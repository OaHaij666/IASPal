"""Package the two completed builds and verify the distributed files."""
import argparse
import gzip
import hashlib
import os
from pathlib import Path
import shutil
import tarfile
import tempfile
import zipfile

ROOT = Path(__file__).resolve().parents[1]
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


def verify_runtime(native_preview=False):
    from PyInstaller.archive.readers import CArchiveReader

    linux = CArchiveReader(str(DIST / LINUX / 'IASPal'))
    windows = DIST / WINDOWS / '_internal'
    files = ['main.lua', 'ias_window.lua', 'ias_solver.lua']
    native = 'IASPalNative.dll'
    physics = 'ias_physics.dll'
    has_native = (ROOT / 'runtime' / native).is_file()
    if native_preview and not has_native:
        raise FileNotFoundError('Build and install IASPalNative.dll before packaging a native preview')
    if has_native and not native_preview:
        raise ValueError('Native runtime is experimental. Use --native-preview when packaging a preview for testing')
    if (ROOT / 'runtime' / physics).is_file():
        files.extend((physics, 'LICENSE-Lua.txt'))
    elif not has_native:
        raise FileNotFoundError('Build and install the IASPal game runtime before release (docs/BUILD.md)')
    if has_native:
        files.extend((native, 'LICENSE-nlohmann-json.txt'))
    elif f'runtime/{native}' in linux.toc or (windows / 'runtime' / native).exists():
        raise ValueError('Found a bundled IASPalNative.dll without the matching build output')
    for name in files:
        path = f'runtime/{name}'
        expected = (ROOT / path).read_bytes()
        if path not in linux.toc or linux.extract(path) != expected:
            raise ValueError(f'outdated Linux manager file {name}')
        if not (windows / path).is_file() or (windows / path).read_bytes() != expected:
            raise ValueError(f'outdated Windows manager file {name}')


def pack_skill(staging):
    """Use the same documentation as the CLI, without requiring a source checkout."""
    source = ROOT / 'skills' / 'iaspal-repair'
    dest = staging / 'iaspal-repair.zip'
    entry = (source / 'SKILL.md').read_text(encoding='utf-8')
    files = {'SKILL.md': entry.replace('../../docs/', 'references/').encode(),
             'references/cases.md': (source / 'references/cases.md').read_bytes(),
             'references/troubleshooting.md': (source / 'references/troubleshooting.md').read_bytes()}
    files.update({'references/' + name: (HERE / name).read_bytes() for name in DOCS})
    with zipfile.ZipFile(dest, 'w') as out:
        for path, data in files.items():
            out.writestr(zipfile.ZipInfo(source.name + '/' + path), data, compress_type=zipfile.ZIP_DEFLATED)
    with zipfile.ZipFile(dest) as src:
        if src.testzip() or any(src.read(source.name + '/' + k) != v for k, v in files.items()):
            raise ValueError('skill verification failed')
    return dest


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--native-preview', action='store_true',
                        help='Package converters with the experimental C++ module for local testing')
    args = parser.parse_args(argv)
    verify_runtime(args.native_preview)
    with tempfile.TemporaryDirectory(dir=DIST) as tmp:
        builds=pack_linux(Path(tmp)),pack_windows(Path(tmp)),pack_skill(Path(tmp))
        checks=Path(tmp)/'SHA256SUMS.txt'
        checks.write_text(''.join(f'{digest(f)}  {f.name}\n' for f in builds),
                          encoding='ascii',newline='\n')
        print(checks.read_text())
        for f in (*builds,checks):
            os.replace(f,DIST/f.name)


if __name__=='__main__':
    main()
