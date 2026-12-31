"""Validate texture payloads and compile one shared recipe per source material."""
import json
import re
import struct
from typing import NamedTuple

from ias_read import check, num, read
import shader_layouts as shaders
from shader_policy import CustomShaderError
from shader_layouts import BASIC, CLIP, GLASS, FLOW

SCALARS = ('metallic', 'roughness', 'ao')
MAP_KEYS = shaders.SLOTS
ID = re.compile(r'[0-9a-f]{16}')


class DDS(NamedTuple):
    width: int
    height: int
    codec: str
    length: int  # Level zero of one slice. We generate our own smaller levels.
    layers: int
    stride: int  # For DDS arrays this includes the intervening mips.


# DXGI sRGB and UNORM variants have identical block encodings. The target
# template sets sRGB on the base texture only.
DXGI = {2: 'RGBA32F', 10: 'RGBA16F', 61: 'L', 28: 'RGBA', 29: 'RGBA', 87: 'BGRA', 91: 'BGRA',
        71: 'BC1', 72: 'BC1', 74: 'BC2', 75: 'BC2', 77: 'BC3', 78: 'BC3',
        80: 'BC4', 83: 'BC5', 98: 'BC7', 99: 'BC7'}
LEGACY = {b'DXT1': 'BC1', b'DXT3': 'BC2', b'DXT5': 'BC3',
          b'ATI1': 'BC4', b'BC4U': 'BC4', b'ATI2': 'BC5', b'BC5U': 'BC5'}


