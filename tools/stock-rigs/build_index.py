"""Build the offline reference from a collector ZIP and the matching AQ snapshot."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct
import sys
from zipfile import ZipFile
import zlib

from make_targets import REV, make_targets

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "converter"))
import stock_rigs as db


def read_input(path):
    with ZipFile(path) as archive:
        if archive.namelist() != ["references.json"] or archive.getinfo("references.json").file_size > 64 << 20:
            raise ValueError("Use the collector's hd2-stock-rigs.zip")
        report = json.loads(archive.read("references.json"))
    if report["schema"] != 1 or report["aq_commit"] != REV:
        raise ValueError("Check the collector schema and AQ revision")
    return report


def build(report, sdk):
    targets = make_targets(sdk)
    with ZipFile(sdk) as z:
        prefix = f"HD2SDK-AQ-Edition-{REV}/hd2_system/"
        catalog = json.loads(z.read(prefix + "ias_pure/stock_catalog.json"))
        expected = json.loads(z.read(prefix + "ias_pure/stock-indexes/" + targets["registry_sha256"] + ".json"))
        avatar = json.loads(z.read(prefix + "avatar_source.json"))

    if report["archives"].keys() != targets["archives"].keys():
        raise ValueError("Collected archives differ from the target list")
    if report["matches_registry"] != (report["registry_sha256"] == targets["registry_sha256"]
                                      if report["registry_sha256"] else None):
        raise ValueError("Inconsistent registry digest")
    names = {d["id"]: d["display_name"] for d in catalog["stock_descriptions"]}
    contracts = catalog["stock_contracts"]
    # AQ lifecycle.physical_contracts assigns variant recipes to their physical archive.
    aliases = {(c["solverArchive"], key) for c in contracts if "solverArchive" in c
               for key in c["appearances"]}
    owners = {c["archive"]: c for c in contracts}
    archives = {}
    matched = 0
    for arc, target in targets["archives"].items():
        row = report["archives"][arc]
        if row["domain"] != target["domain"] or set(row["units"]) | set(row["missing"]) != set(target["units"]):
            raise ValueError(f"Unexpected collection targets in {arc}")
        if row["domain"] == "avatar":
            if list(row["units"].values()) != [avatar["unit_sha256"]]:
                raise ValueError("Avatar does not match AQ reference")
            archives[arc] = dict(row, name="Avatar", recipes=[])
            continue
        for unit, digest in row["units"].items():
            if expected[arc]["units"][unit][0] != digest:
                raise ValueError(f"Review changed Unit before using AQ bindings {arc}/{unit}")
            matched += 1
        owner = owners[arc]
        recipes = [r for r in owner["recipes"] if (arc, r["key"]) not in aliases]
        archives[arc] = dict(row, name=names[owner["id"]], recipes=recipes)
        if "solverArchive" in owner:
            archives[arc]["solver_archive"] = owner["solverArchive"]

    # Index the raw 32-bit patterns, preserving signed zeros and every source slot.
    matrices, indices, rigs = [], {}, {}
    for digest, rig in sorted(report["rigs"].items()):
        nodes = []
        for key, parent, matrix in rig["nodes"]:
            bits = struct.pack("<16f", *matrix)
            if tuple(matrix) != struct.unpack("<16f", bits):
                raise ValueError(f"Not a float32 matrix in {digest}")
            if bits not in indices:
                indices[bits] = len(matrices)
                matrices.append(matrix)
            nodes.append([key, parent, indices[bits]])
        rigs[digest] = dict(bones=rig["bones"], nodes=nodes)
    source = {k: report[k] for k in ("build", "aq_commit", "registry_sha256", "matches_registry",
                                      "summary", "errors")}
    source.update(expected_registry=targets["registry_sha256"], matched_equipment=matched,
                  avatar_sha256=avatar["unit_sha256"])
    data = dict(schema=db.SCHEMA, source=source, labels=report["labels"], matrices=matrices,
                rigs=rigs, archives=archives, channels=[r["name"] for r in avatar["source_bones"]])
    db.validate(data)
    return data


def emit(data, folder):
    raw = json.dumps(data, ensure_ascii=False, sort_keys=True, separators=(",", ":"), allow_nan=False).encode()
    packed = zlib.compress(raw, 9)
    meta = dict(schema=db.SCHEMA, sha256=sha256(raw).hexdigest(), raw_bytes=len(raw),
                compressed_bytes=len(packed), source=data["source"])
    folder.mkdir(parents=True, exist_ok=True)
    (folder / db.INDEX.name).write_bytes(packed)
    (folder / db.META.name).write_text(json.dumps(meta, ensure_ascii=False, sort_keys=True,
                                                 indent=2) + "\n", encoding="utf-8")
    return meta


def verify(report, data):
    """Check every association and every raw float after reading the compiled file."""
    if data["labels"] != report["labels"] or data["rigs"].keys() != report["rigs"].keys():
        raise ValueError("Names or Unit records changed")
    for arc, row in report["archives"].items():
        if any(data["archives"][arc][key] != value for key, value in row.items()):
            raise ValueError(f"Changed archive mapping {arc}")
    for digest, source in report["rigs"].items():
        rec = db.expand(data, digest)
        if rec["bones"] != source["bones"]:
            raise ValueError(f"Changed Bones reference {digest}")
        for orig, restored in zip(source["nodes"], rec["nodes"], strict=True):
            if orig[:2] != restored[:2] or struct.pack("<16f", *orig[2]) != struct.pack("<16f", *restored[2]):
                raise ValueError(f"Reference mismatch {digest}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("collection", type=Path)
    parser.add_argument("aq_sdk", type=Path)
    parser.add_argument("--out", type=Path, default=db.DATA)
    args = parser.parse_args()
    report = read_input(args.collection)
    data = build(report, args.aq_sdk)
    verify(report, data)
    meta = emit(data, args.out)
    verify(report, db.read_index(args.out / db.INDEX.name, args.out / db.META.name))
    print(json.dumps(meta, indent=2))
