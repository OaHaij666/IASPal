"""Whole archive selection through the same CLI used by users."""
from contextlib import redirect_stdout
from pathlib import Path
import io
import json
import shutil
import tempfile
import unittest
import zipfile

import py7zr

import convert
from ias_read import archive
from test_archives import patch, lua, lua_literal
from test_ordinary import make_armor
from test_end_to_end import synthetic_skin
import stock_rigs


class MixedPackage(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        _, self.ext = synthetic_skin(self.root)
        self.bundle = self.root / 'bundle'
        self.skin = self.bundle / '人物'
        self.addon = self.skin / 'Addon'
        self.extra = self.skin / 'optional'
        self.skin.mkdir(parents=True)
        self.manifest = self.skin / 'manifest.json'
        self.manifest.write_text(json.dumps(dict(Name='Correct', Options=[{'Include':['addon']}])), encoding='utf8')

    def cli(self, path=None, fail=False):
        capture = io.StringIO()
        with redirect_stdout(capture):
            code = convert.main([str(path or self.bundle), '--check', '--json', '--materials', str(self.ext)])
        self.assertEqual(code,int(fail),capture.getvalue()[:400])
        return json.loads(capture.getvalue())

    def pack(self, suffix='zip'):
        target = self.root / ('mixed.'+suffix)
        writer = zipfile.ZipFile if suffix=='zip' else py7zr.SevenZipFile
        with writer(target, 'w') as z:
            for p in self.bundle.rglob('*'):
                if p.is_file():
                    z.write(p,p.relative_to(self.bundle).as_posix())
        return target

    def test_unowned_manifests_and_credits(self):
        make_armor(self.addon)
        docs = self.bundle / 'docs'
        docs.mkdir()
        (docs/'manifest.json').write_text('{"Name":"Ignore me"}')
        for folder in (self.skin,docs):
            (folder/'credits.json').write_text('{}')
        for source in (self.bundle,self.pack(),self.pack('7z')):
            with self.subTest(source=source):
                actual = self.cli(source)
                self.assertEqual(actual['name'],'Correct')
                self.assertEqual(len(actual['equipment']['looks']),4)
        self.manifest.rename(self.skin/'metadata.json')
        self.assertEqual(self.cli()['name'],'bundle')

    def test_manifest_precedes_same_name_and_ordinary_route(self):
        make_armor(self.addon)
        before = self.cli()
        shutil.copytree(self.addon,self.extra)
        patch(self.extra,('lua',7,lua('error("unused")')),arc=0x1234)
        for source in (self.bundle,self.pack(),self.pack('7z')):
            with self.subTest(source=source):
                report = self.cli(source)
                self.assertEqual(report['rig'],'stock')
                self.assertEqual(report['asset_folder'],before['asset_folder'])

    def test_ias_honors_scope_before_conflict_and_descriptors(self):
        shutil.copytree(self.root/'source', self.addon)
        before = self.cli()
        patch(self.extra,('lua',3,lua('error("no")')),('unit',21,b'unused'),arc=0xbeef)
        self.assertEqual(self.cli(self.pack())['asset_folder'],before['asset_folder'])
        self.manifest.write_text('{"Include":["missing"]}')
        self.cli(self.pack(),fail=True)

    def test_full_shader_scan_even_for_unmounted_ias_and_duplicate_stem(self):
        shutil.copytree(self.root/'source',self.addon)
        patch(self.extra,('shader_library',1,b'not allowed'))
        for source in (self.bundle,self.pack(),self.pack('7z')):
            with self.subTest(source=source):
                self.assertEqual(self.cli(source,fail=True)['type'],'CustomShaderError')

    def test_unrelated_script_and_native_render_config(self):
        self.manifest.rename(self.skin/'metadata.json')
        make_armor(self.addon)
        before=self.cli(self.pack())
        patch(self.extra,('lua',7,lua('error("unused")')),arc=0x1234)
        patch(self.addon,('render_config',42,b'config'),arc=42)
        report=self.cli(self.pack())
        self.assertEqual(report['asset_folder'],before['asset_folder'])
        self.assertTrue(any('忽略' in row for row in report['warnings']))
        patch(self.addon,('render_config',41,b'not native'),arc=42)
        self.assertIn('render_config',self.cli(fail=True)['error'])

    def test_missing_sidecars_and_streamed_units_matter_only_if_active(self):
        make_armor(self.addon)
        patch(self.extra,('unit',33,b'unused',b'gpu',b'stream'),arc=33)
        next(self.extra.glob('*.stream')).unlink()
        self.assertEqual(len(self.cli(self.pack())['equipment']['looks']),4)
        self.manifest.write_text('{}')
        self.assertIn('越界',self.cli(fail=True)['error'])

    def test_cross_archive_overlay_independent_of_numeric_ids(self):
        for a,b in [(5,6),(6,5)]:
            folder=self.root/str(a)
            patch(folder,('texture',42,b'x',b'red'),arc=a)
            patch(folder,('texture',42,b'x',b'blue'),arc=a,slot=1)
            patch(folder,('texture',42,b'x',b'blue'),arc=b)
            with self.assertRaisesRegex(ValueError,'冲突'):
                archive(folder)

    def test_unrelated_prop_package_with_own_manifest(self):
        make_armor(self.addon)
        sibling = self.bundle/'prop'
        patch(sibling,('unit',29,b'not an armor'),('lua',7,lua('error("unused")')),arc=0x1234)
        (sibling/'manifest.json').write_text('{"Name":"prop"}')
        got=self.cli(self.pack())
        self.assertEqual(got['name'],'Correct')
        self.assertEqual(len(got['equipment']['looks']),4)
        make_armor(sibling,codes=('DP-53',))
        self.assertIn('多份人物',self.cli(fail=True)['error'])

    def test_ordinary_wrapped_by_aq_multiple_owners(self):
        # Recreate the layout of ordinary._write_model with private Unit aliases,
        # a common namespace, and one schema-1 legacy descriptor per outfit.
        folder=self.root/'unwrapped'
        make_armor(folder)
        records=archive(folder)
        rows=[]
        aliases={}
        for code in ['EX-03','EX-16']:
            shapes,eq,routes,profiles={},{},{},{}
            for arc,label,r in stock_rigs.equipment():
                if label.split()[0]!=code:
                    continue
                domain='head' if r['domain']=='helmet' else 'body'
                eq[domain]=dict(archive=r['family'],sourceArchive=arc,equipment=r['key'])
                ids=[p['resource'] for p in r['parts']]
                shapes.setdefault(domain,{})[str(r['shape'])]=ids
                for key in ids:
                    if key not in aliases:
                        rec=records['unit',key]
                        private=len(aliases)+101
                        aliases[key]=f'{private:016x}'
                        rows.append(('unit',private,rec.data,rec.payload() if rec.length else b''))
                    routes[key]=[aliases[key],domain]
                    profiles[aliases[key]]=[]
            model=dict(id='ordinary_'+'a'*32+'_body_'+eq['body']['equipment'],
                       domains={'body':[],'head':[]},name=code,ordinaryReplacement=True,
                       equipment=eq,shapes=shapes)
            desc=dict(schema=1,rig='legacy',model=model,profiles=profiles,routes=routes)
            rows.append(('lua',len(rows),lua('local model='+lua_literal(desc))))
        patch(self.addon,*rows)
        got=self.cli(self.pack())
        self.assertEqual((got['rig'],got['physics_profiles']),('stock',0))
        self.assertEqual(len(got['equipment']['looks']),4)
        key,idx,data=rows[-1]
        rows[-1]=(key,idx,data.replace(b'a'*32,b'b'*32))
        patch(self.addon,*rows)
        self.assertIn('独立',self.cli(fail=True)['error'])

    def test_omit_units_does_not_remove_supplied_materials(self):
        make_armor(self.addon)
        data=convert.prepare(self.bundle,self.root/'work',materials=self.ext)
        key=next(iter(data[2]['_stock']))
        profile=self.root/'repair.json'
        profile.write_text(json.dumps({'omit_units':[key]}))
        with self.assertRaisesRegex(ValueError,'仍含包内材质'):
            convert.prepare(self.bundle,self.root/'work2',profile,self.ext)
        profile.write_text('{"omit_units":"all"}')
        with self.assertRaisesRegex(ValueError,'omit_units'):
            convert.prepare(self.bundle,self.root/'work3',profile,self.ext)

    def test_visible_complete_looks_survive_a_partial_accessory(self):
        self.manifest.rename(self.skin/'metadata.json')
        make_armor(self.addon)
        original, = make_armor(self.root/'other',codes=('DP-53',),domains=('body',))
        arc = original.name.split('.')[0]
        item = next(i for i in stock_rigs.recipes(arc)[0]['parts'] if i['cell']==12)
        name = item['resource']
        rec = archive(original.parent)['unit',name]
        patch(self.addon,('unit',int(name,16),rec.data,rec.payload()),arc=int(arc,16))
        report = self.cli(self.pack())
        self.assertEqual({e['body'] for e in report['equipment']['looks']},
                         {k+'-'+s for k in ('EX-03','EX-16') for s in ('stocky','slim')})
        self.assertTrue(report['warnings'])


if __name__=='__main__':
    unittest.main()
