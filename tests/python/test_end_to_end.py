"""A complete, synthetic pose164 Patch → install ZIP conversion.

This intentionally tiny fixture uses real binary streams and no mocked readers,
mesher, texture cooker, CLI, or PAK writer. It is not a playable character.
"""
from contextlib import redirect_stdout
from hashlib import sha1, sha256
import io
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch as mock
import zipfile

import convert
import resources
from ias_read import literal, uid
from test_archives import lua, patch
from test_lod import fixture, put
from test_materials import descriptor


BODY, CAP, HIDDEN = 21, 22, 23
BONES, COLOR = 101, 102
TORSO, ACCESSORY = uid(501), uid(502)


def rig():
    bones = [('root', 0, 0, 0), ('hips', 0, 0, 1), ('chest', 1, 0, 1.4),
             ('head', 2, 0, 1.65)]
    for side, direction in (('l_', -1), ('r_', 1)):
        i = len(bones)
        bones.extend([
            (side+'clavicle', 2, direction*.1, 1.42),
            (side+'shoulder', i, direction*.2, 1.42),
            (side+'elbow', i+1, direction*.45, 1.42),
            (side+'hand', i+2, direction*.7, 1.42),
            (side+'thigh', 1, direction*.11, .92),
            (side+'knee', i+4, direction*.11, .52),
            (side+'foot', i+5, direction*.11, .12),
        ])
    n = len(bones)
    hashes = range(1000, 1000+n)
    labels = struct.pack(f'<II{n}I', n, 0, *hashes)
    transforms = bytearray(16+136*n)
    put(transforms, 0, n)
    profile = []
    for i, (name, parent, x, z) in enumerate(bones):
        labels += name.encode() + b'\0'
        profile.append([i+1, name])
        struct.pack_into('<16f', transforms, 16+64*(n+i),
                         1,0,0,0, 0,1,0,0, 0,0,1,0, x,0,z,1)
        struct.pack_into('<HH', transforms, 16+128*n+4*i, i, parent)
        put(transforms, 16+132*n+4*i, hashes[i])
    return labels, transforms, profile


def part(fid, transforms):
    unit = fixture()
    data = unit.data
    struct.pack_into('<Q', data, 8, BONES)
    put(data, 52, len(data))
    data.extend(transforms)
    if fid == HIDDEN:
        put(data, 48, 0)
        put(data, 100, 0)
        return 'unit', fid, data
    # Two small triangles in the XZ plane with a shared UV seam.
    gpu = unit.payload()
    z = 1.65 if fid == CAP else 1
    stride, = struct.unpack_from('<I', data, 1136+356)
    for i, (u, v) in enumerate([(0,0), (1,0), (0,1), (1,1), (1,0), (0,1)]):
        struct.pack_into('<8e', gpu, stride*i, .2*u-.1,0,z+.2*v, 0,-1,0, u,v)
    return 'unit', fid, data, gpu


def synthetic_skin(root, color=(42, 160, 230, 255), *, rig_kind="pose164"):
    """Return a ZIP and a separate material directory usable with packaged CLI builds."""
    labels, transforms, profile = rig()
    group = dict(id='cap', label='帽子', default='on', options=[
        dict(id='on', label='显示', routes={}),
        dict(id='off', label='收起', routes={ACCESSORY: uid(HIDDEN)})])
    model = dict(schema=1, rig=rig_kind, author='Synthetic', version='1',
                 model=dict(id='test-only', name='合成服装', shapes={'body': {'wide': [TORSO, ACCESSORY]}},
                            domains={'body': [group]}),
                 profiles={uid(fid): profile for fid in (BODY, CAP, HIDDEN)},
                 routes={TORSO:[uid(BODY), 'body'], ACCESSORY:[uid(CAP), 'body']},
                 authorGrips={}, GAIT_RIG={})
    folder = root / 'source'
    patch(folder, ('lua', 7, lua('local model = '+convert.literal(model))),
          ('bones', BONES, labels), *(part(fid, transforms) for fid in (BODY, CAP, HIDDEN)))
    bundle = root / '人物.zip'
    with zipfile.ZipFile(bundle, 'w') as z:
        for file in sorted(folder.iterdir()):
            z.write(file, 'addon/'+file.name)
    # Basic material. Deliberately omit the two optional texture slots.
    extra = root / '材质'
    mat = descriptor('d51d2a873865d4e5', {0xac652e43:uid(COLOR)})
    header = bytearray(148)
    struct.pack_into('<4s4I', header, 0, b'DDS ', 124, 0, 4, 4)
    struct.pack_into('<II4s', header, 76, 32, 4, b'DX10')
    struct.pack_into('<4I', header, 128, 28, 3, 0, 1)
    patch(extra, ('material', 91, mat.data),
          ('texture', COLOR, bytes(192)+header, b'', bytes(color)*16), slot=7)
    return bundle, extra


class ConversionTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.source, self.extra = synthetic_skin(self.root)

    def cli(self, *args, include_materials=True):
        argv = [str(self.source), '--json', *map(str, args)]
        if include_materials:
            argv.extend(['--materials', str(self.extra)])
        capture = io.StringIO()
        with redirect_stdout(capture):
            code = convert.main(argv)
        self.assertEqual(code, 0, capture.getvalue())
        return json.loads(capture.getvalue())

    def test_custom_shader_fails_before_selection_or_replacing_output(self):
        dest = self.root / 'previous.zip'
        dest.write_bytes(b'original')
        # Both a stock ID and a private ID. Higher layers must not hide the GPU root.
        for fid, folder in [(0xef9b3fc2fc1ba61e, self.extra), (987, self.root/'source')]:
            patch(folder, ('material', fid, descriptor(uid(0), {}).data, b'GPU code'), slot=3)
            patch(folder, ('material', fid, descriptor('d51d2a873865d4e5', {}).data), slot=4)
            for flags in (['--list'], ['--check'], ['--force','-o',str(dest)]):
                with self.subTest(fid=fid, flags=flags):
                    out = io.StringIO()
                    with redirect_stdout(out):
                        code = convert.main([str(self.root/'source'), '--json', '--selected-only',
                            '--no-physics', '--materials', str(self.extra), *flags])
                    self.assertEqual(code, 1)
                    error = json.loads(out.getvalue())
                    self.assertEqual(error['type'], 'CustomShaderError')
                    self.assertIn('自定义 Shader', error['error'])
                    self.assertIn('.patch_3', error['error'])
                    self.assertIn(uid(fid), error['error'])
                    self.assertEqual(dest.read_bytes(), b'original')
            for f in folder.glob('*.patch_[34]*'):
                f.unlink()

    def test_standalone_shader_libraries_in_both_inputs(self):
        for kind in ('shader_library','shader_library_group'):
            for folder in (self.root/'source', self.extra):
                with self.subTest(kind=kind,folder=folder):
                    patch(folder, (kind, 37, b'shader'), slot=2)
                    with self.assertRaisesRegex(ValueError,kind):
                        convert.prepare(self.root/'source', self.root/'work',materials=self.extra)
                    for f in folder.glob('*.patch_2*'):
                        f.unlink()

    def exported(self, name, *args):
        dest = self.root / name
        result = self.cli('--game-runtime', 'lua', '-o', dest, *args)
        folder = result['asset_folder']
        base = 'Pal/Binaries/Win64/ue4ss/Mods/'
        mod = base+'IASPal_'+folder+'/'
        with zipfile.ZipFile(dest) as z:
            self.assertIsNone(z.testzip())
            self.assertIn(base+'IASPal/Scripts/main.lua', z.namelist())
            self.assertNotIn(base+'IASPal/Scripts/ias_solver.lua', z.namelist())
            self.assertIn('Pal/Content/Paks/~mods/IASPalUI.pak', z.namelist())
            archive = z.read('Pal/Content/Paks/~mods/IASPal_'+folder+'.pak')
            report = json.loads(z.read(mod+'IASPal-report.json'))
            avatar = literal(z.read(mod+'Scripts/avatar.lua').decode().removeprefix('return '))
        self.assertEqual(report, {k:v for k,v in result.items() if k!='output'})
        self.assertEqual(report['pak_sha256'], sha256(archive).hexdigest())
        magic, version, start, size, digest = struct.unpack_from('<IIQQ20s', archive, -44)
        self.assertEqual((magic, version), (0x5a6f12e1, 3))
        index = archive[start:-44]
        self.assertEqual((len(index), sha1(index).digest()), (size, digest))
        self.assertIn(b'../../../Pal/Content/', index)
        self.assertEqual(index.count(b'/SK_Grid.uasset'), report['variants'])
        for unit in avatar['units'].values():
            self.assertIn((unit['directory']+'/SK_Grid.uexp').encode(), index)
            for channel in unit['slots'][0]:
                self.assertIn((folder+'/'+channel+'.uasset').encode(), index)
        return report, avatar

    def test_native_export_uses_json_and_preserves_cooked_assets(self):
        legacy, old = self.exported('legacy.zip')
        # A PE-format fixture tests the exporter without loading a DLL.
        runtime = self.root/'runtime'
        runtime.mkdir()
        dll = runtime/'IASPalNative.dll'
        stub = b'MZ' + bytes(58) + struct.pack('<I',64) + b'PE\0\0\x64\x86'
        dll.write_bytes(stub + b'start_mod\0uninstall_mod\0')
        output = self.root/'native.zip'
        with mock.multiple(resources, ROOT=self.root, RUNTIME=runtime,
                           DOCS=self.root/'docs', ASSETS=self.root/'assets',
                           TEMPLATES=self.root/'assets/templates/templates.zip'):
            self.assertEqual(resources.native_runtime(), dll)
            self.assertIn((str(dll), 'runtime'), resources.bundle_data())
            result = self.cli('-o', output)
            dll.write_bytes(stub + b'start_mod\0')
            with self.assertRaisesRegex(ValueError, 'Windows x64 UE4SS'):
                resources.native_runtime()
        directory = result['asset_folder']
        mods = 'Pal/Binaries/Win64/ue4ss/Mods/'
        skin = f'{mods}IASPal_{directory}/'
        self.assertEqual(result['game_runtime'], 'native')
        self.assertEqual(legacy['asset_folder'], directory)
        self.assertEqual(legacy['pak_sha256'], result['pak_sha256'])
        with zipfile.ZipFile(output) as archive, zipfile.ZipFile(self.root/'legacy.zip') as previous:
            self.assertIsNone(archive.testzip())
            self.assertFalse(any(name.endswith('.lua') for name in archive.namelist()))
            self.assertEqual(archive.read(mods+'IASPal/dlls/main.dll'), stub + b'start_mod\0uninstall_mod\0')
            self.assertIn(mods+'IASPal/enabled.txt', archive.namelist())
            for name in ('LICENSE-nlohmann-json.txt', 'LICENSE-Lua.txt'):
                self.assertEqual(archive.read(mods+'IASPal/'+name), (convert.RUNTIME/name).read_bytes())
            self.assertNotIn(skin+'enabled.txt', archive.namelist())
            for name in archive.namelist():
                if name.endswith('.pak'):
                    self.assertEqual(archive.read(name), previous.read(name))
            avatar = json.loads(archive.read(skin+'avatar.json'))
            self.assertEqual(avatar.pop('schema'), 1)
            self.assertEqual(avatar['skin']['name'], '合成服装')
            # Lua syntax represents empty arrays and maps identically.
            for key in ('bones', 'chosen', 'options', 'units', 'geometry'):
                self.assertEqual(avatar[key], old[key], key)
            self.assertEqual(avatar['profiles'], [])

    def test_unavailable_native_export_retains_previous_file(self):
        dest = self.root/'converted.zip'
        dest.write_bytes(b'previous')
        log = io.StringIO()
        with mock.object(resources, 'RUNTIME', self.root), redirect_stdout(log):
            code = convert.main([str(self.source), '--json', '--materials', str(self.extra),
                                 '--game-runtime', 'native', '--force', '-o', str(dest)])
        self.assertEqual(code, 1)
        self.assertIn('缺少 IASPalNative.dll', json.loads(log.getvalue())['error'])
        self.assertEqual(dest.read_bytes(), b'previous')

    def test_diagnosis_profile_and_full_export(self):
        missing = self.cli('--list', include_materials=False)
        self.assertFalse(missing['plan']['valid'])
        self.assertIn(uid(91), missing['plan']['reason'])
        info = self.cli('--list')
        self.assertTrue(info['plan']['valid'])
        self.assertEqual(info['plan']['body'], 'wide')
        self.assertFalse(info['plan']['physics'])
        self.assertEqual(info['catalog']['textures'][uid(COLOR)]['codec'], 'RGBA')
        profile = self.root/'profile.json'
        profile.write_text(json.dumps(info['template']), encoding='utf-8')
        checked = self.cli('--check', '--profile', profile)
        self.assertNotIn('output', checked)
        report, avatar = self.exported('full.zip', '--profile', profile)
        self.assertEqual(checked['asset_folder'], report['asset_folder'])
        self.assertAlmostEqual(report['scale'], .808/.8, places=6)
        self.assertEqual((report['bones'], report['chains']), (18, 0))
        self.assertEqual((report['vertices'], report['triangles']), (12, 4))
        self.assertEqual((report['groups'], report['variants']), (1, 2))
        self.assertEqual(report['files'], 14)  # 2 × 4 skeletal and 3 × 2 shared texture files
        self.assertEqual(report['material_map'][uid(91)]['mode'], 'Basic')
        self.assertEqual(avatar['chosen'][ACCESSORY], uid(CAP))
        on, off = avatar['options'][0]['options']
        self.assertEqual(on['routes'], {ACCESSORY: uid(CAP)})
        self.assertEqual(off['routes'], {ACCESSORY: 'hidden'})
        self.assertNotIn(uid(HIDDEN), avatar['units'])

    def test_legacy_bind_pose_uses_same_route_and_checks(self):
        self.source, self.extra = synthetic_skin(self.root,rig_kind='legacy')
        report, avatar = self.exported('legacy.zip')
        self.assertEqual(report['rig'],'legacy')
        self.assertEqual((report['bones'],report['groups']),(18,1))
        self.assertEqual(avatar['chosen'][ACCESSORY],uid(CAP))
        self.assertEqual(report['overrides'],{})

    def test_selected_only_uses_hidden_state(self):
        report, avatar = self.exported('current.zip', '--option', '帽子=收起', '--selected-only')
        self.assertEqual((report['groups'], report['variants']), (0, 1))
        self.assertEqual((report['vertices'], report['triangles']), (6, 2))
        self.assertEqual(report['options'], {'cap':'off'})
        self.assertEqual(avatar['options'], [])
        self.assertEqual(avatar['chosen'], {TORSO:uid(BODY), ACCESSORY:'hidden'})
        self.assertEqual(set(avatar['units']), {uid(BODY)})

    def test_colorways_with_identical_ids_do_not_overwrite_each_other(self):
        first, _ = self.exported('blue.zip')
        self.source, self.extra = synthetic_skin(self.root, color=(235, 80, 42, 255))
        second, _ = self.exported('red.zip')
        self.assertEqual(first['units'], second['units'])
        self.assertNotEqual(first['asset_folder'], second['asset_folder'])
        self.assertNotEqual(first['pak_sha256'], second['pak_sha256'])


if __name__ == '__main__':
    unittest.main()
