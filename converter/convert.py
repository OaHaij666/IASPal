"""Convert a self-contained IAS appearance into a Palworld install archive."""
import argparse
import errno
import os
from copy import deepcopy
from collections import Counter
import hashlib
import json
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path, PurePosixPath

from resources import ASSETS, RUNTIME, DOCS, native_runtime, physics_files
from ias_read import archive, descriptor_tables, check, same_resource
import cooked, mesh, pak, planner
import expressions
from shader_policy import CustomShaderError, require_stock
import stock_rigs, ordinary, package_scope
from physics_source import solver

LIMIT=3*1024**3
MEMBER=re.compile(r'(?:[a-fA-F0-9]{16}\.patch_\d+(?:\.(?:gpu_resources|stream))?|manifest\.json|credits\.json)$',re.I)

def extract(source,work):
    if source.is_dir():
        check(not (source/'mod_group.json').exists() or any(source.rglob('*.patch_*')),
              '这是 .hd2irpack 骨架配套目录。请用 AQ SDK 配对模型并导出 IAS 纯 Patch，再选择成品。')
        return source
    check(source.is_file(), f'找不到文件 {source}')
    work.mkdir(parents=True,exist_ok=True)
    if re.fullmatch(r'[0-9a-f]{16}\.patch_\d+',source.name,re.I):
        # Explicit loose-file selection is scoped to the matching triplet.
        names = {source.name.casefold()+ext for ext in ('','.gpu_resources','.stream')}
        files = [f for f in source.parent.iterdir() if f.name.casefold() in names]
        check(len({f.name.casefold() for f in files})==len(files) and
              all(f.is_file() and not f.is_symlink() for f in files)
              and sum(f.stat().st_size for f in files)<=LIMIT,'Patch 附属文件重复、无效或过大')
        for f in files:
            shutil.copyfile(f, work/f.name)
        return work
    check(not source.name.lower().endswith(('.gpu_resources','.stream')),
          '请选择 .patch_N 主文件或整个模组目录，附属文件会自动读取')
    def companion(names):
        if any(PurePosixPath(n.replace('\\','/')).name.casefold()=='mod_group.json' for n in names):
            check(any(MEMBER.fullmatch(PurePosixPath(n).name) and '.patch_' in n.lower() for n in names),
                  '这是 .hd2irpack 骨架配套包。请用 AQ SDK 配对模型并导出 IAS 纯 Patch，再选择成品。')
    def validate(names):
        names = [PurePosixPath(n.replace('\\','/')).as_posix().casefold() for n in names]
        check(names,'没有找到 HD2 Patch，请选择已导出的 IAS 或普通模型成品，检查是否有嵌套压缩包')
        check(len(set(names))==len(names),'存在多个同名文件或互斥版本，请解压并单独选择一个版本的目录')
    def wanted(path):
        p=PurePosixPath(path.replace('\\','/'))
        check(not p.is_absolute() and '..' not in p.parts and ':' not in path,
              'unsafe archive path')
        return bool(MEMBER.fullmatch(p.name))
    if zipfile.is_zipfile(source):
        with zipfile.ZipFile(source) as z:
            companion(z.namelist())
            members=[i for i in z.infolist() if wanted(i.filename)]
            validate([i.filename for i in members])
            check(all(not i.is_dir() and not (i.flag_bits & 1) and (i.external_attr>>16)&0xf000!=0xa000
                      for i in members),'不支持加密 ZIP、链接或无效的补丁成员')
            check(sum(i.file_size for i in members)<=LIMIT,'oversized archive')
            for i in members:
                dest=work/PurePosixPath(i.filename.replace('\\','/'))
                dest.parent.mkdir(parents=True,exist_ok=True)
                with z.open(i) as inp, dest.open('xb') as out:
                    shutil.copyfileobj(inp,out)
    else:
        with source.open('rb') as f:
            check(f.read(6)==b'7z\xbc\xaf\x27\x1c','请选择有效的 .7z 或 .zip 文件')
        try:
            import py7zr
        except ImportError:
            # py7zr's optional native filters are unavailable on some Linux
            # Python builds.  The system 7z CLI is equivalent for extraction
            # and keeps the converter usable without a compiler toolchain.
            listing=subprocess.run(['7z','l','-slt','-ba','--',str(source)],check=True,
                                   capture_output=True,text=True).stdout.splitlines()
            entries=[]; row={}
            for line in listing+['']:
                if not line.strip():
                    path=row.get('Path'); size=int(row.get('Size','0') or 0)
                    if path and path!='-' and row.get('Folder','-')!='+' and wanted(path):
                        entries.append((path,size))
                    row={}; continue
                key,sep,value=line.partition(' = ')
                if sep: row[key]=value
            check(entries and len({p for p,_ in entries})==len(entries) and
                  sum(size for _,size in entries)<=LIMIT,'invalid 7z entries or size')
            validate([p for p,_ in entries])
            for path,_ in entries:
                dest=work/PurePosixPath(path.replace('\\','/'))
                dest.parent.mkdir(parents=True,exist_ok=True)
                check(not dest.exists(),'duplicate output basename')
                with dest.open('xb') as out:
                    proc=subprocess.run(['7z','e','-so','-spd','--',str(source),path],check=True,stdout=out)
        else:
            with py7zr.SevenZipFile(source,max_extract_size=LIMIT) as z:
                check(not z.needs_password(),'请先解压加密的 7z，再选择其目录')
                companion(z.getnames())
                files=[i for i in z.list() if wanted(i.filename)]
                validate([i.filename for i in files])
                check(files and all(i.is_file and not i.is_symlink for i in files)
                      and sum(i.uncompressed for i in files)<=LIMIT,'invalid 7z entries or size')
                check(len({i.filename for i in files})==len(files),'duplicate entries')
                z.extract(path=work,targets=[i.filename for i in files])
    return work

