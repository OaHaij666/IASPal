"""Decode the IAS skinned LOD and build a per-avatar skinning palette."""
from collections import defaultdict
import numpy as np
from ias_read import check, num, read, offsets
import ias_materials
import expressions
import ordinary
from source_model import SourceModel

# IAS uses metres, +Y forward, -X left. Pal's skeletal component faces +Y.
AXIS = np.array([-1,1,1], dtype='f')
# Unit version 10800438. Packed formats (29, 30) use a single 32-bit word.
FORMATS = {base+i:(kind,i+1) for base,kind in ((0,'f'),(21,'I'),(25,'B'),(32,'e'))
           for i in range(4)}
FORMATS.update({4:('B',4),29:('I',1),30:('I',1)})

def norm(v):
    return v / np.maximum(1e-14,np.linalg.norm(v,axis=-1,keepdims=True))

def unpack_normals(n):
    if n.shape[1] == 1:
        n = n[:,0]
        xy = np.column_stack((n & 1023,(n >> 10) & 1023)).astype('f')/511.5-1
        z = 1-abs(xy).sum(1,keepdims=True)
        xy = np.where(z<0,(1-abs(xy[:,::-1]))*np.where(xy<0,-1.,1.),xy)
        n = np.column_stack((xy,z))
    return norm(n[:,:3].astype('f'))

def tangent_frame(pos,uv,n,f):
    # Average the UV derivatives within each split vertex, then Gram-Schmidt.
    a,b,c = f.T
    e1,e2 = pos[b]-pos[a],pos[c]-pos[a]
    u,v = uv[b]-uv[a],uv[c]-uv[a]
    sign = np.sign(u[:,0]*v[:,1]-u[:,1]*v[:,0])[:,None]
    t = norm((e1*v[:,1:]-e2*u[:,1:])*sign)
    b = norm((e2*u[:,:1]-e1*v[:,:1])*sign)
    acc = np.zeros_like(pos)
    bit = np.zeros_like(pos)
    for ids in f.T:
        np.add.at(acc,ids,t)
        np.add.at(bit,ids,b)
    acc -= (acc*n).sum(1,keepdims=True)*n
    fallback = np.cross(n,np.where(abs(n[:,0:1])<.8,[1,0,0],[0,1,0]))
    t = norm(np.where(np.linalg.norm(acc,axis=1,keepdims=True)<1e-6,fallback,acc))
    hand = np.where((np.cross(n,t)*bit).sum(1)<0,-1,1)
    return np.rint(np.column_stack((t,np.ones(len(t)),n,hand)).clip(-1,1)*127).astype('i1')

def quaternion(m):
    # Quaternion in the original right-handed IAS frame, XYZW.
    a = norm(m[:3,:3].T).T
    check(np.allclose(a.T@a,np.eye(3),atol=.002) and np.linalg.det(a)>0,
          'non-rigid reference pose')
    x,y,z = a.diagonal()
    q = np.array([1+x-y-z,1-x+y-z,1-x-y+z,1+x+y+z])
    i = np.argmax(q)
    if i==3:
        q[:3] = [a[2,1]-a[1,2],a[0,2]-a[2,0],a[1,0]-a[0,1]]
    else:
        j,k = (i+1)%3,(i+2)%3
        q[j],q[k],q[3] = a[i,j]+a[j,i],a[i,k]+a[k,i],a[k,j]-a[j,k]
    return norm(q).tolist()

