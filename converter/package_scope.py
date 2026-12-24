"""Select a character distribution after all raw records passed shader inspection."""
from collections import defaultdict
import json
from pathlib import PurePosixPath
import re

from ias_read import check
import stock_rigs


def mounted_patches(root, meta, origins):
    """Resolve manifest scopes only after every original record passed shader inspection."""
    if not any(k in meta for k in ("Include","Exclude","Options")):
        return None
    paths = {}
    for path in root.rglob("*"):
        if not re.fullmatch(r"[0-9a-f]{16}\.patch_\d+(?:\.gpu_resources|\.stream)?",path.name,re.I):
            continue
        key = path.relative_to(root).as_posix().casefold()
        check(key not in paths, "存在重名补丁文件")
        paths[key] = path

    def scope(items):
        check(isinstance(items,list), "manifest.json 的 Include 和 Exclude 需要路径列表")
        result = set()
        for item in items:
            check(isinstance(item,str) and ":" not in item, "无效的清单路径")
            p = PurePosixPath(item.replace("\\","/").casefold())
            check(not p.is_absolute() and ".." not in p.parts, "清单路径越界")
            result.update(k for k in paths if not p.parts or k==str(p) or k.startswith(str(p)+"/"))
        return result

    mounted = scope(meta.get("Include",["."]))-scope(meta.get("Exclude",[]))
    choices = set()
    def visit(options, inherited, excluded):
        check(isinstance(options,list), "manifest.json 的 Options 需要列表")
        for option in options:
            check(isinstance(option,dict), "无效的 manifest 选项")
            include = scope(option["Include"]) if "Include" in option else inherited
            exclude = excluded | scope(option.get("Exclude",[]))
            children = option.get("SubOptions",[])
            active = (include & mounted) - exclude
            if active and ("Include" in option or "Exclude" in option or not children):
                choices.add(frozenset(active))
            visit(children,include,exclude)
    options = meta.get("Options",[])
    visit(options, mounted, set())
    if len(choices)>1:
        known = defaultdict(set)
        for arc,_,recipe in stock_rigs.equipment():
            for part in recipe["parts"]:
                known[arc,part["resource"]].add(recipe["domain"])
        branches = []
        for group in choices:
            ids = [(paths[name].name.split('.')[0].lower(),fid)
                   for name in group for fid in origins.get(paths[name],())]
            branches.append(set.intersection(*(known[key] for key in ids)) if ids else set())
        check(len(choices)==len(options)==2 and not any(o.get("SubOptions") for o in options)
              and not set.intersection(*map(set,choices))
              and {"body"} in branches and {"helmet"} in branches,
              "清单包含互斥的 Patch 版本，请解压后选择共同主体和一个匹配版本。")
    selected = set().union(*choices) if options else mounted
    mains = {k for k in selected if re.fullmatch(r"[0-9a-f]{16}\.patch_\d+",paths[k].name,re.I)}
    check(mains, "清单未选中任何人物 Patch")
    for k in mains:
        for ext in (".gpu_resources",".stream"):
            check(k+ext not in paths or k+ext in selected or not paths[k+ext].stat().st_size,
                  f"清单排除了非空附属文件 {k+ext}")
    return {paths[k] for k in mains}


def read_manifest(path):
    check(path.is_file() and not path.is_symlink() and path.stat().st_size <= 1 << 20,
          "无效的 manifest.json")
    meta = json.loads(path.read_text(encoding="utf-8-sig"))
    check(isinstance(meta, dict), "manifest.json 必须是对象")
    for key in ("Name", "Author", "Guid"):
        check(meta.get(key) is None or isinstance(meta[key], str), f"manifest.json 的 {key} 应是文本")
    return meta


def select(source, entries, notices):
    """Find the manifest covering the costume, never a random metadata sibling."""
    units, keys = defaultdict(set), defaultdict(set)
    owners, profiles = set(), set()
    for arc,_,path,(kind,key),record in entries:
        keys[path].add((kind,key))
        if kind=='unit':
            units[path].add(key)
        elif kind=='lua':
            raw=record.data[8:]
            # Keep broken IAS declarations on the IAS path so they fail visibly.
            if (re.search(rb'(?m)^[ \t]*local\s+model\s*=\s*\{',raw.removeprefix(b'\xef\xbb\xbf'))
                    or b'-- HD2-Addon: mods/ias_port/ias_' in raw):
                owners.add(path)
            elif b'expression_profile' in raw or b'"definition"' in raw or b'definition=' in raw or b'["schema"]' in raw and b'["routes"]' in raw:
                profiles.add(path)
    mains = set(keys)
    if not owners and units:
        # Separate a stock outfit from an unrelated weapon/prop manifest.
        # No stock database is needed for a packaged IAS character.
        catalog = defaultdict(set)
        for arc,_,recipe in stock_rigs.equipment():
            catalog[arc].update(p["resource"] for p in recipe["parts"])
        catalog['9ba626afa44a3aa3'] = set().union(*catalog.values())
        owners = {p for p,ids in units.items() if ids & catalog[p.name.split('.')[0].lower()]}
        if not owners:
            owners = set(units)
    manifests = [p for p in source.rglob('*') if p.name.casefold()=='manifest.json'
                 and any(f.is_relative_to(p.parent) for f in (owners or mains))]
    # An enclosing manifest can exclude a complete nested backup, including
    # its own manifest. Determine the mounted mains before judging ambiguity.
    outer = [p for p in manifests if not any(p.parent!=q.parent and p.is_relative_to(q.parent)
                                             for q in manifests)]
    check(len(outer)<=1,'存在多份人物 manifest.json，请分开选择人物目录')
    root = outer[0].parent if outer else source
    meta = read_manifest(outer[0]) if outer else {}
    selected = mounted_patches(root,meta,units)
    if selected is None:
        selected = {p for p in mains if p.is_relative_to(root)}
    check(not any(not p.is_relative_to(root) for p in owners|profiles),
          '存在清单目录以外的人物 Patch，请分开选择')
    check(not any(p not in outer and any(f.is_relative_to(p.parent) for f in selected & owners)
                  for p in manifests), '清单选中了嵌套人物包，请分别选择模型目录')
    selected = set(selected)
    # A sibling package without a candidate character cannot supply a
    # selectable outfit. Leave a standalone art patch without its own manifest
    # available to the character for resolving texture references.
    for m in source.rglob('*'):
        if m.name.casefold()=='manifest.json' and m not in manifests:
            selected = {p for p in selected if not p.is_relative_to(m.parent) or p in profiles}
    # A pure non-model payload in a separate directory cannot contribute
    # geometry, descriptors, skeletons or materials. Never execute its scripts.
    roots = {p.parent for p in selected & (owners|profiles|set(units))}
    for p in list(selected):
        types = {k for k,_ in keys[p]}
        native = keys[p]=={('render_config',p.name.split('.')[0].lower())}
        foreign = (p.parent not in roots and p not in profiles and p not in owners
                   and not types & {'unit','bones','material','texture','render_config'})
        if native or (roots and foreign):
            selected.remove(p)
    check(len({p.name.casefold() for p in selected})==len(selected),
          '存在多个同名文件或互斥版本，请解压并单独选择一个版本的目录')
    omitted=sorted(p.relative_to(source).as_posix() for p in mains-selected)
    if omitted:
        notices.append(f"根据清单和资源类型忽略 {len(omitted)} 个外部或未启用的 Patch，包括 "+'、'.join(omitted[:4]))
    locations = defaultdict(set)
    for path in selected:
        for key in units.get(path,()):
            locations[key].add(path.name.split('.')[0].lower())
    return selected,dict(locations),root,meta
