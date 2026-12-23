#!/usr/bin/env bash
set -euo pipefail
src="$(cd -- "$(dirname -- "$0")" && pwd)"
work="$1"
mkdir -p "$work/Probe/Config" "$work/Probe/Content"
cp "$src"/DefaultGame.ini "$work/Probe/Config/"
cp "$src"/Pal.uproject "$work/Probe/"
cp "$src"/cook.py "$work/"
python3 - "$work" <<'PY'
from PIL import Image
import sys
for n in [4,1024,2048]:
    Image.new('RGB',(n,n),(110,123,250)).save(sys.argv[1]+'/'+str(n)+'.png')
    Image.new('RGBA',(n,n),(110,123,250,128)).save(sys.argv[1]+'/alpha'+str(n)+'.png')
PY
"${BLENDER:-blender}" -b --factory-startup --python-exit-code 1 -P "$src/template.py" -- "$work" >"$work/blender.log" 2>&1
editor="${EDITOR_CMD:-$HOME/.local/opt/UnrealEngine-5.1.1/Engine/Binaries/Linux/UnrealEditor-Cmd}"
opts=(-unattended -nop4 -nullrhi -nosplash -nosound -stdout -FullStdOutLogOutput)
"$editor" "$work/Probe/Pal.uproject" -run=pythonscript "-script=$work/cook.py" "${opts[@]}" >"$work/import.log" 2>&1
"$editor" "$work/Probe/Pal.uproject" -run=cook -targetplatform=Linux -CookDir=/Game/IAS00000000 "${opts[@]}" >"$work/cook.log" 2>&1
ls -lh "$work/Probe/Saved/Cooked/Linux/Pal/Content/IAS00000000"
"${PYTHON:-python3}" "$src/freeze.py" "$work/Probe/Saved/Cooked/Linux/Pal/Content/IAS00000000"
