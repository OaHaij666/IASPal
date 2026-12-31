"""Read source material bindings for the Palworld renderer."""
from dataclasses import dataclass
import math

from ias_read import ADV, check, material
from shader_policy import require_stock
import render_materials

BASIC = {'d51d2a873865d4e5': 'Basic', '7712ee7808e0ec50': 'Basic+',
         '2f9c50d9129837fe': 'Basic+ Legacy', '87da288c087e87e2': 'Albedo/Normal/Mra'}
CLIP = {'d84d04634a1e2f60': 'Alpha Clip', 'c6042e3403385d40': 'Alpha Clip+'}
GLASS, FLOW = '84e5de1cc6b74ada', '110199a9c3401242'
ORIGINAL = '8f669f365f24594e'
BLOOM, SCROLL = 'd3701fc725106c09', 'e2cc05a4988b951d'
ARMOR = 'f5ebd93181fdf00c'
RETICLE, CUTOUT_SCOPE, SCOPE = '2d488b210a54df9d', '6b9f33361b025760', '4ce07f2f0f432035'
TRANSPARENT_ARMOR = '8e7efcdf45ac19cf'

ADVANCED = dict(albedo='AlbedoEmissive', nar='Nar', illuminate='IlluminateData')
STANDARD = dict(albedo='ac652e43', nar='caed6cd6', mra='756f6fa6')
CUTOUT = dict(albedo='848ba63b', nar='1d57dcf3', clip_mask='cbde381b', emission='ca6f2cf1')
FLOWING = dict(noise='fbef0214', noise2='55c87149')
INSECT = dict(albedo='ff2c91cc',nar='caed6cd6',mra='7ca0d044',clip_mask='479fb1ef',emission='c985395a')
LUT = dict(lut='7e662968', id_mask='b281e5f2', nar='c2eb8d6e')


@dataclass(frozen=True)
class Layout:
    name: str
    slots: dict
    effect: str = 'cloth'
    color_param: str = ''


# Parent IDs from the two SDK registries, their published templates, and
# the original-material collection. Slot names are static SDK semantics.
WEAPON_LUT = Layout('Weapon LUT',dict(LUT,clip_mask='89bbcec2'),'masked')
STOCK = {
    **{key: Layout(name, STANDARD) for key,name in BASIC.items()},
    **{key: Layout(name, CUTOUT,'masked') for key,name in CLIP.items()},
    ADV: Layout('Advanced', ADVANCED),
    ORIGINAL: Layout('Original',INSECT,'masked'),
    '54ae9ce1a8fafe8b': Layout('Original Legacy',INSECT,'masked'),
    BLOOM: Layout('Bloom', CUTOUT),
    GLASS: Layout('Glass',dict(nar='dab4d0ee'),'glass','cb577b8f'),
    FLOW: Layout('Translucent Flow',FLOWING,'flow','06776dda'),
    SCROLL: Layout('Flowing',dict(noise='12a0f5c0',nar='f5c97d31'),'flow','EmissiveColor'),
    RETICLE: Layout('Reticle',dict(clip_mask='bdc07044'),'masked','fa2ceef2'),
    SCOPE: Layout('Scope',dict(STANDARD,clip_mask='89bbcec2'),'masked'),
    CUTOUT_SCOPE: Layout('Cutout Scope',dict(albedo='632a8b80',nar='c2eb8d6e',clip_mask='89bbcec2'),'masked'),
    ARMOR: Layout('Armor LUT',LUT),
    '9e0a4db5c90ed6d3': Layout('Armor LUT',LUT),
    TRANSPARENT_ARMOR: Layout('Armor LUT Cutout',LUT,'masked'),
}
SLOTS = frozenset({'alpha_mask'}).union(*(layout.slots for layout in STOCK.values()))


def read_chain(resources, mid):
    """Merge child overrides until reaching an external, known HD2 parent."""
    chain = []
    visited = set()
    current = mid
    render = None
    while ('material',current) in resources:
        check(current not in visited, f'材质 {mid} 的父材质引用成环')
        visited.add(current)
        entry = resources['material',current]
        if entry.render is None:
            require_stock('材质继承链','material',current,entry)
        node = material(entry.data)
        chain.append((current,node))
        if entry.render is not None:
            render = entry.render
            break
        current = node['parent']
        check(int(current,16),f'材质 {mid} 的根 {chain[-1][0]} 缺少原版父材质引用')
    textures, params = {}, {}
    for _,node in reversed(chain):
        textures.update(node['textures'])
        params.update(node['params'])
    check(all(math.isfinite(x) for row in params.values() for x in row), f'材质 {mid} 参数非有限')
    return dict(parent=chain[0][1]['parent'], textures=textures, params=params,
                lineage=[key for key,_ in chain], embedded=False,
                family=render.family if render else current, render=render)


