"""Compile ordinary HD2 armor into the same static model the IAS planner consumes."""
from collections import defaultdict
from hashlib import sha256
import json
import re
import struct

import numpy as np

from ias_read import check, lod_meshes, skeleton, uid, read
import stock_rigs


BOOT = "9ba626afa44a3aa3"
SHAPES = {0: ("stocky", "健壮"), 1: ("slim", "清瘦")}
NO_HEAD = "无独立头部"


def metadata(path, meta):
    name = path.name if path.is_dir() else path.stem
    if path.is_dir() and name.lower() in ("addon", "model", "人物", "模型"):
        name = path.resolve().parent.name
    if not meta.get("Name"):
        name = re.sub(r"-\d+(?:-\d+)*-\d{10}$", "", name)
    return (meta.get("Name") or name).strip(), (meta.get("Author") or "").strip(), meta


def identify(locations):
    """Use catalog ownership, complete cells and physical origins as in AQ ordinary.identify."""
    owners = defaultdict(set)
    catalog = list(stock_rigs.equipment())
    for arc, _, recipe in catalog:
        for part in recipe["parts"]:
            owners[part["resource"]].add(arc)
    matches = {"body": [], "head": []}
    physical = set().union(*locations.values())
    for arc, label, recipe in catalog:
        if recipe.get("family",arc) != arc and arc not in physical:
            continue
        domain = "head" if recipe["domain"] == "helmet" else "body"
        cells = {p["resource"]:p["cell"] for p in recipe["parts"]}
        hits = {u for u in cells if u in locations and (arc in locations[u] or BOOT in locations[u])}
        if not hits:
            continue
        incomplete = {cells[u] for u in cells.keys()-hits}
        ids = [u for u in cells if u in hits and cells[u] not in incomplete]
        if not ids or (incomplete and not any(arc in locations[u] or owners[u]=={arc} for u in ids)):
            continue
        # A shared boot patch can name the very same complete recipe through many owners.
        # Keep aliases for diagnostics, never count those names as independent layers.
        row = dict(archive=arc, family=recipe.get("family",arc), equipment=recipe["key"], shape=recipe["shape"],
                   name=label, parts=ids, cells={u:cells[u] for u in ids},
                   absent_cells=sorted(incomplete), direct=any(arc in locations[u] for u in ids))
        matches[domain].append(row)
    paired_names = {_label(row["name"]) for row in matches["head"]} & {
                    _label(row["name"]) for row in matches["body"]}
    for domain, rows in matches.items():
        # A subset consisting only of one other shape's shared parts is not a new look.
        complete = [set(x["parts"]) for x in rows if not x["absent_cells"]]
        rows[:] = [x for x in rows if not (x["absent_cells"] and
                   any(set(x["parts"]) <= ids for ids in complete))]
        rows.sort(key=lambda x: (len(x["absent_cells"]), not x["direct"], x["name"], x["shape"], x["equipment"]))
        by_parts = {}
        for row in rows:
            # Direct archives, or distinct matching counterparts, establish ownership
            # even when the full mesh recipe is identical (common base armors).
            identity = row["name"] if row["direct"] or _label(row["name"]) in paired_names else None
            sig = (identity,row["shape"],tuple(row["absent_cells"]),tuple(sorted(row["cells"].items())))
            if sig not in by_parts:
                by_parts[sig] = row
            else:
                by_parts[sig].setdefault("alternatives", []).append(
                    {k:row[k] for k in ("name","archive","equipment")})
        matches[domain] = list(by_parts.values())
    return matches


def _label(name):
    return name.replace("头盔", "").strip()


def _assign_keys(rows, body):
    result = {}
    for row in rows:
        code = _label(row["name"]).split()[0]
        key = code
        shape = ""
        if body:
            suffix, shape = SHAPES.get(row["shape"], (str(row["shape"]), str(row["shape"])))
            key += "-"+suffix
        if key in result:
            key += "-"+row["equipment"]
        check(key not in result, f"装备方案冲突 {key}")
        row["label"] = " · ".join(filter(None, (row["name"], shape)))
        result[key] = row
    return result


