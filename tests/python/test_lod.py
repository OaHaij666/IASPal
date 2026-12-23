"""Small synthetic Unit records. No game installation or SDK is imported."""
from pathlib import Path
import struct
import sys
import unittest
from types import SimpleNamespace

import numpy as np

from ias_read import has_art, mesh0, lod_meshes, uid
from mesh import stream


def put(data, at, *words):
    struct.pack_into('<' + 'I' * len(words), data, at, *words)


def fixture(weight=32, joint=28, extra_padding=0):
    """Two LOD groups. Only the second is visible and uses palette 1."""
    d = bytearray(2560)
    put(d, 44, 10800438, 128, 256)
    put(d, 88, 864, 1120, 0, 1600)
    put(d, 112, 2160)
    put(d, 128, 2, 16, 64)
    for group, index in [(144, 0), (192, 1)]:
        put(d, group+12, 1, 1, 28, 44)
        put(d, group+36, 1, index)
    put(d, 256, 4)
    put(d, 864, 2, 16, 128)
    for base, palette in [(880, (0, 1, 2, 3)), (992, (3, 2, 1, 0))]:
        put(d, base, 4, 0, 16, 32, *palette)
        put(d, base+32, 1, 12, 4, 0, 1, 2, 3)
    put(d, 1600, 2, 32, 256)
    for mid, flags, pal in [(1632, 2, 0), (1856, 9, 1)]:
        put(d, mid+36, flags)
        put(d, mid+56, pal, 0)
        put(d, mid+104, 1, 128, 0, 0, 2, 132, 42)
        put(d, mid+132, 0, 0, 3, 0, 3, 0)
        put(d, mid+156, 0, 3, 3, 3, 3, 0)
    put(d, 2160, 1, 42, 91, 0)

    put(d, 1120, 1, 16)
    at = 1136
    fields = ((0,34), (1,34), (4,33), (6,joint), (7,weight))
    put(d, at+328, len(fields))
    for i, (kind, fmt) in enumerate(fields):
        put(d, at+8+i*20, kind, fmt, 0)
    if weight == 4:
        w = bytes([127,128,0,0])
    elif weight == 29:
        w = struct.pack('<I', 341 | (341<<10) | (341<<20) | (3<<30))
    else:
        count = weight%32 + 1
        w = struct.pack('<' + ('e' if weight>=32 else 'f')*count, *([1/count]*count))
    size = joint-20 if joint<25 else joint-24
    indices = struct.pack('<'+('I' if joint<25 else 'B')*size,*range(size))
    gpu = bytearray()
    for i in range(6):
        gpu += struct.pack('<8e', i, 0, 0, 0, 0, 1, 1, 0) + indices + w
    put(d, at+352, 6, len(gpu)//6)
    gpu += bytes(extra_padding)
    put(d, at+392, 6, 0)
    put(d, at+416, 0, len(gpu), len(gpu), 12)
    gpu += struct.pack('<6H', 0, 1, 2, 2, 1, 0)
    return SimpleNamespace(data=d,payload=lambda:gpu)


def parse(unit):
    sk = [dict(global_bind=np.eye(4).ravel())] * 4
    return list(stream(unit, *mesh0(unit.data), sk))


class LODTests(unittest.TestCase):
    def test_lod_uses_visible_group_palette_and_draw_offsets(self):
        unit = fixture()
        self.assertTrue(has_art(unit.data))
        self.assertEqual(mesh0(unit.data)[0], 1856)
        first, second = parse(unit)
        self.assertEqual(first[0], uid(91))
        np.testing.assert_equal(first[1][:,0], [0,-1,-2])
        np.testing.assert_equal(second[1][:,0], [-3,-4,-5])
        np.testing.assert_equal(second[4], [[2,1,0]])
        np.testing.assert_equal(first[5][:,0], [3,3,3])
        np.testing.assert_equal(first[6][0], [255,0,0,0])

    def test_scalar_and_vector_weights(self):
        for base in (0,32):
            for lanes in range(1,5):
                for joint in (20+lanes,24+lanes,28):
                    with self.subTest(base=base,lanes=lanes,joint=joint):
                        first,_ = parse(fixture(base+lanes-1,joint))
                        np.testing.assert_equal(first[5][0,:lanes], list(range(3,3-lanes,-1)))
                        self.assertEqual(first[6].shape,(3,4))
                        self.assertEqual(np.count_nonzero(first[6][0]),lanes)
                        np.testing.assert_equal(first[6].sum(1),[255]*3)
        np.testing.assert_equal(parse(fixture(4))[0][6][0],[127,128,0,0])
        np.testing.assert_equal(parse(fixture(29))[0][6][0],[85,85,85,0])

    def test_zero_padded_and_bad_streams(self):
        unit = fixture(extra_padding=16)
        self.assertEqual(len(parse(unit)),2)
        unit.payload()[-13] = 1
        with self.assertRaisesRegex(ValueError,'padding'):
            parse(unit)
        with self.assertRaisesRegex(ValueError,'missing joint'):
            parse(fixture(35,25))
        unit = fixture()
        put(unit.data,1856+56,2)
        with self.assertRaisesRegex(ValueError,'table 88'):
            parse(unit)
        unit = fixture()
        put(unit.data,1856+156+4,5)
        with self.assertRaisesRegex(ValueError,'range'):
            parse(unit)

    def test_empty_requires_evidence(self):
        d = fixture().data
        put(d,48,0)
        with self.assertRaisesRegex(ValueError,'without LOD'):
            has_art(d)
        put(d,100,0)
        self.assertFalse(has_art(d))
        put(d,52,0)
        with self.assertRaisesRegex(ValueError,'transform'):
            has_art(d)
        d = fixture().data
        put(d,1856+120,0)
        self.assertFalse(has_art(d))
        with self.assertRaisesRegex(ValueError,'no visible'):
            mesh0(d)

    def test_placeholder_does_not_discard_other_draws(self):
        unit = fixture()
        put(unit.data,1856+132+8,1)
        unit.payload()[-12:-6] = bytes(6)
        self.assertTrue(has_art(unit.data))
        only, = parse(unit)
        np.testing.assert_equal(only[1][:,0], [-3,-4,-5])
        put(unit.data,1856+156+8,1)
        unit.payload()[-6:] = bytes(6)
        self.assertFalse(has_art(unit.data))
        put(unit.data,1856+132+8,0)
        with self.assertRaisesRegex(ValueError,'triangle'):
            has_art(unit.data)

    def test_empty_auxiliary_group_and_corrupt_lod(self):
        unit = fixture()
        put(unit.data,144+36,0)
        self.assertEqual(len(parse(unit)),2)
        put(unit.data,192+36,0)
        with self.assertRaisesRegex(ValueError,'no visible'):
            has_art(unit.data)
        put(unit.data,1856+120,0)
        self.assertFalse(has_art(unit.data))
        put(unit.data,144+36,3)
        with self.assertRaisesRegex(ValueError,'mesh list'):
            has_art(unit.data)

    def test_zero_weight_embedded_marker(self):
        unit=fixture()
        put(unit.data,1856+120,1)
        put(unit.data,1856+132,0,0,6,0,6,0)
        struct.pack_into("<3H",unit.payload(),len(unit.payload())-6,5,4,3)
        stride=struct.unpack_from('<I',unit.data,1136+356)[0]
        for i in range(3):
            struct.pack_into('<e',unit.payload(),stride*i+20,0.)
        with self.assertRaisesRegex(ValueError,'weights'):
            parse(unit)
        for i in range(3):
            struct.pack_into('<e',unit.payload(),stride*i,i*.0001)
        row,=parse(unit)
        self.assertEqual(row[4].shape,(1,3))
        self.assertEqual(row[1].shape,(3,3))
        struct.pack_into('<H',unit.payload(),len(unit.payload())-6,0)
        with self.assertRaisesRegex(ValueError,'weights'):
            parse(unit)

    def test_aligned_index_buffer(self):
        for mode,kind,size in [(0,'H',16),(1,'I',32)]:
            unit = fixture()
            put(unit.data,1136+396,mode)
            put(unit.data,1136+428,size)
            gpu = unit.payload()
            indices = struct.pack('<6'+kind,0,1,2,2,1,0)
            gpu[-12:] = indices + bytes(size-len(indices))
            first, second = parse(unit)
            np.testing.assert_equal(second[4], [[2,1,0]])
            gpu[-1] = 1
            with self.assertRaisesRegex(ValueError,'padding'):
                parse(unit)
            gpu[-1] = 0
            put(unit.data,1136+428,size-1)
            with self.assertRaisesRegex(ValueError,'padding'):
                parse(unit)

    def test_shared_stream_keeps_both_mesh_palettes(self):
        unit = fixture()
        put(unit.data,1632+36,1)
        sk = [dict(global_bind=np.eye(4).ravel())] * 4
        meshes = lod_meshes(unit.data)
        self.assertEqual([p for p, _ in meshes], [1632,1856])
        self.assertEqual([next(stream(unit,p,draws,sk))[5][0,0] for p,draws in meshes], [0,3])
        put(unit.data,192+40,0)
        self.assertEqual(len(lod_meshes(unit.data)),1)

    def test_damaged(self):
        for label,offset,value in [('truncated',100,2559),
                                    ('bad_lod',192+40,9), ('bad_draw',1856+124,2400),
                                    ('not_triangles',1856+132+16,2)]:
            with self.subTest(label=label):
                d = fixture().data
                put(d,offset,value)
                with self.assertRaises(ValueError):
                    has_art(d)


if __name__ == '__main__':
    unittest.main()
