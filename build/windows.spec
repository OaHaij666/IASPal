# Run in build/ with Windows CPython 3.12 x64 including Tcl/Tk (PowerShell).
# python -m pip install --only-binary=:all: --require-hashes -r windows-requirements.txt
# python -m PyInstaller --clean --noconfirm --distpath ../dist --workpath "$env:TEMP/iaspal-build" windows.spec
import importlib.metadata
import sys
from pathlib import Path

if sys.platform != "win32" or sys.maxsize <= 2**32:
    raise SystemExit("Build with Windows x64 Python.")
if len(sys.argv) > 2:
    raise SystemExit("Expected at most one IAS 2.2.1 solver archive after --")

src = Path(SPECPATH).parent / "converter"
sys.path.insert(0, str(src))
from resources import bundle_data
datas = bundle_data()
if len(sys.argv) == 2:
    from physics_source import solver
    adapted = Path(workpath) / "ias_solver.lua"
    adapted.write_text(solver(Path(sys.argv[1])), encoding="utf-8", newline="\n")
    datas.append((str(adapted), "runtime"))
else:
    datas.append((str(src.parent / "runtime/ias_solver.lua"), "runtime"))
datas.append((str(Path(sys.base_prefix) / "LICENSE.txt"), "licenses/Python"))
# The NumPy hook already collects its complete dist-info/licenses directory.
for name in ("Pillow", "py7zr", "pycryptodomex", "pybcj", "pyppmd",
             "psutil", "brotli", "backports.zstd", "inflate64", "texttable",
             "multivolumefile", "pyinstaller"):
    dist = importlib.metadata.distribution(name)
    for item in dist.files or []:
        if ".dist-info" in item.parts[0] and item.name.lower().startswith(("license", "copying", "notice")):
            datas.append((str(item.locate()), str(Path("licenses", name, *item.parts[1:-1]))))

a = Analysis([str(src / "entry_windows.py")], pathex=[str(src)], datas=datas)
pyz = PYZ(a.pure)
launchers = [
    EXE(pyz, a.scripts, [], exclude_binaries=True, name=name, console=console,
        icon=str(src.parent / "assets/icons/iaspal.ico"), upx=False)
    for name, console in (("IASPal", False), ("IASPal-cli", True))
]
COLLECT(*launchers, a.binaries, a.datas, name="windows-x64", upx=False)
