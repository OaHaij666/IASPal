"""Plan an IAS export from literal metadata. No editor, game or Lua interpreter."""
from collections import Counter
from itertools import product
import json
import math
from pathlib import Path
import struct

from ias_read import check, lod_meshes, material
from source_model import SourceModel
import ias_materials as mats
import ordinary

DOMAINS = ('body', 'head')
FIELDS = {'schema', 'model_id', *DOMAINS, 'options', 'physics', 'selected_only',
          'scale', 'materials', 'unit_map', 'bone_map', 'omit_units'}
LIMBS = [('shoulder', 'elbow', 'hand'), ('thigh', 'knee', 'foot')]
CORE = {'root', 'hips', 'head', *(s + '_' + n for s in 'lr'
        for n in ('clavicle','shoulder','elbow','hand','thigh','knee','foot'))}
NAMES = CORE | {'boss','spine1','spine2','chest','neck'} | {
    s+'_'+n for s in 'lr' for n in ('ball','hand_twist', *(
        f'{finger}_finger{i}' for finger in ('thumb','index','middle','ring','pinky') for i in (1,2,3)))}
PARSE_ERRORS = (ValueError, KeyError, IndexError, TypeError, struct.error, OverflowError)


def read_profile(path):
    if path is None:
        return {}
    def unique(items):
        keys = dict(items)
        check(len(keys) == len(items), '修复配置中有重复的键')
        return keys
    path = Path(path)
    check(path.stat().st_size <= 1024**2, '修复配置超过 1 MiB')
    p = json.loads(path.read_text(encoding='utf-8-sig'), object_pairs_hook=unique)
    check(isinstance(p,dict), '修复配置必须是 JSON 对象')
    check(not p.keys()-FIELDS, f'未知配置项 {sorted(p.keys()-FIELDS)}')
    check(type(p.get('schema',1)) is int and p.get('schema',1)==1, '需要 schema 1 配置')
    for name in ('model_id', *DOMAINS):
        if name in p:
            check(isinstance(p[name],str) and p[name], f'{name} 必须是非空字符串')
    for name in ('physics','selected_only'):
        if name in p:
            check(type(p[name]) is bool, f'{name} 必须为 true 或 false')
    for name in ('options','unit_map','bone_map'):
        values = p.get(name,{})
        check(isinstance(values,dict) and all(k and isinstance(v,str) and v for k,v in values.items()),
              f'{name} 必须是从字符串到字符串的映射')
    if 'omit_units' in p:
        check(isinstance(p['omit_units'],list) and all(isinstance(k,str) for k in p['omit_units']),
              'omit_units 需要一个普通护甲部件 ID 列表')
    if 'scale' in p:
        check(type(p['scale']) in (int,float) and .3 < p['scale'] < 2, '比例必须大于 0.3 且小于 2')
    return p


def groups(model):
    for domain in DOMAINS:
        yield from model['domains'][domain]


def apply_options(model, entries):
    seen = set()
    for key, value in entries:
        hits = [g for g in groups(model) if key == g['id']]
        if not hits:
            hits = [g for g in groups(model) if key == g['label']]
        check(len(hits)==1, f'差分组 {key} 不存在或重名，请用 --list --json 查询 ID')
        g, = hits
        check(g['id'] not in seen, f'重复设置同一个差分组 {key}')
        seen.add(g['id'])
        choices = [o for o in g['options'] if o['id']==value]
        if not choices:
            choices = [o for o in g['options'] if o['label']==value]
        check(len(choices)==1, f'差分选项 {key}={value} 不存在或重名，请使用选项 ID')
        g['default'] = choices[0]['id']
    return seen


