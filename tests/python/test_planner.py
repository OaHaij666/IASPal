"""Synthetic appearance routing and independent planner decisions."""
from copy import deepcopy
import errno
import json
import os
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import convert
import planner


def suit():
    group = dict(id='dye', label='套装', default='plain', options=[
        dict(id='plain', label='原色', routes={}),
        dict(id='blue', label='蓝色', routes={'shirt':'blueShirt','boots':'blueBoots'}),
        dict(id='half', label='单换', routes={'boots':'blueBoots'}),
        dict(id='duplicate', routes={'boots':'blueBoots'})])
    return dict(rig='pose164', profiles={}, model=dict(id='mock', name='示例',
        shapes=dict(body={'large':['shirt','boots'], 'other':['one']}, head={'visor':['mask']}),
        domains=dict(body=[group], head=[])), routes={
            'one':['jumpsuit','body'],'shirt':['shirtBase','body'],
            'boots':['bootsBase','body'],'mask':['face','head']})


def bind():
    anchors = {key:('root',(0,0,0)) for key in planner.CORE}
    for s in 'lr':
        for a,b,c in planner.LIMBS:
            names = [s+'_'+k for k in (a,b,c)]
            anchors[names[0]] = ('hips',(0,0,.9))
            anchors[names[1]] = (names[0],(0,0,.5))
            anchors[names[2]] = (names[1],(0,0,.1))
    return anchors