def literal(obj):
    if obj is None: return 'nil'
    if isinstance(obj,list):
        return '{'+','.join(map(literal,obj))+'}'
    if isinstance(obj,dict):
        return '{'+','.join('['+literal(k)+']='+literal(v) for k,v in obj.items())+'}'
    if isinstance(obj,str):
        return '"'+''.join('\\%03d'%ord(c) if ord(c)<32 else '\\'+c if c in '"\\' else c for c in obj)+'"'
    return json.dumps(obj,allow_nan=False)

def prepare(path, work, profile=None, materials=None, face=None):
    cfg = planner.read_profile(profile)
    check(path.exists(), f'找不到人物包 {path}')
    warnings = []
    source = extract(path,work/'source')
    def select(entries):
        nonlocal locations, owner, manifest
        selected,locations,owner,manifest = package_scope.select(source,entries,warnings)
        return selected
    locations,owner,manifest = {},source,{}
    scan = expressions.ShaderScan()
    r = archive(source,notices=warnings,inspect_record=scan.inspect,select_patches=select)
    faces = {}
    expressions.take_faces(r,faces)
    if face:
        external_faces = {}
        companion = archive(extract(face,work/'face'),
                            inspect_record=lambda *row: require_stock(*row,source='补充表情包'))
        expressions.take_faces(companion,external_faces,external=True)
        check(external_faces,'表情包中没有 HD2FF 表情描述')
        check(any(('unit',fid) in r for fid in external_faces),'HD2FF 表情包与当前人物的 Unit ID 不匹配')
        for fid,item in external_faces.items():
            check(faces.setdefault(fid,item)==item, '补充表情与内置表情冲突')
    if materials:
        extra = extract(materials, work/'materials')
        add = archive(extra,notices=warnings,inspect_record=lambda *row: scan.inspect(*row,source='补充材质包'))
        check(not any(k in ('unit','lua','bones') for k,_ in add),'补充材质包中包含人物、脚本或骨架，请仅选择独立材质包')
        imported = 0
        for key,res in add.items():
            if key[0] not in ('material','texture'):
                continue
            if key in r:
                check(same_resource(res,r[key]), f'补充材质包与人物包中的 {key[0]} {key[1]} 冲突，请核对版本')
            else:
                r[key] = res
                imported += 1
        check(any(k in ('material','texture') for k,_ in add), '补充包内没有材质或贴图')
    if any(kind=='lua' for kind,_ in r):
        models, ph = descriptor_tables(r)
        check(all(not any(k.startswith('_') for k in row) for row in models),'IAS 描述含内部保留字段')
        scan.resolve(r,models)
        if all(row.get('model',{}).get('ordinaryReplacement') for row in models):
            check(not ph,'普通护甲描述不应包含附加物理')
            r,locations=ordinary.unwrap(models,r)
            m=ordinary.describe(path,r,locations,warnings,meta=manifest)
        else:
            check(len(models)==1,f'检测到 {len(models)} 份人物描述，请选择一个独立的 IAS 人物包')
            m=models[0]
            check(m.get('rig') in ('pose164','legacy') and m.get('schema')==1,
                  '需要 schema 1 的 pose164 或 legacy 人物描述')
    else:
        scan.resolve(r,[])
        m, ph = ordinary.describe(path,r,locations,warnings,meta=manifest), {}
    if faces:
        m['_faces'] = {fid:p for fid,p in faces.items() if ('unit',fid) in r}
        check(m['_faces'],'HD2FF 表情包与当前人物的 Unit ID 不匹配')
        m['_face_pack'] = face
        warnings.append(f"已匹配 {len(m['_faces'])} 份 HD2FF 表情配置。")
    m['_metadata_root']=owner
    if materials:
        m['_material_pack'],m['_extra_count'] = materials,imported
    planner.normalize(r,m,cfg,warnings)
    m['_profile'] = cfg
    m['_warnings'] = warnings
    m['_plan'] = planner.analyze(r,m,ph,cfg,warnings)
    return source,r,m,ph


