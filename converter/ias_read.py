"""Read the static data subset of IAS character patches. No Lua execution."""
import json
import math
import re
import struct
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from render_materials import RenderMaterial

TYPES = {0xE0A48D0BE9A7453F:'unit', 0x18DEAD01056B72E9:'bones',
         0xEAC0B497876ADEDF:'material', 0xCD4238C6A0C69E32:'texture',
         0xA14E8DFA2CD117E2:'lua', 0xAD9C6D9ED1E5E77A:'package',
         0x27862FE24795319C:'render_config',
         0xE5EE32A477239A93:'shader_library', 0x9E5C3CC74575AEB5:'shader_library_group'}
ADV = 'ef9b3fc2fc1ba61e'
SLOTS = {0x4C567810:'Nar', 0x90B84A53:'IlluminateData', 0xE67AC0C7:'AlbedoEmissive'}
PARAMS = {0xC985395A:'EmissiveColor', 0x02F6DC5B:'EmissiveIntensity'}

def check(ok, reason):
    if not ok:
        raise ValueError(reason)

def read(d, at, fmt='I'):
    return struct.unpack_from('<'+fmt, d, at)

def num(d, at):
    return read(d, at)[0]

def uid(x):
    return f'{x:016x}'

def resource_hash(path):
    """Stingray's resource ID (MurmurHash64A, seed zero)."""
    data = path.encode()
    mask, mul = (1 << 64)-1, 0xc6a4a7935bd1e995
    h = len(data)*mul & mask
    for at in range(0, len(data), 8):
        word = int.from_bytes(data[at:at+8], 'little')
        if at+8 <= len(data):
            word = word*mul & mask
            word = (word ^ (word >> 47))*mul & mask
        h = (h ^ word)*mul & mask
    h = (h ^ (h >> 47))*mul & mask
    return h ^ (h >> 47)

def offsets(d, base):
    count = num(d, base)
    check(count < 65536, 'unsupported offset table')
    return [base+off for off in read(d,base+4,f'{count}I')]

@dataclass
class Resource:
    data: bytes
    gpu: Path
    offset: int
    length: int
    render: 'RenderMaterial | None' = None

    def payload(self):
        with self.gpu.open('rb') as handle:
            handle.seek(self.offset)
            data = handle.read(self.length)
        check(len(data)==self.length, 'truncated GPU payload')
        return data

def same_resource(a,b):
    if a.data != b.data or a.length != b.length:
        return False
    if not a.length:
        return True
    with a.gpu.open('rb') as left, b.gpu.open('rb') as right:
        left.seek(a.offset)
        right.seek(b.offset)
        remaining = a.length
        while remaining:
            count = min(remaining,1024**2)
            if left.read(count) != right.read(count):
                return False
            remaining -= count
    return True


