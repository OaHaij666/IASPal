"""Run bundle.sh on an x86-64 Linux host with CPython, Tcl and Tk."""
import importlib.metadata
import platform
import sys
import sysconfig
from pathlib import Path

if sys.platform != "linux" or platform.machine() != "x86_64":
    raise SystemExit("Build with Linux x86-64 Python.")
src = Path(SPECPATH).parent / "converter"
sys.path.insert(0, str(src))
from resources import bundle_data
datas = bundle_data()
license_file = Path(sysconfig.get_path("stdlib")) / "LICENSE.txt"
if license_file.exists():
    datas.append((str(license_file), "licenses/Python"))
for name in ("Pillow", "py7zr", "pycryptodomex", "pybcj", "pyppmd",
             "psutil", "brotli", "backports.zstd", "inflate64", "texttable",
             "multivolumefile", "pyinstaller"):
    dist = importlib.metadata.distribution(name)
    for item in dist.files or []:
        if ".dist-info" in item.parts[0] and item.name.lower().startswith(("license", "copying", "notice")):
            datas.append((str(item.locate()), str(Path("licenses", name, *item.parts[1:-1]))))

a = Analysis([str(src / "convert.py")], pathex=[str(src)],
             datas=datas, hiddenimports=["convert", "window"])
# Use the distribution's C++ runtime, rather than importing the build host's glibc requirement.
a.binaries = [row for row in a.binaries
              if Path(row[0]).name not in {"libstdc++.so.6", "libgcc_s.so.1"}]
pyz = PYZ(a.pure)
exe = EXE(pyz, a.scripts, a.binaries, a.datas, [], name="IASPal", console=True, upx=False)
