"""Read data-only HD2FF profiles and IAS native-v3 morph declarations."""
from dataclasses import replace
import math
import re
import struct

import numpy as np

from ias_read import check, literal, lod_meshes, material, num, offsets, read, resource_hash, uid
from shader_policy import CustomShaderError, require_stock
import render_materials
import shader_layouts

CONTROLS = ('glitch_amount', 'glitch_speed', 'glitch_gridsize', 'glitch_color_power',
            'glitch_center_offset', 'self_light', 'hd2cl_morph_weight7',
            'hd2cl_morph_weight8', 'hd2cl_morph_weight9')
AXIS = np.array([-1., 1., 1.])


def layout(formats, stride):
    capacity = {(160, 13):6, (208, 16):9}.get((stride, len(formats)))
    if not capacity:
        return None
    expected = {(5,0):4, (0,0):2, (1,0):30, (7,0):35, (6,0):28}
    expected.update({(4,i):3 for i in range(len(formats)-5)})
    return capacity if formats == expected else None


def packed_layout(formats,stride):
    return stride==104 and formats=={(5,0):4, (0,0):2, (1,0):30, (7,0):35, (6,0):28,
                                      (4,0):3, (4,1):3, (4,2):3, (4,3):1, (4,4):1, (4,5):1}


def native_draws(data):
    streams = offsets(data, num(data,92))
    for p,draws in lod_meshes(data):
        at = streams[num(data,p+60)]
        check(num(data,at+328)<=16,'IAS 形态顶点字段过多')
        fields = [read(data,at+8+20*i,'III') for i in range(num(data,at+328))]
        formats = {(kind,ch):fmt for kind,fmt,ch in fields}
        stride = num(data,at+356)
        size = layout(formats,stride) if len(fields)==len(formats) else None
        if len(fields)==len(formats) and packed_layout(formats,stride):
            size = 'packed'
        for mid,*_ in draws:
            yield mid,size


def validate_channel(c):
    check(isinstance(c.get('id'),str) and re.fullmatch('[A-Za-z0-9_-]+',c['id']) and
          isinstance(c.get('name'),str) and c['name'], '形态键名称或 ID 无效')
    check(not c.get('source_object') or isinstance(c['source_object'],str),'形态键来源无效')
    check(all(type(x) in (int,float) and math.isfinite(x)
              for x in (c['min'],c['max'],c['default'],c.get('scale',1),c.get('baseline',0)))
          and c['min']<c['max'] and c['min']<=c['default']<=c['max'] and c.get('scale',1)!=0,
          '形态键范围无效')


class ShaderScan:
    """Check each layer for a stock, supported render, or native morph layout."""
    def __init__(self):
        self.pending = []
        self.render_materials = []

    def inspect(self, patch, kind, key, record, source='人物包'):
        try:
            require_stock(patch,kind,key,record,source=source)
        except CustomShaderError as error:
            if (kind!='material' or len(record.data)<136 or record.length<4 or
                    read(record.data,24,'Q')[0]):
                raise
            require_stock(patch,kind,key,replace(record,length=0),source=source)
            render = render_materials.identify(record)
            if render:
                self.render_materials.append((key,record,render))
                return
            if num(record.data,104)<6:
                raise
            self.pending.append((key,record,error))

    def resolve(self, resources, models, notices=None):
        for key,record,render in self.render_materials:
            if resources.get(('material',key)) is record:
                resources['material',key] = replace(record,render=render)
        model = models[0] if len(models)==1 else None
        morph = model['model'].get('morph') if model is not None else None
        render_morph = isinstance(morph,dict) and morph.get('backend')=='native_vertex_morph_v1' and self.render_materials
        if not self.pending and not render_morph:
            return
        try:
            check(model is not None, '缺少唯一的 IAS 人物描述')
            if render_morph and not self.pending and efs_gain_only(resources, model, morph):
                del model['model']['morph']
                if notices is not None:
                    notices.append('EFS 亮度是材质参数，帕鲁侧使用场景光照，未导出该滑条。独立 EFS 自动眨眼当前不受支持。')
                return
            aliases, packed, unsupported = native_aliases(resources,model)
        except (ValueError,IndexError,KeyError,TypeError,struct.error,OverflowError,AttributeError) as exc:
            if self.pending:
                raise self.pending[0][2] from exc
            raise ValueError(f'共享渲染材质的 IAS 形态描述无效：{exc}') from exc
        for key,record,error in self.pending:
            if key not in aliases or resources.get(('material',key)) is not record:
                raise error
        for key,base in aliases.items():
            resources['material',key] = resources['material',base]
        model['_native_aliases'] = aliases
        if packed:
            model['_packed_morph_steps'] = packed
        if unsupported:
            for fid in unsupported:
                del morph['profiles'][fid]
            if not morph['profiles']:
                del model['model']['morph']
            if notices is not None:
                notices.append(f'{len(unsupported)} 个部件使用共享渲染器的非标准形态编码，'
                               '保留其静态外观。该部分的表情和自动眨眼未导出。')


