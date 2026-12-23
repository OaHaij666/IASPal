import struct
import unittest
import zipfile
from unittest.mock import patch
from resources import TEMPLATES
from pathlib import Path

import convert
from ias_read import Resource, uid
import shader_layouts as layouts
import cooked, ias_materials as mats
import test_materials as fixtures
from test_materials import MID,COLOR,NORMAL,MASK,descriptor


def with_parameters(obj,params):
    header=bytearray(obj.data)
    struct.pack_into('<I',header,104,len(params))
    values=bytearray()
    for field,row in params.items():
        header+=struct.pack('<5I',len(row)-1,0,int(field,16),len(values),0)
        values+=struct.pack('<'+'f'*len(row),*row)
    return Resource(bytes(header+values),None,0,0)


class SpecialMaterials(unittest.TestCase):
    setUp=fixtures.MaterialTests.setUp
    add_texture=fixtures.MaterialTests.add_texture
    resolve=fixtures.MaterialTests.resolve
    mask=fixtures.MaterialTests.mask

    def test_alpha_clip_has_separate_opacity_and_albedo_metallic(self):
        for parent in mats.CLIP:
            r=descriptor(parent,{0x848ba63b:COLOR,0x1d57dcf3:NORMAL,0xcbde381b:MASK})
            self.r['material',MID]=with_parameters(r,{'529a4aaf':[.05]})
            self.add_texture(COLOR,(145,102,64,27))
            m=self.resolve()
            self.assertEqual(self.mask(m),(27,32,252))
            self.assertEqual(m['textures']['ClipMask'],MASK)
            self.assertIsNone(self.resolve(clip_mask=None)['textures']['ClipMask'])
            self.r['material',MID]=with_parameters(r,{'529a4aaf':[-.6]})
            self.assertIsNone(self.resolve()['textures']['ClipMask'])

    def test_glass_and_effect_color(self):
        for parent,field in [(mats.GLASS,'cb577b8f'),(mats.FLOW,'06776dda')]:
            self.r['material',MID]=with_parameters(descriptor(parent,{}),
                {field:[0,1,.5], 'f7a19ea6':[1,0,0]})
            mat=self.resolve()
            self.assertEqual(cooked.base_color(self.r,mat).getpixel((0,0)),(0,255,188))
            self.assertEqual(cooked.base_color(self.r,self.resolve(color=[80,75,70])).getpixel((0,0)),(80,75,70))
            self.assertNotEqual(mats.slot_key(mat),mats.slot_key(self.resolve(color=[255,0,0])))

    def test_stock_glass_uses_normal_roughness_opacity_channels(self):
        rec=descriptor(mats.GLASS,{0xdab4d0ee:NORMAL})
        self.r['material',MID]=with_parameters(rec,{'cb577b8f':[0,1,0],'ab58e70d':[.25]})
        mat = self.resolve()
        self.assertEqual(self.mask(mat),(0,252,255))
        self.assertEqual(mat['effect']['opacity'],.25)
        self.assertEqual(cooked.base_color(self.r,mat).getpixel((0,0)),(0,255,0,32))
        override = self.resolve(alpha_mask=NORMAL)
        self.assertEqual(cooked.base_color(self.r,override).getpixel((0,0)),(0,255,0,120))
        self.assertNotEqual(mats.texture_keys(override)[0], mats.texture_keys(mat)[0])
        self.r['material',MID]=with_parameters(rec,{'cb577b8f':[5036850,4,-2318]})
        with self.assertRaisesRegex(ValueError,'颜色'):
            self.resolve()

    def test_original_clearcoat_does_not_become_metal(self):
        for parent in (layouts.ORIGINAL,'54ae9ce1a8fafe8b'):
            self.r['material',MID]=descriptor(parent,{0xff2c91cc:COLOR,0x7ca0d044:MASK,0x479fb1ef:MASK})
            mat=self.resolve()
            self.assertEqual(self.mask(mat),(0,78,218))
            self.assertEqual(mat['effect']['kind'],'masked')

    def test_reticle_stock_color_mask_and_brightness(self):
        rec=descriptor(layouts.RETICLE,{0xbdc07044:MASK})
        self.r['material',MID]=with_parameters(rec,{'fa2ceef2':[1,0,0],'d177ec1f':[12],'21ae1ffc':[.25]})
        mat=self.resolve()
        self.assertEqual(mat['effect']['kind'],'masked')
        self.assertEqual(mat['effect']['strength'],3)
        self.assertEqual(cooked.emission_image(self.r,mat['effect']).getpixel((0,0)),(12,0,0))
        del self.r['texture',MASK]
        with self.assertRaisesRegex(ValueError,'clip_mask'):
            self.resolve()

    def test_scopes_and_bloom(self):
        for parent,bindings in [(layouts.SCOPE,{0xac652e43:COLOR,0x756f6fa6:MASK}),
                                (layouts.CUTOUT_SCOPE,{0x632a8b80:COLOR,0xc2eb8d6e:NORMAL})]:
            self.r['material',MID]=descriptor(parent,{**bindings,0x89bbcec2:MASK})
            self.assertEqual(self.resolve()['effect']['mask'],MASK)
        self.r['material',MID]=descriptor(layouts.BLOOM,{0x848ba63b:COLOR,0xca6f2cf1:MASK})
        self.assertEqual(self.resolve()['effect']['kind'],'emissive')

    def test_weapon_lut_and_cutout_scope_are_distinct_under_the_same_parent(self):
        slots = {0x632a8b80:COLOR,0x89bbcec2:MASK,0xb281e5f2:MASK,0x7e662968:NORMAL}
        self.r['material',MID]=descriptor(layouts.CUTOUT_SCOPE,slots)
        self.assertEqual(self.resolve()['textures']['AlbedoEmissive'],COLOR)
        self.assertEqual(self.report[MID]['mode'],'Cutout Scope')
        self.add_texture(NORMAL,(64,32,128,255),(23,4))
        self.r['material',MID]=descriptor(layouts.CUTOUT_SCOPE,{**slots,0xf5ff78d:COLOR,0xeb230f44:COLOR})
        self.assertEqual(self.resolve()['textures']['Lut'],(NORMAL,MASK))
        self.assertEqual(self.report[MID]['mode'],'Weapon LUT')
        self.assertEqual(self.report[MID]['effect']['mask'],MASK)

    def test_advanced_tint_mask_does_not_change_emission(self):
        self.add_texture(MASK,(10,25,40,255))
        plain=self.resolve()
        self.r['material',MID]=with_parameters(self.r['material',MID],{
            'c3befbff':[1,0,0],'02f6dc5b':[2],'c985395a':[0,0,1]})
        mat=self.resolve()
        self.assertEqual(cooked.base_color(self.r,mat).getpixel((0,0)),(100,0,0))
        self.assertNotEqual(mats.texture_keys(plain)[0],mats.texture_keys(mat)[0])
        self.assertEqual(mat['effect']['emission_alpha'],COLOR)

    def test_armor_array_with_mips_linear_palette_and_cutout(self):
        # ID array slice 1 starts after the first mip chain, including 2x2.
        pixels=bytes([0,255,0,0])*16+bytes([0,0,255,0])*4
        pixels+=bytes([255,0,0,0, 0,0,0,0, 0,0,0,255, 0,0,0,0])*4+bytes(16)
        self.add_texture(MASK,(),count=2,payload=pixels)
        resource=self.r['texture',MASK]
        header=bytearray(resource.data)
        struct.pack_into('<I',header,192+28,2)
        resource.data=bytes(header)
        table=bytearray(23*8*8)
        for index in range(8):
            struct.pack_into('<4e',table,index*23*8,.5 if index==4 else 0,1 if index==1 else 0,0,0)
            struct.pack_into('<e',table,(index*23+6)*8+6,index/8)
            struct.pack_into('<e',table,(index*23+10)*8,.5)
        self.add_texture(COLOR,(),(23,8),dxgi=10,payload=table)
        bindings={0x7e662968:COLOR,0xb281e5f2:MASK,0xc2eb8d6e:NORMAL}
        for parent in (layouts.ARMOR,'9e0a4db5c90ed6d3',layouts.TRANSPARENT_ARMOR):
            self.r['material',MID]=descriptor(parent,bindings)
            mat=self.resolve()
            self.assertEqual(self.mask(mat),(128,128,252))
            image=cooked.base_color(self.r,mat)
            self.assertEqual(image.getpixel((0,0))[:3],(188,0,0))
            self.assertEqual(image.getpixel((1,0))[:3],(0,255,0))
            if parent==layouts.TRANSPARENT_ARMOR:
                self.assertEqual(image.getchannel(3).getpixel((2,0)),0)
                self.assertEqual(image.getchannel(3).getpixel((0,0)),255)
            with zipfile.ZipFile(TEMPLATES) as z, patch.object(cooked,'skeletal',return_value={}):
                assets,slots=cooked._cook_one(z,self.r,[(mat,)],[])
            self.assertIn(slots[0][2]+'.uexp',assets)
        resource.length -= 17
        with self.assertRaisesRegex(ValueError,'最高分辨率'):
            self.resolve()
        del self.r['texture',MASK]
        with self.assertRaisesRegex(ValueError,'id_mask'):
            self.resolve()
        self.assertEqual(self.resolve(color=[0,0,0])['color'],[0,0,0])

    def test_static_color_validation_on_stock(self):
        self.r['material',MID]=descriptor(fixtures.ADV,{})
        self.assertEqual(self.resolve(color=[0,0,0])['color'],[0,0,0])
        for rule in [dict(color=[255,1]),dict(color=[1,1,True]),dict(color=[-1,1,2]),
                     dict(color=[1,2,3], albedo=COLOR)]:
            with self.assertRaises(ValueError):
                self.resolve(**rule)

    def test_private_parent_inheritance_and_cyclic_references(self):
        root = uid(112)
        template = descriptor(uid(0),{0xE67AC0C7:MASK,0x4C567810:NORMAL,0x90B84A53:MASK})
        template.length = 10
        self.r['material',root] = template
        self.r['material',MID] = descriptor(root,{0xE67AC0C7:COLOR})
        with self.assertRaisesRegex(ValueError,'自定义 Shader'):
            self.resolve(effect='cloth',color=[1,2,3])
        self.r['material',root] = descriptor(fixtures.ADV,{0xE67AC0C7:MASK,0x4C567810:NORMAL,0x90B84A53:MASK})
        result = self.resolve()
        self.assertFalse(result['embedded'])
        self.assertEqual(result['lineage'],[MID,root])
        self.assertEqual(result['textures']['AlbedoEmissive'],COLOR)
        self.assertEqual(result['textures']['Nar'],NORMAL)
        self.r['material',root] = descriptor(MID,{})
        with self.assertRaisesRegex(ValueError,'成环'):
            self.resolve()

    def test_different_shader_settings_do_not_merge_same_textures(self):
        parent = next(iter(mats.CLIP))
        self.r['material',MID] = descriptor(parent,{0x848ba63b:COLOR,0xcbde381b:MASK})
        clipped = self.resolve(clip_threshold=.2)
        solid = self.resolve(effect='cloth')
        self.assertNotEqual(mats.slot_key(solid),mats.slot_key(clipped))
        self.assertEqual(cooked.base_color(self.r,clipped).getchannel('A').getextrema(),(0,0))
        bright = self.resolve(clip_threshold=.01,emission=NORMAL,emission_strength=4)
        self.assertEqual(cooked.base_color(self.r,bright).getchannel('A').getextrema(),(255,255))
        self.assertNotEqual(mats.slot_key(bright),mats.slot_key(self.resolve(clip_threshold=.01)))
        with zipfile.ZipFile(TEMPLATES) as z, patch.object(cooked,'skeletal',return_value={}):
            assets,slots = cooked._cook_one(z,self.r,[(bright,),(solid,),(clipped,)],[])
        self.assertEqual(len(slots[1]),3)
        self.assertIn(b'PF_DXT5',assets[slots[0][0]+'.uexp'])
        self.assertNotEqual(slots[0][2],slots[1][2])
        self.assertEqual(slots[0][3]['strength'],4)
        self.assertIn(slots[0][3]['emission']+'.uasset',assets)
        self.assertIn(slots[0][3]['mask']+'.uexp',assets)

    def test_ultra_layout_without_gpu_cannot_claim_a_stock_id(self):
        keys = (0xe67ac0c7,0xfe1b13e1,0x6daf643a,0xd9a8ed0b,0x89bbcec2,0x2738ffea)
        for parent in (uid(0),fixtures.ADV,uid(444)):
            self.r['material',MID]=descriptor(parent,dict(zip(keys,[COLOR,MASK,NORMAL,COLOR,MASK,MASK])))
            with self.assertRaisesRegex(ValueError,'自定义 Shader'):
                self.resolve(effect='cloth',albedo=COLOR)

    def test_dual_noise_motion_and_fallback(self):
        base=descriptor(mats.FLOW,{0xfbef0214:MASK,0x55c87149:COLOR})
        self.r['material',MID]=with_parameters(base,{'06776dda':[.2,.3,.7],'b961d0c7':[.5,-.25]})
        first=self.resolve()
        self.assertEqual(first['effect']['speed'],[.5,-.25])
        self.assertNotEqual(mats.slot_key(first),mats.slot_key(self.resolve(flow_speed=[.2,.3])))
        self.assertEqual(self.resolve(effect='cloth')['effect'],dict(kind='cloth'))
        self.assertEqual(first['effect']['noise'],MASK)
        self.assertEqual(first['effect']['noise2'],COLOR)

    def test_aq_half_float_defaults_and_invalid_pixels(self):
        pixels=struct.pack('<4e',.5,-1,2,.25)*16
        self.add_texture(COLOR,(),dxgi=10,payload=pixels)
        self.assertEqual(mats.texture_info(self.r,COLOR).length,128)
        self.assertEqual(cooked.decode(self.r,COLOR).getpixel((2,1)),(128,0,255,64))
        self.add_texture(COLOR,(),dxgi=10,payload=struct.pack('<e',float('nan'))+pixels[2:])
        with self.assertRaisesRegex(ValueError,'浮点'):
            cooked.decode(self.r,COLOR)
