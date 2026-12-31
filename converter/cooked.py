"""Write the variable-size parts of an offline-generated UE 5.1.1 grid."""
import io
import hashlib
import re
import struct
import zlib
import zipfile
from resources import TEMPLATES
from pathlib import Path
import numpy as np
from PIL import Image, ImageChops
from ias_read import check, num
from ias_materials import SCALARS, texture_keys, texture_info

def name_hash(name):
    # Serialized ASCII FName comparison and display checksums.
    h=0
    for ch in name.upper():
        v=((h^ch)&255)<<24
        for _ in range(8):
            v=((v<<1)^(0x04C11DB7 if v&0x80000000 else 0))&0xffffffff
        h=(h>>8)^v
    return struct.pack('<HH',h&65535,zlib.crc32(name.decode().encode('utf-32le'))&65535)

def rename(raw,old,new):
    old,new=old.encode('ascii'),new.encode('ascii')
    check(len(old)==len(new) and old in raw,'template name mismatch')
    out=bytearray(raw)
    for match in re.finditer(rb'[/_A-Za-z0-9]*'+re.escape(old)+rb'[/_A-Za-z0-9]*\x00',raw):
        a,b=match.span()
        name=match.group()[:-1]
        renamed=name.replace(old,new)
        if raw[b:b+4]==name_hash(name):
            out[b:b+4]=name_hash(renamed)
        out[a:b-1]=renamed
    check(old==new or old not in out,'incomplete template rename')
    return out

def put(buf,offset,*values):
    struct.pack_into('<'+'I'*len(values),buf,offset,*values)

def align_rig(data,start,bones):
    check(len(bones)<=239, 'UE template bone palette exceeds 239')
    check(num(data,start)==240 and num(data,start+2884)==240,'template rig mismatch')
    frames=[(np.zeros(3),np.array([0.,0.,0.,1.]))]
    for i,b in enumerate(bones,1):
        p=np.array(b['p'])
        q=np.array(b['q'])*[1,-1,-1,1]
        parent=b['parent']
        p0,q0=frames[parent]
        frames.append((p,q))
        r=-q0[:3]
        local_p=p-p0
        local_p=local_p+2*np.cross(r,q0[3]*local_p+np.cross(r,local_p))
        local_q=q0[3]*q[:3]+q[3]*r+np.cross(r,q[:3])
        put(data,start+4+i*12+8,parent)
        struct.pack_into('<10d',data,start+2888+i*80,*local_q,q0@q,*local_p,1,1,1)

def skeletal(z,parts,bones):
    header=bytearray(z.read('SK_Grid.uasset'))
    d=bytearray(z.read('prefix'))
    sk=bytearray(z.read('SK_Grid_Skeleton.uexp'))
    align_rig(d,3490,bones)
    align_rig(sk,11858,bones)
    d+=struct.pack('<I',len(parts))
    cursor=base=0
    indices=[]
    palette=np.arange(240,dtype='<u2').tobytes()
    for slot,(pos,tan,uv,weights,f,_) in enumerate(parts):
        sec=bytearray(z.read('section'))
        struct.pack_into('<HII',sec,2,slot,cursor,len(f))
        put(sec,25,base)
        sec[37:517]=palette
        put(sec,517,len(pos))
        put(sec,555,len(pos))
        d+=sec+bytes(8*len(pos)+4)
        indices.append(f+base)
        base+=len(pos)
        cursor+=f.size
    d+=struct.pack('<I',240)+palette
    buf=bytearray(struct.pack('<HBII',1,4,4,cursor))
    buf+=np.concatenate(indices).astype('<u4').tobytes()
    pos,tan,uv,w=(np.concatenate([p[i] for p in parts]) for i in range(4))
    check(np.max(np.abs(pos[:,:2]))<=141 and -60<=pos[:,2].min() and pos[:,2].max()<=250,
          'model outside template bounds, try --scale')
    check(np.all(w[:,4:].sum(1)==255) and w[:,:4].max()<=len(bones),'skin quantization')
    buf+=struct.pack('<4I',12,base,12,base)+pos.astype('<f4').tobytes()
    buf+=struct.pack('<H6I',1,1,base,0,0,8,base)+tan.astype('i1').tobytes()
    buf+=struct.pack('<II',4,base)+uv.astype('<f2').tobytes()
    buf+=struct.pack('<H7I',1,0,4,4*base,base,0,1,8*base)+w.astype('u1').tobytes()
    d+=struct.pack('<I',len(buf)+26)+buf+z.read('end')
    check(num(header,6702)==4693227 and num(header,442)==4700017,'export template size')
    struct.pack_into('<Q',header,6702,len(d)-4)
    struct.pack_into('<Q',header,442,len(d)-4+len(header))
    return {'SK_Grid.uasset':header,'SK_Grid.uexp':d,'SK_Grid_Skeleton.uasset':
            z.read('SK_Grid_Skeleton.uasset'),'SK_Grid_Skeleton.uexp':sk}

