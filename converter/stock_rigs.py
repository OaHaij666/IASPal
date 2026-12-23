"""Offline HD2 bind poses. Keep the packed cache private and return independent records."""
from collections import Counter
from copy import deepcopy
from functools import lru_cache
import hashlib
import json
import math
from resources import ASSETS
from pathlib import Path
import re
import zlib


DATA = ASSETS / 'data'
INDEX = DATA / "hd2_stock_rigs.json.zlib"
META = DATA / "hd2_stock_rigs.meta.json"
SCHEMA = 2
LIMIT = 32 << 20


class StockRigError(ValueError):
    """The bundled database or a requested reference is unavailable."""


def _check(ok, reason):
    if not ok:
        raise StockRigError(reason)


def _hex(value, width):
    return isinstance(value, str) and len(value) == width and re.fullmatch("[0-9a-f]+", value)


def validate(data):
    _check(isinstance(data, dict) and data.get("schema") == SCHEMA, "原版骨架索引版本无效")
    for key in ("source", "labels", "rigs", "archives"):
        _check(isinstance(data.get(key), dict) and data[key], f"缺少骨架索引表 {key}")
    source, labels, rigs = data["source"], data["labels"], data["rigs"]
    matrices = data.get("matrices")
    _check(isinstance(matrices, list) and matrices, "绑定矩阵表无效")
    for m in matrices:
        _check(isinstance(m, list) and len(m) == 16 and all(
            type(x) in (float, int) and math.isfinite(x) for x in m), "骨架绑定矩阵无效")
    _check(all(_hex(h, 8) and isinstance(s, str) and s for h, s in labels.items())
           and len(set(labels.values())) == len(labels), "骨名表无效")
    observed = set()
    for digest, rig in rigs.items():
        _check(_hex(digest, 64) and isinstance(rig, dict) and _hex(rig.get("bones"), 16),
               "骨架记录摘要或 Bones ID 无效")
        nodes = rig.get("nodes")
        _check(isinstance(nodes, list) and nodes, f"骨架节点缺失 {digest}")
        seen = set()
        for i, node in enumerate(nodes):
            _check(isinstance(node, list) and len(node) == 3, "骨架节点格式无效")
            h, parent, mid = node
            _check(_hex(h, 8) and h not in seen, f"节点哈希无效或重复 {h}")
            seen.add(h)
            # The captured scene graphs have one self-parented origin and are topological.
            _check(type(parent) is int and 0 <= parent < max(i, 1), f"节点 {i} 父索引无效")
            _check(type(mid) is int and 0 <= mid < len(matrices), "绑定矩阵索引越界")
        observed.update(seen)

    refs, counts, avatars = set(), Counter(), []
    for arc, row in data["archives"].items():
        _check(_hex(arc, 16) and isinstance(row, dict), "归档记录无效")
        domain = row.get("domain")
        _check(domain in ("body", "helmet", "avatar") and isinstance(row.get("name"), str),
               "归档类型或名称无效")
        units, missing = row.get("units"), row.get("missing")
        _check(isinstance(units, dict) and isinstance(missing, list)
               and all(_hex(u, 16) for u in missing) and len(set(missing)) == len(missing)
               and not units.keys() & set(missing), "Unit 缺失列表与索引冲突")
        for unit, sha in units.items():
            _check(_hex(unit, 16) and isinstance(sha, str) and sha in rigs,
                   f"归档 {arc} 的 Unit {unit} 引用无效")
            refs.add(sha)
        counts[domain + "_found"] += len(units)
        counts[domain + "_requested"] += len(units) + len(missing)
        if domain == "avatar":
            avatars.extend(units.values())
            continue
        parts, choices = set(), set()
        for recipe in row["recipes"]:
            key, shape = recipe["key"], recipe["shape"]
            _check(recipe["domain"] == domain and _hex(key, 8) and type(shape) is int
                   and (key, shape) not in choices, f"装备或体型索引无效 {arc}")
            choices.add((key, shape))
            for part in recipe["parts"]:
                _check(_hex(part["resource"], 16) and type(part["cell"]) is int
                       and part["cell"] >= 0, f"部件索引无效 {arc}")
                parts.add(part["resource"])
        _check(parts == units.keys() | set(missing), f"装备部件与采集表不一致 {arc}")

    _check(refs == rigs.keys() and labels.keys() <= observed, "索引中存在无归属记录")
    _check(avatars == [source["avatar_sha256"]], "第三人称 Avatar 引用不一致")
    channels = data["channels"]
    _check(len(channels) == len(set(channels)) and {"root", "head", "hips", "l_hand", "r_hand",
           "l_foot", "r_foot"} <= set(channels), "Avatar 标准关节缺失或重复")
    av = rigs[avatars[0]]["nodes"]
    mapped = {labels.get(h): i for i, (h, _, _) in enumerate(av)}
    _check(set(channels) <= mapped.keys(), "Avatar 缺少已登记的标准关节")
    for name in channels:
        parent = av[mapped[name]][1]
        _check(name == "root" or labels.get(av[parent][0]) in channels, f"标准骨架父链不完整 {name}")
    counts.update(errors=len(source["errors"]), unique_records=len(rigs),
                  unnamed_hashes=len(observed - labels.keys()))
    _check(dict(counts) == source["summary"] and counts["body_found"] + counts["helmet_found"]
           == source["matched_equipment"], "骨架索引覆盖统计与实际记录不一致")
    return data