def pair(matches):
    bodies = _assign_keys(matches["body"], True)
    heads = _assign_keys(matches["head"], False)
    check(bodies, "未匹配原版身体方案。纯头盔、独立材质、私有 Unit 或归档不匹配无法单独生成人物。")
    def labels(row):
        return {_label(r["name"]) for r in [row, *row.get("alternatives", [])]}
    families = {(b["archive"],b["equipment"]) for b in bodies.values()}
    for body in bodies.values():
        found = [h for h, row in heads.items() if labels(body) & labels(row)]
        if len(found)==1:
            body["heads"] = found
        elif len(heads)==1 and len(families)==1:
            body["heads"] = list(heads)
            body["shared_head"] = True
        elif found or (heads and len(families)==1):
            body["heads"] = [NO_HEAD, *(found or heads)]
            body["ambiguous"] = True
        else:
            body["heads"] = [NO_HEAD]
    return bodies, heads


def reference(row, fid, binding, standard):
    """Check against the replaced stock Unit. Only an unambiguous sibling can substitute."""
    arc = row["archive"]
    def frames(key):
        return {h:mat for h,_,mat in stock_rigs.rig_for(arc,key)["nodes"] if h in standard}
    stock = frames(fid)
    if not binding:
        return None
    authored = {n["hash"]:n["global_bind"] for n in binding["raw"]}
    common = sorted(stock.keys() & authored.keys())
    check(common, f"{arc}/{fid} 无法匹配原装备关节，请检查模型和骨架版本")
    def agrees(rest):
        return all(h in rest and max(abs(a-b) for a,b in zip(rest[h],authored[h])) <= 2e-5
                   for h in common)
    source = fid
    exact = agrees(stock)
    if not exact:
        by_shape = defaultdict(set)
        for recipe in stock_rigs.recipes(arc):
            if recipe["key"] == row["equipment"]:
                for part in recipe["parts"]:
                    if part["cell"] == row["cells"][fid]:
                        by_shape[recipe["shape"]].add(part["resource"])
        if len(by_shape)>1 and all(len(v)==1 for v in by_shape.values()):
            for alt in sorted(set.union(*by_shape.values())-{fid}):
                if alt in stock_rigs.units(arc) and agrees(frames(alt)):
                    source, exact = alt, True
                    break
    return dict(unit=source, common=len(common), pose=(
        "alternate" if source!=fid else "stock" if exact else "authored"))


def bind(resources, fid, labels, standard):
    """Keep palette indices in source order. Fill missing *joints*, never missing geometry."""
    d = resources["unit",fid].data
    raw = skeleton(resources, d, stock_names=labels)
    ids = {node["hash"]:i for i,node in enumerate(raw)}
    check(len(ids)==len(raw), f"{fid} 的节点哈希重复，无法确定蒙皮绑定")
    names = {n["name"]:n["hash"] for n in standard}
    check(len({n["name"] for n in raw})==len(raw) and
          all(names.get(n["name"],n["hash"])==n["hash"] for n in raw),
          f"{fid} 骨名重复或与原版哈希不符")
    # Validate the original graph before replacing its standard channels.
    visited = set()
    for i in range(len(raw)):
        chain = set()
        while i not in visited:
            check(i not in chain, f"{fid} 原始骨架存在父子循环")
            chain.add(i)
            parent = raw[i]["parent"]
            if i == parent:
                break
            i = parent
        visited.update(chain)
    nodes = [dict(node) for node in raw]
    present = sum(n["hash"] in ids for n in standard)
    check(any(n["hash"] in ids and n["name"]!="root" for n in standard),
          f"{fid} 没有可匹配的原版人形关节")
    for node in standard:
        if node["hash"] not in ids:
            ids[node["hash"]] = len(nodes)
            nodes.append({})
    profile = []
    for node in standard:
        i = ids[node["hash"]]
        p = ids[standard[node["parent"]]["hash"]]
        nodes[i] = dict(node, parent=p)
        profile.append([i+1,node["name"]])
    return dict(raw=raw, nodes=nodes, profile=profile, matched=present,
                bones=uid(read(d,8,"Q")[0]), supplied=("bones",uid(read(d,8,"Q")[0])) in resources)