def _bc_strip_decode(f, w, h, codec, key, limit=4096):
    """Reduce a large BC image in block-aligned bands without allocating the full RGBA level."""
    factor = 1
    while max(w, h) > limit*factor:
        factor *= 2
    out = Image.new('RGBA', ((w+factor-1)//factor, (h+factor-1)//factor))
    row = ((w+3)//4) * (8 if codec in ('BC1','BC4') else 16)
    mode = {'BC4':'L','BC5':'RGB'}.get(codec, 'RGBA')
    for start in range(0,h,256):
        height = min(h-start,256)
        size = row*((height+3)//4)
        raw = f.read(size)
        check(len(raw)==size, f'贴图 {key} 数据不完整')
        im = Image.frombytes(mode,(w,height),raw,'bcn',(int(codec[-1]),codec))
        # Alpha often encodes metallic or emissive intensity. Average channels independently.
        if mode=='RGBA':
            im = Image.merge('RGBA', [c.reduce(factor) for c in im.split()])
        else:
            im = im.reduce(factor).convert('RGBA')
        out.paste(im, (0,start//factor))
    return out


def decode(r,key,*,layer=None):
    w,h,codec,length,layers,stride=texture_info(r,key,allow_array=layer is not None)
    check(layer is None or 0<=layer<layers, f'贴图 {key} 的数组层越界')
    item=r['texture',key]
    # Consume only the first mip. Request the BCN decoder directly so that
    # sRGB DXGI aliases and legacy DXT headers behave the same across Pillow builds.
    with item.gpu.open('rb') as f:
        f.seek(item.offset+(layer or 0)*stride)
        if max(w,h)>8192:
            return _bc_strip_decode(f,w,h,codec,key)
        pixels=f.read(length)
    check(len(pixels)==length,f'贴图 {key} 数据不完整')
    if codec=='L':
        return Image.frombytes('L',(w,h),pixels).convert('RGBA')
    if codec in ('RGBA16F','RGBA32F'):
        # Bound temporary float32 memory even for an 8K input.
        source = np.frombuffer(pixels,dtype='<f2' if codec=='RGBA16F' else '<f4').reshape(h,w,4)
        result = np.empty((h,w,4),dtype=np.uint8)
        for start in range(0,h,128):
            block = source[start:start+128].astype(np.float32)
            check(np.isfinite(block).all(),f'贴图 {key} 含无效浮点像素')
            result[start:start+128] = np.rint(block.clip(0,1)*255)
        return Image.fromarray(result)
    if codec.startswith('BC'):
        mode={'BC4':'L','BC5':'RGB'}.get(codec,'RGBA')
        im=Image.frombytes(mode,(w,h),pixels,'bcn',(int(codec[-1]),codec))
        return im if mode=='RGBA' else im.convert('RGBA')
    return Image.frombytes('RGBA',(w,h),pixels,'raw',codec)

def texture(z,channel,index,im):
    # The UE templates are square. Resize in normalized UV space with no
    # letterboxing so rectangular textures still cover exactly the same UVs.
    edge=max(im.size)
    size=4 if edge<=4 else 1024 if edge<=1024 else 2048
    original=f'T_{channel}{size}_0000'
    name=f'T_{channel}{size}_{index:04d}'
    hdr=rename(z.read(original+'.uasset'),original,name)
    data=bytearray(z.read(original+'.uexp'))
    fmt = {'N':'BC5','A':'DXT5'}.get(channel,'DXT1')
    codec = ('PF_'+fmt+'\0').encode('ascii')
    off=data.index(codec)+len(codec)+8
    im=im.convert('RGBA' if channel=='A' else 'RGB').resize((size,size),Image.Resampling.LANCZOS)
    while size:
        b=io.BytesIO()
        im.save(b,'DDS',pixel_format=fmt)
        raw=b.getvalue()[148 if fmt=='BC5' else 128:]
        check(struct.unpack_from('<IIIQ',data,off)==(72,len(raw),len(raw),len(hdr)+off+20),
              'texture mip mismatch')
        off+=20
        data[off:off+len(raw)]=raw
        off+=len(raw)
        check(struct.unpack_from('<III',data,off)==(size,size,1),'texture extent')
        off+=12
        size//=2
        if size: im=im.resize((size,size),Image.Resampling.BOX)
    check(off+16==len(data),'unexpected texture export')
    return name,{name+'.uasset':hdr,name+'.uexp':data}

def armor_maps(r,keys):
    """Sample the base palette in UV0. Four prioritized ID channels per DDS slice."""
    lut,mask = keys
    info = texture_info(r,mask,allow_array=True)
    table = np.asarray(decode(r,lut))
    rows = np.zeros((info.height,info.width),dtype=np.uint8)
    for layer in range(info.layers):
        image = decode(r,mask,layer=layer)
        # Lower channels win inside a layer, later layers override earlier ones.
        for channel in (3,2,1,0):
            rows[np.asarray(image.getchannel(channel))>=127] = 4*layer+channel
    # Primary linear RGB, base metallic, base roughness. Detail and camo are
    # not included. Apply the transfer function only to the tiny palette.
    linear = table[:,0,:3].astype(np.float32)/255
    colors = np.rint(255*np.where(linear<=.0031308,12.92*linear,1.055*linear**(1/2.4)-.055)).astype('u1')
    pbr = np.stack((table[:,6,3],table[:,10,0]),axis=1)
    return (Image.fromarray(colors[rows]),Image.fromarray(pbr[rows,0]),Image.fromarray(pbr[rows,1]))


def packed_mask(r,tx,nar,adjust,armor=None):
    if 'Lut' in tx:
        _,metal,rough = armor or armor_maps(r,tx['Lut'])
        ao = nar.getchannel(2) if nar and texture_info(r,tx['Nar']).codec!='BC5' else None
        channels = [metal,rough,ao]
    elif 'GlassMap' in tx:
        channels = [None,nar.getchannel(2),None]
    elif 'Mra' in tx:
        mra=decode(r,tx['Mra']) if tx['Mra'] else None
        channels=[mra.getchannel(i) if mra else None for i in range(3)]
        if mra and tx.get('render_mask')=='cloth':
            channels = [channels[0],ImageChops.invert(mra.getchannel(3)),channels[2]]
        elif tx.get('render_mask')=='hair':
            channels[:2] = [None,None]
        elif tx.get('clearcoat'):
            channels[0] = None  # Original.R is clearcoat, not metal.
    else:
        light=tx['IlluminateData']
        if tx.get('ClipMetal'):
            metal=decode(r,tx['ClipMetal']).getchannel(3)
        else:
            metal=decode(r,light).getchannel(0) if light else None
        codec=texture_info(r,tx['Nar']).codec if nar else None
        rough=nar.getchannel(3) if nar and codec not in ('BC5','BC1') else None
        ao=nar.getchannel(2) if nar and codec!='BC5' else None
        channels=[metal,rough,ao]
    for i,key in enumerate(SCALARS):
        if key in adjust or channels[i] is None:
            value=adjust.get(key,(0,.5,1)[i])
            channels[i]=Image.new('L',(4,4),round(value*255))
    edge=min(4096,max(max(c.size) for c in channels))
    return Image.merge('RGB',tuple(c if c.size==(edge,edge) else c.resize((edge,edge))
                                   for c in channels))

def normal_map(nar,flip):
    if nar is None:
        return Image.new('RGB',(4,4),(128,128,255))
    if not flip:
        return nar
    return Image.merge('RGB',(nar.getchannel(0),nar.getchannel(1).point(lambda v:255-v),
                              nar.getchannel(2)))

def opacity_map(r, effect):
    key = effect.get('mask') or effect.get('alpha')
    if effect.get('lut_cutout'):
        return decode(r,key,layer=1).getchannel(3).point(lambda a: 0 if a>127 else 255)
    opacity = decode(r,key).getchannel(effect.get('alpha_channel',0))
    if effect.get('mask'):
        threshold = round(255*effect['threshold'])
        opacity = opacity.point(lambda x: 255 if x>=threshold else 0)
    return opacity


def base_color(r,mat,armor=None):
    if 'Lut' in mat['textures']:
        image = (armor or armor_maps(r,mat['textures']['Lut']))[0]
    elif 'color' in mat:
        image = Image.new('RGB',(4,4),tuple(mat['color']))
    else:
        image = decode(r,mat['textures']['AlbedoEmissive'])
    if 'tint' in mat:
        mask = decode(r,mat['textures']['IlluminateData']).getchannel(3).resize(image.size)
        image = image.convert('RGB')
        tinted = image.point([round(x*c**(1/2.2)) for c in mat['tint'] for x in range(256)])
        image = Image.composite(tinted,image,mask)
    effect = mat.get('effect',{})
    if effect.get('mask') or effect.get('alpha'):
        opacity = opacity_map(r,effect)
        size = tuple(max(a,b) for a,b in zip(image.size,opacity.size))
        image = image.convert('RGB').resize(size)
        image.putalpha(opacity.resize(size))
    return image


def emission_image(r,effect):
    source = effect.get('emission')
    mask = effect.get('emission_alpha')
    if mask:
        alpha = decode(r,mask).getchannel(3)
        # The emissive texture uses the sRGB template. Encode the linear mask
        # and linear tint before multiplying into any artist-supplied color.
        alpha = alpha.point(lambda x: 255*(x/255)**(1/2.2))
    if source:
        result = decode(r,source).convert('RGB')
        if effect.get('mono_emission'):
            result = result.getchannel(0).convert('RGB')
        if mask:
            result = ImageChops.multiply(result,alpha.resize(result.size).convert('RGB'))
    else:
        result = alpha.convert('RGB')
    color = effect['emission_color']
    return result.point([round(i*c**(1/2.2)) for c in color for i in range(256)])


def bake_efs_face(r, settings, bake, maps):
    bindings = {}
    for role, source in settings['maps'].items():
        key = ('M', 'efs_face', source)
        if key not in maps:
            bake(key, decode(r, source))
        bindings[role] = maps[key]
    return dict(role='Face', maps=bindings)


def bake_effect(r,effect,bake,maps):
    """Resolve source texture references to cooked material parameters."""
    slot = dict(effect)
    if 'strength' in effect:
        key = ('B','emission',effect['emission'],effect['emission_alpha'],tuple(effect['emission_color']),effect.get('mono_emission'))
        if key not in maps:
            bake(key,emission_image(r,effect))
        slot['emission'] = maps[key]
        del slot['emission_alpha'],slot['emission_color']
    for role in ('mask','alpha','noise','noise2'):
        source = effect.get(role)
        if not source:
            slot.pop(role,None)
            continue
        if role in ('mask','alpha'):
            key = ('M','opacity',source,effect.get('threshold'),effect.get('alpha_channel'),effect.get('lut_cutout'))
            if key not in maps:
                bake(key,opacity_map(r,effect))
        else:
            key = ('A','noise',source)
            if key not in maps:
                noise = decode(r,source).getchannel(0)
                rgba = noise.convert('RGBA')
                rgba.putalpha(noise)
                bake(key,rgba)
        slot[role] = maps[key]
    for key in ('lut_cutout','alpha_channel','mono_emission'):
        slot.pop(key,None)
    return slot


def _cook_one(z,r,parts,bones,maps=None):
    """Cook one mesh folder and return assets plus its material slots."""
    assets=skeletal(z,parts,bones)
    if maps is None: maps={}
    slots=[]
    def bake(key,im):
        maps[key],extra=texture(z,key[0],len(maps)+1,im)
        assets.update(extra)
    for *_,mat in parts:
        tx=mat['textures']
        adjust=mat.get('adjustments',{})
        n=tx['Nar']
        # Cache by target role and effective settings. A shared source image
        # can legitimately be bound as color in one material and data in another.
        base,normal,mask=texture_keys(mat)
        armor = armor_maps(r,tx['Lut']) if 'Lut' in tx and (base not in maps or mask not in maps) else None
        if base not in maps:
            bake(base,base_color(r,mat,armor))
        if normal not in maps or mask not in maps:
            nar=decode(r,n) if n and (normal not in maps or 'Mra' not in tx) else None
            if normal not in maps:
                bake(normal,normal_map(nar,normal[2]))
            if mask not in maps:
                packed = packed_mask(r,tx,nar,adjust,armor)
                if mask[3]:  # The masked parent expects AO/Roughness/Metallic.
                    packed = Image.merge('RGB',packed.split()[::-1])
                bake(mask,packed)
            del nar
        del armor
        row = [maps[base],maps[normal],maps[mask]]
        if mat['effect']['kind']!='cloth' or 'efs' in mat['effect']:
            effect = bake_effect(r,mat['effect'],bake,maps)
            if 'efs' in effect:
                effect['efs'] = bake_efs_face(r,effect['efs'],bake,maps)
                effect['efs']['has_normal'] = bool(n)
            row.append(effect)
        slots.append(row)
    return assets,slots

def palette_bones(bones,ids):
    local={0:0}
    result=[]
    for i in ids:
        row=bones[i-1]
        check(i not in local and row['parent'] in local, 'invalid local skeleton hierarchy')
        result.append(dict(row,parent=local[row['parent']]))
        local[i]=len(result)
    return result


def generate(r,parts,meta,directory,components=None):
    bones=meta['bones'][:meta.get('render_count')]
    palettes=[palette_bones(bones,ids) for ids in meta.get('palettes',[])]
    with zipfile.ZipFile(TEMPLATES) as z:
        if components is None:
            assets,slots=_cook_one(z,r,parts,bones)
            meta.update(slots=slots,directory=directory)
            return {directory+'/'+name:rename(raw,'IAS00000000',directory) if name.endswith('.uasset')
                    else raw for name,raw in assets.items()}

        # Share textures across units, including alternate meshes for the same part.
        result={}
        units={}
        maps={}
        for fid,c in components.items():
            owner = meta.get('shared_meshes',{}).get(fid)
            if owner:
                units[fid] = units[owner]
                continue
            cdir='IAS'+hashlib.sha256((directory+fid).encode()).hexdigest()[:8]
            rig=palettes[c['palette']-1] if palettes else bones
            cooked,slots=_cook_one(z,r,c['parts'],rig,maps)
            for name,raw in cooked.items():
                folder=directory if name.startswith('T_') else cdir
                result[folder+'/'+name]=rename(raw,'IAS00000000',folder) if name.endswith('.uasset') else raw
            units[fid]=dict(directory=cdir,textures=directory,slots=slots,sections=c['sections'])
            if palettes:
                units[fid]['palette']=c['palette']
        meta.update(directory=directory,units=units)
        return result