def efs_gain_only(resources, model, spec):
    """Validate the references of a material-only control in an IAS v3 descriptor."""
    if (spec['version'] != 3 or spec['native_face_preserved'] is not True or
            spec.get('blink') or len(spec['channels']) != 1 or not spec['profiles']):
        return False
    channel, = spec['channels']
    validate_channel(channel)
    seen = set()
    for fid, profile in spec['profiles'].items():
        mids = set(profile['materials'])
        if (profile['controls'] != {channel['id']: render_materials.EFS_GAIN_CONTROL} or
                fid not in model['profiles'] or
                not mids or len(mids) != len(profile['materials'])):
            return False
        draws = [(mid, layout) for mid, layout in native_draws(resources['unit', fid].data)
                 if mid in mids]
        if {mid for mid, _ in draws} != mids or any(layout != 'packed' for _, layout in draws):
            return False
        seen.update(mids)
    for mid in seen:
        record = resources['material', mid]
        if not record.render or not record.render.efs_gain:
            return False
    return True


def verify_clone(root, base, capacity):
    check(root.length>=4 and read(root.data,24,'Q')[0]==0 and
          read(root.data,16,'Q')[0]==root.length and
          (not base.length or (base.render is not None and base.render==root.render)),
          '形态材质头不匹配')
    with root.gpu.open('rb') as f:
        f.seek(root.offset)
        check(f.read(4)==struct.pack('<I',179),'形态材质布局无效')
    original,private = material(base.data),material(root.data)
    params = dict(original['params'])
    for i,name in enumerate(CONTROLS[:capacity]):
        key = f'{resource_hash(name)>>32:08x}'
        if i>=6 or (base.render and base.render==root.render and key not in params):
            params[key] = (0.,)
        check(params.get(key)==(0.,), '形态材质标量无效')
    extra = private['params'].keys()-params.keys()
    if base.render:
        check(all(private['params'][key]==(0.,) for key in extra),
              '共享渲染形态材质增加了非中性的参数')
        params.update((key,(0.,)) for key in extra)
    count = num(root.data,64)
    start = 136 + 12*count
    end = start + 20*len(params)
    scalars = {v[2] for v in struct.iter_unpack('<5I',root.data[start:end])
               if v[0]==v[1]==v[4]==0 and end+v[3]+4<=len(root.data)}
    check(all(resource_hash(name)>>32 in scalars for name in CONTROLS[:capacity]),
          'IAS 形态控制参数不匹配')
    check(original['textures']==private['textures'] and private['params']==params and
          num(root.data,104)==len(params), '原版底材纹理或参数不一致')