def normalize(r, m, p, warnings):
    model = m['model']
    if m.get('rig') == 'legacy':
        warnings.append('legacy 使用 Unit 绑定姿态与标准关节映射，未使用 HD2 原生握持数据。')
    # Empty Lua tables have no key-type information. Preserve diagnostics
    # even for an incomplete export with no private animation profiles.
    for field in ('profiles', 'routes'):
        if field not in m or m[field] == []:
            m[field] = {}
        check(isinstance(m[field],dict), f'人物描述的 {field} 必须是映射')
    check('model_id' not in p or p['model_id']==model.get('id'), '修复配置的 model_id 与当前人物不符')
    check(isinstance(model.get('name'),str) and model['name'], '缺少人物名称')
    m['author'] = m.get('author') or model.get('author','')
    m.setdefault('version','')
    model['domains'] = model.get('domains') or {}
    check(isinstance(model.get('shapes'),dict) and model['shapes'].get('body'),
          '此包没有身体方案。仅头盔无法单独替换整个人物，请使用含身体的成品包。')
    if 'head' not in model['shapes'] and not model['domains'].get('head'):
        model['shapes']['head'] = {'无独立头部':[]}
        warnings.append('作者未定义单独的头部，使用身体包中的模型。请确认身体已包含所需头部外观。')
    if model.get('morph'):
        check(m.get('_native_aliases'), 'IAS 形态键缺少已验证的 v3 材质或对应的原版底材')
        warnings.append('已匹配 IAS 官方形态键和原版底材，忽略 HD2 GPU 程序。')
    if m.get('equipmentSockets'):
        warnings.append('检测到 HD2 收纳挂点，帕鲁仍使用自己的装备挂点。')
    if m.get('authorGrips'):
        warnings.append('握持按帕鲁骨骼与手掌方向补偿，未直接套用 HD2 武器偏移。')
    if m.get('unitPose'):
        warnings.append('检测到分部件姿态数据，转换使用模型绑定姿态，请在游戏内核对关节和接缝。')
    for domain in DOMAINS:
        shapes = model['shapes'].get(domain)
        check(isinstance(shapes,dict) and shapes, f'缺少 {domain} 方案，需要完整人物包')
        check(domain not in p or p[domain] in shapes, f'修复配置指定了不存在的 {domain} 方案')
        model['domains'][domain] = model['domains'].get(domain) or []
    count = (sum(1 for _ in ordinary.combinations(model)) if '_stock' in m else
             len(model['shapes']['body'])*len(model['shapes']['head']))
    check(count<=1024, '身体与头部组合超过 1024 个')
    counts = Counter(g['id'] for g in groups(model))
    for domain in DOMAINS:
        for g in model['domains'][domain]:
            if counts[g['id']]>1:
                g['id'] = domain + '.' + g['id']
            g['label'] = g.get('label') or g['id']
            ids = [o['id'] for o in g['options']]
            check(ids and len(set(ids))==len(ids), f"{g['id']} 缺少选项或 ID 重复")
            if g.get('default') not in ids:
                g['default'] = ids[0]
                warnings.append(f"{g['label']} 缺少有效默认项，暂选第一项。")
            for opt in g['options']:
                opt['label'] = opt.get('label') or opt['id']
                opt['routes'] = opt.get('routes') or {}
                check(isinstance(opt['routes'],dict), f"{opt['label']} 的 routes 必须是映射")
    check(len({g['id'] for g in groups(model)})==sum(counts.values()), '同一部位的差分组 ID 重复')
    for domain in DOMAINS:
        for g in model['domains'][domain]:
            for o in g['options']:
                for key in o['routes']:
                    check(key in m['routes'] and m['routes'][key][1]==domain,
                          f"差分 {g['label']} 引用了错误的 {domain} 路由 {key}")
    apply_options(model,p.get('options',{}).items())
    # Explicit one-hop repairs never rewrite resource IDs in the archive.
    remap = p.get('unit_map',{})
    if '_stock' in m:
        check(not remap and not p.get('bone_map'), '普通护甲使用原版装备映射，不能手动替换 Unit 或标准骨名')
    if remap:
        uses = [(row,0) for row in m['routes'].values()]
        uses.extend((opt['routes'],src) for g in groups(model) for opt in g['options'] for src in opt['routes'])
        missing = set(remap)-{row[key] for row,key in uses}
        check(not missing, f'unit_map 包含未引用的目标 {sorted(missing)}')
        for fid in remap.values():
            check(fid in m['profiles'] and ('unit',fid) in r, f'unit_map 替代部件 {fid} 缺少模型或动画配置')
        for row,key in uses:
            row[key] = remap.get(row[key],row[key])
    mapping = p.get('bone_map',{})
    if mapping:
        names = {item[1] for profile in m['profiles'].values() for item in profile}
        check(not (set(mapping)-names), f'bone_map 含未知源骨骼 {sorted(set(mapping)-names)}')
        check(not (set(mapping.values())-NAMES), 'bone_map 目标必须是 IASPal 支持的标准骨骼')
        check(len(set(mapping.values()))==len(mapping), 'bone_map 目标重复')
    omit=set(p.get('omit_units',[]))
    if omit:
        check('_stock' in m and omit.issubset(m['_stock']), 'omit_units 仅接受已识别的普通护甲部件')
        for fid in sorted(omit):
            mids={row[0] for _,draws in lod_meshes(r['unit',fid].data) for row in draws}
            check(mids and all(('material',mid) not in r for mid in mids),
                  f'{fid} 仍含包内材质，不能以缺材质为由忽略')
            warnings.append(f"按配置隐藏缺少全部材质的部件 {fid}，缺失材质 "+'、'.join(sorted(mids)))
    m['_bone_map'] = mapping
    mats.validate_rules(r,p.get('materials',{}))
    m['_assets'] = SourceModel(r, p.get('materials',{}),stock=m.get('_stock'),errors=m.get('_stock_errors'))
    m['_assets'].omitted=omit