def settings(prepared, args):
    """Apply UI or CLI choices to a fresh copy, so successive exports are independent."""
    source,r,base,ph = prepared
    m = {**base, 'model':deepcopy(base['model'])}
    cfg = dict(m['_profile'])
    for key in planner.DOMAINS:
        value = getattr(args,key,None)
        if value is not None:
            cfg[key] = value
    if '_stock' in m and getattr(args,'body',None) is not None and getattr(args,'head',None) is None:
        if args.body != base['_profile'].get('body'):
            cfg.pop('head',None)
    for key in ('scale','selected_only'):
        value = getattr(args,key,None)
        if value is not None:
            cfg[key] = value
        elif getattr(args,'progress',None) and key=='scale':
            cfg.pop(key,None)  # the GUI's blank scale entry explicitly resets to automatic
    if getattr(args,'no_physics',None) is not None:
        cfg['physics'] = not args.no_physics
    entries = []
    for arg in args.option:
        k,eq,v = arg.partition('=')
        check(eq and k and v, f'差分参数应为 组名=选项，收到 {arg}')
        entries.append((k,v))
    seen = planner.apply_options(m['model'],entries)
    m['_profile'] = cfg
    m['_plan'] = planner.analyze(r,m,ph,cfg,m['_warnings'],seen)
    plan = m['_plan']
    if seen:
        _,active = planner.project(m,plan['body'],plan['head'])
        unused = seen-{g['id'] for gs in active.values() for g in gs}
        check(not unused, f'以下差分对当前身体或头部无效 {sorted(unused)}')
    return source,r,m,ph


def rig_diagnostic():
    """Run the same limb and scale checks used for IAS characters."""
    nodes = stock_rigs.standard_skeleton()
    anchors = {n["name"]: (nodes[n["parent"]]["name"], n["global_bind"][12:15]) for n in nodes}
    return dict(stock_rigs.source_info(), reference_scale=planner.fit(anchors))


def inspection(prepared):
    _,r,m,ph = prepared
    model,plan = m['model'],m['_plan']
    template = dict(m['_profile'],schema=1,body=plan['body'],head=plan['head'],
                    physics=plan['physics'],selected_only=plan['selected_only'],
                    options={g['id']:g['default'] for g in planner.groups(model)})
    if model.get('id'):
        template['model_id'] = model['id']
    for field in ('materials','unit_map','bone_map'):
        template.setdefault(field,{})
    try:
        stock = rig_diagnostic()
    except ValueError as exc:
        # Existing IAS characters carry their own bones and do not need this database.
        stock = dict(error=str(exc), type=type(exc).__name__)
    return dict(schema=1, name=model['name'], author=m['author'], version=m['version'],
                rig=m['rig'], model=model, routes=m['routes'], plan=plan, template=template,
                units={fid:dict(bones=[row[1] for row in rows], physics=fid in ph)
                       for fid,rows in m['profiles'].items()},
                features=features(m),catalog=planner.catalog(r,m.get("_assets")),
                stock_rigs=stock)


def features(m):
    return dict(morph=bool(m['model'].get('morph') or m.get('_faces')), equipment_sockets=bool(m.get('equipmentSockets')),
                author_grips=bool(m.get('authorGrips')), per_unit_pose=bool(m.get('unitPose')),
                external_resources=m.get('_extra_count',0))