def native_aliases(r,m):
    spec = m['model']['morph']
    check(spec['version']==3 and spec['backend']=='native_vertex_morph_v1'
          and spec['native_face_preserved'] is True,'需要 IAS 原生 v3 形态键')
    channels = set()
    for c in spec['channels']:
        validate_channel(c)
        check(c['id'] not in channels,'重复形态键')
        channels.add(c['id'])
    check(not spec.get('blink') or spec['blink'] in channels, '眨眼通道缺失')
    owners = []
    for (kind,key),record in r.items():
        if kind=='lua' and b'local model' in record.data:
            hit = re.search(rb'(?m)^-- HD2-Addon: (mods/[a-zA-Z0-9_/-]+)\s*$', record.data[8:].removeprefix(b"\xef\xbb\xbf"))
            if hit:
                entry = hit[1].decode()
                check(uid(resource_hash(entry))==key,'IAS Addon 与 Lua 资源 ID 不匹配')
                owners.append(entry)
    check(len(owners)==1,'形态键缺少 IAS Addon 路径')
    originals = {mid for (kind,mid),v in r.items() if kind=='material' and (not v.length or v.render)}
    aliases = {}
    packed = {}
    unsupported = set()
    for fid,part in spec['profiles'].items():
        controls = part['controls']
        check(0<len(controls)<=9 and set(controls)<=channels and
              controls==dict(zip(sorted(controls),CONTROLS)),'IAS 形态槽不匹配')
        mids = set(part['materials'])
        check(fid in m['profiles'] and mids and len(mids)==len(part['materials']) and not mids.intersection(aliases),
              '形态材质重复')
        capacity = 9 if len(controls)>6 else 6
        draws = [(mid,n) for mid,n in native_draws(r['unit',fid].data) if mid in mids]
        check({mid for mid,_ in draws}==mids,'形态材质使用部件不匹配')
        for mid in originals:
            private = uid(resource_hash(f'{owners[0]}/morph/{fid}/{capacity}/{mid}'))
            if private not in mids:
                continue
            shader_layouts.classify(shader_layouts.read_chain(r,mid))
            verify_clone(r['material',private], r['material',mid], capacity)
            aliases[private]=mid
        check(mids<=aliases.keys(),'无法匹配形态材质的原版实例')
        if any(n!=capacity for _,n in draws):
            check(all(r['material',mid].render for mid,_ in draws),
                  '形态顶点布局不匹配')
            steps = {mid:render_materials.packed_morph_scale(r['material',mid])
                     for mid,n in draws if n=='packed'}
            if len(controls)==9 and set(steps)==mids and all(steps.values()):
                packed[fid] = steps
            else:
                unsupported.add(fid)
    # Never allow a skin to re-use a private control material on an
    # unrelated geometry stream, even if hidden by its default variant.
    for (kind,fid),unit in r.items():
        if kind=='unit':
            for _,draws in lod_meshes(unit.data):
                for mid,*_ in draws:
                    if mid in aliases:
                        check(mid in spec['profiles'].get(fid,{}).get('materials',[]),
                              '形态材质被其他部件引用')
    return aliases, packed, unsupported


def face_record(record):
    """Recognize a profile without evaluating any Lua, including its header."""
    data = record.data
    if b'expression_profile' not in data or len(data)<8:
        return None
    text = data[8:].decode('utf-8-sig').strip()
    match = re.match(r'(?:--[^\n]*\n\s*)*return\s*(?=\{)', text)
    if not match:
        return None
    check(read(data,0,'II')==(len(data)-8,2) and len(data)<4*1024**2, '表情包头无效')
    row = literal(text[match.end():])
    check(isinstance(row,dict) and isinstance(row.get('expression_profile'),dict),
          'HD2FF 表情表无效')
    profile = row['expression_profile']
    check(row['schema']==profile['schema']==1 and profile['unit_hash'] in row['units'] and
          row['scene_items']==profile['scene_items'],'HD2FF 表情版本或部件不符')
    return profile


