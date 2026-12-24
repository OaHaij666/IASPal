#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
export PYTHONPATH="$PWD/converter${PYTHONPATH:+:$PYTHONPATH}" PYTHONDONTWRITEBYTECODE=1
python="${PYTHON:-python3}"
"$python" -m unittest discover -s tests/python
"$python" -m unittest discover -s tools/stock-rigs
luajit tests/lua/test_panel.lua
luajit tests/lua/test_expressions.lua
luajit tests/lua/test_face_window.lua
luajit tests/lua/test_palettes.lua "$@"
solver="${1:-runtime/ias_solver.lua}"
luajit tests/lua/test_runtime.lua "$solver"
luajit tests/lua/test_garment.lua "$solver"