def texture_info(r, key, *, allow_array=False):
    item = r.get(('texture', key))
    tag = f'贴图 {key}'
    check(item is not None, f'{tag} 未打包')
    dds = item.data[192:340]
    check(len(dds) >= 128 and dds[:4] == b'DDS ' and num(dds, 4) == 124 and
          num(dds, 76) == 32 and num(dds, 80) & 4, f'{tag} 的 DDS 头不受支持')
    h, w, pitch, depth = read(dds, 12, '4I')
    check(0 < w <= 16384 and 0 < h <= 16384, f'{tag} 尺寸 {w}×{h} 超出 1 到 16384')
    check(depth <= 1 and not (num(dds, 112) & 0x20fe00), f'{tag} 需要普通二维贴图')
    count = 1
    fmt = dds[84:88]
    if fmt == b'DX10':
        check(len(dds) == 148, f'{tag} 的 DDS DX10 头不完整')
        fmt, dim, flags, count = read(dds, 128, '4I')
        check(dim == 3 and not (flags & 4) and 1 <= count <= (16 if allow_array else 1), f'{tag} 为数组、立方体或非二维贴图')
        codec = DXGI.get(fmt)
    else:
        codec = LEGACY.get(fmt)
    check(codec, f'{tag} 暂不支持 DDS 格式 {fmt}')
    check(max(w,h) <= 8192 or (codec.startswith('BC') and count == 1),
          f'{tag} 超过 8192 时需要单层 BC 压缩贴图')
    def level_size(width,height):
        if codec.startswith('BC'):
            block = 8 if codec in ('BC1', 'BC4') else 16
            return ((width + 3) // 4) * ((height + 3) // 4) * block
        return width * height * {'RGBA16F':8, 'RGBA32F':16, 'L':1}.get(codec,4)
    if not codec.startswith('BC'):
        check(not num(dds,8) & 8 or pitch==level_size(w,1), f'{tag} 不支持带行填充的像素')
    length = level_size(w,h)
    levels = max(1,num(dds,28)) if count>1 else 1
    check(levels<=max(w,h).bit_length(), f'{tag} 的数组 mip 数量无效')
    stride = sum(level_size(max(1,w>>i),max(1,h>>i)) for i in range(levels))
    required = (count-1)*stride+length
    check(item.length >= required, f'{tag} 缺少最高分辨率数据，需要 {required} 字节')
    return DDS(w,h,codec,length,count,stride)


def validate_rules(r, rules):
    check(isinstance(rules, dict), 'materials 须为以材质 ID 为键的对象')
    for mid, rule in rules.items():
        prefix = f'materials.{mid}'
        check(isinstance(mid, str) and ID.fullmatch(mid) and ('material', mid) in r,
              f'{prefix} 须使用包内材质的 16 位小写十六进制 ID')
        check(isinstance(rule, dict) and rule, f'{prefix} 须提供至少一项材质调整')
        check('color' not in rule or 'albedo' not in rule, f'{prefix} 只能选择 color 或 albedo 其中一种')
        for field, value in rule.items():
            name = f'{prefix}.{field}'
            if field in MAP_KEYS:
                if value is None and field not in ('albedo','lut','id_mask'):
                    continue
                check(isinstance(value, str) and ID.fullmatch(value) and ('texture', value) in r,
                      f'{name} 须使用包内贴图的 16 位小写十六进制 ID')
            elif field in SCALARS:
                check(type(value) in (float, int) and 0 <= value <= 1, f'{name} 需要 0 到 1 的数值')
            elif field in ('opacity','clip_threshold','emission_strength'):
                maximum = 64 if field=='emission_strength' else 1
                check(type(value) in (int,float) and 0<=value<=maximum, f'{name} 需要 0 到 {maximum} 的数值')
            elif field == 'effect':
                check(value in ('cloth','masked','glass','flow'), f'{name} 需要 cloth / masked / glass / flow')
            elif field == 'flow_speed':
                check(isinstance(value,list) and len(value)==2 and
                      all(type(v) in (int,float) and -50<=v<=50 for v in value), f'{name} 需要两个 -50 至 50 的数')
            elif field == 'flip_normal_y':
                check(type(value) is bool, f'{name} 需要 true 或 false')
            elif field == 'color':
                check(isinstance(value,list) and len(value)==3 and
                      all(type(c) is int and 0<=c<=255 for c in value), f'{name} 需要三个 0 到 255 的 RGB 整数')
            else:
                raise ValueError(f'无法识别的材质选项 {name}')


def texture_keys(mat):
    """Texture cache identity includes packing, channel semantics and edits."""
    tx = mat['textures']
    adjust = mat.get('adjustments', {})
    mask = ('basic', tx['Mra']) if 'Mra' in tx else ('advanced', tx['Nar'], tx['IlluminateData'])
    if 'ClipMetal' in tx:
        mask = ('clip', tx['Nar'], tx['ClipMetal'])
    if tx.get('render_mask'):
        mask = (tx['render_mask'],tx['Mra'])
    lut = tx.get('Lut')
    if lut:
        mask = ('lut',lut,tx['Nar'])
    elif 'GlassMap' in tx:
        mask = ('glass',tx['GlassMap'])
    elif 'Mra' in tx and tx.get('clearcoat'):
        mask = ('clearcoat',tx['Mra'])
    effect = mat.get('effect',{})
    alpha = tuple(effect.get(k) for k in ('mask','threshold','alpha','alpha_channel','lut_cutout'))
    channel = 'A' if any(alpha) else 'B'
    return ((channel,tx['AlbedoEmissive'],tuple(mat.get('color',())),lut,alpha,
             tuple(mat.get('tint',())),tx['IlluminateData'] if 'tint' in mat else None),
            ('N',tx['Nar'],adjust.get('flip_normal_y',False)),
            ('M',mask,tuple(adjust.get(k) for k in SCALARS),effect.get('kind')=='masked'))


def slot_key(mat):
    """The same textures can drive different shaders, colors and animation speeds."""
    return (*texture_keys(mat),json.dumps(mat.get('effect'),sort_keys=True,allow_nan=False))


def choose_color(mat,layout,rule,field):
    if 'color' in rule or 'albedo' in rule or not layout.color_param:
        return rule.get('color')
    param = mat['params'].get(layout.color_param,())
    check(len(param)==3 and all(c>=0 for c in param),
          f'{field} 无法识别 {layout.name} 静态颜色，请指定 albedo 或 color')
    return shaders.srgb_color(shaders.linear_color(param))


def resolve(r, mid, rules=None, report=None):
    check(('material',mid) in r, f'缺少材质 {mid}，请补全原包及其资源补丁')
    rule = (rules or {}).get(mid,{})
    field = f'materials.{mid}'
    try:
        mat = shaders.read_chain(r,mid)
    except CustomShaderError:
        raise
    except (ValueError,struct.error) as exc:
        raise ValueError(f'材质 {mid} 数据无法解析，{exc}') from exc
    layout = shaders.classify(mat)
    mode = layout.name
    warnings = []
    render = mat.get('render')
    source_bindings = mat['textures']
    if render and render.family=='Workshop Shared v7':
        warnings.append(f'{render.family} 使用静态贴图与帕鲁材质重建。原版描边、阴影渐变、'
                        '屏幕空间高光和分层折射无法复现。')
    color = choose_color(mat,layout,rule,field)
    slots = dict(layout.slots)
    use_lut = 'lut' in slots and 'color' not in rule and 'albedo' not in rule
    if use_lut:
        warnings.append('按 UV0、ID 遮罩及主 LUT 烘焙，省略图案、贴花、污渍及细节层。')
    else:
        slots.pop('lut',None)
        slots.pop('id_mask',None)
        slots.setdefault('albedo','AlbedoEmissive')
    slots.setdefault('nar',None)
    if mat['family'] in (shaders.CUTOUT_SCOPE,shaders.SCOPE,shaders.RETICLE):
        warnings.append('瞄具按 UV0 静态遮罩近似，不模拟视角、镜头距离或瞄准缩放。')
    for key in ('emission','clip_mask','alpha_mask','noise','noise2'):
        if key in rule:
            slots.setdefault(key,None)
    invalid = (rule.keys() & MAP_KEYS) - slots.keys()
    check(not invalid, f'{field} 的 {mode} 模板不适用 {sorted(invalid)}，可用贴图为 {list(slots)}')
    default_effect = rule.get('effect',layout.effect)
    for field_name,allowed in [('flow_speed',('flow',)),('noise',('flow',)),('noise2',('flow',)),
                               ('alpha_mask',('glass',)),('opacity',('glass','flow')),
                               ('clip_threshold',('masked',))]:
        if field_name in rule:
            check(default_effect in allowed, f'{field}.{field_name} 需要指定效果 {allowed}')
    if 'clip_mask' in slots:
        threshold = rule.get('clip_threshold',shaders.scalar(mat['params'],'529a4aaf',.5))
        if default_effect != 'masked' or not 0<=threshold<=1:
            slots.pop('clip_mask')
            if default_effect=='masked':
                warnings.append('裁剪阈值超出标准范围，保留完整几何，可指定 clip_threshold。')
        else:
            mat['threshold'] = threshold
    if default_effect!='glass':
        slots.pop('alpha_mask',None)
    if default_effect!='flow':
        slots.pop('noise',None)
        slots.pop('noise2',None)
    if rule.get('effect')=='cloth':
        slots.pop('emission',None)
    selected = {}
    for name,slot in slots.items():
        if name=='albedo' and color is not None:
            mat['color'] = color
            selected[name] = None
            continue
        key = rule.get(name, mat['textures'].get(slot) if slot else None)
        if ('texture',key) not in r:
            required = name in ('albedo','id_mask','lut') or (
                mode=='Reticle' and name=='clip_mask' and default_effect=='masked')
            check(not required and (name not in rule or key is None),
                  f'材质 {mid} 缺少 {slot} 贴图 {key}，请在 {field}.{name} 指定包内贴图 ID')
            if name not in rule and slot and (key or name in ('mra','illuminate','clip_mask')):
                warnings.append(f'{slot} 未打包，使用中性值或关闭相应效果。')
            selected[name] = None
            continue
        try:
            info = texture_info(r,key,allow_array=name=='id_mask')
            if name=='lut':
                check(info.codec in ('RGBA16F','RGBA32F','RGBA','BGRA','BC2','BC3','BC7'), '主 LUT 需要 RGBA 四通道')
                check(11<=info.width<=512 and 1<=info.height<=256, '主 LUT 需要至少 11 列')
            if name=='id_mask':
                check(info.codec in ('RGBA','BGRA','BC2','BC3','BC7'), 'ID 遮罩需要 RGBA 四通道')
            if info.codec in ('BC4','BC5','L'):
                check(name in ('illuminate','clip_mask','alpha_mask','noise','noise2') or
                      (name=='nar' and info.codec=='BC5'),f'贴图 {key} 的 {info.codec} 通道不足')
        except ValueError as exc:
            fallback = '' if name in ('albedo','lut','id_mask') or mode=='Reticle' else '，也可设为 null 使用中性值'
            raise ValueError(f'材质 {mid} 的 {slot} 不可用。{exc}。请更换 {field}.{name}{fallback}') from exc
        if info.codec in ('RGBA16F','RGBA32F') and name!='lut':
            warnings.append('浮点贴图按 0 至 1 量化为 8 位，超出范围的高光会被截断。')
        if max(info.width, info.height)>8192:
            warnings.append(f'贴图 {key} 为 {info.width}×{info.height}，分块缩小后再烘焙。')
        if name=='nar' and layout.slots is not shaders.STANDARD and info.codec in ('BC5','BC1'):
            warnings.append(f'法线为 {info.codec}，缺失的辅助通道使用中性值。')
        selected[name] = key

    tx = dict(AlbedoEmissive=selected.get('albedo'),Nar=selected['nar'],
              IlluminateData=selected.get('illuminate'))
    if 'mra' in slots:
        tx['Mra'] = selected['mra']
        if render and 'mra' not in rule:
            tx['render_mask'] = render.mask_kind
    if use_lut:
        lut_info = texture_info(r,selected['lut'])
        mask_info = texture_info(r,selected['id_mask'],allow_array=True)
        check(lut_info.height>=4*mask_info.layers, f'{field} 的主 LUT 行数不足以覆盖 ID 遮罩')
        tx['Lut'] = (selected['lut'],selected['id_mask'])
        if mat['family']==shaders.TRANSPARENT_ARMOR and default_effect=='masked' and 'clip_mask' not in rule:
            check(mask_info.layers>=2, f'{field} 透明护甲需要第二层 ID 遮罩')
            mat['lut_cutout'] = True
    if layout.slots is shaders.INSECT:
        tx['clearcoat'] = True
    if layout.slots is shaders.ADVANCED and tx['IlluminateData'] and tx['AlbedoEmissive']:
        tint = shaders.vector(mat['params'],'c3befbff',[1.,1.,1.])
        if tint!=[1.,1.,1.] and texture_info(r,tx['IlluminateData']).codec not in ('BC1','BC4','BC5','L'):
            mat['tint'] = shaders.linear_color(tint)
    if layout.slots is shaders.CUTOUT:
        tx.update(ClipMetal=selected['albedo'],ClipMask=selected.get('clip_mask'))
    mat['textures'] = tx
    adjustments = {k:rule[k] for k in (*SCALARS,'flip_normal_y') if k in rule}
    if mode=='Glass':
        if tx['Nar'] and 'nar' not in rule and texture_info(r,tx['Nar']).codec not in ('BC1','BC5'):
            tx['GlassMap'] = tx['Nar']
            if 'alpha_mask' not in rule:
                mat['glass_map'] = tx['Nar']
        roughness = shaders.scalar(mat['params'],'4dec56f9',.5)
        if 0<=roughness<=1 and not tx.get('GlassMap'):
            adjustments.setdefault('roughness',roughness)
    if adjustments:
        mat['adjustments'] = adjustments
    mat['effect'] = shaders.effects(mat,layout,selected,rule,warnings)
    if render and render.efs_maps and mat['effect']['kind'] in ('cloth','masked','emissive'):
        maps = {}
        for role in render.efs_maps:
            slot, source = shaders.render_materials.EFS_MAPS[role]
            key = source_bindings.get(slot)
            if ('texture',key) not in r:
                warnings.append(f'{source} 贴图缺失，使用可用的脸部贴图及帕鲁材质。')
                continue
            texture_info(r,key)
            maps[role] = key
        if 'FaceSDF' in maps:
            mat['effect']['efs'] = dict(role='Face',maps=maps)
    mat.pop('render')
    if report is not None:
        report[mid] = dict(parent=mat['parent'],mode=mode,textures=selected,
                           lineage=mat['lineage'],family=mat['family'],embedded=False,effect=mat['effect'],
                           overrides=rule,warnings=warnings)
        for key in ('color','threshold','tint'):
            if key in mat:
                report[mid][key] = mat[key]
    return mat