def unwrap(models, resources):
    """Reverse AQ ordinary.py's per-outfit aliases before stock recognition."""
    result = {k:v for k,v in resources.items() if k[0] in ('bones','texture','material','package')}
    locations = defaultdict(set)
    namespace = None
    catalog = {(arc,r['key'],'head' if r['domain']=='helmet' else 'body',str(r['shape'])):r
               for arc,_,r in stock_rigs.equipment()}
    for desc in models:
        m = desc['model']
        match = re.fullmatch(r'ordinary_([0-9a-f]{32})_.+',m.get('id',''))
        check(match and desc.get('schema')==1 and desc.get('rig')=='legacy'
              and not any(m.get('domains',{}).values()),'不支持的 AQ 普通护甲描述')
        namespace = namespace or match[1]
        check(match[1]==namespace,'检测到多套独立的普通护甲 Mod，请分别转换')
        seen = set()
        for domain,shapes in m['shapes'].items():
            info=m['equipment'][domain]
            arc=info['sourceArchive']
            for shape,ids in shapes.items():
                row=catalog.get((arc,info['equipment'],domain,shape))
                check(row and row['family']==info['archive'],f'AQ 装备与原版记录不符 {arc}/{shape}')
                slots={p['resource']:p['cell'] for p in row['parts']}
                cells={slots.get(fid) for fid in ids}
                check(ids and None not in cells and len(set(ids))==len(ids)
                      and set(ids)=={key for key,cell in slots.items() if cell in cells},
                      f'AQ 装备部件或槽位不完整 {arc}/{shape}')
                for key in ids:
                    alias,side=desc['routes'][key]
                    check(side==domain and alias in desc['profiles'] and ('unit',alias) in resources,
                          f'AQ 人物部件缺失 {key}')
                    record=resources['unit',alias]
                    check(result.setdefault(('unit',key),record) is record,
                          f'AQ 多套装备中的部件 {key} 指向不同模型')
                    locations[key].add(arc)
                    seen.add(key)
        check(seen==set(desc['routes']),'AQ 护甲路由与装备不一致')
    return result,dict(locations)


def describe(path, resources, locations, warnings, *, meta=None):
    check(locations, "补丁没有人物 Unit。仅贴图、材质或前置包无法生成整套人物。")
    extra = {k for k,_ in resources} - {"unit","bones","material","texture","package"}
    check(not extra, f"普通人物包包含其他资源类型 {sorted(extra)}，请单独选择护甲包")
    name, author, meta = metadata(path, meta or {})
    bodies, heads = pair(identify(locations))
    selected = {u for row in (*bodies.values(), *heads.values()) for u in row["parts"]}
    unused = sorted(locations.keys()-selected)
    if unused:
        warnings.append(f"有 {len(unused)} 个 Unit 未匹配到完整装备槽，详见诊断中的 unmatched。")
    if any(NO_HEAD in row["heads"] for row in bodies.values()):
        warnings.append("部分护甲没有唯一的配套头盔，默认使用身体包中的头部。请检查模型是否完整。")
    labels, standard = stock_rigs.bone_labels(), stock_rigs.standard_skeleton()
    profiles, bindings, errors, details = {}, {}, {}, {}
    for fid in sorted(selected):
        profiles[fid] = []
        try:
            if not lod_meshes(resources["unit",fid].data):
                details[fid] = dict(empty=True)
                continue
            binding = bind(resources, fid, labels, standard)
            bindings[fid] = binding
            profiles[fid] = binding["profile"]
            details[fid] = {k:binding[k] for k in ("matched","bones","supplied")}
        except (KeyError, ValueError, struct.error, IndexError) as exc:
            errors[fid] = str(exc)
            details[fid] = dict(error=str(exc))
    channels = {n["hash"] for n in standard}
    shapes, routes = {}, {}
    for domain, table in (("body", bodies), ("head", heads)):
        shapes[domain] = {key:row["parts"] for key,row in table.items()}
        for row in table.values():
            row["references"] = {}
            for fid in row["parts"]:
                check(routes.setdefault(fid,[fid,domain])[1]==domain, f"身体与头盔争用 Unit {fid}")
                try:
                    ref = reference(row, fid, bindings.get(fid), channels)
                    if ref:
                        row["references"][fid] = ref
                except ValueError as exc:
                    row.setdefault("reference_errors",[]).append(str(exc))
    if any(NO_HEAD in row["heads"] for row in bodies.values()):
        shapes["head"][NO_HEAD] = []
    # Keep identity stable when the input is moved or extracted to a directory.
    checksum = sha256()
    for (kind, key), entry in sorted(resources.items()):
        checksum.update(f"{kind}/{key}/{len(entry.data)}/{entry.length}/".encode())
        checksum.update(entry.data)
        if entry.length:
            with entry.gpu.open("rb") as stream:
                stream.seek(entry.offset)
                remaining = entry.length
                while remaining:
                    block = stream.read(min(remaining,1<<20))
                    check(block, f"资源 {key} 不完整")
                    checksum.update(block)
                    remaining -= len(block)
    model = dict(name=name, id="ordinary_"+checksum.hexdigest()[:24], shapes=shapes,
                 domains={"body":[], "head":[]}, ordinaryReplacement=True,
                 equipment=dict(body=bodies,head=heads), bindings=details, unmatched=unused)
    return dict(schema=1, rig="stock", author=author, version=str(meta.get("Version") or ""),
                model=model, profiles=profiles, routes=routes, _stock=bindings, _stock_errors=errors,
                authorGrips={}, GAIT_RIG={})