def project(m, body, head, selected_only=False):
    """Expand sparse choices: a missing route returns to the base unit.

    Enumerate the union of alternate units, not the Cartesian product of choices.
    This same expansion drives preflight, the mesh builder and the F4 menu.
    """
    model = m['model']
    chosen, active, owners = {}, {k:[] for k in DOMAINS}, {}
    for domain,shape in zip(DOMAINS,(body,head)):
        shapes = model['shapes'][domain]
        check(shape in shapes, f'不存在 {domain} 方案 {shape}')
        keys = shapes[shape]
        if domain=='head' and shape=='无独立头部' and not keys:
            continue
        check(isinstance(keys,list) and keys and len(set(keys))==len(keys),f'{domain} {shape} 的部件列表无效')
        for key in keys:
            check(key not in chosen and key in m['routes'],f'路由 {key} 缺失或重复')
            row = m['routes'][key]
            check(len(row)==2 and row[1]==domain, f'路由 {key} 不属于 {domain}')
            chosen[key] = row[0]
        for g in model['domains'][domain]:
            used = sorted(set(keys) & {key for o in g["options"] for key in o["routes"]})
            if not used:
                continue
            for key in used:
                check(key not in owners, f"路由 {key} 同时由 {owners.get(key)} 和 {g['id']} 控制，需修正描述")
                owners[key] = g['id']
            variants = []
            for o in g['options']:
                routes = {key:o['routes'].get(key,m['routes'][key][0]) for key in used}
                if o['id']==g['default']:
                    chosen.update(routes)
                variants.append(dict(id=o['id'],label=o['label'],routes=routes))
            if not selected_only:
                active[domain].append(dict(domain=domain,id=g['id'],label=g['label'],
                                           default=g['default'],options=variants))
    return chosen, active


def validate_rules(sim,link):
    def vec(row,n):
        check(len(row)==n and all(type(v) in (float,int) and math.isfinite(v) for v in row),
              '衣物驱动参数无效')
    v2 = sim.get('poseVersion')==2
    known = set(sim['sources'])
    for row in sim['localBones']:
        check(row[0] not in known and row[1] in known,'物理骨骼必须按父子顺序排列')
        known.add(row[0])
        check(not row[4] or type(row[4]) is int and 1<=row[4]<=len(sim['rules']), '衣物规则索引无效')
    if v2:
        check(sorted(sim.get('poseChainOrder',[]))==list(range(1,len(sim['chains'])+1)),
              '衣物模拟链顺序无效')
    for rule in sim['rules']:
        check(1<=len(rule['inputs'])<=2 and len(rule['axes'])==3,'衣物驱动轴无效')
        if v2 or 'target' in rule:
            check(rule['target'] in known,'衣物目标骨骼缺失')
        for a,b,neutral in rule['inputs']:
            link(a)
            link(b)
            vec(neutral,4)
            check(not v2 or a in known and b in known,'衣物输入骨骼缺失')
        for axis in rule['axes']:
            vec(axis[:3],3)
            points=axis[3]
            kind=axis[4] if len(axis)>4 else 0
            check(points and kind in range(5) and (len(rule['inputs'])==1 or axis[2] in (1,2,3)),
                  '衣物插值参数无效')
            for point in points:
                vec(point,4)
            if kind in (3,4):
                check(all(a[0]<b[0] for a,b in zip(points,points[1:])), '衣物曲线顺序无效')
            if kind in (2,3):
                check(len(axis[5])==len(points),'衣物曲线切线缺失')
                for tangent in axis[5]:
                    vec(tangent,3)


