"""Package the two completed builds and verify the distributed files."""
import gzip
import hashlib
import os
from pathlib import Path
import shutil
import tarfile
import tempfile
import zipfile

import sys
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'converter'))
HERE = ROOT / 'docs'
DIST = ROOT / 'dist'
DOCS = ('README.md','ALGORITHM.md','INSTALL.txt')
LINUX = 'linux-x64'
WINDOWS = 'windows-x64'


def digest(file):
    with file.open('rb') as f:
        return hashlib.file_digest(f,'sha256').hexdigest()


def members(platform):
    root = DIST/platform
    required = (['IASPal','IASPal-cli'] if platform==LINUX else
                ['IASPal.exe','IASPal-cli.exe','_internal/assets/data/hd2_stock_rigs.json.zlib',
                 '_internal/assets/data/hd2_stock_rigs.meta.json',
                 '_internal/runtime/ias_solver.lua',
                 '_internal/runtime/main.lua','_internal/assets/templates/templates.zip','_internal/python312.dll'])
    for name in required:
        if not (root/name).is_file():
            raise FileNotFoundError(root/name)
    for name in DOCS:
        shutil.copyfile(HERE/name,root/name)
    allowed = set(required) | set(DOCS)
    paths = []
    for f in sorted(root.rglob('*')):
        if f.is_symlink():
            raise ValueError(f'Unexpected symlink {f}')
        if f.is_file():
            rel = f.relative_to(root)
            if str(rel) not in allowed and not (platform==WINDOWS and rel.parts[0]=='_internal'):
                raise ValueError(f'Unexpected file {f}')
            paths.append((f,'IASPal-'+platform+'/'+rel.as_posix()))
    return paths


def pack_linux(staging):
    target = staging/('IASPal-'+LINUX+'.tar.gz')
    files = members(LINUX)
    with target.open('wb') as dest, gzip.GzipFile(fileobj=dest,filename='',mode='wb',mtime=0) as stream:
        with tarfile.open(fileobj=stream,mode='w') as out:
            for f,name in files:
                row = tarfile.TarInfo(name)
                row.size = f.stat().st_size
                row.mode = 0o755 if f.name in ('IASPal','IASPal-cli') else 0o644
                with f.open('rb') as src:
                    out.addfile(row,src)
    with tarfile.open(target) as src:
        if src.getnames()!=[name for f,name in files]:
            raise ValueError('Linux file list mismatch')
        for f,name in files:
            with src.extractfile(name) as stream:
                if hashlib.file_digest(stream,'sha256').hexdigest()!=digest(f):
                    raise ValueError(name)
    return target


def pack_windows(staging):
    target = staging/('IASPal-'+WINDOWS+'.zip')
    files = members(WINDOWS)
    with zipfile.ZipFile(target,'w') as out:
        for f,name in files:
            info = zipfile.ZipInfo(name)
            info.create_system = 0
            info.external_attr = 0x20
            out.writestr(info, f.read_bytes(), compress_type=zipfile.ZIP_DEFLATED, compresslevel=6)
    with zipfile.ZipFile(target) as src:
        if src.namelist()!=[name for f,name in files]:
            raise ValueError('Windows file list mismatch')
        for f,name in files:
            with src.open(name) as stream:
                if hashlib.file_digest(stream,'sha256').hexdigest()!=digest(f):
                    raise ValueError(name)
    return target


def pack_runtime(staging):
    """Patch a shared manager without replacing any character or its PAK."""
    import pak
    internal = DIST/WINDOWS/'_internal'
    root = 'Pal/Binaries/Win64/ue4ss/Mods/IASPal/'
    scripts = {}
    for name in ('main.lua','ias_window.lua','ias_solver.lua'):
        data = (internal/"runtime"/name).read_bytes()
        if name=='ias_solver.lua':
            if b'function Solver.bindProfile(' not in data:
                raise ValueError('outdated solver in Windows build')
        elif data != (ROOT/"runtime"/name).read_bytes():
            raise ValueError(f'outdated manager file {name}')
        scripts[root+'Scripts/'+name] = data
    ui=staging/'IASPalUI.pak'
    pak.write(ui,{'IASPalUI/'+name:(ROOT/"assets/ui"/name).read_bytes()
                  for name in ('WBP_IASPal.uasset','WBP_IASPal.uexp')})
    scripts['Pal/Content/Paks/~mods/IASPalUI.pak']=ui.read_bytes()
    scripts[root+'INSTALL.txt']=(HERE/'INSTALL.txt').read_bytes()
    dest=staging/'IASPal-runtime-update.zip'
    with zipfile.ZipFile(dest,'w') as out:
        for path,data in scripts.items():
            out.writestr(zipfile.ZipInfo(path), data, compress_type=zipfile.ZIP_DEFLATED)
    with zipfile.ZipFile(dest) as src:
        if src.testzip() or any(src.read(k)!=v for k,v in scripts.items()):
            raise ValueError('runtime patch verification failed')
    return dest


def pack_skill(staging):
    """Use the same documentation as the CLI, without requiring a source checkout."""
    source = ROOT / 'skills' / 'iaspal-repair'
    dest = staging / 'iaspal-repair.zip'
    entry = (source / 'SKILL.md').read_text(encoding='utf-8')
    files = {'SKILL.md': entry.replace('../../docs/', 'references/').encode(),
             'references/cases.md': (source / 'references/cases.md').read_bytes()}
    files.update({'references/' + name: (HERE / name).read_bytes() for name in DOCS})
    with zipfile.ZipFile(dest, 'w') as out:
        for path, data in files.items():
            out.writestr(zipfile.ZipInfo(source.name + '/' + path), data, compress_type=zipfile.ZIP_DEFLATED)
    with zipfile.ZipFile(dest) as src:
        if src.testzip() or any(src.read(source.name + '/' + k) != v for k, v in files.items()):
            raise ValueError('skill verification failed')
    return dest


def main():
    with tempfile.TemporaryDirectory(dir=DIST) as tmp:
        builds=pack_linux(Path(tmp)),pack_windows(Path(tmp)),pack_runtime(Path(tmp)),pack_skill(Path(tmp))
        checks=Path(tmp)/'SHA256SUMS.txt'
        checks.write_text(''.join(f'{digest(f)}  {f.name}\n' for f in builds),
                          encoding='ascii',newline='\n')
        print(checks.read_text())
        for f in (*builds,checks):
            os.replace(f,DIST/f.name)


if __name__=='__main__':
    main()
