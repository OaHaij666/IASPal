"""Synthetic IAS containers. No downloaded skins, solver, game or Lua runtime."""
import json
from pathlib import Path
import struct
import tempfile
import unittest
import zipfile

import py7zr

import convert
from ias_read import TYPES, archive, descriptors, literal, uid


TYPE_ID = {name: key for key, name in TYPES.items()}
MODEL = """
-- AQ-style entry point, with whitespace and a literal declaration
local model =
{
    ["schema"] = 1, ["rig"] = "pose164",
    ["model"] = {
        ["name"] = "合成测试", ["domains"] = {},
        ["shapes"] = { ["body"] = { ["wide"] = { "torso" } } }
    },
    ["routes"] = { ["torso"] = {"000000000000000a", "body"} },
    ["profiles"] = { ["000000000000000a"] = {} }
} -- trailing comment
error("the loader must not execute this")
"""


def lua_literal(obj):
    if obj is None: return 'nil'
    if isinstance(obj,list):
        return '{'+','.join(map(lua_literal,obj))+'}'
    if isinstance(obj,dict):
        return '{'+','.join('['+lua_literal(k)+']='+lua_literal(v) for k,v in obj.items())+'}'
    if isinstance(obj,str):
        return '"'+''.join('\\%03d'%ord(c) if ord(c)<32 else '\\'+c if c in '"\\' else c for c in obj)+'"'
    return json.dumps(obj,allow_nan=False)

def lua(text):
    blob = text.encode('utf-8-sig')
    return struct.pack('<II', len(blob), 2) + blob


def patch(root, *rows, arc=0x1234, slot=0):
    """Write a 7Q6I directory and nonzero stream/GPU offsets."""
    root.mkdir(parents=True, exist_ok=True)
    path = root / f'{arc:016x}.patch_{slot}'
    types = set(row[0] for row in rows)
    header = bytearray(72 + 32*len(types) + 80*len(rows))
    struct.pack_into('<III', header, 0, 0xf0000011, len(types), len(rows))
    payload, gpu, stream = bytearray(), bytearray(b'GPU'), bytearray(b'STREAM')
    for i, (kind, fid, data, *sidecars) in enumerate(rows):
        g, s = (sidecars + [b'', b''])[:2]
        struct.pack_into('<7Q6I', header, 72 + 32*len(types) + 80*i,
                         fid, TYPE_ID[kind], len(header)+len(payload),
                         len(stream), len(gpu), 0, 0, len(data), len(s), len(g), 0, 0, 0)
        payload += data
        gpu += g
        stream += s
    path.write_bytes(header + payload)
    if len(gpu) > 3:
        Path(str(path)+'.gpu_resources').write_bytes(gpu)
    if len(stream) > 6:
        Path(str(path)+'.stream').write_bytes(stream)
    return path


class ArchiveTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.main = self.root / '模型'
        self.extra = self.root / '材质'
        self.work = self.root / 'work'

    def test_numeric_material_layers_include_sidecars(self):
        patch(self.main, ('material', 2, b'new'), ('texture', 3, b'tex', b'blue'), slot=10)
        patch(self.main, ('material', 2, b'old'), ('texture', 3, b'tex', b'pink'), slot=2)
        notices = []
        records = archive(self.main, notices=notices)
        self.assertEqual(records['material', uid(2)].data, b'new')
        self.assertEqual(records['texture', uid(3)].payload(), b'blue')
        self.assertEqual(len(notices), 2)
        self.assertTrue(all('.patch_10' in text for text in notices))

    def test_conflicting_archives_and_same_slot(self):
        for name, arc, slot in [('other', 0x4321, 9), ('same', 0x1234, 2)]:
            with self.subTest(name=name):
                folder = self.main / name
                patch(folder, ('material', 2, b'first'), slot=2)
                patch(folder/'other', ('material', 2, b'second'), arc=arc, slot=slot)
                with self.assertRaisesRegex(ValueError, '冲突'):
                    archive(folder)

    def test_identical_texture_ids_compare_payloads(self):
        row = ('texture', 2, b'header', b'red')
        patch(self.main, row)
        patch(self.main, ('texture', 1, b'x', b'padding'), row, arc=0x4321)
        self.assertEqual(archive(self.main)['texture', uid(2)].payload(), b'red')
        patch(self.main, ('texture', 2, b'header', b'tan'), arc=0x4321)
        with self.assertRaisesRegex(ValueError, '冲突'):
            archive(self.main)

    def test_unit_changes_cannot_shadow_lower_slots(self):
        patch(self.main, ('unit', 9, b'original'))
        patch(self.main, ('unit', 9, b'revised'), slot=4)
        with self.assertRaisesRegex(ValueError, '冲突'):
            archive(self.main)

    def test_texture_stream_priority_and_gpu_fallback(self):
        path = patch(self.main, ('texture', 5, b'hdr', b'tail', b'full'),
                     ('texture', 6, b'hdr', b'other'))
        Path(str(path)+'.stream').rename(str(path)+'.STREAM')
        records = archive(self.main)
        self.assertEqual(records['texture', uid(5)].payload(), b'full')
        self.assertEqual(records['texture', uid(6)].payload(), b'other')

    def test_truncated_texture_and_streamed_geometry_are_rejected(self):
        path = patch(self.main, ('texture', 1, b'hdr', b'gpu', b'full'))
        Path(str(path)+'.stream').write_bytes(b'bad')
        with self.assertRaisesRegex(ValueError, '越界'):
            archive(self.main)
        patch(self.main, ('unit', 1, b'hdr', b'gpu', b'full'))
        with self.assertRaisesRegex(ValueError, '流式网格'):
            archive(self.main)

    def test_static_lua_model_and_physics(self):
        physics = 'return\n{["unit"]="tail",["definition"]={["on"]=true,["v"]={-1.2e-3,false}}};'
        patch(self.main, ('lua', 1, lua(MODEL)), ('lua', 2, lua(physics)))
        model, defs = descriptors(archive(self.main))
        self.assertEqual(model['model']['name'], '合成测试')
        self.assertEqual(defs, {'tail': {'on': True, 'v': [-.0012, False]}})

    def test_lua_rejects_computed_values_and_duplicate_keys(self):
        for text in ('{["x"]=f()}', '{["x"]=1,["x"]=2}', '{1e999}', '{} .. "x"'):
            with self.subTest(text=text), self.assertRaises(ValueError):
                literal(text)
        patch(self.main, ('lua', 1, lua(MODEL.replace('} -- trailing', '} or f() -- trailing'))))
        with self.assertRaisesRegex(ValueError, '动态计算'):
            descriptors(archive(self.main))

    def test_rejects_multiple_models(self):
        patch(self.main, ('lua', 1, lua(MODEL)), ('lua', 2, lua(MODEL)))
        with self.assertRaisesRegex(ValueError, '2 份人物描述'):
            convert.prepare(self.main, self.work)

    def test_empty_lua_tables_preserve_diagnostics(self):
        model = MODEL.replace('{ ["000000000000000a"] = {} }', '{}')
        for missing_route in (False, True):
            if missing_route:
                model = model.replace('{ ["torso"] = {"000000000000000a", "body"} }', '{}')
            patch(self.main, ('lua', 1, lua(model)))
            with self.subTest(missing_route=missing_route):
                report = convert.inspection(convert.prepare(self.main, self.work))
                self.assertEqual(report['units'], {})
                self.assertIsInstance(report['routes'], dict)
                self.assertFalse(report['plan']['valid'])
                self.assertIn('路由' if missing_route else '缺少模型', report['plan']['reason'])

    def test_recognizes_companion_bundles(self):
        self.main.mkdir()
        (self.main/'mod_group.json').write_text('{}', encoding='utf-8')
        companion = self.root / 'skeleton.hd2irpack.zip'
        with zipfile.ZipFile(companion, 'w') as z:
            z.writestr('nested/mod_group.json', '{}')
        for path in (self.main, companion):
            with self.subTest(path=path), self.assertRaisesRegex(ValueError, 'hd2irpack'):
                convert.prepare(path, self.work)

    def test_nested_7z_with_patch_and_manifest(self):
        patch(self.main, ('lua', 1, lua(MODEL)), ('texture', 2, b'hdr', b'gpu', b'full'))
        path = self.root / '成品.7z'
        with py7zr.SevenZipFile(path, 'w') as z:
            for file in self.main.iterdir():
                z.write(file, '成品/patches/'+file.name)
            z.writestr(b'{}', '成品/manifest.json')
            z.writestr(b'{}', 'source/mod_group.json')
        source, resources, model, _ = convert.prepare(path, self.work)
        self.assertEqual(resources['texture', uid(2)].payload(), b'full')
        self.assertEqual(model['model']['name'], '合成测试')
        self.assertEqual(len(list(source.rglob('manifest.json'))), 1)
        self.assertFalse(list(source.rglob('mod_group.json')))

    def test_zip_rejects_alternative_package_directories(self):
        path = self.root / '多版本.zip'
        with zipfile.ZipFile(path, 'w') as z:
            for version in ('default', 'alternative'):
                z.writestr(version+'/1234123412341234.patch_0', b'duplicate filename')
        with self.assertRaisesRegex(ValueError, '同名文件'):
            convert.prepare(path, self.work)

    def test_zip_materials_add_missing_resources_and_preserve_main(self):
        base = ('material', 1, b'base')
        patch(self.main, ('lua', 1, lua(MODEL)), base)
        patch(self.extra, base, ('texture', 2, b'hdr', b'', b'full'), ('package', 3, b'ignored'))
        extra_zip = self.root / '补充材质.zip'
        with zipfile.ZipFile(extra_zip, 'w') as z:
            for file in self.extra.iterdir():
                z.write(file, 'nested/'+file.name)
            z.writestr('extra.txt', 'ignored')
        result = convert.prepare(self.main, self.work, materials=extra_zip)
        _, resources, meta, _ = result
        self.assertEqual(resources['texture', uid(2)].payload(), b'full')
        self.assertEqual(resources['material', uid(1)].data, b'base')
        self.assertNotIn(('package', uid(3)), resources)
        self.assertEqual(meta['_extra_count'], 1)
        self.assertEqual(meta['_material_pack'], extra_zip)
        self.assertFalse((self.work/'materials'/'extra.txt').exists())
        # Missing body geometry should still allow diagnosis and template export.
        report = convert.inspection(result)
        self.assertFalse(report['plan']['valid'])
        self.assertIn('缺少模型', report['plan']['reason'])
        self.assertEqual(report['template']['body'], 'wide')
        self.assertEqual(report['features']['external_resources'], 1)

    def test_external_pack_rejects_conflicts_and_character_data(self):
        patch(self.main, ('lua', 1, lua(MODEL)), ('texture', 1, b'hdr', b'abc'))
        patch(self.extra, ('texture', 1, b'hdr', b'xyz'))
        with self.assertRaisesRegex(ValueError, '冲突'):
            convert.prepare(self.main, self.work, materials=self.extra)
        for kind in ('lua', 'unit', 'bones'):
            patch(self.extra, ('material', 2, b'base'), (kind, 8, b'other'))
            with self.subTest(kind=kind), self.assertRaisesRegex(ValueError, '仅选择独立材质包'):
                convert.prepare(self.main, self.work, materials=self.extra)


if __name__ == '__main__':
    unittest.main()