class Planning(unittest.TestCase):
    def setUp(self):
        self.calls = []
        self.bad = set()
        self.m = suit()
        self.ph = {}
        self.r = {}
        reader = patch.object(planner, 'inspect_unit', self.inspect)
        reader.start()
        self.addCleanup(reader.stop)

    def inspect(self, m,ph,fid):
        self.calls.append(fid)
        if fid in self.bad or fid in ph:
            raise ValueError('broken '+fid)
        return ({},[]) if fid == 'empty' else (bind(), ['material'])

    def prepare(self, **profile):
        m = deepcopy(self.m)
        warnings = []
        planner.normalize(self.r,m,profile,warnings)
        m.update(_profile=profile,_warnings=warnings,
                 _plan=planner.analyze(self.r,m,self.ph,profile,warnings))
        return None,self.r,m,self.ph

    def test_sparse_group_multiple_routes_and_dedup(self):
        m = self.prepare(options={'套装':'单换'})[2]
        chosen, active = planner.project(m,'large','visor')
        self.assertEqual(chosen,dict(shirt='shirtBase',boots='blueBoots',mask='face'))
        _, menu = planner.visible_menu(chosen,active,[])
        self.assertEqual([o['id'] for o in menu[0]['options']],['plain','blue','half'])
        self.assertEqual(menu[0]['options'][1]['routes'],dict(shirt='blueShirt',boots='blueBoots'))
        self.assertEqual(menu[0]['options'][0]['routes'],dict(shirt='shirtBase',boots='bootsBase'))
        self.assertEqual(self.calls.count('face'),1)
        self.assertEqual(self.calls.count('blueBoots'),1)

    def test_author_order_breaks_tie_without_favoring_numeric_shapes(self):
        s = self.m['model']['shapes']
        s['body']['0'] = s['body']['large']
        s['head']['3'] = s['head']['visor']
        plan = self.prepare()[2]['_plan']
        self.assertEqual((plan['body'],plan['head']), ('large','visor'))

    def test_alternate_failure_does_not_drop_selected_shape_or_option(self):
        self.bad.add('blueBoots')
        prepared = self.prepare()
        self.assertEqual(prepared[2]['_plan']['body'],'other')
        args = SimpleNamespace(option=['dye=plain'])
        plan = convert.settings(prepared,args)[2]['_plan']
        self.assertEqual(plan['body'],'large')
        self.assertFalse(plan['valid'])
        self.assertIn('非当前差分',plan['reason'])
        args.selected_only=True
        new = convert.settings(prepared,args)[2]['_plan']
        self.assertTrue(new['valid'])
        self.assertNotIn('blueBoots',new['candidates'][0]['units'])
        args.body='other'
        with self.assertRaisesRegex(ValueError,'没有适用'):
            convert.settings(prepared,args)

    def test_exports_are_independent_even_when_gui_resets_profile_scale(self):
        original = self.prepare(scale=1.2,options={'dye':'blue'})
        args = SimpleNamespace(option=['dye=half'],progress=lambda _:None)
        m = convert.settings(original,args)[2]
        self.assertIsNone(m['_plan']['scale'])
        self.assertAlmostEqual(m['_plan']['auto_scale'],1.01)
        self.assertEqual(next(planner.groups(m['model']))['default'],'half')
        self.assertEqual(next(planner.groups(original[2]['model']))['default'],'blue')
        self.assertEqual(original[2]['_plan']['scale'],1.2)

    def test_fallback_only_when_not_pinned(self):
        data = self.prepare()
        with patch.object(convert,'build_candidate',side_effect=[ValueError('bad vertex'),'passed']) as f:
            self.assertEqual(convert.load_mesh(data),'passed')
            self.assertEqual(f.call_count,2)
            self.assertEqual(data[2]['_plan']['body'],'other')
            self.assertIn('bad vertex',data[2]['_plan']['warnings'][-1])
        with patch.object(convert,'build_candidate',side_effect=ValueError('bad mesh')) as f:
            with self.assertRaisesRegex(ValueError,'bad mesh'):
                convert.load_mesh(self.prepare(body='large'))
            self.assertEqual(f.call_count,1)

    def test_empty_route_cannot_hide_entire_character(self):
        self.m['model']['shapes'] = {'body':{'only':['boots']}}
        self.m['routes']['boots'][0]='empty'
        p = self.prepare()[2]['_plan']
        self.assertFalse(p['valid'])
        self.assertIn('均隐藏',p['reason'])
        m = self.prepare(selected_only=True,options={'dye':'blue'})[2]
        self.assertTrue(m['_plan']['valid'])

    def test_option_aliases_and_ambiguous_labels(self):
        g = self.m['model']['domains']['body'][0]
        g['options'][1]['label']='原色'
        with self.assertRaisesRegex(ValueError,'重名'):
            self.prepare(options={'dye':'原色'})
        with self.assertRaisesRegex(ValueError,'重复设置'):
            planner.apply_options(self.m['model'], [('dye','blue'),('套装','plain')])
        g['default']='missing'
        self.assertIn('默认项', self.prepare()[2]['_plan']['warnings'][0])

    def test_cross_domain_group_collision_and_invalid_ownership(self):
        model = self.m['model']
        model['domains']['head'] = [dict(id='dye',options=[
            dict(id='up',routes={}),dict(id='down',routes={'mask':'visorDown'})])]
        m = self.prepare()[2]
        self.assertEqual([g['id'] for g in planner.groups(m['model'])],['body.dye','head.dye'])
        model['domains']['head'][0]['options'][0]['routes']={'boots':'wrong'}
        with self.assertRaisesRegex(ValueError,'路由'):
            self.prepare()

    def test_no_physics_keeps_all_renderable_choices(self):
        self.ph={'face':{'rules':[{}]}}
        p = self.prepare()
        self.assertFalse(p[2]['_plan']['valid'])
        args = SimpleNamespace(option=[],no_physics=True)
        plan = convert.settings(p,args)[2]['_plan']
        self.assertTrue(plan['valid'])
        self.assertFalse(plan['physics'])
        self.assertEqual(plan['candidates'][0]['groups'],1)

    def test_explicit_remap_and_wrong_model_id(self):
        with self.assertRaisesRegex(ValueError,'model_id'):
            self.prepare(model_id='other')
        with self.assertRaisesRegex(ValueError,'未引用'):
            self.prepare(unit_map={'typo':'alt'})
        self.r={('unit','alt'):None}
        self.m['profiles']={'alt':[[1,'HandL']]}
        m=self.prepare(unit_map={'blueShirt':'alt'},bone_map={'HandL':'l_hand'})[2]
        self.assertEqual(next(planner.groups(m['model']))['options'][1]['routes']['shirt'],'alt')
        self.assertEqual(m['_bone_map'],{'HandL':'l_hand'})
        with self.assertRaisesRegex(ValueError,'未知源骨骼'):
            self.prepare(bone_map={'Typo':'l_hand'})

    def test_fit_uses_both_legs_and_rejects_invalid_kinematics(self):
        a=bind()
        a['l_foot']=('l_knee',(0,0,.06))
        self.assertAlmostEqual(planner.fit(a),.808/.82)
        a['r_foot']=('r_knee',(0,0,.3))
        with self.assertRaisesRegex(ValueError,'腿高'):
            planner.fit(a)
        self.assertEqual(planner.fit(a,1.1),1.1)
        a['r_foot']=('root',(0,0,.3))
        with self.assertRaisesRegex(ValueError,'层级'):
            planner.fit(a,1.1)
        del a['l_hand']
        with self.assertRaisesRegex(ValueError,'l_hand'):
            planner.fit(a)

    def test_profile_rejects_bad_or_ambiguous_inputs(self):
        with tempfile.TemporaryDirectory() as d:
            path=Path(d)/'repair.json'
            for raw in ['{"schema":1,"schema":1}', '{"plan":{}}','{"physics":1}',
                        '{"scale":NaN}','{"scale":2}','{"head":3}','{"options":[]}']:
                path.write_text(raw,encoding='utf-8')
                with self.subTest(raw=raw),self.assertRaises(ValueError):
                    planner.read_profile(path)
            path.write_text(json.dumps({'schema':1,'selected_only':False}),encoding='utf-8-sig')
            self.assertFalse(planner.read_profile(path)['selected_only'])

    @unittest.skipIf(os.name=='nt','Only applies to Linux filesystems lacking hard links')
    def test_publish_does_not_clobber_on_fat_filesystem(self):
        with tempfile.TemporaryDirectory() as d:
            stage,dest=Path(d)/'tmp',Path(d)/'existing.zip'
            stage.write_bytes(b'new')
            with patch('os.link',side_effect=OSError(errno.EOPNOTSUPP,'no link')):
                convert.publish(stage,dest,False)
                self.assertEqual(dest.read_bytes(),b'new')
                dest.write_bytes(b'protected')
                with self.assertRaises(FileExistsError):
                    convert.publish(stage,dest,False)
                self.assertEqual(dest.read_bytes(),b'protected')


if __name__ == '__main__':
    unittest.main()