def take_faces(r, faces, *, external=False):
    for key,record in list(r.items()):
        if key[0]!='lua':
            check(not external or key[0]=='package','补充表情包只接受 HD2FF FaceProfile')
            continue
        profile = face_record(record)
        if profile is None:
            check(not external,'无法识别的表情描述')
            continue
        fid = profile['unit_hash']
        check(isinstance(fid,str) and re.fullmatch('[0-9a-f]{16}',fid),'HD2FF 部件 ID 无效')
        check(faces.setdefault(fid,profile)==profile, '同一头部有冲突的表情描述')
        del r[key]


def face_bones(profile,sk):
    head = profile['head_index']-1
    check(len(sk)==profile['scene_items'] and 0<=head<len(sk) and
          sk[head]['name']==profile['head_name']=='head','HD2FF 头部骨架不匹配')
    h = np.array(sk[head]['global_bind']).reshape(4,4).T
    ids = {c['id'] for c in profile['channels']}
    check(len(ids)==len(profile['channels'])>0,'HD2FF 通道重复或为空')
    seen = set()
    for node in profile['nodes']:
        index = node['index']-1
        check(index not in seen and 0<=index<len(sk) and sk[index]['name']==node['name']
              and sk[index]['parent']==head, 'HD2FF 表情骨骼或父级不匹配')
        seen.add(index)
        p = np.array(sk[index]['global_bind'][12:15])
        check(np.allclose(h[:3,:3] @ node['bind_position'] + h[:3,3],p,atol=.0001),
              f"HD2FF 绑定位置不符 {node['name']}")
        out = {}
        for key,delta in node['deltas'].items():
            check(key in ids and len(delta)==3 and all(type(x) in (int,float) and
                  math.isfinite(x) and abs(x)<1 for x in delta),'HD2FF 位移无效')
            if any(delta):
                out[key] = (h[:3,:3] @ delta * AXIS).tolist()
        yield index,out


def payload(fields,part,capacity,basis):
    # The last capacity words are octahedral normal targets, not float deltas.
    # Preserve the original normals on PoseableMesh, which has no morph API.
    lanes = np.concatenate([fields[4,i][part,2:] for i in range(3)] +
                           [fields[4,i][part] for i in range(3,capacity+2)], axis=1)
    delta = lanes[:,:3*capacity].reshape(-1,capacity,3)
    check(np.isfinite(delta).all(), 'IAS 形态顶点含非有限值')
    return (delta @ basis.T)*AXIS


def packed_payload(fields,part,step,basis):
    """Decode four tagged 10/10/10 position offsets into IAS control order."""
    tags = fields[4,0][part,3]
    check(np.isfinite(tags).all() and np.all((tags>=0) & (tags<65536) & (tags==np.floor(tags))),
          'IAS 压缩表情标签无效')
    ids = (tags.astype('u4')[:,None] >> np.arange(0,16,4,dtype='u4')) & 15
    check(np.all(ids<=9),'IAS 压缩表情通道超出范围')
    packed = np.concatenate([fields[4,i][part,:2].view('<u4') for i in (1,2)],axis=1)
    biased = packed + np.uint32(0xe0000000)
    xyz = ((biased[:,:,None] >> np.array([0,10,20],dtype='u4')) & 1023).astype('f4')
    xyz = (xyz-512)*step
    rows,slots = np.nonzero(ids)
    deltas = np.zeros((len(part),9,3),dtype='f4')
    np.add.at(deltas,(rows,ids[rows,slots]-1),xyz[rows,slots])
    return (deltas @ basis.T)*AXIS