def influences(fields,formats,part,remap,real,bone_count,stats):
    """Combine repeated joints across all SDK skin channels before packing four lanes."""
    lanes = []
    for kind,channel in sorted(fields):
        if kind != 7:
            continue
        check((6,channel) in fields and 21 <= formats[6,channel] <= 28,
              'missing joint indices or unsupported joint format')
        fmt = formats[7,channel]
        check(fmt in (0,1,2,3,4,29,32,33,34,35),'unsupported weight format')
        raw = fields[7,channel][part]
        if fmt == 29:
            weights = ((raw >> np.array([0,10,20],dtype='u4')) & 1023).astype('f')/1023
        else:
            weights = raw.astype('f')
            if fmt == 4:
                weights /= 255
        ids = fields[6,channel][part]
        check(not np.any(weights[:,ids.shape[1]:]), 'missing joint indices')
        width = min(weights.shape[1],ids.shape[1])
        lanes.append((ids[:,:width],weights[:,:width]))
    ids = np.concatenate([pair[0] for pair in lanes],axis=1)
    w = np.concatenate([pair[1] for pair in lanes],axis=1)
    total=w.sum(1)
    check(np.all(w>=0) and np.allclose(total,1,atol=.02),'invalid skin weights')
    if stats is not None and np.any(abs(total-1)>.01):
        stats['normalized_vertices']=stats.get('normalized_vertices',0)+int(np.sum(abs(total-1)>.01))
    indices = np.where(w>0,ids,0)
    check(indices.max()<len(remap) and np.all(remap<len(real)),'bad bone remap')
    joints = real[remap[indices]]
    check(np.all(joints<bone_count),'bad bone index')
    if w.shape[1]>4:
        for col in range(1,w.shape[1]):
            equal = joints[:,:col] == joints[:,col,None]
            rows = np.flatnonzero(equal.any(axis=1))
            w[rows,equal[rows].argmax(axis=1)] += w[rows,col]
            w[rows,col] = 0
        order = np.argsort(-w,axis=1,kind='stable')
        w = np.take_along_axis(w,order,axis=1)
        if stats is not None:
            stats['reduced_vertices'] += int(np.count_nonzero(w[:,4]))
            stats['max_dropped_weight'] = max(stats['max_dropped_weight'],float(w[:,4:].sum(1).max()))
        w = w[:,:4]
        joints = np.take_along_axis(joints,order[:,:4],axis=1)
    elif w.shape[1]<4:
        pad = ((0,0),(0,4-w.shape[1]))
        w = np.pad(w,pad)
        joints = np.pad(joints,pad)
    quantized = np.rint(w/w.sum(1,keepdims=True)*255).astype('i4')
    quantized[np.arange(len(w)),w.argmax(1)] += 255-quantized.sum(1)
    return joints,quantized