def read_index(index, meta):
    try:
        m = json.loads(meta.read_bytes())
        _check(isinstance(m, dict) and m.get("schema") == SCHEMA, "骨架索引元数据版本不符")
        _check(index.stat().st_size == m["compressed_bytes"] <= LIMIT and
               0 < m["raw_bytes"] <= LIMIT, "骨架库大小不符")
        reader = zlib.decompressobj()
        raw = reader.decompress(index.read_bytes(), m["raw_bytes"] + 1)
        _check(reader.eof and not reader.unused_data and len(raw) == m["raw_bytes"]
               and hashlib.sha256(raw).hexdigest() == m["sha256"], "原版骨架数据库校验失败")
        data = validate(json.loads(raw))
        _check(data["source"] == m["source"], "骨架数据来源与元数据不符")
        return data
    except StockRigError:
        raise
    except (OSError, KeyError, ValueError, TypeError, OverflowError, zlib.error) as exc:
        raise StockRigError(f"无法读取 HD2 原版骨架数据库，建议重新解压完整程序。{exc}") from exc


@lru_cache(maxsize=1)
def _index():
    return read_index(INDEX, META)


def archives(domain=None):
    return tuple(a for a, r in _index()["archives"].items() if domain is None or r["domain"] == domain)


def _record(archive_id, domain=None):
    row = _index()["archives"].get(archive_id)
    _check(row is not None, f"未知原版归档 {archive_id}")
    _check(domain is None or domain == row["domain"], f"原版归档 {archive_id} 类型不匹配")
    return row


def units(archive_id, *, domain=None):
    return dict(_record(archive_id, domain)["units"])


def recipes(archive_id):
    """Physical equipment keys, shape identifiers and slot-to-Unit associations."""
    return deepcopy(_record(archive_id)["recipes"])


def equipment():
    """Enumerate physical recipes without exposing the mutable database."""
    for arc, row in _index()["archives"].items():
        for recipe in row["recipes"]:
            yield arc, row["name"], dict(deepcopy(recipe), family=row.get("solver_archive",arc))


def bone_labels():
    return {int(h, 16): name for h, name in _index()["labels"].items()}


def expand(data, digest):
    r = data["rigs"][digest]
    return dict(bones=r["bones"], nodes=[[h, p, data["matrices"][idx].copy()] for h, p, idx in r["nodes"]])


def rig_for(archive_id, unit_id, *, domain=None):
    row = _record(archive_id, domain)
    if unit_id in row["missing"]:
        raise StockRigError(f'{row["name"]} 缺少原版骨架记录 {archive_id}/{unit_id}')
    _check(unit_id in row["units"], f"未登记的原版部件 {archive_id}/{unit_id}")
    return expand(_index(), row["units"][unit_id])


def avatar_rig():
    data = _index()
    return expand(data, data["source"]["avatar_sha256"])


def bone_name(bone_hash):
    key = bone_hash.lower() if isinstance(bone_hash, str) else f"{bone_hash:08x}"
    return _index()["labels"].get(key, f"hash_{key}")


def named_nodes(rig):
    return [dict(hash=h, name=bone_name(h), parent=p, global_bind=m.copy()) for h, p, m in rig["nodes"]]


def standard_skeleton():
    """Ordered Avatar channels in ias_read.skeleton layout. Keep raw indices for rebinding."""
    channels = set(_index()["channels"])
    result, lookup = [], {}
    for index, node in enumerate(named_nodes(avatar_rig())):
        if node["name"] in channels:
            here = len(result)
            parent = here if node["name"] == "root" else lookup[node["parent"]]
            result.append(dict(node, parent=parent, source_index=index))
            lookup[index] = here
    return result


def source_info():
    data = _index()
    missing = [dict(archive=a, unit=u, name=r["name"], domain=r["domain"])
               for a, r in data["archives"].items() for u in r["missing"]]
    return dict(deepcopy(data["source"]), missing=missing, avatar_nodes=len(avatar_rig()["nodes"]),
                standard_channels=len(standard_skeleton()), matrices=len(data["matrices"]),
                nodes=sum(len(r["nodes"]) for r in data["rigs"].values()),
                recipes=sum(len(r["recipes"]) for r in data["archives"].values()))