def load_mesh(prepared):
    plan = prepared[2]['_plan']
    check(plan['valid'], plan['reason'] or '没有可用的组合')
    failures = []
    for item in plan['candidates']:
        if not item['valid'] or not item['eligible']:
            continue
        try:
            result = build_candidate(prepared,item)
        except planner.PARSE_ERRORS as exc:
            failures.append(f"身体 {item['body']} / 头部 {item['head']} · {exc}")
            if '_stock' in prepared[2] and item.get('groups'):
                failures.append('可用 --body 指定完整护甲并加 --selected-only 单独转换。')
                break
            continue
        plan.update(body=item['body'],head=item['head'],auto_scale=item['scale'])
        if failures:
            plan['warnings'].append('以下方案的网格检查失败，已改用下一个通过的方案。'+' | '.join(failures))
        return result
    raise ValueError('网格检查失败。'+' | '.join(failures))


def build_candidate(prepared,item):
    source,r,m,ph = prepared
    plan = m['_plan']
    body,head = item['body'],item['head']
    chosen, menu = m['_projections'][body,head]
    targets = dict.fromkeys(chosen.values())
    for group in menu:
        for option in group['options']:
            targets.update(dict.fromkeys(option['routes'].values()))
    targets.pop('hidden', None)
    decisions = {}
    components,meta = mesh.build_components(
        r, m, ph if plan['physics'] else {}, targets, item['scale'], material_report=decisions)
    if '_stock' in m:
        ordinary.check_coverage(m['model'],ordinary.looks(plan,body,head,menu),meta.pop('_weighted'))
        ordinary.share_meshes(components,meta)
    check(all(fid=='hidden' or fid in components for g in menu for o in g['options'] for fid in o['routes'].values()),
          '存在未打包的差分模型')
    for fid,unit in components.items():
        for pos,*_ in unit['parts']:
            check(abs(pos[:,:2]).max()<=141 and -60<=pos[:,2].min() and pos[:,2].max()<=250,
                  f'部件 {fid} 超出模板范围，请检查坐标或减小 --scale')
    return components,meta,decisions,chosen,menu


def progress(args, message):
    callback = getattr(args,'progress',None)
    if callback:
        callback(message)
    elif not getattr(args,'json',False):
        print(message, flush=True)


def publish(staged, dest, force):
    """Only publish a completed ZIP, never replace an unapproved existing file."""
    if force:
        staged.replace(dest)
    elif os.name == 'nt':
        staged.rename(dest)
    else:
        try:
            os.link(staged, dest)
        except OSError as exc:
            if exc.errno not in (errno.EPERM, errno.EOPNOTSUPP, errno.ENOSYS):
                raise
            # Filesystems like exFAT lack hard links. Keep no-clobber semantics.
            with staged.open('rb') as src:
                dst = dest.open('xb')
                try:
                    with dst:
                        shutil.copyfileobj(src, dst)
                except BaseException:
                    dest.unlink(missing_ok=True)
                    raise


def select_runtime(args):
    mode = getattr(args, 'game_runtime', None)
    if mode == 'lua' or (args.solver and mode is None):
        return None
    check(not args.solver, '--solver 仅适用于 Lua 游戏运行时')
    dll = native_runtime()
    if mode == 'native':
        check(dll is not None, '缺少 IASPalNative.dll，请先构建原生游戏运行时')
    return dll


def write_runtime(manager, skin_root, meta, args, dll):
    manager.mkdir(parents=True)
    skin_root.mkdir(parents=True)
    (manager/'enabled.txt').touch()
    if dll is not None:
        dlls = manager/'dlls'
        dlls.mkdir()
        shutil.copyfile(dll, dlls/'main.dll')
        for name in ('LICENSE-nlohmann-json.txt', 'LICENSE-Lua.txt'):
            shutil.copyfile(RUNTIME / name, manager / name)
        descriptor = json.dumps(dict(meta, schema=1), ensure_ascii=False,
                                allow_nan=False, separators=(',', ':'))
        (skin_root/'avatar.json').write_text(descriptor+'\n', encoding='utf-8', newline='\n')
        return

    scripts = manager/'Scripts'
    skin_scripts = skin_root/'Scripts'
    scripts.mkdir()
    skin_scripts.mkdir()
    (skin_scripts/'avatar.lua').write_text('return '+literal(meta)+'\n', encoding='utf-8', newline='\n')
    # Each skin registers its own descriptor without replacing another skin.
    (skin_scripts/'main.lua').write_text(
        "local p='Mods/"+skin_root.name+"/Scripts/avatar.lua'\n"+
        "local old=ModRef:GetSharedVariable('IASPalSkinPaths')\n"+
        "old=type(old)=='string' and old or ''\n"+
        "local exists=false\n"+
        "for item in old:gmatch('[^|]+') do if item==p then exists=true end end\n"+
        "if not exists then ModRef:SetSharedVariable('IASPalSkinPaths',old..(old=='' and '' or '|')..p) end\n"+
        "print('[IASPal] registered skin '..tostring(p)..'\\n')\n",
        encoding='utf-8', newline='\n')
    (skin_root/'enabled.txt').touch()
    if meta['profiles']:
        fallback = RUNTIME/'ias_solver.lua'
        if args.solver:
            code=solver(args.solver)
        else:
            check(fallback.is_file(),'缺少内置求解器，请检查安装或通过 --solver 指定 IAS 2.2.1 源码包')
            code=fallback.read_text(encoding='utf-8')
        (scripts/'ias_solver.lua').write_text(code, encoding='utf-8', newline='\n')
        for file in physics_files():
            shutil.copyfile(file, scripts/file.name)
    for name in ('main.lua','ias_window.lua'):
        shutil.copyfile(RUNTIME/name, scripts/name)


