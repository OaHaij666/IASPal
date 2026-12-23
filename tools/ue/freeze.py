"""Store only static template bytes. Variable buffers are generated at conversion."""
from pathlib import Path
import struct, sys, zipfile

source=Path(sys.argv[1])
data={p.name:p.read_bytes() for p in source.iterdir() if p.is_file()}
d=data.pop('SK_Grid.uexp')
assert len(d)==4693231 and len(data['SK_Grid.uasset'])==6790
assert struct.unpack_from('<II',d,28972)==(0,4418)
assert struct.unpack_from('<I',d,637292)==(4055925,)
data.update(prefix=d[:28964],section=d[28968:28968+559],end=d[-36:])
target = Path(__file__).resolve().parents[2] / 'assets' / 'templates' / 'templates.zip'
target.parent.mkdir(parents=True, exist_ok=True)
with zipfile.ZipFile(target,'w',zipfile.ZIP_DEFLATED) as z:
    for name,raw in sorted(data.items()):
        z.writestr(name,raw)
