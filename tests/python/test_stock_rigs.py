from contextlib import redirect_stderr, redirect_stdout
from io import StringIO
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import convert
import stock_rigs as db


class TestStockRigs(unittest.TestCase):
    def test_diagnostics_without_character(self):
        out = StringIO()
        with redirect_stdout(out):
            self.assertEqual(convert.main(["--stock-rigs", "--json"]), 0)
        info = json.loads(out.getvalue())
        self.assertEqual(info["build"], "27243501")
        self.assertFalse(info["matches_registry"])
        self.assertEqual(info["matched_equipment"], 3279)
        self.assertEqual(info["nodes"], 49935)
        self.assertEqual(info["matrices"], 1111)
        self.assertEqual(info["recipes"], 444)
        self.assertEqual(info["summary"]["unique_records"], 2050)
        self.assertEqual(info["summary"]["body_found"], 3114)
        self.assertEqual(info["summary"]["helmet_found"], 165)
        self.assertEqual([len(db.archives(k)) for k in ("body", "helmet", "avatar")], [139,164,1])
        self.assertAlmostEqual(info["reference_scale"], 0.96480145)
        with redirect_stderr(StringIO()), self.assertRaises(SystemExit) as err:
            convert.main(["--stock-rigs", "-o", "should-not-exist.zip"])
        self.assertEqual(err.exception.code, 2)

    def test_reference_reconstruction(self):
        rig = db.standard_skeleton()
        raw = db.named_nodes(db.avatar_rig())
        self.assertEqual(len(raw), 108)
        self.assertEqual(len(rig), 64)
        self.assertEqual((rig[0]["name"], rig[0]["parent"]), ("root", 0))
        for i, node in enumerate(rig):
            source = raw[node["source_index"]]
            self.assertEqual(node["hash"], source["hash"])
            self.assertEqual(node["global_bind"], source["global_bind"])
            if i:
                self.assertLess(node["parent"], i)
                self.assertEqual(rig[node["parent"]]["source_index"], source["parent"])
        rig[0]["global_bind"][0] = 777
        self.assertNotEqual(db.standard_skeleton()[0]["global_bind"][0], 777)
        self.assertEqual(db.bone_name(0xFFFFFFFF), "hash_ffffffff")

    def test_missing_and_unregistered(self):
        missing, = db.source_info()["missing"]
        self.assertEqual(missing["unit"], "f6951a878a05b33c")
        with self.assertRaisesRegex(db.StockRigError, "B-02"):
            db.rig_for(missing["archive"], missing["unit"])
        with self.assertRaisesRegex(db.StockRigError, "未登记"):
            db.rig_for(missing["archive"], "0000000000000000")
        with self.assertRaisesRegex(db.StockRigError, "类型不匹配"):
            db.units(missing["archive"], domain="body")
        with self.assertRaisesRegex(db.StockRigError, "未知"):
            db.units("0000000000000000")

    def test_body_shapes_and_shared_slots(self):
        pairs = {}
        for arc in db.archives("body"):
            for r in db.recipes(arc):
                ids = {p["resource"] for p in r["parts"]}
                self.assertTrue(ids <= db.units(arc).keys())
                pairs.setdefault((arc, r["key"]), {})[r["shape"]] = ids
        self.assertEqual(len(pairs), 140)
        self.assertTrue(all(s.keys() == {0, 1} for s in pairs.values()))
        self.assertTrue(any(s[0] & s[1] and s[0] != s[1] for s in pairs.values()))
        arc, _ = next(iter(pairs))
        u = next(iter(db.units(arc)))
        r = db.rig_for(arc, u, domain="body")
        r["nodes"].clear()
        self.assertTrue(db.rig_for(arc, u)["nodes"])
        info = db.source_info()
        info["summary"].clear()
        self.assertTrue(db.source_info()["summary"])

    def test_bad_file_does_not_block_ias_diagnostics(self):
        from test_end_to_end import synthetic_skin
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            data, extra = synthetic_skin(root)
            with patch.object(db, "INDEX", root/"not-found"):
                db._index.cache_clear()
                self.addCleanup(db._index.cache_clear)
                out = StringIO()
                with redirect_stdout(out):
                    self.assertEqual(convert.main(["--stock-rigs", "--json"]), 1)
                self.assertEqual(json.loads(out.getvalue())["type"], "StockRigError")
                d = convert.inspection(convert.prepare(data, root/"work", materials=extra))
                self.assertEqual(d["stock_rigs"]["type"], "StockRigError")
                self.assertTrue(d["plan"]["valid"])

    def test_digest_and_integrity(self):
        with tempfile.TemporaryDirectory() as tmp:
            meta = json.loads(db.META.read_bytes())
            meta["sha256"] = "a"*64
            bad = Path(tmp)/"corrupted.json"
            bad.write_text(json.dumps(meta), encoding="utf-8")
            with self.assertRaisesRegex(db.StockRigError, "校验失败"):
                db.read_index(db.INDEX, bad)
        d = db.read_index(db.INDEX, db.META)
        first = next(iter(d["rigs"].values()))["nodes"]
        for item, field, value in [(first[1], 1, 1), (first[0], 2, -1),
                                   (d["matrices"][0], 3, float("nan")),
                                   (d["source"]["summary"], "body_found", 0)]:
            old = item[field]
            item[field] = value
            with self.assertRaises(db.StockRigError):
                db.validate(d)
            item[field] = old


if __name__ == "__main__":
    unittest.main()