def build(args,work,prepared=None):
    prepared = prepared or prepare(args.input,work,getattr(args,'profile',None),getattr(args,'materials',None),getattr(args,'face',None))
    prepared = settings(prepared,args)
    source,r,m,ph = prepared
    plan = m['_plan']
    body,head = plan['body'],plan['head']
    if args.list:
        return inspection(prepared)
    dry = getattr(args,'check',False)
    dest = args.output or args.input.with_name(args.input.stem+'-Palworld.zip')
    if not dry:
        for protected in (args.input,getattr(args,'profile',None),args.solver,m.get('_material_pack'),m.get('_face_pack')):
            check(not protected or dest.resolve()!=protected.resolve(), '输出不能覆盖输入文件或配置')
        check(dest.suffix.lower()=='.zip','请使用 .zip 后缀')
        check(args.force or not dest.exists(),f'{dest} 已存在，指定新文件名或添加 --force')
        dll = select_runtime(args)
    progress(args, f"{m['model']['name']}    身体 {body} / 头部 {head}    正在校验网格、骨架与差分…")
    components,meta,decisions,chosen,domains = load_mesh(prepared)
    body,head = plan['body'],plan['head']
    _, initial = planner.project(m,body,head)
    selected_options = {g['id']:g['default'] for gs in initial.values() for g in gs}
    if '_stock' in m:
        selected_options.update({g['id']:g['default'] for g in domains})
    all_parts=[part for fid in sorted(components) for part in components[fid]['parts']]
    sections=sum(c['sections'] for c in components.values())
    signatures=json.dumps([chosen,domains,sorted(components),meta,
                           [row[-1] for row in all_parts]],sort_keys=True).encode()
    h=hashlib.sha256(signatures)
    h.update(m['model']['name'].encode())
    # Two colourways can reuse every Unit and texture ID. Include the actual
    # source data and UVs so their component folders can coexist in game.
    for key in sorted({v for row in decisions.values() for v in row['textures'].values() if v}):
        item = r['texture',key]
        h.update(item.data[192:340])
        with item.gpu.open('rb') as f:
            f.seek(item.offset)
            left = item.length
            while left:
                buf = f.read(min(left,1024**2))
                check(buf, f'贴图 {key} 的数据不完整')
                h.update(buf)
                left -= len(buf)
    for pos,tan,uv,weights,tri,_ in all_parts:
        h.update(tan.tobytes())
        h.update(uv.tobytes())
        h.update(weights.tobytes())
        h.update(pos.tobytes())
        h.update(tri.tobytes())
    directory='IAS'+h.hexdigest()[:8]
    warnings = list(plan['warnings'])
    warnings.extend(dict.fromkeys(w for d in decisions.values() for w in d['warnings']))
    effects = Counter(d['effect']['kind'] for d in decisions.values())
    warnings.append('仅转换已识别的 HD2 原版材质。使用帕鲁预编译效果和 UV0，最高 2048。')
    geometry = meta['geometry']
    if geometry.get('embedded_markers'):
        warnings.append(f"去掉 {geometry['embedded_markers']} 个独立的零权重亚毫米占位三角形。")
    if geometry.get('normalized_vertices'):
        warnings.append(f"已归一化 {geometry['normalized_vertices']} 个权重总和偏差 1% 至 2% 的顶点。")
    if geometry['reduced_vertices']:
        warnings.append(f"有 {geometry['reduced_vertices']} 个顶点保留四个最强骨权重，最大舍弃比例 {geometry['max_dropped_weight']:.2%}。")
    if meta.get('followers'):
        warnings.append('部分部件超过单网格容量，已拆分并保留统一的差分和物理控制。')
    if any(d['mode']=='Advanced' for d in decisions.values()):
        warnings.append('Advanced 使用 Nar.RG 法线，Nar.A 粗糙度、Nar.B 环境遮蔽和 IlluminateData.R 金属度为估算。')
    if plan['selected_only']:
        warnings.append('仅导出当前组合，游戏内无法切换差分。')
    if not plan['physics'] and ph:
        warnings.append('按设置关闭附加骨物理。')
    report=dict(name=m['model']['name'],rig=m['rig'],author=m['author'],version=m['version'],
                asset_folder=directory,units=chosen,scale=meta['scale'],bones=len(meta['bones']),
                vertices=sum(len(p[0]) for p in all_parts),triangles=sum(len(p[4]) for p in all_parts),
                sections=sections,materials=len(all_parts),chains=sum(len(p['definition']['chains'])
                for p in meta['profiles']),physics_profiles=len(meta['profiles']),warnings=warnings,
                body=body,head=head,variants=sum('owner' not in c for c in components.values()),
                render_components=len(components)-len(meta.get('shared_meshes',{})),geometry=geometry,groups=len(domains),
                effects=dict(effects),material_map=decisions,
                options=selected_options, selected_only=plan['selected_only'], features=features(m),
                overrides={k:v for k,v in m['_profile'].items() if k in ('unit_map','bone_map','materials','omit_units') and v})
    if m.get('_faces') and not set(m['_faces']).intersection(components):
        warnings.append('当前选择未包含表情包匹配的头部。请核对头部方案和差分。')
    if meta.get('expressions'):
        spec=meta['expressions']
        report['expressions']=dict(channels=[c['id'] for c in spec['channels']],
                                   blink=spec['blink'],units=list(spec['units']),
                                   stock_materials=m.get('_native_aliases',{}))
        if 'max_morph_error_mm' in geometry:
            warnings.append(f"形态键使用辅助骨骼，单通道顶点最大近似误差 {geometry['max_morph_error_mm']:.3f} mm（原骨架）。法线沿用绑定网格。")
    if meta['profiles']:
        report['garment_rules'] = sum(len(p['definition']['rules']) for p in meta['profiles'])
        report['dynamic_colliders'] = sum(len(p['definition'].get('dynamic',[])) for p in meta['profiles'])
        report['physics_hz'] = sorted({round(1/p['definition'].get('fixed_dt',1/60),4)
                                       for p in meta['profiles']})
    if '_stock' in m:
        eq = m['model']['equipment']
        shared = meta.get('shared_meshes',{})
        looks = ordinary.looks(plan,body,head,domains)
        appearances = {frozenset(shared.get(f,f) for f in c['visible']) for c in looks}
        if len(appearances)<len(looks):
            warnings.append(f"原包的 {len(looks)} 个护甲与体型组合共用 {len(appearances)} 套网格与材质。")
        report['equipment'] = dict(body=eq['body'][body], head=eq['head'].get(head),
                                   build=stock_rigs.source_info()['build'], unmatched=m['model']['unmatched'],
                                   shared_meshes=shared, unique_meshes=len(components)-len(shared),
                                   looks=looks, unique_appearances=len(appearances))
    if 'render_count' in meta:
        report['render_bones'] = meta['render_count']
        report['simulation_only_bones'] = report['bones']-report['render_bones']
        warnings.append(f"网格使用 {report['render_bones']} 根骨骼，另有 {report['simulation_only_bones']} 根未蒙皮辅助骨仅在脚本中计算。")
    if 'palettes' in meta:
        report['palette_sizes'] = list(map(len,meta['palettes']))
        warnings.append(f"角色分为 {len(meta['palettes'])} 套局部骨架，共用同一个动作和物理解算结果。请在游戏内检查部件接缝。")
    progress(args,f"{report['bones']} 根骨骼，{report['groups']} 组差分，{report['chains']} 条物理链")
    if dry:
        return report
    if dll is not None and meta['profiles']:
        warnings.append('若附加骨物理未能绑定，可在游戏的 UE4SS.log 中查看原因。')
    meta.update(skin=dict(id=m['model'].get('id',directory),name=m['model']['name'],
                          author=m.get('author',''),body=body,head=head),
                chosen=chosen,options=domains,gripData=m.get('authorGrips'),
                gaitData=m.get('GAIT_RIG'))
    progress(args,'正在转换贴图、合并材质并生成帕鲁资源…')
    assets=cooked.generate(r,all_parts,meta,directory,components)
    report['files']=len(assets)
    progress(args,'正在写入 PAK 和衣橱配置…')
    install=work/'install'
    mods=install/'Pal/Binaries/Win64/ue4ss/Mods'
    manager=mods/'IASPal'
    skin_root=mods/f'IASPal_{directory}'
    write_runtime(manager,skin_root,meta,args,dll)
    report['game_runtime'] = 'native' if dll is not None else 'lua'
    package=install/f'Pal/Content/Paks/~mods/IASPal_{directory}.pak'
    package.parent.mkdir(parents=True)
    pak.write(package,assets)
    pak.write(package.with_name('IASPalUI.pak'),{
        'IASPalUI/'+name:(ASSETS/'ui'/name).read_bytes()
        for name in ('WBP_IASPal.uasset','WBP_IASPal.uexp')})
    with package.open('rb') as f:
        report['pak_sha256']=hashlib.file_digest(f,'sha256').hexdigest()
    for filename in ['credits.json','manifest.json']:
        path=next((p for p in m['_metadata_root'].iterdir() if p.name.casefold()==filename and p.is_file()),None)
        if path and not path.is_symlink() and path.stat().st_size<65536:
            try:
                report[filename]=json.loads(path.read_text(encoding='utf-8-sig'))
            except (UnicodeError, ValueError):
                warnings.append(f'{filename} 无法解析，原文件仍保留在输入包中。')
    (skin_root/'IASPal-report.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8',newline='\n')
    (manager/'INSTALL.txt').write_text((DOCS/'INSTALL.txt').read_text(encoding='utf-8'),encoding='utf-8',newline='\n')
    dest.parent.mkdir(exist_ok=True,parents=True)
    with tempfile.NamedTemporaryFile(dir=dest.parent,delete=False) as tmp:
        staged=Path(tmp.name)
    try:
        progress(args,'正在压缩安装包并校验文件…')
        with zipfile.ZipFile(staged,'w',zipfile.ZIP_DEFLATED,compresslevel=2) as z:
            for file in sorted(install.rglob('*'),key=lambda p:p.relative_to(install).as_posix()):
                if file.is_file():
                    # Canonical names, timestamps, permissions and line endings on both systems.
                    info=zipfile.ZipInfo(file.relative_to(install).as_posix())
                    info.create_system=3
                    info.external_attr=0o100644 << 16
                    info.compress_type=zipfile.ZIP_DEFLATED
                    with file.open('rb') as src, z.open(info,'w') as dst:
                        shutil.copyfileobj(src,dst)
        with zipfile.ZipFile(staged) as z:
            check(not z.testzip(),'安装 ZIP 校验失败')
        publish(staged,dest,args.force)
    finally:
        staged.unlink(missing_ok=True)
    report['output']=str(dest.resolve())
    return report