def inspect_unit(m, ph, fid):
    assets = m['_assets']
    unit = assets.unit(fid)
    if not unit.meshes:
        check(not ph.get(fid), '空部件含物理配置，请检查绑定关系')
        return {}, []
    check(fid in m['profiles'], f'{fid} 缺少动画配置')
    nodes, mids = unit.nodes, unit.materials
    for mid in mids:
        assets.recipe(mid)
    def link(i):
        check(type(i) is int and 1<=i<=len(nodes), f'{fid} 非法骨索引 {i}')
        return nodes[i-1]
    for i,name,*_ in m['profiles'][fid]:
        check(link(i)['name']==name,f'{fid} 动画骨 {i} 与 {name} 不符')
    if fid in ph:
        sim = ph[fid]
        validate_rules(sim,link)
        check(sim['count']==len(nodes), '物理配置不兼容，可尝试 --no-physics')
        dt = sim.get('fixed_dt',1/60)
        check(type(dt) in (float,int) and 1/240-1e-9<=dt<=1/15+1e-8,
              '物理配置 fixed_dt 超出 IAS 支持的 15–240 Hz')
        for i,name in sim.get('guards',[]):
            check(link(i)['name']==name, '物理骨名称不符，可尝试 --no-physics')
        for i,parent,_,_,_,name,*flags in sim['localBones']:
            check(not flags or len(flags)==1 and flags[0] is True,
                  '未知的物理辅助骨标记，可尝试 --no-physics')
            check(link(i)['name']==name and link(i)['parent']==parent-1, '物理骨层级不符，可尝试 --no-physics')
            link(parent)
        for i in sim['sources']:
            link(i)
        for col in sim['cols']:
            link(col[0])
            link(col[1])
        for chain in sim['chains']:
            for row in chain['j']:
                for i in row[0]:
                    link(i)
    alias = m['_bone_map']
    names = [alias.get(b['name'],b['name']) for b in nodes]
    check(names.count('root')==1, '需要唯一的 root 骨骼')
    check(len(set(names))==len(names) or not alias,'修改后的骨骼名有冲突')
    anchors = {}
    for b,name in zip(nodes,names):
        if name in CORE:
            check(name not in anchors, f'同名骨骼 {name} 存在歧义')
            anchors[name] = (names[b['parent']],b['global_bind'][12:15])
    return anchors, mids


def fit(anchors, scale=None):
    missing = sorted(CORE - anchors.keys())
    check(not missing, '缺少必要骨骼 ' + ', '.join(missing))
    for side in ('l_', 'r_'):
        for limb in LIMBS:
            a,b,c = [side+x for x in limb]
            check(anchors[b][0]==a and anchors[c][0]==b, f'不支持的四肢层级 {a} → {b} → {c}')
            for i,j in ((a,b),(b,c)):
                check(math.dist(anchors[i][1],anchors[j][1]) > 1e-5, f'骨段长度无效 {i} → {j}')
    if scale is None:
        heights = [anchors[s+'_thigh'][1][2]-anchors[s+'_foot'][1][2] for s in 'lr']
        check(min(heights)>0 and max(heights)/min(heights)<1.12,
              '两侧腿高异常，需检查绑定姿态或手动指定 --scale')
        # Preserve the previous conversion exactly for symmetric reference poses.
        scale = .808/(heights[0] if abs(heights[0]-heights[1])<1e-5 else sum(heights)/2)
    check(.3 < scale < 2, '匹配比例超出范围，需手动指定 --scale（大于 0.3 且小于 2）')
    return scale


def visible_menu(chosen, active, empty):
    # Empty transform-only Units describe deliberate visibility switches. They
    # have no Unreal object, but the menu must still be able to select them.
    remap = lambda routes:{k:('hidden' if v in empty else v) for k,v in routes.items()}
    selected = remap(chosen)
    fixed = set(chosen)
    menu = []
    guaranteed = False
    for g in active['head'] + active['body']:
        unique = {}
        for o in g['options']:
            routes = remap(o['routes'])
            fixed.difference_update(routes)
            signature = tuple(sorted(routes.items()))
            if signature not in unique or o['id']==g['default']:
                unique[signature] = dict(o,routes=routes)
        if all(any(v!='hidden' for v in o['routes'].values()) for o in unique.values()):
            guaranteed = True
        if len(unique)>1:
            menu.append(dict(g,options=list(unique.values())))
    check(guaranteed or any(selected[k]!='hidden' for k in fixed),
          '存在整套模型均隐藏的组合，请选有可见网格的方案并仅导出当前组合')
    return selected,menu


