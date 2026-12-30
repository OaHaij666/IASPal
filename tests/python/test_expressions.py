"""Data-only native IAS 2.2.1 and HD2FF fixtures, without shader code."""
from contextlib import redirect_stdout
import io
import json
from pathlib import Path
import struct
import tempfile
import unittest
import zipfile

import numpy as np

import convert
import expressions as ex
from ias_read import archive, descriptor_tables, literal, uid
from test_archives import patch, lua, lua_literal
from test_end_to_end import stub_runtime, synthetic_skin, BODY, COLOR
from test_lod import put
from test_materials import descriptor


def material(parent, count):
    buf = bytearray(descriptor(uid(parent), {0xac652e43:uid(COLOR)}).data)
    put(buf,104,count)
    put(buf,120,4*count)
    for i,name in enumerate(ex.CONTROLS[:count]):
        buf.extend(struct.pack('<5I',0,0,ex.resource_hash(name)>>32,4*i,0))
    buf.extend(bytes(4*count))
    if not parent:
        put(buf,16,4)
    return buf


def native_fixture(root,capacity=6,*,fault=None):
    synthetic_skin(root)
    resources = archive(root/'source')
    model = descriptor_tables(resources)[0][0]
    entry = 'mods/ias_port/ias_'+'0'*32
    fid,mid = uid(BODY),uid(91)
    alias = ex.resource_hash(f'{entry}/morph/{fid}/{capacity}/{mid}')
    if fault=='id':
        alias += 1
    ids=['channel'+str(i) for i in range(capacity)]
    controls=dict(zip(ids,ex.CONTROLS))
    channels=[dict(id=k,name=k,min=-1,max=1,default=0,scale=1,baseline=0) for k in ids]
    spec = dict(version=3,backend='native_vertex_morph_v1',native_face_preserved=True,
                channels=channels,profiles={fid:dict(controls=controls,materials=[uid(alias)])},
                blink=ids[0],automatic_default=True)
    model['model']['morph']=spec
    data=bytearray(resources['unit',fid].data)
    struct.pack_into('<Q',data,2168,alias)
    stride=160 if capacity==6 else 208
    at=1136
    fields=[(5,4,0),(0,2,0),(1,30,0),(4,3,0),(4,3,1),(4,3,2),(7,35,0),(6,28,0)]
    fields.extend((4,3,i) for i in range(3,capacity+2))
    put(data,at+328,len(fields))
    for i,field in enumerate(fields):
        put(data,at+8+20*i,*field)
    if fault=='layout':
        put(data,at+8+20*9,4,3,17)
    put(data,at+352,6,stride)
    put(data,at+416,0,stride*6,stride*6,12)
    gpu=bytearray(6*stride)
    for i,(u,v) in enumerate([(0,0),(1,0),(0,1),(0,1),(1,0),(1,1)]):
        off=i*stride
        struct.pack_into('<3fI2f',gpu,off+4,u*.1,0,1+v*.2,511,u,v)
        struct.pack_into('<4e4B',gpu,off+68,.75,.25,0,0,0,1,0,0)
        lanes=[off+20+16*t+8+k*4 for t in range(3) for k in range(2)]
        lanes+=list(range(off+80,off+stride,4))
        struct.pack_into('<f',gpu,lanes[0],.002)
        struct.pack_into('<f',gpu,lanes[3*capacity-1],-.01)
        struct.pack_into('<I',gpu,lanes[3*capacity],0x3fffffff)
    gpu.extend(struct.pack('<6H',0,1,2,2,1,0))
    original=material(0xd51d2a873865d4e5,6)
    private=material(0,capacity)
    if fault=='texture':
        put(private,140,123)
    if fault=='control':
        put(private,156,12345)
    owner=lua('-- HD2-Addon: '+entry+'\nlocal model = '+lua_literal(model))
    rows=[('lua',ex.resource_hash(entry),owner),('unit',BODY,data,gpu),
          ('material',alias,private,struct.pack('<I',179)),('material',91,original)]
    for (k,key),res in resources.items():
        if k!='lua' and key!=fid:
            rows.append((k,int(key,16),res.data,res.payload()))
    texture=archive(root/'材质')['texture',uid(COLOR)]
    rows.append(('texture',COLOR,texture.data,b'',texture.payload()))
    patch(root/'native',*rows)
    return root/'native'


class ExpressionTests(unittest.TestCase):
    def test_native_6_and_9(self):
        for capacity in (6,9):
            with self.subTest(capacity=capacity),tempfile.TemporaryDirectory() as tmp:
                root=Path(tmp)
                source=native_fixture(root,capacity)
                out=root/'out.zip'
                log=io.StringIO()
                with stub_runtime(root), redirect_stdout(log):
                    status=convert.main([str(source),'--json','-o',str(out)])
                self.assertEqual(status,0,log.getvalue())
                report=json.loads(log.getvalue())
                self.assertEqual(report['geometry']['morph_helpers'],2)
                self.assertEqual(report['geometry']['morph_vertices'],6)
                self.assertEqual(report['geometry']['max_morph_error_mm'],0)
                self.assertEqual(len(report['expressions']['channels']),capacity)
                with zipfile.ZipFile(out) as z:
                    data=json.loads(z.read(next(p for p in z.namelist() if p.endswith('/avatar.json'))))
                for b in [b for b in data['bones'] if b.get('helper')]:
                    self.assertEqual(b['p'],data['bones'][b['parent']-1]['p'])
                    shifts=b['expressions'][uid(BODY)]
                    np.testing.assert_allclose(shifts['channel0'],[-.002,0,0])
                    np.testing.assert_allclose(shifts['channel'+str(capacity-1)],[0,0,-.01])

    def test_impostors_rejected(self):
        for fault in ('id','texture','control','layout'):
            with self.subTest(fault=fault),tempfile.TemporaryDirectory() as tmp:
                source=native_fixture(Path(tmp),fault=fault)
                with self.assertRaises(ex.CustomShaderError):
                    convert.prepare(source,Path(tmp)/'work')

    def test_ff_data_only(self):
        self.assertEqual(literal('{schema=1,nodes={{name="lid",index=2,},},}')['nodes'][0]['index'],2)
        for text in ('{x=os.exit()}', '{x=1,x=2}', '{x=1,["x"]=2}', '{x=function() end}'):
            with self.assertRaises(ValueError):
                literal(text)
        head=np.eye(4)
        head[:2,:2]=[[0,-1],[1,0]]
        lid=head.copy()
        lid[1,3]=.04
        sk=[dict(name='head',global_bind=head.T.ravel()),
            dict(name='lid',parent=0,global_bind=lid.T.ravel())]
        profile=dict(head_index=1,head_name='head',scene_items=2,channels=[dict(id='eye')],
                     nodes=[dict(name='lid',index=2,bind_position=[.04,0,0],deltas=dict(eye=[-.02,0,0]))])
        self.assertEqual(list(ex.face_bones(profile,sk)),[(1,{'eye':[0.,-.02,0.]})])
        profile['nodes'][0]['index']=1
        with self.assertRaises(ValueError):
            list(ex.face_bones(profile,sk))