def archive(root, *, notices=None, inspect_record=None, select_patches=None):
    """Index one distribution. Material layers are ordered only within an archive."""
    resources, origins = {}, {}
    paths, entries = [], []
    issues = {}
    for path in Path(root).rglob('*'):
        match = re.fullmatch(r'([a-f0-9]{16})\.patch_(\d+)',path.name,re.I)
        if match:
            paths.append((match[1].lower(),int(match[2]),path))
    check(paths,'没有找到 HD2 补丁，请选择含 .patch_数字 的人物包或目录')
    names = Counter(f.name.casefold() for _,_,f in paths)
    for arc,slot,path in sorted(paths):
        check(not path.is_symlink() and path.is_file(), f'无效的补丁文件 {path.name}')
        d = path.read_bytes()
        hint = '，不同目录有同名文件，请核对版本' if names[path.name.casefold()]>1 else ''
        check(len(d)>=72, f'补丁头不完整 {path.name}'+hint)
        magic,types,files = read(d,0,'III')
        start = 72+32*types+80*files
        check(magic==0xf0000011 and start<=len(d), f'补丁目录无效 {path.name}')
        sidecars = {}
        for suffix in ('.gpu_resources','.stream'):
            target = Path(str(path)+suffix)
            if not target.exists():
                target = next((f for f in path.parent.iterdir()
                               if f.name.casefold()==target.name.casefold()),target)
            check(not target.is_symlink(), f'不接受链接文件 {target.name}')
            sidecars[suffix] = target,target.stat().st_size if target.is_file() else 0
        gpu,gsize = sidecars['.gpu_resources']
        stream,ssize = sidecars['.stream']
        for i in range(files):
            row = read(d,72+32*types+80*i,'7Q6I')
            fid,kind,to,so,go = row[:5]
            size,ss,gs = row[7:10]
            key = (TYPES.get(kind,uid(kind)),uid(fid))
            # Validate the primary record before the stock-only inspection.
            # An unmounted variant need not ship the sidecars of the active one.
            check(not size or start<=to<=len(d)-size, f'{path.name} / {key[1]} 的数据越界')
            if (gs and go+gs>gsize) or (ss and so+ss>ssize):
                issues[path,key] = f'{path.name} / {key[1]} 的数据越界，请检查 .stream 和 .gpu_resources'
            elif ss and key[0]=='unit':
                issues[path,key] = f'{path.name} / {key[1]} 是不支持的流式网格'
            # AQ's texture reader takes the stream first, when present.
            record = Resource(d[to:to+size],stream,so,ss) if ss and key[0]=='texture' else Resource(d[to:to+size],gpu,go,gs)
            # Conversion policy must see every record, even those later shadowed.
            if inspect_record is not None:
                inspect_record(path.name, *key, record)
            entries.append((arc,slot,path,key,record))
    selected = select_patches(entries) if select_patches else None
    first_art, changed = {}, set()
    for arc,slot,path,key,record in entries:
        if selected is not None and path not in selected:
            continue
        if (path,key) in issues:
            raise ValueError(issues[path,key])
        if key[0] in ('material','texture'):
            # Every layer of a cross-archive reference must agree. Comparing
            # only the highest slot depends on which archive sorts first.
            base,first,initial = first_art.setdefault(key,(arc,path,record))
            if base!=arc:
                check(key not in changed and same_resource(initial,record),
                      f'{key[0]} {key[1]} 在 {first.name} 与 {path.name} 中冲突，请只选择一种版本')
            elif initial is not record and not same_resource(initial,record):
                changed.add(key)
        if key in resources:
            previous,number,old = origins[key]
            check(old!=path, f'{path.name} 内资源 {key[1]} 重复')
            if previous!=arc or slot==number or key[0] not in ('material','texture'):
                check(same_resource(resources[key],record),
                      f'{key[0]} {key[1]} 在 {old.name} 与 {path.name} 中冲突，请只选择一种版本')
                continue
            if notices is not None:
                notices.append(f'{key[0]} {key[1]} 采用 {path.name} 的高编号覆盖。')
        origins[key] = (arc,slot,path)
        resources[key] = record
    check(resources,'补丁中没有资源')
    return resources

# Deliberately limited to the literal syntax emitted by this converter.
TOKEN = re.compile(r'\s*("(?:[^"\\]|\\.)*"|-?\d+(?:\.\d+)?(?:[eE][-+]?\d+)?|[A-Za-z_][A-Za-z_0-9]*|[\[\]{},=])')

def literal(src, *, declaration=False):
    pos = 0
    def peek():
        m = TOKEN.match(src,pos)
        check(m, f'unsupported Lua at offset {pos}')
        return m.group(1)
    def pop(expect=None):
        nonlocal pos
        token = peek()
        check(expect is None or token==expect, f'expected {expect} at {pos}')
        pos = TOKEN.match(src,pos).end()
        return token
    def value(depth=0):
        check(depth<64, 'descriptor nesting')
        tok = pop()
        if tok!='{':
            check(tok in ('true','false') or tok[0] in '-0123456789"', 'expected literal value')
            v = json.loads(tok)
            check(not isinstance(v,float) or math.isfinite(v),'invalid number')
            return v
        first = peek()
        keyed = first=='[' or (first.isidentifier() and first not in ('true','false'))
        out = {} if keyed else []
        while peek()!='}':
            if keyed:
                if peek()=='[':
                    pop('[')
                    key = json.loads(pop())
                    pop(']')
                else:
                    key = pop()
                    check(key.isidentifier() and key not in ('true','false','nil'), 'invalid literal key')
                check(isinstance(key,str) and key not in out,'invalid or duplicate key')
                pop('=')
                out[key] = value(depth+1)
            else:
                out.append(value(depth+1))
            if peek()!='}':
                pop(',')
        pop('}')
        return out
    result = value()
    if declaration:
        tail = src[pos:].split('\n',1)[0].strip()
        check(not tail or tail==';' or tail.startswith('--'), '不支持动态计算的 IAS 描述')
    else:
        check(src[pos:].strip() in ('',';'),'unexpected trailing expression')
    return result

