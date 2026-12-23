"""Offline skeleton metadata for IASPal. Only base TOCs, no patches, no GPU payloads."""
import argparse
from bisect import bisect_right
from collections import Counter
from contextlib import ExitStack
from functools import lru_cache
from hashlib import sha256
import json
import math
from pathlib import Path
import re
import struct
from zipfile import ZipFile, ZIP_DEFLATED

UNIT, BONES = 0xE0A48D0BE9A7453F, 0x18DEAD01056B72E9
ROW = struct.Struct("<7Q6I")
BLOCK = struct.Struct("<QQIIBB6x")
MAX_RECORD = 64 << 20


def check(test, what):
    if not test:
        raise ValueError(what)


def read_at(f, pos, size):
    f.seek(pos)
    data = f.read(size)
    check(len(data) == size, "truncated data")
    return data


class BaseData:
    """Address only the requested base archives, including split NXA and DSAR blocks."""

    def __init__(self, root, wanted, stack):
        self.root, self.stack = root, stack
        self.files, self.segments = {}, {}
        self.block = lru_cache(8)(self._block)
        stack.callback(self.block.cache_clear)
        index = "bundles.nxa"
        if (root / index).is_file() and any(not (root / arc).is_file() for arc in wanted):
            _, _, _, total = self.open(index)
            check(24 <= total <= 512 << 20, "invalid bundle index size")
            data = self.physical(index, 0, total)
            count, = struct.unpack_from("<I", data, 16)
            check(24 + 24 * count <= total, "invalid bundle count")
            for i in range(count):
                size, name, n, offset = struct.unpack_from("<QIII", data, 24 + 24*i)
                arc = data[name:data.index(b"\0", name)].decode("utf8")
                if arc not in wanted:
                    continue
                check(0 < n <= 1000000 and offset + 16*n <= total, "invalid segment table")
                parts = sorted(struct.iter_unpack("<QI3xB", data[offset:offset+16*n]))
                self.segments[arc] = ([p[0] for p in parts] + [size], parts)

    def open(self, name):
        if name not in self.files:
            path = self.root / name
            f = self.stack.enter_context(path.open("rb"))
            length = path.stat().st_size
            starts, rows = [], []
            if read_at(f, 0, 4) == b"DSAR":
                n, = struct.unpack("<I", read_at(f, 8, 4))
                check(0 < n <= 4000000 and 32 + BLOCK.size*n <= length, "invalid DSAR block count")
                rows = list(BLOCK.iter_unpack(read_at(f, 32, BLOCK.size*n)))
                starts = [r[0] for r in rows]
                length = starts[-1] + rows[-1][2]
            self.files[name] = f, starts, rows, length
        return self.files[name]

    def _block(self, name, i):
        from lz4.block import decompress, LZ4BlockError
        f, _, rows, _ = self.files[name]
        _, disk, size, packed, _, _ = rows[i]
        check(max(size, packed) <= MAX_RECORD, "oversized LZ4 block")
        try:
            data = decompress(read_at(f, disk, packed), uncompressed_size=size)
        except LZ4BlockError as e:
            raise ValueError(f"cannot decompress block {i}") from e
        check(len(data) == size, "truncated LZ4 block")
        return data

    def physical(self, name, pos, size):
        f, starts, rows, total = self.open(name)
        check(0 <= pos <= pos + size <= total, "read outside base archive")
        if not rows:
            return read_at(f, pos, size)
        out = []
        while size:
            i = bisect_right(starts, pos) - 1
            check(i >= 0, "missing DSAR start")
            base, disk, length, _, method, _ = rows[i]
            local = pos - base
            take = min(size, length - local)
            check(take > 0 and method in (0, 3), f"unsupported DSAR block {method}")
            out.append(read_at(f, disk + local, take) if method == 0 else self.block(name, i)[local:local+take])
            pos += take
            size -= take
        return b"".join(out)

    def read(self, arc, pos, size):
        if arc not in self.segments or (self.root / arc).is_file():
            return self.physical(arc, pos, size)
        starts, parts = self.segments[arc]
        check(starts[0] <= pos <= pos + size <= starts[-1], "invalid logical archive range")
        out = []
        while size:
            i = bisect_right(starts, pos) - 1
            origin, disk, bundle = parts[i]
            take = min(size, starts[i+1] - pos)
            check(take > 0, "invalid bundle range")
            out.append(self.physical(f"bundles.{bundle:02d}.nxa", disk + pos - origin, take))
            pos += take
            size -= take
        return b"".join(out)

    def entries(self, arc):
        magic, kinds, count = struct.unpack("<III", self.read(arc, 0, 12))
        check(magic == 0xf0000011 and kinds <= 4096 and count <= 1000000, "unexpected TOC header")
        return ROW.iter_unpack(self.read(arc, 72 + 32*kinds, ROW.size*count))


