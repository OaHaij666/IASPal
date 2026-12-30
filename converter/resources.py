"""Source tree and PyInstaller bundles share the same resource layout."""
from pathlib import Path
import sys

ROOT = Path(sys._MEIPASS) if getattr(sys, 'frozen', False) else Path(__file__).resolve().parents[1]
ASSETS = ROOT / 'assets'
TEMPLATES = ASSETS / 'templates' / 'templates.zip'
RUNTIME = ROOT / 'runtime'
DOCS = ROOT / 'docs'


def native_runtime():
    """Return the optional UE4SS C++ mod built for the Windows game process."""
    dll = RUNTIME / 'IASPalNative.dll'
    if not dll.is_file():
        return None
    data = dll.read_bytes()
    pe = int.from_bytes(data[60:64], 'little')
    if not (data.startswith(b'MZ') and data[pe:pe+6] == b'PE\0\0\x64\x86'
            and all(name + b'\0' in data for name in (b'start_mod', b'uninstall_mod'))):
        raise ValueError(f'Expected a Windows x64 UE4SS C++ module: {dll}')
    return dll


def physics_files():
    """The game is a Windows x64 process on both native Windows and Proton."""
    dll = RUNTIME / 'ias_physics.dll'
    if not dll.is_file():
        return ()
    data = dll.read_bytes()
    pe = int.from_bytes(data[60:64], 'little')
    if not (data.startswith(b'MZ') and data[pe:pe+6] == b'PE\0\0\x64\x86'
            and b'luaopen_ias_physics\0' in data):
        raise ValueError(f'Expected a Windows x64 IASPal physics module: {dll}')
    return dll, RUNTIME / 'LICENSE-Lua.txt'


def bundle_data():
    files = [DOCS / 'INSTALL.txt', RUNTIME / 'main.lua', RUNTIME / 'ias_window.lua',
             ASSETS / 'ui' / 'WBP_IASPal.uasset', ASSETS / 'ui' / 'WBP_IASPal.uexp',
             TEMPLATES, ASSETS / 'icons' / 'iaspal.png',
             ASSETS / 'data' / 'hd2_stock_rigs.json.zlib',
             ASSETS / 'data' / 'hd2_stock_rigs.meta.json']
    legacy_physics = physics_files()
    files.extend(legacy_physics)
    native = native_runtime()
    if native is not None:
        files.extend((native, RUNTIME / 'LICENSE-nlohmann-json.txt'))
        if not legacy_physics:
            files.append(RUNTIME / 'LICENSE-Lua.txt')
    return [(str(f), str(f.parent.relative_to(ROOT))) for f in files]