def combinations(model):
    for b,row in model["equipment"]["body"].items():
        for h in row["heads"]:
            yield b,h


def validate_choice(model, body, head, empty, profile):
    eq = model["equipment"]
    row = eq["body"][body]
    check(head in row["heads"], "身体与头盔不属于同一装备方案")
    check(not row.get("ambiguous") or head==NO_HEAD or profile.get("head")==head,
          "头盔归属不明确，请明确选择头部方案或用 --head 指定。")
    check(set(row["parts"])-set(empty), "身体方案没有可见网格，不能只导出头盔")
    for e in (row,eq["head"].get(head)):
        if e and e.get("reference_errors"):
            raise ValueError(" / ".join(e["reference_errors"]))
    return row


def wardrobe(m, candidates, selected_only, warnings):
    """A complete outfit switch replaces all slots together, including zero-draw slots."""
    eq = m["model"]["equipment"]
    valid = [c for c in candidates if c["valid"] and
             (not eq["body"][c["body"]].get("ambiguous") or c["eligible"])]
    for c in valid:
        c["included"] = not selected_only or c["eligible"]
    if not selected_only and len(valid)<len(candidates):
        for item in candidates:
            if not item.get("included"):
                why = item["reason"] or "头盔归属不明确"
                warnings.append(f"未加入衣橱 {item['body']} / {item['head']} · {why}")
    if selected_only or len(valid)<2:
        return
    projections = m["_projections"]
    # Route the slot, not the source Unit. Multiple equipment sets can own the same Unit.
    slots = set()
    choices = []
    for item in valid:
        b,h = item["body"], item["head"]
        chosen, _ = projections[b,h]
        routes = {}
        for domain, row in (("body",eq["body"][b]), ("head",eq["head"].get(h))):
            if not row:
                continue
            counts = defaultdict(int)
            for fid, cell in row["cells"].items():
                key = f"{domain}.{cell}.{counts[cell]}"
                counts[cell]+=1
                routes[key] = chosen[fid]
        slots.update(routes)
        label = b.replace("-stocky", " · 健壮").replace("-slim", " · 清瘦")
        if eq["body"][b].get("ambiguous"):
            label += " / "+h
        choices.append(dict(id=b+"/"+h, label=label, routes=routes))
    for choice in choices:
        routes = choice["routes"]
        choice["routes"] = {slot:routes.get(slot, "hidden") for slot in sorted(slots)}
    for item, choice in zip(valid,choices):
        group = dict(id="equipment", label="护甲与体型", domain="body",
                     default=choice["id"], options=choices)
        projections[item["body"],item["head"]] = choice["routes"], [group]
        item["groups"] = 1