def display(data,args):
    if args.json:
        print(json.dumps(data,ensure_ascii=False,indent=2,allow_nan=False))
    elif args.stock_rigs:
        print(f'HD2 原版骨架库校验通过，BuildID {data["build"]}')
        print(f'Avatar 共 {data["avatar_nodes"]} 个节点，标准骨架含 {data["standard_channels"]} 个关节')
        counts = data['summary']
        for key, label in (('body', '身体'), ('helmet', '头盔'), ('avatar', 'Avatar')):
            print(f'{label}引用 {counts[key+"_found"]}/{counts[key+"_requested"]}')
        if data['matches_registry'] is False:
            print(f'装备登记表版本有差异，已采集的 {data["matched_equipment"]} 条装备引用均与 SDK 摘要相符。')
        for row in data['missing']:
            print(f'缺少 {row["name"]}  {row["archive"]}/{row["unit"]}')
    elif args.list:
        plan = data['plan']
        print(data['name'],data['rig'],data['author'])
        for row in plan['candidates']:
            mark = ' *' if (row['body'],row['head'])==(plan['body'],plan['head']) else ''
            note = '通过初检' if row['valid'] else row['reason']
            print(f"身体 {row['body']} / 头部 {row['head']}{mark}    {note}")
            if row.get('effects'):
                print('  材质效果', '  '.join(f'{k} {v}' for k,v in row['effects'].items()))
        for g in planner.groups(data['model']):
            choices = ' / '.join(('*' if opt['id']==g['default'] else '')+opt['label'] for opt in g['options'])
            print(f"{g['label']} [{g['id']}]    {choices}")
        for warning in plan['warnings']:
            print('提示',warning)
    else:
        print('材质效果', '  '.join(f'{k} {v}' for k,v in data['effects'].items()))
        for warning in data.get('warnings',[]):
            print('提示',warning)
        print('网格检查通过' if args.check else '完成 '+data['output'])


