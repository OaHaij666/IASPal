"""Synthetic stock patches through the real readers, planner, cooker and CLI."""
from contextlib import redirect_stdout
import io
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch as replace
import zipfile

import numpy as np
from PIL import Image
import convert
import cooked
from ias_read import literal
import ordinary
import stock_rigs
from test_archives import patch, lua
from test_end_to_end import BODY, CAP, HIDDEN, part, synthetic_skin
from test_lod import put
from test_materials import descriptor


def transforms():
    nodes = stock_rigs.standard_skeleton()
    n = len(nodes)
    t = bytearray(16+136*n)
    put(t,0,n)
    for i,node in enumerate(nodes):
        struct.pack_into('<16f',t,16+64*(n+i),*node['global_bind'])
        struct.pack_into('<HH',t,16+128*n+4*i,i,node['parent'])
        put(t,16+132*n+4*i,int(node['hash'],16))
    return t


def make_armor(path, *, codes=('EX-03','EX-16'), domains=('body','helmet'), corrupt=None):
    # The source supplies no Bones. Use the actual stock hash for hips in palette 1.
    t = transforms()
    if corrupt:
        corrupt(t)
    primary = []
    for arc in stock_rigs.archives():
        recipes = stock_rigs.recipes(arc)
        if not recipes or stock_rigs._record(arc)['name'].split()[0] not in codes:
            continue
        if recipes[0]['domain'] not in domains:
            continue
        slots = {p['resource']:p['cell'] for r in recipes for p in r['parts']}
        records = []
        for fid, cell in slots.items():
            kind = CAP if cell==0 else BODY if cell==12 else HIDDEN
            _,_,data,*gpu = part(kind,t)
            struct.pack_into('<Q',data,8,0)
            put(data,1008,2)
            records.append(('unit',int(fid,16),data,*gpu))
        primary.append(patch(path,*records,arc=int(arc,16)))
    return primary