def prototypes(values, limit=160):
    """Keep exact delta vectors on small meshes, cover larger ones by radius."""
    unique, back = np.unique(values,axis=0,return_inverse=True)
    if len(unique)<=limit:
        return unique,back.ravel()
    centres = []
    distance = np.full(len(unique),np.inf)
    nearest = np.zeros(len(unique),dtype=np.int32)
    pivot = np.argmax(np.sum(unique*unique,axis=1))
    for i in range(limit):
        row=unique[pivot]
        centres.append(row)
        d = np.sum((unique-row)**2,axis=1)
        nearest[d<distance] = i
        np.minimum(distance,d,out=distance)
        pivot = distance.argmax()
        if distance[pivot]<=1e-8:  # 0.1 mm in the source rig
            break
    return np.array(centres),nearest[back.ravel()]


def bind_native(fid,controls,delta,joints,weights,bones,stats,cache):
    """A helper has its parent's bind matrix, so replacing a skinning lane
    preserves that lane's weight, neutral pose and parent animation exactly.
    """
    ids = sorted(controls,key=lambda key:CONTROLS.index(controls[key]))
    slots = [CONTROLS.index(controls[key]) for key in ids]
    values = delta[:,slots].reshape(len(joints),-1)
    active = np.flatnonzero(np.any(values!=0,axis=1))
    if not len(active):
        return
    values = values[active]
    check(np.abs(values).max()<5, 'IAS 形态位移超出人物范围')
    centres,index = prototypes(values)
    error = np.linalg.norm((centres[index]-values).reshape(-1,3),axis=1)
    stats['morph_vertices'] = stats.get('morph_vertices',0)+len(active)
    stats['max_morph_error_mm'] = max(stats.get('max_morph_error_mm',0.),float(error.max()*1000))
    for lane in range(4):
        mask = weights[active,lane]>0
        if not np.any(mask):
            continue
        pairs,lookup = np.unique(np.stack((joints[active[mask],lane],index[mask]),axis=1),
                                 axis=0,return_inverse=True)
        replacements = []
        for parent,slot in pairs:
            parent = int(parent)
            key = parent,centres[slot].tobytes()
            if key not in cache:
                base = bones[parent-1]
                shifts = {k:v.tolist() for k,v in zip(ids,centres[slot].reshape(-1,3)) if v.any()}
                bones.append(dict(name=f'ias_morph_{len(bones)}',parent=parent,
                                  p=base['p'],q=base['q'],expressions={fid:shifts},helper=True))
                cache[key] = len(bones)
                stats['morph_helpers'] = stats.get('morph_helpers',0)+1
            replacements.append(cache[key])
        joints[active[mask],lane] = np.array(replacements)[lookup.ravel()]


def declaration(model,visible):
    native = model['model'].get('morph') or {}
    channels,consumers = {},{}
    blink = native.get('blink') or None
    for fid,profile in native.get('profiles',{}).items():
        if fid in visible:
            consumers[fid] = sorted(profile['controls'])
    for c in native.get('channels',[]):
        if any(c['id'] in ids for ids in consumers.values()):
            channels[c['id']] = c
    for fid,p in model.get('_faces',{}).items():
        if fid not in visible:
            continue
        check(fid not in consumers,'同一部件不能同时驱动两套表情')
        consumers[fid]=[]
        for c in p['channels']:
            key=c['id']
            item=dict(id=key,name=key,min=0,max=1,default=0,mode=c['mode'],
                      group=c.get('group',''),threshold=c.get('threshold',.5),eye_bias=c.get('eye_bias',0))
            validate_channel(item)
            check(all(type(x) in (int,float) and 0<=x<=1 for x in (item['threshold'],item['eye_bias'])),
                  'HD2FF 表情参数无效')
            check(channels.setdefault(key,item)==item, '表情通道定义冲突')
            consumers[fid].append(key)
            if c.get('trigger') in ('blink','blink_and_death'):
                check(not blink or blink==key,'多个独立的眨眼控制器')
                blink=key
    if not channels:
        return None
    return dict(channels=list(channels.values()),units=consumers,blink=blink or False,
                automatic=native.get('automatic_default',True),
                idle=native.get('idle_automatic_default',False))
