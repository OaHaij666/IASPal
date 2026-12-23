"""Small generated fixtures exercise material translation without game files."""
import io
import struct
import sys
import tempfile
import unittest
import zipfile
from resources import TEMPLATES
from pathlib import Path
from unittest.mock import patch

from PIL import Image

from ias_read import ADV, SLOTS, Resource, uid
import cooked
import ias_materials as materials

MID, COLOR, NORMAL, MASK = map(uid, range(1, 5))


def descriptor(parent, bindings):
    d = bytearray(136)
    struct.pack_into('<Q', d, 24, int(parent, 16))
    n = len(bindings)
    struct.pack_into('<I', d, 64, n)
    d += struct.pack(f'<{n}I{n}Q', *bindings, *[int(v, 16) for v in bindings.values()])
    return Resource(bytes(d), None, 0, 0)


class MaterialTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.r = {}
        self.add_texture(COLOR, (100, 40, 200, 0))
        self.add_texture(NORMAL, (120, 103, 252, 32))
        self.add_texture(MASK, (12, 78, 218, 10))
        slots = dict(AlbedoEmissive=COLOR, Nar=NORMAL, IlluminateData=MASK)
        self.r['material', MID] = descriptor(ADV, {k: slots[v] for k, v in SLOTS.items()})

    def add_texture(self, key, color, size=(4, 4), *, dxgi=28, count=1, payload=None):
        w, h = size
        header = bytearray(148)
        struct.pack_into('<4s4I', header, 0, b'DDS ', 124, 0, h, w)
        struct.pack_into('<II4s', header, 76, 32, 4, b'DX10')
        struct.pack_into('<4I', header, 128, dxgi, 3, 0, count)
        pixels = bytes(color) * (w*h) if payload is None else payload
        gpu = self.root / key
        gpu.write_bytes(b'offset' + pixels)
        self.r['texture', key] = Resource(bytes(192) + header, gpu, 6, len(pixels))

    def resolve(self, **rule):
        self.report = {}
        rules = {MID: rule} if rule else {}
        materials.validate_rules(self.r, rules)
        return materials.resolve(self.r, MID, rules, self.report)

    def mask(self, mat):
        tx = mat['textures']
        nar = cooked.decode(self.r, tx['Nar']) if tx['Nar'] else None
        return cooked.packed_mask(self.r, tx, nar, mat.get('adjustments', {})).getpixel((0, 0))

    def test_advanced(self):
        self.assertEqual(self.mask(self.resolve()), (12, 32, 252))
        self.assertEqual(self.report[MID]['warnings'], [])
        self.assertEqual(self.mask(self.resolve(roughness=0, metallic=.5, ao=1)), (128, 0, 255))
        self.assertEqual(self.mask(self.resolve(nar=None, illuminate=None)), (0, 128, 255))
        y = cooked.normal_map(cooked.decode(self.r, NORMAL), True).getpixel((0, 0))
        self.assertEqual(y, (120, 152, 252))

    def test_basic(self):
        for parent in materials.BASIC:
            bindings = {0xac652e43: COLOR, 0xcaed6cd6: NORMAL, 0x756f6fa6: MASK}
            self.r['material', MID] = descriptor(parent, bindings)
            self.assertEqual(self.mask(self.resolve()), (12, 78, 218))
            self.assertEqual(self.mask(self.resolve(mra=None)), (0, 128, 255))
            with self.assertRaisesRegex(ValueError, 'illuminate'):
                self.resolve(illuminate=MASK)

    def test_missing(self):
        del self.r['texture', NORMAL]
        self.assertEqual(self.mask(self.resolve()), (12, 128, 255))
        self.assertTrue(self.report[MID]['warnings'])
        del self.r['texture', COLOR]
        with self.assertRaisesRegex(ValueError, f'{MID}.albedo'):
            self.resolve()
        self.assertEqual(self.resolve(albedo=MASK)['textures']['AlbedoEmissive'], MASK)

    def test_unknown_parent_cannot_masquerade_as_stock(self):
        for bindings in ({}, {0xac652e43:COLOR,0xcaed6cd6:NORMAL,0x756f6fa6:MASK}):
            self.r['material', MID] = descriptor(uid(123), bindings)
            for rule in ({}, dict(albedo=COLOR), dict(color=[1,2,3],effect='cloth')):
                with self.assertRaisesRegex(ValueError, '未确认.*'+uid(123)):
                    self.resolve(**rule)

    def test_invalid_rules(self):
        for bad in [dict(roughness=-1), dict(metallic=True), dict(ao=float('nan')),
                    dict(albedo=None), dict(nar='../test.png'), dict(flip_normal_y=1),
                    dict(shader='test'), dict(albedo=uid(88))]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                self.resolve(**bad)

    def test_dds_headers(self):
        self.add_texture(COLOR, (12, 34, 56, 78), size=(1, 3), dxgi=91)
        im = cooked.decode(self.r, COLOR)
        self.assertEqual(im.size, (1, 3))
        self.assertEqual(im.getpixel((0, 2)), (56, 34, 12, 78))
        self.add_texture(COLOR, (1,), dxgi=98, count=3)
        with self.assertRaisesRegex(ValueError, '数组'):
            self.resolve()
        self.add_texture(COLOR, (1, 2, 3, 4))
        self.add_texture(NORMAL, (), dxgi=98)
        with self.assertRaisesRegex(ValueError, f'{MID}.nar'):
            self.resolve()
        self.assertEqual(materials.texture_info(self.r, MASK).length, 64)

    def test_block_compression(self):
        for dxgi, fmt in [(71, 'DXT1'), (72, 'DXT1'), (75, 'DXT3'), (78, 'DXT5'), (83, 'BC5')]:
            with self.subTest(fmt=fmt):
                out = io.BytesIO()
                im = Image.new('RGBA', (4, 8), (201, 100, 56, 150))
                if fmt in ('BC5', 'DXT1'):
                    im = im.convert('RGB')
                im.save(out, 'DDS', pixel_format=fmt)
                d = out.getvalue()
                self.add_texture(NORMAL, (), im.size, dxgi=dxgi, payload=d[148 if fmt == 'BC5' else 128:])
                with Image.open(io.BytesIO(d)) as original:
                    self.assertEqual(cooked.decode(self.r, NORMAL).tobytes(), original.convert('RGBA').tobytes())
                if fmt == 'BC5':
                    self.assertEqual(self.mask(self.resolve()), (12, 128, 255))

    def test_cache_by_role_and_adjustment(self):
        first = self.resolve(nar=COLOR)
        second = self.resolve(nar=COLOR, flip_normal_y=True)
        third = self.resolve(nar=COLOR, metallic=.8)
        with zipfile.ZipFile(TEMPLATES) as z, patch.object(cooked, 'skeletal', return_value={}):
            parts = [(first,), (second,), (third,), (first,)]
            assets, slots = cooked._cook_one(z, self.r, parts, [])
        self.assertEqual(len(assets), 10)
        self.assertEqual(slots[0], slots[3])
        self.assertTrue(slots[0][0].startswith('T_B'))
        self.assertTrue(slots[0][1].startswith('T_N'))
        self.assertNotEqual(slots[0][1], slots[1][1])
        self.assertEqual(slots[0][2], slots[1][2])
        self.assertNotEqual(slots[0][2], slots[2][2])

    def test_merge_only_equivalent_output(self):
        left, right = self.resolve(), self.resolve()
        right['params']['unused'] = 42
        right['textures']['detail'] = COLOR
        self.assertEqual(materials.slot_key(left), materials.slot_key(right))
        for override in [dict(albedo=MASK), dict(ao=.7), dict(nar=None),
                         dict(flip_normal_y=True), dict(illuminate=NORMAL)]:
            self.assertNotEqual(materials.slot_key(left), materials.slot_key(self.resolve(**override)))


if __name__ == '__main__':
    unittest.main()