def stream(unit,p,sections,sk,*,payload=None,stats=None,positions_only=False,morph=None):
    d,g = unit.data,unit.payload() if payload is None else payload

    def record(field,index,minimum):
        base = num(d,field)
        check(128<=base<=len(d)-4, f'missing Unit table {field}')
        entries = offsets(d,base)
        check(index<len(entries) and base+4+len(entries)*4<=entries[index]<=len(d)-minimum,
              f'invalid entry {index} in Unit table {field}')
        return entries[index]

    at = record(92,num(d,p+60),432)
    n,stride = read(d,at+352,'II')
    count,mode = read(d,at+392,'II')
    vb,vs,ib,size = read(d,at+416,'4I')
    padding = vs-n*stride
    check(mode in (0,1) and stride>0 and
          vb+vs<=len(g) and ib+size<=len(g) and num(d,at+328)<=16,'invalid stream')
    # Some SDK exporters include the terminal 16-byte alignment in the
    # index buffer size. Index count still excludes these zero bytes.
    live = count*(2<<mode)
    check(size==live or (size==(live+15)//16*16 and not any(g[ib+live:ib+size])),
          'invalid index buffer size or padding')
    check(0<=padding<16 or (padding==16 and ib==vb+vs and g[ib-16:ib]==bytes(16)),
          'unexpected vertex buffer padding')
    fields,formats,off = {},{},0
    for i in range(num(d,at+328)):
        kind,fmt,channel = read(d,at+8+20*i,'III')
        check(fmt in FORMATS,f'unsupported vertex format {fmt}')
        check((kind,channel) not in fields, 'duplicate vertex component')
        dtype,width = FORMATS[fmt]
        item = np.dtype('<'+dtype)
        check(off+item.itemsize*width<=stride,'component exceeds vertex stride')
        fields[kind,channel] = np.ndarray((n,width),item,g,vb+off,(stride,item.itemsize))
        formats[kind,channel] = fmt
        off += item.itemsize*width
    check(off==stride and all((k,0) in fields for k in (0,1,4,6,7)), 'unsupported skin layout')
    capacity = expressions.layout(formats,stride)
    check(formats[0,0] in (2,3,34,35) and formats[1,0] in (2,3,21,30,34,35)
          and formats[4,0] in (1,3,33), 'unsupported position, normal or UV layout')
    if not positions_only:
        check({ch for k,ch in fields if k==6} == {ch for k,ch in fields if k==7},
              'missing joint or weight channel')
    ix = np.frombuffer(g,'<u4' if mode else '<u2',count,ib)
    origin = num(d,p+48)
    check(origin<len(sk),'invalid mesh transform')
    transform = np.array(sk[origin]['global_bind']).reshape(4,4).T
    basis = transform[:3,:3]
    check(np.isfinite(transform).all() and abs(np.linalg.det(basis))>1e-12,'invalid mesh transform')
    inverse = np.linalg.inv(basis)
    at = record(88,num(d,p+56),16)
    nb,_,ro,fo = read(d,at,'4I')
    check(0<nb<65536 and ro>=16 and at+ro+4*nb<=len(d) and fo>=16 and at+fo+4<=len(d),
          'invalid bone palette')
    real = np.frombuffer(d,'<u4',nb,at+ro)
    table = at+fo
    groups = num(d,table)
    check(table+4+8*groups<=len(d),'invalid palette group table')
    for mid,vo,nv,start,numidx,group in sections:
        check(vo+nv<=n and start+numidx<=count and group<groups,'bad draw range or palette group')
        part,inv = np.unique(ix[start:start+numidx],return_inverse=True)
        check(part.size and int(part[-1])<nv,'bad vertex index')
        # Draw indices are relative to this section, including in shared streams.
        part = part.astype(np.intp)+vo
        faces = inv.reshape(-1,3)
        pos = fields[0,0][part,:3].astype('f')
        if positions_only:
            yield (pos@basis.T + transform[:3,3])*AXIS
            continue
        normal = unpack_normals(fields[1,0][part])
        uv = fields[4,0][part,:2].astype('f')
        pos = (pos@basis.T + transform[:3,3]).astype('f')*AXIS
        normal = norm(normal@inverse).astype('f')*AXIS
        check(np.isfinite(pos).all() and np.isfinite(uv).all() and np.isfinite(normal).all()
              and np.max(np.abs(uv))<=65504,'invalid geometry')
        addr,slots = read(d,table+4+group*8,'II')
        check(addr>=4+8*groups and table+addr+4*slots<=len(d), 'bad palette address')
        remap = np.frombuffer(d,'<u4',slots,table+addr)
        # Some exports append a tiny, disconnected, unweighted triangle
        # to a populated draw. Never drop a vertex shared with a real face.
        empty = np.ones(len(part),dtype=bool)
        for kind,channel in fields:
            if kind==7:
                empty &= ~(fields[kind,channel][part]!=0).any(axis=1)
        if empty.any():
            markers=empty[faces].all(axis=1)
            check(markers.any() and not markers.all() and not empty[faces[~markers]].any()
                  and np.all(np.linalg.norm(np.ptp(pos[faces[markers]],axis=1),axis=1)<.001),
                  'invalid skin weights')
            used,idx=np.unique(faces[~markers],return_inverse=True)
            faces=idx.reshape(-1,3)
            part,pos,normal,uv=part[used],pos[used],normal[used],uv[used]
            if stats is not None:
                stats['embedded_markers']=stats.get('embedded_markers',0)+int(markers.sum())
        joints,weights = influences(fields,formats,part,remap,real,len(sk),stats)
        row = mid,pos,normal,uv,faces,joints,weights
        if morph is not None:
            delta = None
            if mid in morph['materials']:
                step = morph.get('packed_steps',{}).get(mid)
                if step is not None:
                    check(expressions.packed_layout(formats,stride), '缺少 IAS 压缩表情顶点数据')
                    delta = expressions.packed_payload(fields,part,step,basis)
                else:
                    check(capacity, '缺少 IAS 扩展顶点数据')
                    delta = expressions.payload(fields,part,capacity,basis)
            row += (delta,)
        yield row

def compact_palette(bones, profiles, bins, anchors):
    """Keep unweighted simulation branches in Lua when the render palette is full.

    Preserve the original order in both partitions. All ancestors of weighted
    vertices and animation anchors stay in the UE partition, so no rendered
    joint needs to inherit a transform from a script-only joint.
    """
    if len(bones) <= 239:
        return len(bones)
    visible = set(anchors)
    for parts in bins.values():
        for _,_,_,_,joints,_ in parts:
            visible.update(map(int,np.unique(joints)))
    visible.discard(0)
    for i in range(len(bones),0,-1):
        parent = bones[i-1]['parent']
        check(0 <= parent < i, '骨架顺序无效')
        if i in visible and parent:
            visible.add(parent)
    order = sorted(range(1,len(bones)+1), key=lambda i:i not in visible)
    new = np.zeros(len(bones)+1,dtype='i4')
    new[order] = np.arange(1,len(bones)+1)
    bones[:] = [dict(bones[i-1],parent=int(new[bones[i-1]['parent']])) for i in order]
    for profile in profiles:
        profile['ids'] = [[slot,int(new[i])] for slot,i in profile['ids']]
    for parts in bins.values():
        for _,_,_,_,joints,_ in parts:
            joints[:] = new[joints]
    return len(visible)


def split_palettes(components, bones, anchor_names):
    """Pack whole Units into compatible UE skeletons without duplicating simulation."""
    anchors = {i for i,b in enumerate(bones,1) if b['name'] in anchor_names}
    uses = {}
    for fid,unit in components.items():
        joints = anchors.copy()
        for _,_,_,weights,_,_ in unit['parts']:
            joints.update(map(int,np.unique(weights[:,:4])))
        joints.discard(0)
        for i in range(len(bones),0,-1):
            if i in joints and bones[i-1]['parent']:
                joints.add(bones[i-1]['parent'])
        check(len(joints)<=239,f'部件 {fid} 及其必要父骨需要 {len(joints)} 根骨骼，单套上限 239')
        uses[fid] = joints
    # Largest first, then prefer the group sharing most ancestors.
    groups = []
    for fid in sorted(uses,key=lambda key:(-len(uses[key]),key)):
        joints = uses[fid]
        choices = [(len(joints-group),i) for i,group in enumerate(groups) if len(group|joints)<=239]
        if choices:
            _,i = min(choices)
            groups[i].update(joints)
        else:
            i = len(groups)
            groups.append(joints.copy())
        components[fid]['palette'] = i+1
    palettes = [sorted(group) for group in groups]
    for i,group in enumerate(palettes,1):
        index = np.zeros(len(bones)+1,dtype='i4')
        index[group] = np.arange(1,len(group)+1)
        for unit in components.values():
            if unit['palette']!=i:
                continue
            for _,_,_,weights,_,_ in unit['parts']:
                weights[:,:4] = index[weights[:,:4]]
                check(np.all(weights[:,:4][weights[:,4:]>0]>0),'缺失局部骨骼映射')
    return palettes


def split_units(units,bones,anchor_names):
    """Split oversized render batches without changing their selection or physics owner."""
    anchors = {i for i,b in enumerate(bones,1) if b['name'] in anchor_names}

    def ancestors(ids):
        used = set(anchors)
        used.update(map(int,ids))
        used.discard(0)
        for i in sorted(used,reverse=True):
            parent = bones[i-1]['parent']
            while parent and parent not in used:
                used.add(parent)
                parent = bones[parent-1]['parent']
        return used

    def batches(part):
        pos,tan,uv,weights,faces,mat = part
        used = ancestors(np.unique(weights[:,:4]))
        if len(used)<=239:
            yield part,used
            return
        check(len(faces)>1,'单个三角形连同父骨超过 239 根，无法无损拆分')
        # Tangents were computed on the source mesh. Preserve them at chunk seams.
        for half in np.array_split(faces,2):
            idx,local = np.unique(half,return_inverse=True)
            yield from batches((pos[idx],tan[idx],uv[idx],weights[idx],local.reshape(-1,3),mat))

    result = {}
    for fid,unit in units.items():
        chunks = []
        for part in unit['parts']:
            for sub,used in batches(part):
                candidate = next((c for c in chunks if len(c['parts'])<32
                                  and len(c['used']|used)<=239),None)
                if candidate is None:
                    candidate = dict(parts=[],used=set())
                    chunks.append(candidate)
                candidate['used'].update(used)
                candidate['parts'].append(sub)
        for i,chunk in enumerate(chunks):
            key = fid if not i else f'{fid}#{i}'
            check(key not in result and (not i or key not in units),'部件分组 ID 重复')
            result[key] = dict(parts=chunk['parts'],sections=unit['sections'] if not i else 0)
            if i:
                result[key]['owner'] = fid
    return result


def unit_streams(unit,source,stats,morph=None):
    payload = unit.payload()
    for p,draws in source.meshes:
        if source.raw_nodes is None:
            yield from stream(unit,p,draws,source.nodes,payload=payload,stats=stats,morph=morph)
            continue
        for mid,pos,no,uv,faces,j,w in stream(unit,p,draws,source.raw_nodes,payload=payload,stats=stats):
            pos,no = ordinary.rebind(source.raw_nodes,source.nodes,j,w,pos,no,AXIS,stats)
            yield mid,pos,no,uv,faces,j,w


def build(r,model,physics,chosen,scale=None,*,split=False,material_rules=None,material_report=None):
    if material_rules is not None:
        ias_materials.validate_rules(r,material_rules)
    assets = model.get('_assets')
    if assets is None or (material_rules is not None and material_rules != assets.rules):
        assets = SourceModel(r, material_rules or {},stock=model.get('_stock'),errors=model.get('_stock_errors'))
    stats = dict(reduced_vertices=0, max_dropped_weight=0., visible_meshes=0)
    weighted = defaultdict(set)
    bins = defaultdict(list)
    bones,by_name,profiles = [],{},[]
    mats,sections = {},0
    # Some artists leave the base limb palette unweighted on a rigid part.
    # Remember authenticated profile entries and fill only missing IK anchors
    # after the weighted joints have kept their original order.
    aliases = model.get('_bone_map', {})
    required = {s+'_'+key for s in 'lr' for key in ('clavicle','shoulder','elbow','hand','thigh','knee','foot')}
    last = {aliases.get(row[1],row[1]):fid for fid in chosen.values() for row in model['profiles'][fid]}
    for fid in chosen.values():
        unit = r['unit',fid]
        source = assets.unit(fid)
        sk = source.nodes
        stats['visible_meshes'] += len(source.meshes)
        names = [aliases.get(b['name'],b['name']) for b in sk]
        check(names.count('root')==1, f'{fid} 需要唯一的 root 骨骼')
        root = names.index('root')
        # Local outputs belong to the Unit, even when another part exports
        # the same names and bind matrices. IAS can share simulations without
        # sharing their final bone writes. Keep common animation anchors global.
        private = {row[0]-1 for row in physics.get(fid,{}).get('localBones',[])}
        face = model.get('_faces',{}).get(fid)
        if face:
            private.update(row['index']-1 for row in face['nodes'])
        mapping,visiting = {},set()
        def joint(i):
            if i in mapping: return mapping[i]
            check(i not in visiting,'bone cycle')
            visiting.add(i)
            row = sk[i]
            name = names[i]
            par = 0 if i==root else joint(row['parent'])
            mat = np.array(row['global_bind']).reshape(4,4).T
            point = mat[:3,3]*AXIS
            if row['parent'] in private and i!=root:
                private.add(i)
            if name in required or name in ('root','boss','hips','spine1','spine2','chest','neck','head'):
                private.discard(i)
            key = (fid,i) if i in private else name
            if key not in by_name:
                by_name[key] = len(bones)+1
                bones.append(dict(name=name,parent=par,p=point.tolist(),q=quaternion(mat)))
            else:
                old = bones[by_name[key]-1]
                check(old['parent']==par and np.allclose(old['p'],point,atol=.0005) and
                      abs(np.dot(old['q'],quaternion(mat)))>.9999, f'incompatible shared joint {name}')
            visiting.remove(i)
            mapping[i] = by_name[key]
            return mapping[i]
        for i,name,*_ in model['profiles'][fid]:
            check(sk[i-1]['name']==name,'invalid animation profile')
            if names[i-1] in ('root','boss','hips','spine1','spine2','chest','neck','head'): joint(i-1)
        if fid in physics:
            ph = physics[fid]
            check(ph['count']==len(sk),'unsupported physics profile')
            needed = set(ph['sources'])
            for i,parent,_,_,_,name,*_flags in ph['localBones']:
                check(sk[i-1]['name']==name and sk[i-1]['parent']==parent-1,'invalid physics hierarchy')
                needed.update([i,parent])
            for c in ph['cols']: needed.update(c[:2])
            for c in ph['chains']:
                for j in c['j']: needed.update(j[0])
            for rule in ph['rules']:
                for pair in rule['inputs']:
                    needed.update(pair[:2])
                if 'target' in rule:
                    needed.add(rule['target'])
            parents = [0 if i==root else b['parent']+1 for i,b in enumerate(sk)]
            profiles.append(dict(fid=fid,ids=[[i,joint(i-1)] for i in sorted(needed)],
                                 parents=parents,definition=ph))
        if face:
            for i,shifts in expressions.face_bones(face,sk):
                bones[joint(i)-1].setdefault('expressions',{})[fid]=shifts
        morph = (model['model'].get('morph') or {}).get('profiles',{}).get(fid)
        if morph:
            morph = dict(morph,packed_steps=model.get('_packed_morph_steps',{}).get(fid,{}))
        helpers = {}
        for mid,pos,no,uv,faces,joints,w,*extra in unit_streams(unit,source,stats,morph):
            sections += 1
            lut = np.zeros(len(sk),dtype='i4')
            for i in np.unique(joints[w>0]):
                lut[i]=joint(int(i))
                if source.raw_nodes is not None:
                    weighted[fid].add(names[i])
            palette = lut[joints]
            palette[w==0]=0
            if extra and extra[0] is not None:
                expressions.bind_native(fid,morph['controls'],extra[0],palette,w,bones,stats,helpers)
            mat = assets.recipe(mid)
            if material_report is not None:
                material_report[mid] = assets.decisions[mid]
            sig = ias_materials.slot_key(mat)
            if split:
                sig = (fid,sig)
            mats[sig] = mat
            bins[sig].append((pos,no,uv,faces,palette,w))
        for i,name,*_ in model['profiles'][fid]:
            key = names[i-1]
            if key in required and key not in by_name and last[key]==fid:
                joint(i-1)
    check('root' in by_name and 'head' in by_name, '缺少衣橱运行时必需的 root 或 head 骨骼')
    check(split or len(bins)<=32,f'{len(bins)} material sets exceed 32')
    for side in 'lr':
        for key in ('clavicle','shoulder','elbow','hand','thigh','knee','foot'):
            check(side+'_'+key in by_name, 'incomplete humanoid skeleton: '+side+'_'+key)
    if scale is None:
        z = lambda name:bones[by_name[name]-1]['p'][2]
        scale = .808/(z('l_thigh')-z('l_foot'))
    check(.3<scale<2.,'bad character scale')
    # The in-game IK solver assumes direct parentage, even if unweighted
    # reference nodes were omitted by the source artist.
    for side in ('l_', 'r_'):
        for start,end in (('shoulder','elbow'),('elbow','hand'),('thigh','knee'),('knee','foot')):
            check(bones[by_name[side+end]-1]['parent']==by_name[side+start],
                  'unsupported limb hierarchy: '+side+end)
    render_count = compact_palette(bones,profiles,bins,
            [by_name[name] for name in required | {'root','head','hips'} if name in by_name])
    for bone in bones: bone['p']=[x*scale*100 for x in bone['p']]
    result = {} if split else []
    for sig,parts in bins.items():
        cursor,tri = 0,[]
        for pos,_,_,faces,_,_ in parts:
            tri.append(faces+cursor)
            cursor+=len(pos)
        pos,n,uv,_,j,w = (np.concatenate(col) for col in zip(*parts))
        faces = np.concatenate(tri)
        part = (pos*scale*100,tangent_frame(pos,uv,n,faces),uv,
                np.column_stack((j,w)),faces,mats[sig])
        if split:
            unit = result.setdefault(sig[0],dict(parts=[],sections=0))
            unit['parts'].append(part)
            unit['sections'] += len(parts)
        else:
            result.append(part)
    meta=dict(bones=bones,profiles=profiles,scale=scale,geometry=stats)
    spec = expressions.declaration(model,chosen.values())
    if spec:
        meta['expressions'] = spec
    if weighted:
        meta['_weighted'] = weighted
    anchors = required | {'root','head','hips'}
    if split and (render_count > 239 or any(len(u['parts'])>32 for u in result.values())):
        result = split_units(result,bones,anchors)
        followers = defaultdict(list)
        for key,unit in result.items():
            if 'owner' in unit:
                followers[unit['owner']].append(key)
        if followers:
            meta['followers'] = dict(followers)
    if render_count < len(bones):
        meta['render_count'] = render_count
    if render_count > 239:
        check(split,'超过单套 239 根骨骼，请启用分部件导出')
        meta['palettes'] = split_palettes(result,bones,anchors)
    return result,meta,sections

def build_components(r, model, physics, targets, scale, *, material_report):
    """Build precisely the visible targets resolved by the planner."""
    components, meta, _ = build(r,model,physics,{fid:fid for fid in targets},scale,
                                split=True,material_report=material_report)
    check(all(fid in components for fid in targets), 'missing mesh for a variant')
    return components,meta
