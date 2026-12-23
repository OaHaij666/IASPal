#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
export PYTHONPATH="$PWD/converter${PYTHONPATH:+:$PYTHONPATH}" PYTHONDONTWRITEBYTECODE=1
python="${PYTHON:-python3}"
"$python" -m unittest discover -s tests/python
"$python" -m unittest discover -s tools/stock-rigs
luajit tests/lua/test_panel.lua
luajit tests/lua/test_palettes.lua "$@"
if [[ $# == 1 ]]; then luajit tests/lua/test_runtime.lua "$1"; fi
