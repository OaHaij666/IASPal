"""Source tree and PyInstaller bundles share the same resource layout."""
from pathlib import Path
import sys

ROOT = Path(sys._MEIPASS) if getattr(sys, 'frozen', False) else Path(__file__).resolve().parents[1]
ASSETS = ROOT / 'assets'
TEMPLATES = ASSETS / 'templates' / 'templates.zip'
RUNTIME = ROOT / 'runtime'
DOCS = ROOT / 'docs'


def bundle_data():
    files = [DOCS / 'INSTALL.txt', RUNTIME / 'main.lua', RUNTIME / 'ias_window.lua',
             ASSETS / 'ui' / 'WBP_IASPal.uasset', ASSETS / 'ui' / 'WBP_IASPal.uexp',
             TEMPLATES, ASSETS / 'icons' / 'iaspal.png',
             ASSETS / 'data' / 'hd2_stock_rigs.json.zlib',
             ASSETS / 'data' / 'hd2_stock_rigs.meta.json']
    return [(str(f), str(f.parent.relative_to(ROOT))) for f in files]
