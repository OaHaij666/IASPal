"""Regenerate the numeric lookup from the pinned HD2SDK AQ snapshot, without importing Blender."""
import json
import sys
from pathlib import Path
from zipfile import ZipFile

REV = "f999f3375407020d4ea827db132b2b53b655aa89"
AVATAR = "18235e0c9ec0e636", "4d1c334d294dfa97"


def make_targets(path):
    with ZipFile(path) as source:
        root = f"HD2SDK-AQ-Edition-{REV}/hd2_system/ias_pure/"
        catalog = json.loads(source.read(root + "stock_catalog.json"))
        index, = (p for p in source.namelist() if p.startswith(root + "stock-indexes/") and p.endswith(".json"))
        stock = json.loads(source.read(index))
    targets = {c["archive"]: {"domain": c["domain"], "units": sorted(stock[c["archive"]]["units"])}
               for c in catalog["stock_contracts"]}
    expected = {p["resource"] for c in catalog["stock_contracts"] for r in c["recipes"] for p in r["parts"]}
    if set(targets) != set(stock) or {k for t in targets.values() for k in t["units"]} != expected:
        raise ValueError("AQ catalog and index disagree")
    targets[AVATAR[0]] = {"domain": "avatar", "units": [AVATAR[1]]}
    return {"aq_commit": REV, "registry_sha256": Path(index).stem, "archives": targets}


if __name__ == "__main__":
    data = make_targets(sys.argv[1])
    Path(__file__).with_name("targets.json").write_text(
        json.dumps(data, separators=(",", ":"), sort_keys=True) + "\n", encoding="utf-8")