def main(argv=None):
    parser=argparse.ArgumentParser(description='IASPal · 将 HD2 普通护甲替换包或 IAS 2.x 人物包转换为幻兽帕鲁安装 ZIP。仅支持 HD2 原版材质，含自定义 Shader 的包将被拒绝。无参数启动窗口。')
    parser.add_argument('input',type=Path,nargs='?',help='人物包 .7z、.zip、.patch_N 主文件或已解压的目录')
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--gui',action='store_true',help='打开图形界面，可预载人物包和 --profile')
    mode.add_argument('--list',action='store_true',help='预检所有方案并列出差分，不写安装包')
    mode.add_argument('--check',action='store_true',help='验证所选方案的网格、骨架、差分与材质绑定，不烘焙贴图')
    mode.add_argument('--stock-rigs',action='store_true',help='校验内置 HD2 骨架库并显示覆盖率，无需输入人物包')
    parser.add_argument('-o','--output',type=Path,help='安装 ZIP 的输出位置')
    parser.add_argument('--face',type=Path,help='独立的 HD2FF FaceProfile 表情补丁包')
    parser.add_argument('--materials',type=Path,help='补充作者独立的材质包，接受 .zip、.7z 或目录')
    parser.add_argument('--profile',type=Path,help='使用 UTF-8 JSON 修复配置')
    parser.add_argument('--body',help='身体方案 ID。普通护甲以此为初始套装，配合 --selected-only 可只导出这一套')
    parser.add_argument('--head',help='头部方案 ID。普通护甲默认匹配配套头盔')
    parser.add_argument('--option',action='append',default=[],metavar='PART=VALUE',help='指定初始差分，支持名称或 ID，可重复')
    parser.add_argument('--scale',type=float,help='指定比例，默认按双腿绑定姿态匹配')
    parser.add_argument('--no-physics',action='store_true',default=None,help='不导出附加骨物理')
    parser.add_argument('--selected-only',action='store_true',default=None,help='只导出当前部件，不带可切换差分')
    parser.add_argument('--solver',type=Path,help='指定适配的本地 IAS 物理源码 ZIP')
    parser.add_argument('--game-runtime', choices=('native','lua'),
                        help='发行版默认使用 native。lua 用于兼容，源码缺少原生模块时自动使用 lua。')
    parser.add_argument('--force',action='store_true',help='允许替换已存在的输出 ZIP')
    parser.add_argument('--json',action='store_true',help='标准输出只写一个 JSON 对象，--list 时包含诊断与 template')
    argv = sys.argv[1:] if argv is None else argv
    args=parser.parse_args(argv)
    if args.gui or not argv:
        if any((args.output,args.list,args.check,args.option,args.body,args.head,args.scale is not None,
                args.no_physics,args.selected_only,args.force,args.solver,args.json,args.game_runtime)):
            parser.error('图形界面可接受人物包路径、--profile、--materials 和 --face')
        from window import run
        return run(prepare,build,source=args.input,profile=args.profile,materials=args.materials,face=args.face)
    if args.stock_rigs:
        if (args.input is not None or args.face is not None or args.materials is not None or args.profile is not None
                or args.output is not None or args.body is not None or args.head is not None
                or args.option or args.scale is not None or args.no_physics or args.selected_only
                or args.solver or args.force or args.game_runtime):
            parser.error('--stock-rigs 仅接受 --json，无需输入人物包')
    elif not args.input:
        parser.error('请指定人物包或使用 --gui')
    if (args.list or args.check) and (args.output or args.force or args.solver or args.game_runtime):
        parser.error('检查模式不生成安装包，不接受 --output、--force、--solver 或 --game-runtime')
    try:
        if args.stock_rigs:
            data = rig_diagnostic()
        else:
            with tempfile.TemporaryDirectory(prefix='iaspal-') as tmp:
                data = build(args,Path(tmp))
        display(data,args)
    except Exception as exc:
        if args.json:
            error = dict(error=str(exc),type=type(exc).__name__)
            if isinstance(exc,CustomShaderError):
                error['resource'] = exc.resource
            print(json.dumps(error,ensure_ascii=False))
        else:
            print(f'转换失败 [{type(exc).__name__}] {exc}',file=sys.stderr)
        return 1
    return 0


if __name__=='__main__':
    raise SystemExit(main())
