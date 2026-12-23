#!/usr/bin/env bash
# Usage: PYTHON=/path/to/venv/bin/python bash bundle.sh [IAS-MDL-source.zip]
set -euo pipefail
if [[ $# == 1 ]]; then set -- "$(realpath -- "$1")"; fi
cd "$(dirname -- "$0")"
work=$(mktemp -d "${TMPDIR:-/var/tmp}/iaspal-bundle.XXXXXXXX")
echo "$work"
python="${PYTHON:-python3}"
"$python" -m PyInstaller --clean --noconfirm --workpath "$work/build" \
    --distpath "$work/dist" linux.spec -- "$@"
mkdir -p ../dist/linux-x64
install -m 755 "$work/dist/IASPal" ../dist/linux-x64/IASPal
install -m 755 IASPal-cli ../dist/linux-x64/IASPal-cli