class StockConversion(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.path = self.root/'普通'
        _,self.extra = synthetic_skin(self.root)

    def cli(self,*args,source=None,fail=False,materials=True):
        capture = io.StringIO()
        argv = [str(source or self.path),'--json',*map(str,args)]
        if materials:
            argv.extend(['--materials',str(self.extra)])
        with redirect_stdout(capture):
            code = convert.main(argv)
        self.assertEqual(code,int(fail),capture.getvalue()[:900])
        return json.loads(capture.getvalue())

    def test_complete_sets_route_together_and_share_identical_render_resources(self):
        make_armor(self.path)
        listing = self.cli('--list')
        pairs = [(c['body'],c['head']) for c in listing['plan']['candidates'] if c['valid']]
        self.assertEqual(pairs,[(k+'-'+s,k) for k in ('EX-03','EX-16') for s in ('stocky','slim')])
        self.assertFalse(listing['plan']['physics'])
        self.assertFalse(any(b.get('supplied') for b in listing['model']['bindings'].values()))
        dest = self.root/'converted.zip'
        result = self.cli('--body','EX-16-slim','--game-runtime','lua','-o',dest)
        self.assertEqual(result['head'],'EX-16')
        self.assertEqual(result['rig'],'stock')
        self.assertEqual(result['render_components'],2)
        self.assertEqual(result['equipment']['unique_appearances'],1)
        self.assertEqual(result['chains'],0)
        with zipfile.ZipFile(dest) as z:
            self.assertIsNone(z.testzip())
            self.assertFalse(any(k.endswith('ias_solver.lua') for k in z.namelist()))
            data = literal(z.read(next(k for k in z.namelist() if k.endswith('/avatar.lua'))).decode()[7:])
        group, = data['options']
        self.assertEqual(group['default'],'EX-16-slim/EX-16')
        self.assertEqual(len(group['options']),4)
        for opt, look in zip(group['options'],result['equipment']['looks']):
            self.assertEqual(set(opt['routes']),set(data['chosen']))
            self.assertEqual(set(opt['routes'].values())-{'hidden'},set(look['visible']))
            self.assertEqual(len(look['visible']),2)
            if opt['id']==group['default']:
                self.assertEqual(opt['routes'],data['chosen'])
        self.assertEqual(len(data['shared_meshes']),2)

    def test_selected_only_and_incompatible_head(self):
        make_armor(self.path)
        result = self.cli('--check','--selected-only','--body','EX-16-slim')
        self.assertEqual(len(result['equipment']['looks']),1)
        self.assertEqual(result['groups'],0)
        self.assertEqual(result['variants'],2)
        error = self.cli('--check','--body','EX-03-slim','--head','EX-16',fail=True)
        self.assertIn('--list',error['error'])

    def test_missing_material_and_loose_triplet_scope(self):
        main, = make_armor(self.path,codes=('DP-53',),domains=('body',))
        patch(self.path,('lua',3,lua('error("no")')),slot=7)
        self.assertFalse(self.cli('--list',source=main,materials=False)['plan']['valid'])
        result = self.cli('--check',source=main)
        self.assertEqual(result['head'],ordinary.NO_HEAD)
        self.assertIn('主文件',self.cli('--list',source=str(main)+'.gpu_resources',fail=True)['error'])
        self.cli('--check',fail=True)  # a malformed Lua file must not fall through

    def test_helmet_only_is_not_a_playable_character(self):
        make_armor(self.path,codes=('DP-53',),domains=('helmet',))
        self.assertIn('纯头盔',self.cli('--check',fail=True)['error'])

    def test_ambiguous_helmets_not_auto_attached(self):
        make_armor(self.path,codes=('DP-53',),domains=('body',))
        make_armor(self.path,domains=('helmet',))
        self.assertEqual(self.cli('--check')['head'],ordinary.NO_HEAD)
        report = self.cli('--check','--head','EX-16')
        self.assertEqual([x['head'] for x in report['equipment']['looks']],['EX-16','EX-16'])

    def test_helmet_owned_by_one_set_is_not_attached_to_another(self):
        make_armor(self.path,codes=('DP-53',))
        make_armor(self.path,codes=('EX-03',),domains=('body',))
        listed = self.cli('--list')
        self.assertEqual(listed['model']['equipment']['body']['EX-03-slim']['heads'],[ordinary.NO_HEAD])

    def test_manifest_independent_slots_and_shader_scanned_even_if_excluded(self):
        for name in ('body','helmet'):
            make_armor(self.path/name,codes=('DP-53',),domains=(name,))
        meta = {'Name':'普通测试','Author':'Tester','Options':[{'Include':['body']},{'Include':['helmet']}],
                'Exclude':['alt']}
        (self.path/'manifest.json').write_text(json.dumps(meta))
        result = self.cli('--check')
        self.assertEqual((result['name'],result['author'],result['head']),('普通测试','Tester','DP-53'))
        patch(self.path/'alt',('material',987,descriptor('0000000000000000',{}).data,b'program'))
        dest = self.root/'armor.zip'
        with zipfile.ZipFile(dest,'w') as z:
            for f in self.path.rglob('*'):
                if f.is_file():
                    z.write(f,'addon/'+f.relative_to(self.path).as_posix())
        self.assertEqual(self.cli('--list',source=dest,fail=True)['type'],'CustomShaderError')

    def test_exclusive_versions_not_silently_combined(self):
        for name in ('DP-53','EX-03'):
            make_armor(self.path/name,codes=(name,))
        (self.path/'manifest.json').write_text(json.dumps({'Options':[{'Include':['DP-53']},{'Include':['EX-03']}]}))
        self.assertIn('互斥',self.cli('--check',fail=True)['error'])

    def test_bad_hierarchy_is_detected_before_rest_pose_replacement(self):
        def corrupt(t):
            struct.pack_into('<HH',t,16+128*64+4,1,2)
        make_armor(self.path,codes=('DP-53',),corrupt=corrupt)
        self.assertIn('循环',self.cli('--check',fail=True)['error'])

    def test_missing_original_reference_is_local_to_one_candidate(self):
        make_armor(self.path)
        get = stock_rigs.rig_for
        def missing(arc,key):
            if arc=='3a169e8ac4b9c62e':
                raise stock_rigs.StockRigError('缺少原版骨架记录')
            return get(arc,key)
        with replace.object(stock_rigs,'rig_for',missing):
            result = self.cli('--check')
        self.assertEqual({x['head'] for x in result['equipment']['looks']},{'EX-03'})


class StockDetails(unittest.TestCase):
    def test_shared_whole_recipe_preserves_explicit_armor_owners(self):
        def recipe(arc,key):
            return arc,arc,dict(domain='body',key=key,shape=0,
                                parts=[dict(resource='common',cell=1)])
        data = [recipe('armor1','a'),recipe('armor1','alias'),recipe('armor2','b')]
        with replace.object(stock_rigs,'equipment',lambda: iter(data)):
            rows = ordinary.identify({'common':{'armor1','armor2'}})['body']
            self.assertEqual([r['archive'] for r in rows],['armor1','armor2'])
            self.assertEqual(len(rows[0]['alternatives']),1)
            row, = ordinary.identify({'common':{ordinary.BOOT}})['body']
            self.assertEqual(len(row['alternatives']),2)

    def test_complete_cell_and_physical_ownership(self):
        def recipe(arc, parts, family=None):
            return arc,arc,dict(domain='body',key=arc,shape=0,family=family or arc,
                                parts=[dict(resource=r,cell=k) for r,k in parts])
        data = [recipe('A',[('a',0),('b',1),('c',1)]),recipe('B',[('a',0),('d',1)]),
                recipe('C',[('a',0),('x',2)],'A')]
        with replace.object(stock_rigs,'equipment',lambda: iter(data)):
            self.assertFalse(ordinary.identify({'a':{ordinary.BOOT}})['body'])
            row, = ordinary.identify({'a':{'A'},'b':{'A'}})['body']
            self.assertEqual((row['parts'],row['absent_cells']),(['a'],[1]))
            self.assertFalse(ordinary.identify({'x':{ordinary.BOOT}})['body'])
            self.assertFalse(ordinary.identify({'d':{'A'}})['body'])

    def test_alternate_requires_the_entire_common_pose(self):
        def rig(arc,key):
            return dict(nodes=[['one',0,[1.]],['two',0,[2. if key=='x' else 3.]]])
        rec = [dict(key='k',shape=s,parts=[dict(cell=1,resource=r)]) for s,r in enumerate('xy')]
        row = dict(archive='A',equipment='k',cells={'x':1})
        raw = [dict(hash='one',global_bind=[1.]),dict(hash='two',global_bind=[3.])]
        with replace.object(stock_rigs,'rig_for',rig), replace.object(stock_rigs,'recipes',lambda _:rec), \
             replace.object(stock_rigs,'units',lambda _:set('xy')):
            def pose():
                return ordinary.reference(row,'x',dict(raw=raw),{'one','two'})['pose']
            self.assertEqual(pose(),'alternate')
            raw[0]['global_bind'] = [1.001]
            self.assertEqual(pose(),'authored')
            raw[0]['global_bind'] = [1.]
            rec[0]['parts'].append(dict(cell=1,resource='z'))
            self.assertEqual(pose(),'authored')

    def test_bind_shift_is_weighted_in_source_axes(self):
        def node(x):
            mat = np.eye(4)
            mat[0,3] = x
            return dict(name='joint',global_bind=mat.T.ravel())
        args = [np.array([[0,1]]),np.array([[51,204]]),np.zeros((1,3)),np.array([[0.,1,0]]),
                np.array([-1.,1,1]),{}]
        pos,normal = ordinary.rebind([node(1),node(0)],[node(0),node(0)],*args)
        np.testing.assert_allclose(pos,[[.2,0,0]])
        np.testing.assert_allclose(normal,[[0,1,0]])

    def test_no_artificial_ik_anchors_for_accessory(self):
        model = dict(equipment=dict(body=dict(A=dict(parts=['f'],absent_cells=[1]))))
        for names in ({'head'},{'chest'}):
            with self.assertRaises(ValueError):
                ordinary.check_coverage(model,[dict(body='A',visible=['f'])],{'f':names})

    def test_band_decoder_matches_independent_channels_and_rejects_truncation(self):
        for codec,width,height,limit,factor in [('BC1',8196,4,4096,4),('BC3',100,260,128,4)]:
            size = width*height//16*(8 if codec=='BC1' else 16)
            raw = (bytes(range(256))*(1+size//256))[:size]
            expected = Image.frombytes('RGBA',(width,height),raw,'bcn',(int(codec[-1]),codec))
            expected = Image.merge('RGBA',[c.reduce(factor) for c in expected.split()])
            image = cooked._bc_strip_decode(io.BytesIO(raw),width,height,codec,'test',limit)
            self.assertEqual(image.tobytes(),expected.tobytes())
            with self.assertRaisesRegex(ValueError,'不完整'):
                cooked._bc_strip_decode(io.BytesIO(raw[:-1]),width,height,codec,'test',limit)


if __name__ == '__main__':
    unittest.main()
