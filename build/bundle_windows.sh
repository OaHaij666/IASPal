#!/usr/bin/env bash
# Linux -> Windows x64. The game, Steam prefix and host Python stay untouched.
# bash build/bundle_windows.sh [IAS-2.2.1.zip]
set -euo pipefail
if [[ $# -gt 1 || ( $# -eq 1 && ! -f "$1" ) ]]; then
    echo "Usage: bash bundle_windows.sh [IAS-2.2.1.zip]" >&2
    exit 2
fi
solver=
if [[ $# == 1 ]]; then solver=$(realpath -- "$1"); fi
src=$(cd "$(dirname -- "$0")" && pwd -P)
host_python=$(command -v "${PYTHON:-python3}")
if [[ $host_python != /* ]]; then host_python="$PWD/$host_python"; fi
if ! command -v wine >/dev/null; then
    proton="${PROTON_FILES:-$HOME/.local/share/Steam/steamapps/common/Proton - Experimental/files}"
    if [[ ! -x "$proton/bin/wine" ]]; then
        echo "Install 64-bit Wine or set PROTON_FILES to Proton's files directory." >&2
        exit 1
    fi
    export PATH="$proton/bin:$PATH"
    export LD_LIBRARY_PATH="$proton/lib/x86_64-linux-gnu:$proton/lib/i386-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
fi

cache="${IASPAL_WINDOWS_CACHE:-${XDG_CACHE_HOME:-$HOME/.cache}/iaspal/windows-cp312}"
mkdir -p "$cache/wheels"
cd "$cache"
while read -r sha filename; do
    if ! echo "$sha  $filename" | sha256sum --status --check; then
        curl --retry 3 -fLSs "https://www.python.org/ftp/python/3.12.10/amd64/$filename" -o "$filename"
        echo "$sha  $filename" | sha256sum --check
    fi
done <<'CHECKSUMS'
0075fe3c252b2af487443a7fbf666c8055e2d111ce7a75de7df0a5d45efb8794  core.msi
64bef9bfc893cce8c697020fd4564a4e62c7f06e8f4b8ac3c5dfec37bdc56458  exe.msi
699b862a3a0330114f8ddae9b92e394b4ee93341ba90e19710982cae62cd4079  lib.msi
55c96ffad69b1c834aa52e11b9ce41637a178ba6ad6607e83956044834276e2a  tcltk.msi
CHECKSUMS
download=("$host_python" -m pip download --platform win_amd64 --implementation cp --python-version 3.12
    --no-deps --only-binary=:all: --require-hashes --dest wheels --find-links wheels
    -r "$src/windows-requirements.txt")
"${download[@]}" --no-index -q 2>/dev/null || "${download[@]}"

work=$(mktemp -d "${TMPDIR:-/var/tmp}/iaspal-wine.XXXXXXXX")
export WINEPREFIX="$work/prefix" WINEDEBUG=-all WINEDLLOVERRIDES='mscoree,mshtml='
unset PYTHONHOME PYTHONPATH WINEARCH
export PYTHONUTF8=1 PYTHONDONTWRITEBYTECODE=1
cleanup() {
    wineserver -k >/dev/null 2>&1 || true
    wineserver -w >/dev/null 2>&1 || true
    rm -rf -- "$work"
}
trap cleanup EXIT
wine wineboot -u
ln -s "$src/.." "$WINEPREFIX/dosdevices/i:"
args=()
if [[ -n "$solver" ]]; then
    cp -- "$solver" "$WINEPREFIX/drive_c/ias-source.zip"
    args=('C:\ias-source.zip')
fi
for part in core exe lib tcltk; do
    wine msiexec /a "$part.msi" /qn TARGETDIR='C:\Python312'
done
python_win='C:\Python312\python.exe'
wine "$python_win" -m ensurepip
wine "$python_win" -m pip install --no-index --find-links wheels --require-hashes \
    --only-binary=:all: -r 'I:\build\windows-requirements.txt'
wine "$python_win" -m pip check
wine "$python_win" -m PyInstaller --clean --noconfirm --distpath 'I:\dist' \
    --workpath 'C:\iaspal-build' 'I:\build\windows.spec' -- "${args[@]}"
wine 'I:\dist\windows-x64\IASPal-cli.exe' --help