def looks(plan, body, head, menu):
    return [dict(body=c["body"], head=c["head"],
                 visible=[u for u in c["units"] if u not in c["empty_units"]])
            for c in plan["candidates"] if c.get("included") and
            (menu or (c["body"],c["head"])==(body,head))]


def check_coverage(model, looks, channels):
    """Check actual vertex influences, without counting IK-only fallback nodes."""
    core = {"hips","spine1","spine2","chest"}
    for look in looks:
        body = look["body"]
        row = model["equipment"]["body"][body]
        weighted = set().union(*(channels[f] for f in look["visible"] if f in row["parts"]))
        check(weighted & core, f"{body} 没有躯干蒙皮，无法用局部配件生成整个人物")
        if row["absent_cells"]:
            check(weighted & {"l_thigh","r_thigh","l_knee","r_knee","l_foot","r_foot"},
                  f"{body} 仅有局部护甲，缺少腿部蒙皮，请补齐身体包")


def share_meshes(components, meta):
    """Keep logical Unit IDs and their F4 labels even for byte-identical render assets."""
    if meta.get("followers") or meta.get("palettes"):
        return
    owners, shared = {}, {}
    for fid, component in components.items():
        signature = sha256()
        for *arrays, mat in component["parts"]:
            for a in arrays:
                signature.update(str((a.shape, a.dtype.str)).encode())
                signature.update(a.tobytes())
            signature.update(json.dumps(mat, sort_keys=True, allow_nan=False).encode())
        owner = owners.setdefault(signature.digest(),fid)
        if owner != fid:
            shared[fid] = owner
    if shared:
        meta["shared_meshes"] = shared


def rebind(raw, target, joints, weights, pos, normal, axis, stats):
    """Transform source model-space points into the shared Avatar bind pose using LBS."""
    used = np.unique(joints[weights>0])
    correction = np.zeros((len(raw),3,4), dtype=np.float64)
    normals = np.zeros((len(raw),3,3), dtype=np.float64)
    for i in used:
        a = np.asarray(raw[i]["global_bind"]).reshape(4,4).T
        b = np.asarray(target[i]["global_bind"]).reshape(4,4).T
        check(np.isfinite(a).all() and abs(np.linalg.det(a[:3,:3]))>1e-10,
              f'关节 {raw[i]["name"]} 绑定矩阵不可逆')
        try:
            transform = b @ np.linalg.inv(a)
            normals[i] = np.linalg.inv(transform[:3,:3]).T - np.eye(3)
        except np.linalg.LinAlgError as exc:
            raise ValueError(f'关节 {raw[i]["name"]} 绑定矩阵不可逆') from exc
        correction[i] = (transform - np.eye(4))[:3]
    if not np.any(np.abs(correction[used])>1e-6):
        return pos,normal
    offset = np.zeros_like(pos, dtype=np.float64)
    tilt = np.zeros_like(offset)
    xyz, directions = pos*axis,normal*axis
    for lane in range(weights.shape[1]):
        rows = np.flatnonzero(weights[:,lane])
        if not rows.size:
            continue
        delta = correction[joints[rows,lane]]
        factor = weights[rows,lane,None]/255.
        offset[rows] += (np.einsum("nij,nj->ni",delta[:,:,:3],xyz[rows])+delta[:,:,3])*factor
        tilt[rows] += np.einsum("nij,nj->ni",normals[joints[rows,lane]],directions[rows])*factor
    delta = np.linalg.norm(offset,axis=1)
    stats["max_bind_shift_m"] = max(stats.get("max_bind_shift_m",0.),float(delta.max()))
    corrected = directions+tilt
    lengths = np.linalg.norm(corrected,axis=1,keepdims=True)
    check(np.isfinite(delta).all() and np.isfinite(lengths).all(), "校准后顶点或法线无效")
    return (pos+offset*axis).astype("f"), (corrected/np.maximum(lengths,1e-12)*axis).astype("f")
