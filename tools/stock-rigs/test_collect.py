import contextlib
import io
import json
from pathlib import Path
import struct
import tempfile
import unittest
from zipfile import ZipFile
import collect

ARC = "0000000000000001"
KEY = "abcd123456789abc"
LOOKUP = {"aq_commit": "test", "registry_sha256": "test",
          "archives": {ARC: {"domain": "body", "units": [KEY]}}}


def dsar(raw, compressed=False):
    chunks = [raw[k:k+97] for k in range(0, len(raw), 97)]
    head = struct.pack("<4s4xI20x", b"DSAR", len(chunks))
    body = b""
    for i, part in enumerate(chunks):
        payload = part
        if compressed:
            from lz4.block import compress
            payload = compress(part, store_size=False)
        head += collect.BLOCK.pack(i*97, 32*(1+len(chunks))+len(body), len(part),
                                   len(payload), 3 if compressed else 0, 0)
        body += payload
    return head + body


def toc():
    root = 3167719909
    unit = bytearray(128)
    struct.pack_into("<Q", unit, 8, 4)
    struct.pack_into("<I", unit, 52, 128)
    matrix = [1.0,0,0,0,0,1,0,0,0,0,1,0,1.25,0,0,1]
    unit += struct.pack("<I12x64x16fHHI", 1, *matrix, 0, 0, root)
    bones = struct.pack("<III", 1, 0, root) + b"root\0"
    toc = struct.pack("<III124x", 0xf0000011, 2, 2)
    for uid, kind, pos, data in [(int(KEY, 16), collect.UNIT, 296, unit),
                                  (4, collect.BONES, 296+len(unit), bones)]:
        toc += collect.ROW.pack(uid, kind, pos, 0,0,0,0, len(data),0,0,0,0,0)
    return toc + unit + bones


def bundled(path, compressed):
    raw = toc()
    index = bytearray(48)
    index += ARC.encode() + b"\0"
    struct.pack_into("<I4xQIII", index, 16, 1, len(raw), 48, 2, len(index))
    for i, (start, segment) in enumerate(((0, raw[:357]), (357, raw[357:]))):
        index += struct.pack("<QI3xB", start, 9, i)
        (path / f"bundles.{i:02d}.nxa").write_bytes(dsar(b"ignored!!" + segment, compressed))
    (path / "bundles.nxa").write_bytes(dsar(bytes(index), compressed))


class TestCollect(unittest.TestCase):
    def read(self, path, tag, code=0):
        file = path.parent / (tag + ".zip")
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(collect.collect(path, LOOKUP, file), code)
        with ZipFile(file) as z:
            self.assertEqual(z.namelist(), ["references.json"])
            return json.loads(z.read("references.json"))

    def test_archive(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d)/"data"
            path.mkdir()
            (path / (ARC + ".patch_0")).write_bytes(b"not game data")
            self.assertEqual(self.read(path, "missing", 2)["archives"][ARC]["missing"], [KEY])
            (path / ARC).write_bytes(toc())
            report = self.read(path, "plain")
            sha = report["archives"][ARC]["units"][KEY]
            h, parent, matrix = report["rigs"][sha]["nodes"][0]
            self.assertEqual((report["labels"][h], parent, matrix[12]), ("root", 0, 1.25))
            self.assertEqual(report["rigs"][sha]["bones"], "0000000000000004")
            (path / ARC).write_bytes(toc()[:150])
            self.assertEqual(self.read(path, "truncated", 2)["summary"]["unique_records"], 0)
            (path / ARC).write_bytes(dsar(toc()))
            self.assertEqual(self.read(path, "dsar"), report)
            (path / ARC).unlink()
            bundled(path, False)
            self.assertEqual(self.read(path, "split"), report)
            bundled(path, True)
            self.assertEqual(self.read(path, "compressed"), report)
            with self.assertRaises(FileExistsError):
                self.read(path, "plain")


if __name__ == "__main__":
    unittest.main()