def descriptor_tables(resources):
    models, physics = [], {}
    for (k,f),entry in resources.items():
        if k!='lua':
            continue
        size,fmt = read(entry.data,0,'II')
        check(size==len(entry.data)-8 and fmt==2,'unsupported Lua wrapper')
        text = entry.data[8:].decode('utf-8-sig').strip()
        if re.match(r'return\s*\{',text):
            obj = literal(text[len('return'):])
            check(isinstance(obj,dict) and 'definition' in obj and obj.get('unit') and obj['unit'] not in physics,
                  f'物理描述表 {f} 缺少 definition、unit 或与其他配置重复')
            definition = obj['definition']
            version = obj.get('version',3 if definition.get('poseVersion')==2 else 1)
            check(type(version) is int and version in (1,2,3) and
                  definition.get('poseVersion')==(2 if version==3 else None),'未知的 IAS 物理版本')
            if 'version' in obj:
                definition['resourceVersion'] = version
            physics[obj['unit']] = definition
        else:
            marker = re.search(r'^[ \t]*local\s+model\s*=\s*(?=\{)',text,re.M)
            check(marker,f'无法识别 Lua 资源 {f}，请仅选择一个 IAS 人物的 Addon，移除前置和其他模组')
            models.append(literal(text[marker.end():],declaration=True))
    check(models,'补丁中没有 IAS 人物描述。请使用作者导出的 IAS 纯 Patch 成品，普通护甲或材质包无法单独转换。')
    return models,physics


def descriptors(resources):
    models,physics=descriptor_tables(resources)
    check(len(models)==1,f'检测到 {len(models)} 份人物描述，请选择一个独立的 IAS 人物包')
    check(models[0].get('rig') in ('pose164', 'legacy') and models[0].get('schema')==1,
          '需要 schema 1 的 pose164 或 legacy 人物描述')
    return models[0],physics

def resolve(model,body=None,head=None):
    selected = {}
    for domain,shape in [('body',body),('head',head)]:
        shapes = model['model']['shapes'].get(domain, {})
        if not shapes:
            continue
        if shape is None:
            shape = next(iter(shapes))
        overrides = {}
        for part in model['model']['domains'].get(domain, []):
            choice = next(o for o in part['options'] if o['id']==part['default'])
            overrides.update(choice['routes'])
        for source in model['model']['shapes'][domain][shape]:
            selected[source] = overrides.get(source,model['routes'][source][0])
    return selected

def material(d):
    parent = uid(read(d,24,'Q')[0])
    nt,nv = num(d,64),num(d,104)
    check(136+12*nt+20*nv<=len(d),'bad material header')
    tt = read(d,136,f'{nt}I')
    textures = {SLOTS.get(t,f'{t:08x}'):uid(x) for t,x in zip(tt,read(d,136+4*nt,f'{nt}Q'))}
    params = {}
    for i in range(nv):
        kind,_,param,off,_ = read(d,136+12*nt+20*i,'5I')
        check(kind in (0,1,2,3,12),'unsupported variable')
        params[PARAMS.get(param,f'{param:08x}')] = read(d,136+12*nt+20*nv+off,f'{kind+1}f')
    return dict(parent=parent,textures=textures,params=params)

def bone_labels(b):
    nb,nl = read(b,0,'II')
    check(nb<65536 and nl<256,'bone count')
    labels = b[8+4*nb+8*nl:].rstrip(b'\0').decode().split('\0')
    check(len(labels)==nb,'bone name count')
    return dict(zip(read(b,8+4*nl,f'{nb}I'),labels))

def skeleton(resources,d,*,stock_names=None):
    key = ('bones',uid(read(d,8,'Q')[0]))
    if stock_names is None:
        names = bone_labels(resources[key].data)
    else:
        # Ordinary replacements may omit Bones, including a zero Bones reference.
        names = bone_labels(resources[key].data) if key in resources else {}
        for h, label in stock_names.items():
            check(names.setdefault(h,label)==label, f'骨名与原版哈希不一致 {h:08x}')
    at = num(d,52)
    check(128<=at<=len(d)-16, 'invalid transform table')
    count = num(d,at)
    base = at+16
    check(0<count<65536 and base+136*count<=len(d),'transform count')
    nodes = []
    for i in range(count):
        h = num(d,base+132*count+i*4)
        parent = read(d,base+128*count+i*4,'HH')[1]
        check(parent<count,'bad parent')
        nodes.append(dict(name=names.get(h,f'hash_{h:08x}'),hash=f'{h:08x}',parent=parent,
                          global_bind=read(d,base+64*(count+i),'16f')))
    return nodes

