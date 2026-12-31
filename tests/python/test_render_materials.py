"""Synthetic records for the two render interfaces and the packed IAS stream."""
import struct
import tempfile
import unittest
from pathlib import Path

import numpy as np

import cooked
import expressions
import ias_materials
import render_materials as render
from ias_read import Resource, archive, resource_hash, uid
from test_archives import patch
from test_lod import fixture, put
import test_materials as fixtures
from test_materials import COLOR, MID, MASK, NORMAL, descriptor


def material_record(passes,bindings,*reflection):
    hashes = [resource_hash(name)>>32 for name in passes]
    code = b'DXBC\0__lhd2_E59_prepare__MainTex\0' + b'\0'.join(reflection) + b'\0'
    boundary = 48+4*len(hashes)
    size = boundary+len(code)
    gpu = struct.pack('<12I',179,0,size,boundary,1,boundary,*([0]*6))
    gpu += struct.pack(f'<{len(hashes)}I',*hashes) + code
    data = bytearray(descriptor(uid(0),{int(k,16):v for k,v in bindings.items()}).data)
    struct.pack_into('<Q',data,16,len(gpu))
    return bytes(data),gpu


class SharedRenderTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.r = {}

    def test_both_families_use_declared_textures_and_alpha(self):
        other = uid(5)
        efs = material_record(('ef_d_body','ef_ty_r4_draw_10'),
                              {render.MAIN:COLOR,render.EFS_NORMAL:NORMAL,render.EFS_MASK:MASK},
                              b'__lhd2_E59_prepare__EFNormalTexture',b'__lhd2_E59_prepare__EFMaskTexture')
        workshop = material_record((render.WORKSHOP_OPAQUE,*render.WORKSHOP_GLASS),
                                   {**dict.fromkeys(render.WORKSHOP_SLOTS,NORMAL),render.MAIN:COLOR},
                                   b'__lhd2_E59_prepare__BumpMap')
        patch(self.root/'input',('material',int(MID,16),*efs),('material',int(other,16),*workshop))
        scan = expressions.ShaderScan()
        self.r = archive(self.root/'input',inspect_record=scan.inspect)
        scan.resolve(self.r,[])
        fixtures.MaterialTests.add_texture(self,COLOR,(200,42,19,64))
        fixtures.MaterialTests.add_texture(self,NORMAL,(128,128,255,255))
        fixtures.MaterialTests.add_texture(self,MASK,(220,65,215,31))
        report = {}
        efs_recipe = ias_materials.resolve(self.r,MID,report=report)
        glass_recipe = ias_materials.resolve(self.r,other,report=report)
        self.assertEqual(report[MID]['mode'],'EFS 1.1')
        self.assertEqual(report[other]['mode'],'Workshop Shared v7')
        self.assertEqual(efs_recipe['textures']['Nar'],NORMAL)
        self.assertEqual(efs_recipe['effect']['kind'],'masked')
        self.assertEqual(efs_recipe['effect']['alpha_channel'],3)
        self.assertNotIn('efs',efs_recipe['effect'])
        self.assertEqual(cooked.base_color(self.r,efs_recipe).getpixel((0,0)),(200,42,19,0))
        self.assertEqual(fixtures.MaterialTests.mask(self,efs_recipe),(0,128,215))
        self.assertEqual(glass_recipe['effect']['kind'],'glass')
        self.assertNotIn('efs',glass_recipe['effect'])
        self.assertEqual(cooked.base_color(self.r,glass_recipe).getpixel((0,0)),(200,42,19,64))

    def test_only_faces_with_a_bound_sdf_get_the_special_material(self):
        sdf, mask = uid(5), uid(6)
        bindings = {render.MAIN: COLOR, **{
            render.EFS_MAPS[role][0]: source for role, source in
            [('FaceSDF', sdf), ('FaceMask', mask)]
        }}
        reflection = tuple(
            ('__lhd2_E59_prepare__' + render.EFS_MAPS[role][1]).encode()
            for role in ('FaceSDF', 'FaceMask')
        )
        data, gpu = material_record(('ef_d_body', 'ef_ty_r4_draw_3'), bindings, *reflection)
        patch(self.root/'input', ('material', int(MID, 16), data, gpu))
        scan = expressions.ShaderScan()
        self.r = archive(self.root/'input', inspect_record=scan.inspect)
        scan.resolve(self.r, [])
        for source in (COLOR, mask):
            fixtures.MaterialTests.add_texture(self, source, (120, 130, 140, 255))
        self.assertNotIn('efs', ias_materials.resolve(self.r, MID)['effect'])
        fixtures.MaterialTests.add_texture(self, sdf, (90, 150, 0, 255))
        face = ias_materials.resolve(self.r, MID)['effect']['efs']
        self.assertEqual(face, {'role': 'Face', 'maps': {'FaceSDF': sdf, 'FaceMask': mask}})
        self.assertNotIn('efs', ias_materials.resolve(self.r, MID, {MID: {'effect': 'glass'}})['effect'])

    def test_known_texture_slot_does_not_authorize_an_unrelated_program(self):
        data,gpu = material_record(('ef_d_body',),{render.MAIN:COLOR})
        patch(self.root/'input',('material',int(MID,16),data,gpu))
        scan = expressions.ShaderScan()
        with self.assertRaises(expressions.CustomShaderError):
            archive(self.root/'input',inspect_record=scan.inspect)

    def test_efs_material_gain_can_share_units_and_uses_the_reflected_binding(self):
        first, second = uid(8), uid(9)
        unit = fixture().data
        struct.pack_into('<Q', unit, 2168, int(MID,16))
        fields = [(5,4,0), (0,2,0), (1,30,0), (7,35,0), (6,28,0),
                  *((4,3,i) for i in range(3)), *((4,1,i) for i in range(3,6))]
        put(unit, 1136+328, len(fields))
        put(unit, 1136+356, 104)
        for i, field in enumerate(fields):
            put(unit, 1136+8+20*i, *field)

        for has_gain in (True, False):
            with self.subTest(has_gain=has_gain):
                root = self.root / str(has_gain)
                reflection = [b'c_ias_gain'] if has_gain else []
                data, gpu = material_record(('ef_d_body', 'ef_ty_r4_draw_3'),
                                            {render.MAIN: COLOR}, *reflection)
                data = bytearray(data)
                put(data, 104, 1)
                data += struct.pack('<5If', 0, 0, int(render.EFS_GAIN_SLOT,16), 0, 0, 0)
                patch(root, ('material', int(MID,16), data, gpu),
                      ('unit', int(first,16), unit), ('unit', int(second,16), unit))
                scan = expressions.ShaderScan()
                self.r = archive(root, inspect_record=scan.inspect)
                profiles = {fid: dict(materials=[MID], controls={'gain_slider': render.EFS_GAIN_CONTROL})
                            for fid in (first, second)}
                morph = dict(version=3, backend='native_vertex_morph_v1', native_face_preserved=True,
                             channels=[dict(id='gain_slider', name='Brightness', min=0, max=2, default=1)],
                             profiles=profiles)
                model = dict(model=dict(morph=morph), profiles=dict.fromkeys(profiles))
                if has_gain:
                    warnings = []
                    scan.resolve(self.r, [model], warnings)
                    self.assertNotIn('morph', model['model'])
                    self.assertTrue(self.r['material',MID].render.efs_gain)
                    self.assertIn('未导出该滑条', warnings[0])
                else:
                    with self.assertRaisesRegex(ValueError, 'IAS 形态'):
                        scan.resolve(self.r, [model])

    def test_packed_position_offsets_use_control_ids_and_axis(self):
        def pack(xyz):
            word = sum((x+512)<<(i*10) for i,x in enumerate(xyz))
            return (word-0xe0000000) & 0xffffffff
        tags = np.array([[0,0,0,1|(3<<4)|(1<<12)]],dtype='<f4')
        uv1 = np.array([[pack((1,2,-3)),pack((6,-2,0)),0,0]],dtype='<u4')
        uv2 = np.array([[0,pack((2,0,1)),0,0]],dtype='<u4')
        fields = {(4,0):tags,(4,1):uv1.view('<f4'),(4,2):uv2.view('<f4')}
        delta = expressions.packed_payload(fields,np.array([0]),0.001,np.eye(3))
        np.testing.assert_allclose(delta[0,0],[-.003,.002,-.002])
        np.testing.assert_allclose(delta[0,2],[-.006,-.002,0])
        self.assertEqual(np.count_nonzero(delta),5)
        tags[0,3] = 15
        with self.assertRaisesRegex(ValueError,'通道'):
            expressions.packed_payload(fields,np.array([0]),.001,np.eye(3))

    def test_packed_step_read_from_vertex_shader_and_requires_consensus(self):
        def row(step):
            return struct.pack('<4f6I4f',-512,-512,-512,0,0x0a000038,0,0,0,0,0,
                               step,step,step,0)
        def write(steps):
            ops = struct.pack('<8I',*(0xe0000000,)*8)+b''.join(row(step) for step in steps)
            code = struct.pack('<2I',0x10050,2+len(ops)//4)+ops
            gpu = struct.pack('<4s16x4I4sI',b'DXBC',1,44+len(code),1,36,b'SHEX',len(code))+code
            path = self.root/'gpu'
            path.write_bytes(gpu)
            return Resource(b'',path,0,len(gpu))
        self.assertAlmostEqual(render.packed_morph_scale(write([0.00006]*4)),0.00006)
        self.assertIsNone(render.packed_morph_scale(write([0.00006]*3+[0.00007])))