def labels(data):
    count, lod = struct.unpack_from("<II", data)
    start = 8 + 4*count + 8*lod
    check(count <= 65535 and start <= len(data), "invalid Bones table")
    keys = struct.unpack_from(f"<{count}I", data, 8 + 4*lod)
    names = data[start:].split(b"\0")
    check(len(names) >= count, "truncated Bones names")
    return {f"{k:08x}": s.decode("utf8") for k, s in zip(keys, names) if s}


def skeleton(data):
    bid, = struct.unpack_from("<Q", data, 8)
    offset, = struct.unpack_from("<I", data, 52)
    count, = struct.unpack_from("<I", data, offset)
    start = offset + 16
    check(0 < count <= 65535 and offset >= 56 and start + 136*count <= len(data), "invalid Unit transforms")
    nodes = []
    for i in range(count):
        parent, = struct.unpack_from("<H", data, start + 128*count + i*4 + 2)
        key, = struct.unpack_from("<I", data, start + 132*count + i*4)
        matrix = struct.unpack_from("<16f", data, start + 64*(count+i))
        check(all(map(math.isfinite, matrix)), "nonfinite transform")
        nodes.append([f"{key:08x}", parent, matrix])
    return {"bones": f"{bid:016x}", "nodes": nodes}


def collect(root, lookup, output, build=""):
    targets = lookup["archives"]
    check(all(re.fullmatch("[0-9a-f]{16}", a) for a in targets), "invalid archive ID")
    registry = root / "game" / "generated_customization_armor_sets.dl_bin"
    digest = sha256(registry.read_bytes()).hexdigest() if registry.is_file() else None
    report = dict(schema=1, build=build, registry_sha256=digest, aq_commit=lookup["aq_commit"],
                  matches_registry=digest == lookup["registry_sha256"] if digest else None,
                  archives={}, errors=[], labels={}, rigs={})
    stats = Counter()
    observed = set()
    with ExitStack() as stack:
        game = BaseData(root, targets, stack)
        for number, (arc, target) in enumerate(targets.items(), 1):
            wanted = set(target["units"])
            units = {}
            domain = target["domain"]
            stats[domain+"_requested"] += len(wanted)
            try:
                rows = list(game.entries(arc))
            except (OSError, ValueError, struct.error, RuntimeError) as e:
                report["errors"].append([arc, "toc", e.strerror if isinstance(e, OSError) else str(e)])
                rows = []
            for row in rows:
                key, kind = f"{row[0]:016x}", row[1]
                if kind != BONES and not (kind == UNIT and key in wanted):
                    continue
                try:
                    check(0 < row[7] <= MAX_RECORD, "invalid resource size")
                    data = game.read(arc, row[2], row[7])
                    if kind == BONES:
                        for h, name in labels(data).items():
                            if report["labels"].setdefault(h, name) != name:
                                report["errors"].append([arc, key, "conflicting bone name " + h])
                        continue
                    check(key not in units, "duplicate Unit")
                    sha = sha256(data).hexdigest()
                    if sha not in report["rigs"]:
                        report["rigs"][sha] = skeleton(data)
                    units[key] = sha
                    observed.update(node[0] for node in report["rigs"][sha]["nodes"])
                except (OSError, ValueError, struct.error, RuntimeError) as e:
                    report["errors"].append([arc, key, e.strerror if isinstance(e, OSError) else str(e)])
            stats[domain+"_found"] += len(units)
            report["archives"][arc] = dict(domain=domain, units=units, missing=sorted(wanted - units.keys()))
            if number % 20 == 0:
                print(f"{number}/{len(targets)}", flush=True)
    report["labels"] = {h: s for h, s in report["labels"].items() if h in observed}
    stats.update(errors=len(report["errors"]), unique_records=len(report["rigs"]),
                 unnamed_hashes=len(observed - report["labels"].keys()))
    report["summary"] = dict(stats)
    print(json.dumps(report["summary"], sort_keys=True))
    with ZipFile(output, "x", ZIP_DEFLATED) as z:
        z.writestr("references.json", json.dumps(report, separators=(",", ":"), allow_nan=False))
    return 0 if stats["unique_records"] and not stats["errors"] and all(
        stats[k+"_found"] == stats[k+"_requested"] for k in ("body", "helmet", "avatar")) else 2


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("data", type=Path, help="HD2 data directory or game root")
    parser.add_argument("-o", "--output", type=Path, default=Path("hd2-stock-rigs.zip"))
    parser.add_argument("--build", default="", help="optional Steam BuildID")
    args = parser.parse_args()
    root = args.data.resolve()
    if (root / "data").is_dir():
        root /= "data"
    if not root.is_dir() or args.output.resolve().is_relative_to(root) or args.output.exists():
        parser.error("Select an existing data directory and a new output file outside it.")
    if args.build and not args.build.isdecimal():
        parser.error("BuildID must be numeric")
    table = json.loads(Path(__file__).with_name("targets.json").read_bytes())
    try:
        return collect(root, table, args.output, args.build)
    except ModuleNotFoundError as e:
        if e.name not in ("lz4", "lz4.block"):
            raise
        parser.error("This installation uses compressed blocks. Install lz4 in the collector environment.")


if __name__ == "__main__":
    raise SystemExit(main())