def classify(mat):
    render = mat.get('render')
    if render:
        slots = dict(albedo=render_materials.MAIN,nar=render.normal_slot)
        if render.mask_slot:
            slots['mra'] = render.mask_slot
        if render.effect in ('masked','outline'):
            slots['clip_mask'] = render_materials.MAIN
        if render.effect=='glass':
            slots['alpha_mask'] = render_materials.MAIN
        return Layout(render.family,slots,'masked' if render.effect=='outline' else render.effect)
    family = mat['family']
    check(family in STOCK, f"材质 {mat['lineage'][0]} 的父材质未确认属于支持的原版模板 {family}，"
                            "请核对配套材质包或补充原版模板资料。")
    # AQ Cutout Scope and Community Edition Weapon LUT share a parent.
    # In CE, 632a8b80 holds a decal sheet, not the primary albedo.
    if family==CUTOUT_SCOPE and {'0f5ff78d','eb230f44','7e662968','b281e5f2'} <= mat['textures'].keys():
        return WEAPON_LUT
    return STOCK[family]


def scalar(params, field, default):
    value = params.get(field)
    return value[0] if value and len(value)==1 else default


def vector(params, field, default):
    value = params.get(field)
    return list(value) if value and len(value)==len(default) else list(default)


def linear_color(values):
    return [max(0.,min(1.,x)) for x in values]


def srgb_color(values):
    return [round(255*(12.92*x if x<=.0031308 else 1.055*x**(1/2.4)-.055)) for x in values]


def effects(mat, layout, selected, rule, warnings):
    """Compile finite, portable parameters. No source shader code is included."""
    params = mat['params']
    kind = rule.get('effect',layout.effect)
    if kind=='masked' and not selected.get('clip_mask') and not mat.get('lut_cutout'):
        check('effect' not in rule, '指定 masked 需要 clip_mask 和有效的裁剪阈值')
        kind = 'cloth'
    spec = dict(kind=kind)
    if kind=='masked':
        if mat.get('lut_cutout'):
            spec.update(mask=selected['id_mask'],threshold=.5,lut_cutout=True)
        else:
            spec.update(mask=selected['clip_mask'],threshold=mat['threshold'])
            if mat.get('render') and 'clip_mask' not in rule:
                spec['alpha_channel'] = 3
        warnings.append('裁剪按遮罩和阈值重建，边缘受压缩及 mip 影响。')
    if kind=='glass':
        opacity = scalar(params,'ab58e70d',.55) if layout.name=='Glass' else .55
        spec['opacity'] = rule.get('opacity',max(0.,min(1.,opacity)))
        if mat.get('glass_map'):
            spec.update(alpha=mat['glass_map'],alpha_channel=3)
        if selected.get('alpha_mask'):
            spec['alpha'] = selected['alpha_mask']
            if mat.get('render') and 'alpha_mask' not in rule:
                spec['alpha_channel'] = 3
        warnings.append('透明效果使用帕鲁 Jewel 材质，折射与透明度按近似值处理。')
    if kind=='flow':
        rgb = [(x/255)**2.2 for x in mat.get('color',[255,255,255])]
        a = 'ff8c5913' if layout.name=='Flowing' else 'b961d0c7'
        spec.update(noise=selected.get('noise'),noise2=selected.get('noise2'),
                    speed=rule.get('flow_speed',vector(params,a,[.04,.02])),
                    speed2=vector(params,'3f591185',[-.02,.015]),
                    tint=rgb,tint2=linear_color(vector(params,'f7a19ea6',rgb)),
                    opacity=rule.get('opacity',.6))
        warnings.append('流光由帕鲁双层滚动材质近似，速度和颜色来自可识别参数。')
        if not spec['noise']:
            warnings.append('未找到流光噪声贴图，使用帕鲁材质的默认纹理。')
        return spec

    emissive_map = selected.get('emission')
    from_alpha = layout.slots is ADVANCED
    strength = scalar(params,'EmissiveIntensity',0) if from_alpha else (
        scalar(params,'32c02400',1) if emissive_map else 0)
    if layout.slots is INSECT:
        strength = scalar(params,'EmissiveIntensity',0)
    if layout.name=='Reticle' and 'emission' not in rule:
        emissive_map = selected.get('clip_mask')
        strength = scalar(params,'d177ec1f',1) * max(0,min(1,scalar(params,'21ae1ffc',1)))
    strength = rule.get('emission_strength', strength)
    if rule.get('effect')=='cloth':
        return dict(kind='cloth')
    if strength>0 and (emissive_map or (from_alpha and selected.get('albedo'))):
        if kind=='cloth':
            spec['kind']='emissive'
        spec.update(strength=min(64.,strength),
                    emission=emissive_map,
                    emission_alpha=selected.get('albedo') if from_alpha else None,
                    emission_color=linear_color(vector(params,'EmissiveColor',[1.,1.,1.])))
        if layout.name=='Reticle' and 'emission' not in rule:
            spec['emission_color'] = [(v/255)**2.2 for v in mat.get('color',[255]*3)]
            spec['mono_emission'] = True
        warnings.append('发光由贴图、颜色和强度近似，曝光响应与原作有差异。')
    return spec