def _lod0(d):
    """Find the drawable top tier. The mesh's palette index is independent of LOD."""
    check(len(d)>=128 and num(d,44)==10800438, 'unsupported or truncated Unit header')

    def table(field, minimum):
        base = num(d,field)
        if not base:
            return []
        check(128<=base<=len(d)-4, f'invalid Unit table at {field}')
        count = num(d,base)
        start = base+4+4*count
        check(count<65536 and start<=len(d), f'truncated Unit table at {field}')
        rows = offsets(d,base)
        check(all(start<=a<=len(d)-minimum for a in rows),f'bad Unit record in table {field}')
        return rows

    def draws(p):
        count,offset = read(d,p+120,'II')
        check(count<65536 and (not count or (offset>=128 and p+offset+24*count<=len(d))),
              'invalid mesh section table')
        result = []
        for a in range(p+offset,p+offset+24*count,24):
            row = read(d,a,'6I')
            _,_,vertices,_,indices,_ = row
            if not indices:
                continue
            check(vertices>0 and indices%3==0, 'invalid triangle section')
            # A one-point draw (0,0,0) marks an unequipped variant. Any
            # in-range triangle over fewer than three vertices is degenerate.
            # Skip just that draw, never the other sections in the same mesh.
            if vertices>=3:
                result.append(row)
        return result

    meshes = table(100,128)
    groups = table(48,24)
    if not groups:
        # The SDK also emits transform-only parts, sometimes with helper
        # meshes. A real draw without LOD metadata is ambiguous, never empty.
        for p in meshes:
            if num(d,p+36) & 1:
                check(not draws(p), 'visible mesh without LOD metadata')
        return []
    candidates = []
    listed = False
    for group in groups:
        count,rel = read(d,group+16,'II')
        top = group+rel
        check(0<count<65536 and rel>=20+4*count and top+12<=len(d),'bad LOD tier')
        n = num(d,top+8)
        check(n<=len(meshes) and top+12+4*n<=len(d),'bad LOD mesh list')
        # Empty auxiliary tiers may precede or follow a drawable tier.
        if not n:
            continue
        listed=True
        for i in read(d,top+12,f'{n}I'):
            check(i<len(meshes),'LOD mesh index out of range')
            if num(d,meshes[i]+36) & 1:
                candidates.append(meshes[i])
    if not listed and not any(num(d,p+36)&1 and draws(p) for p in meshes):
        return []
    check(candidates, 'no visible LOD0 mesh')
    # A mesh may be referenced by multiple LOD groups. Each draw belongs
    # to one mesh and uses *its own* transform, stream and bone palette.
    return [(p, rows) for p in dict.fromkeys(candidates) if (rows := draws(p))]


def has_art(d):
    """Return False only for an intentionally empty Unit with a valid transform graph."""
    if _lod0(d):
        return True
    _validate_empty(d)
    return False


def _validate_empty(d):
    base = num(d,52)
    check(128<=base<=len(d)-16,'empty Unit lacks a transform table')
    count = num(d,base)
    check(0<count<65536 and base+16+136*count<=len(d),'invalid empty Unit transform count')
    parents = base+16+128*count+2
    check(all(read(d,parents+4*i,'H')[0]<count for i in range(count)),
          'invalid empty Unit transform parent')


def lod_meshes(d):
    """Resolve material slots once for every visible LOD0 draw in this Unit."""
    meshes = _lod0(d)
    if not meshes:
        _validate_empty(d)
        return []
    at = num(d,112)
    check(128<=at<=len(d)-4,'missing material table')
    n = num(d,at)
    check(at+4+12*n<=len(d),'material table bounds')
    mats = {}
    for slot,key in zip(read(d,at+4,f'{n}I'),read(d,at+4+n*4,f'{n}Q')):
        check(mats.setdefault(slot,uid(key))==uid(key),'material slot collision')
    return [(p, _sections(d,p,rows,mats)) for p,rows in meshes]


def _sections(d,p,draws,mats):
    check(num(d,p+56)!=0xffffffff,'unskinned LOD0 is unsupported')
    nm,mo = read(d,p+104,'II')
    check(0<nm<65536 and mo>=128 and p+mo+4*nm<=len(d),'mesh material table bounds')
    ids = read(d,p+mo,f'{nm}I')
    sections = []
    for mi,vo,nv,io,ni,group in draws:
        check(mi<nm and ids[mi] in mats,'unresolved mesh material slot')
        sections.append((mats[ids[mi]],vo,nv,io,ni,group))
    return sections


def mesh0(d):
    """Single-mesh compatibility entry point for older inspection tools."""
    meshes = lod_meshes(d)
    check(meshes, 'no visible LOD0 geometry')
    check(len(meshes)==1, 'multiple visible LOD0 meshes, use lod_meshes()')
    return meshes[0]
