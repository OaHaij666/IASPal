"""Prepare the EFS cook project or freeze its Windows material exports."""
import argparse
from pathlib import Path
import re
import shutil
import sys
import tempfile

from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
PACKAGE = ROOT / 'assets' / 'efs' / 'IASPalEFS.pak'
ASSETS = ('M_Face', 'T_WhiteData')


def prepare(work):
    project = work / 'Probe'
    config = project / 'Config'
    config.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(HERE / 'Pal.uproject', project / 'Pal.uproject')
    (config / 'DefaultGame.ini').write_text(
        (HERE / 'DefaultGame.ini').read_text(encoding='ascii').replace('bCookAll=True', 'bCookAll=False') +
        'bShareMaterialShaderCode=False\nbSharedMaterialNativeLibraries=False\n', encoding='ascii')
    (config / 'DefaultEngine.ini').write_text(
        '[/Script/WindowsTargetPlatform.WindowsTargetSettings]\n'
        'DefaultGraphicsRHI=DefaultGraphicsRHI_DX11\n'
        '!D3D11TargetedShaderFormats=ClearArray\n+D3D11TargetedShaderFormats=PCD3D_SM5\n'
        '!D3D12TargetedShaderFormats=ClearArray\n+D3D12TargetedShaderFormats=PCD3D_SM5\n'
        '+D3D12TargetedShaderFormats=PCD3D_SM6\n', encoding='ascii')
    Image.new('RGB', (4, 4), 'white').save(work / 'White.png')
    for name in ('efs.py', 'efs_face.hlsl'):
        shutil.copyfile(HERE / name, work / name)


def collect(work):
    sys.path.insert(0, str(ROOT / 'converter'))
    import pak

    saved = work / 'Probe' / 'Saved'
    log = (saved / 'Logs' / 'Pal.log').read_text(encoding='utf-8-sig', errors='replace')
    if ('LogCook: Display: Done!' not in log or
            re.search(r'Failed to compile Material /Game/IASPalEFS/|valid ShaderMap! Shadermap pointer is null', log)):
        raise ValueError('The Windows cook did not produce valid shader maps. Check Saved/Logs/Pal.log.')
    cooked = saved / 'Cooked' / 'Windows' / 'Pal' / 'Content' / 'IASPalEFS'
    assets = {f'IASPalEFS/{name}{ext}': (cooked / f'{name}{ext}').read_bytes()
              for name in ASSETS for ext in ('.uasset', '.uexp')}
    for name, data in assets.items():
        if not data:
            raise ValueError(f'Empty cooked export: {name}')
    PACKAGE.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=PACKAGE.parent) as temp:
        staged = Path(temp) / PACKAGE.name
        pak.write(staged, assets)
        staged.replace(PACKAGE)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('stage', choices=('prepare', 'packages', 'collect'))
    parser.add_argument('work', type=Path, nargs='?')
    args = parser.parse_args()
    if args.stage == 'packages':
        print('-package=' + '+'.join(f'/Game/IASPalEFS/{name}' for name in ASSETS))
    else:
        if args.work is None:
            parser.error('specify the working directory')
        {'prepare': prepare, 'collect': collect}[args.stage](args.work)