def required_anchor(m,ph,fid,name):
    """Check conflicting palette entries only if used by mesh, physics or ancestors."""
    import numpy as np
    from mesh import stream
    assets = m['_assets']
    source=assets.unit(fid)
    if fid not in assets.channels:
        entry=assets.resources['unit',fid]
        payload=entry.payload()
        used=set()
        for p,draws in source.meshes:
            for *_,j,w in stream(entry,p,draws,source.nodes,payload=payload):
                used.update(map(int,np.unique(j[w>0])))
        assets.channels[fid]=used
    pending=list(assets.channels[fid])
    if fid in ph:
        pending.extend(i-1 for i in ph[fid]['sources'])
        for rule in ph[fid]['rules']:
            pending.extend(i-1 for pair in rule['inputs'] for i in pair[:2])
        pending.extend(row[0]-1 for row in ph[fid]['localBones'])
    seen=set()
    while pending:
        i=pending.pop()
        if i in seen:
            continue
        seen.add(i)
        bone=source.nodes[i]
        if m['_bone_map'].get(bone['name'],bone['name'])==name:
            return True
        if bone['name']!='root':
            pending.append(bone['parent'])
    return False


def check_stock_weights(m,body,head,ids,empty):
    """Screen one look at a time before assembling the combined F4 menu."""
    from mesh import stream
    import numpy as np
    assets = m['_assets']
    row = m['model']['equipment']['body'][body]
    visible = [f for f in ids if f not in empty and f in row['parts']]
    for fid in visible:
        if fid not in assets.channels:
            unit = assets.resources['unit',fid]
            source = assets.unit(fid)
            payload = unit.payload()
            names = set()
            for p,draws in source.meshes:
                for *_,j,w in stream(unit,p,draws,source.raw_nodes,payload=payload):
                    names.update(source.nodes[i]['name'] for i in np.unique(j[w>0]))
            assets.channels[fid] = names
    ordinary.check_coverage(m['model'],[dict(body=body,head=head,visible=visible)],assets.channels)


