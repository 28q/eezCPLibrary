"""Small synthetic round-trip, revision coherence and duplicate-path regressions."""
import copy
import json
from pathlib import Path
import tempfile
import unittest
from catalog_index import make, COMPACT, RICH
from check_catalog import read_catalog, records, operations


class CatalogTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        (self.root / "assets").mkdir()
        (self.root / "sequence_operations").mkdir()
        self.put("verification_labels.json", {k: {"key": k} for k in ("unverified", "verified")})
        self.put("fps_search.json", {"daily/a.hpp": {"problem": "shadowed", "tags": "FPS"}})
        self.guides = {"daily/a.hpp": {
            "problem": "x < y", "statement": "x < f(y)", "how": "base", "search_how": "more",
            "tags": ["a", "b"], "examples": {"task": "verify/t.cpp"}, "constraints": ["A", "B"], "cost": "O(1)"}}
        self.put("problems.json", self.guides)
        self.op = {"id": "id", "family": "perm", "title": "<X>", "path": "daily/a.hpp", "aliases": ["Alias"],
                   "anchor": "here", "problem": "$X$", "result": "a&b"}
        self.put("sequence_operations/a.json", [self.op])
        self.inventory = {"libraryCategories": [
            {"name": "tests", "pages": [{"path": "tests/u.hpp", "title": "unknown"}]},
            {"name": "daily", "pages": [{"path": "daily/a.hpp", "title": "title"}]}],
            "verificationCategories": [{"name": "verify", "pages": [{"path": "verify/v.cpp", "title": "test"}]}]}

    def put(self, path, data):
        (self.root / path).write_text(json.dumps(data, ensure_ascii=False), encoding="utf-8")

    def build(self, inventory=None):
        head = json.dumps({"data": self.inventory if inventory is None else inventory})
        result = make(f"---\n{head}\n---\n".encode(), self.root, {"daily/a.hpp": "verified", "tests/u.hpp": "unknown"})
        for dest, raw in result.items():
            (self.root / dest).write_bytes(raw)
        return read_catalog(self.root)

    def test_round_trip(self):
        compact, guides = self.build()
        self.assertEqual([x[0] for x in compact["cards"]], ["daily/a.hpp", "tests/u.hpp", "verify/v.cpp"])
        self.assertEqual([x[3] for x in compact["cards"]], ["verified", "unverified", "unverified"])
        attrs, statement = records(compact, guides)[0]
        self.assertEqual((attrs["data-tags"], statement), ('["a", "b"] task', "x < f(y)"))
        self.assertEqual((attrs["data-guide-how"], attrs["data-guide-constraints"]), ("more", "A B"))
        self.assertEqual(operations(compact, guides), [self.op])
        self.assertEqual(compact["preview"]["cards"], {"daily/a.hpp": ["x < f(y)", "O(1)"]})
        self.assertEqual(compact["preview"]["operations"], {"id": ["$X$", "a&b"]})
        self.assertNotIn("x < y", (self.root / COMPACT).read_text())
        self.assertEqual((compact, guides), self.build())

    def test_changed_rich_content_changes_compact_revision(self):
        first, old_rich = self.build()
        self.guides["daily/a.hpp"]["problem"] = "changed"
        self.put("problems.json", self.guides)
        second, _ = self.build()
        self.assertNotEqual(first["rev"], second["rev"])
        self.put(RICH, old_rich)
        with self.assertRaises(AssertionError):
            read_catalog(self.root)

    def test_no_duplicate_rows(self):
        repeated = copy.deepcopy(self.inventory)
        repeated["libraryCategories"][0]["pages"] *= 2
        with self.assertRaisesRegex(ValueError, "duplicate dashboard path"):
            self.build(repeated)
        self.put("sequence_operations/repeated.json", [self.op])
        with self.assertRaisesRegex(ValueError, "duplicate operation id"):
            self.build()


if __name__ == "__main__":
    unittest.main()
