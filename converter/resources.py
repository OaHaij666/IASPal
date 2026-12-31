"""Source tree and PyInstaller bundles share the same resource layout."""
from pathlib import Path
import sys

ROOT = Path(sys._MEIPASS) if getattr(sys, 'frozen', False) else Path(__file__).resolve().parents[1]
ASSETS = ROOT / 'assets'
TEMPLATES = ASSETS / 'templates' / 'templates.zip'
EFS_PAK = ASSETS / 'efs' / 'IASPalEFS.pak'
RUNTIME = ROOT / 'runtime'
DOCS = ROOT / 'docs'
RUNTIME_LICENSE = 'LICENSE-nlohmann-json.txt'


def native_runtime():
    """Return the required Win64 UE4SS C++ mod for both Windows and Proton."""
    dll = RUNTIME / 'IASPalNative.dll'
    if not dll.is_file():
        raise FileNotFoundError('缺少 IASPalNative.dll，请先构建原生游戏运行时（见 docs/BUILD.md）')
    data = dll.read_bytes()
    pe = int.from_bytes(data[60:64], 'little')
    if not (data.startswith(b'MZ') and data[pe:pe+6] == b'PE\0\0\x64\x86'
            and all(name+b'\0' in data for name in (b'start_mod', b'uninstall_mod'))):
        raise ValueError(f'Expected a Windows x64 UE4SS C++ module: {dll}')
    if b'iaspal_runtime_abi\0' not in data:
        raise ValueError(f'IASPalNative.dll 版本过旧，请重新构建或安装 C++ 运行时：{dll}')
    if b'$LuaVersion: Lua' in data or b'@ias_solver.lua\0' in data:
        raise ValueError(f'IASPalNative.dll 包含旧版 Lua 求解器，请重新构建 C++ 运行时：{dll}')
    return dll


def bundle_data():
    files = [DOCS / 'INSTALL.txt', native_runtime(), RUNTIME / RUNTIME_LICENSE,
             ASSETS / 'ui' / 'WBP_IASPal.uasset', ASSETS / 'ui' / 'WBP_IASPal.uexp',
             TEMPLATES, EFS_PAK, ASSETS / 'icons' / 'iaspal.png',
             ASSETS / 'data' / 'hd2_stock_rigs.json.zlib',
             ASSETS / 'data' / 'hd2_stock_rigs.meta.json']
    return [(str(f), str(f.parent.relative_to(ROOT))) for f in files]