def analyze(r, m, ph, profile, warnings=(), required=()):
    model = m['model']
    shapes = model['shapes']
    only = profile.get('selected_only',False)
    enabled = bool(ph) and profile.get('physics',True)
    units, candidates = {}, []
    m['_projections'] = {}
    stock = '_stock' in m
    pairs = ordinary.combinations(model) if stock else product(*[shapes[d] for d in DOMAINS])
    for body,head in pairs:
        item = dict(body=body,head=head,valid=False,reason='',errors=[])
        candidates.append(item)
        try:
            chosen, active = project(m,body,head)
            item['applicable'] = [g['id'] for gs in active.values() for g in gs]
            if only:
                active = {d:[] for d in DOMAINS}
            alts = {v for gs in active.values() for g in gs for o in g['options'] for v in o['routes'].values()}
            ids = list(dict.fromkeys(chosen.values()))
            ids += sorted(alts-set(ids))
            item.update(units=ids, groups=sum(map(len,active.values())), sources=len(chosen))
            anchors,empty,providers = {},[],{}
            for fid in ids:
                if fid not in units:
                    try:
                        units[fid] = inspect_unit(m,ph if enabled else {},fid)
                    except PARSE_ERRORS as e:
                        units[fid] = f'部件 {fid} · {e}'
                if isinstance(units[fid],str):
                    suffix = '（非当前差分，可尝试仅导出当前组合）' if fid not in chosen.values() else ''
                    item['errors'].append(units[fid]+suffix)
                    continue
                if not units[fid][1]:
                    empty.append(fid)
                for name,ref in units[fid][0].items():
                    old = anchors.setdefault(name,ref)
                    owners=providers.setdefault(name,[])
                    if old[0]!=ref[0] or max(abs(a-b) for a,b in zip(old[1],ref[1]))>.00051:
                        live=ph if enabled else {}
                        if not stock and not required_anchor(m,live,fid,name):
                            continue
                        check(not stock and not any(required_anchor(m,live,f,name) for f in owners),
                              f'部件 {fid} 的 {name} 绑定与其他部件不兼容')
                        anchors[name],owners=ref,[]
                        providers[name]=owners
                    owners.append(fid)
            if not item['errors']:
                if stock:
                    row = ordinary.validate_choice(model,body,head,empty,profile)
                    item['absent_cells'] = row['absent_cells']
                    if row['absent_cells'] or len(shapes['body'])>1:
                        check_stock_weights(m,body,head,ids,empty)
                selected,menu = visible_menu(chosen,active,empty)
                m['_projections'][body,head] = (selected,menu)
                item['empty_units'] = empty
                item['groups'] = len(menu)
                item['scale'] = fit(anchors,profile.get('scale'))
                mids = {mid for fid in ids for mid in units[fid][1]}
                recipes = m['_assets'].decisions
                item['effects'] = dict(Counter(recipes[key]['effect']['kind']
                                               for key in sorted(mids) if key in recipes))
        except PARSE_ERRORS as e:
            item['errors'].append(str(e))
        item['valid'] = not item['errors']
        item['reason'] = next(iter(item['errors']),'')
    # Stable sorting preserves the author's declaration order for ties.
    def rank(c):
        return (not c['valid'], len(c.get('absent_cells',[])), -c.get('groups',0), -c.get('sources',0))
    candidates.sort(key=rank)
    for c in candidates:
        c['eligible'] = (all(k not in profile or c[k]==profile[k] for k in DOMAINS)
                         and set(required).issubset(c.get('applicable',[])))
    eligible = [c for c in candidates if c['eligible']]
    check(eligible,'没有适用所选差分、身体和头部的组合，请用 --list 查询')
    best = eligible[0]
    warnings = list(warnings)
    if m['_assets'].placeholders:
        markers=m['_assets'].placeholders
        warnings.append(f'已跳过 {len(markers)} 个部件中的 {sum(map(len,markers.values()))} 个亚毫米占位三角形。')
    if stock:
        ordinary.wardrobe(m,candidates,only,warnings)
        if best.get('absent_cells'):
            warnings.append(f"原包仅替换部分护甲，缺少槽位 {best['absent_cells']}，不会补入原版网格。")
        if model['equipment']['body'][best['body']].get('shared_head'):
            warnings.append('身体和头盔名称不同，已使用包中唯一的头部方案，请核对外观。')
    if not best['valid']:
        warnings.append('当前方案未通过检查，请更换方案或导入修复配置。')
    elif any(not c['valid'] and c['eligible'] for c in candidates):
        warnings.append(f"部分方案不兼容，建议身体 {best['body']} / 头部 {best['head']}。")
    if best.get('empty_units'):
        warnings.append('已识别无可见网格的空部件，保留其隐藏状态。')
    return dict(body=best['body'],head=best['head'],valid=best['valid'],reason=best['reason'],
                scale=profile.get('scale'),auto_scale=best.get('scale'),physics=enabled,
                selected_only=only,warnings=warnings,candidates=candidates)


def catalog(r, assets=None):
    """Expose IDs even for unsupported material layouts so an agent can repair a binding."""
    textures, materials, units = {}, {}, {}
    for (kind,key),entry in sorted(r.items()):
        try:
            if kind=='unit':
                meshes = lod_meshes(entry.data)
                units[key] = (dict(materials=sorted({row[0] for _,draws in meshes for row in draws}),
                                   visible_meshes=len(meshes)) if meshes else dict(empty=True))
            if kind=='texture':
                textures[key] = mats.texture_info(r,key,allow_array=True)._asdict()
            if kind=='material':
                mat = material(entry.data)
                check(all(math.isfinite(x) for row in mat['params'].values() for x in row),
                      f'材质 {key} 含无效浮点参数')
                materials[key] = dict(parent=mat['parent'],textures=mat['textures'],
                                      parameters=mat['params'], embedded=bool(entry.length and int(mat['parent'],16)==0))
                if assets and key in assets.decisions:
                    materials[key]['conversion'] = assets.decisions[key]
        except PARSE_ERRORS as e:
            ({'texture':textures,'unit':units,'material':materials}[kind])[key] = dict(error=str(e))
    return dict(textures=textures,materials=materials,units=units)
