import hashlib
import tempfile
import unittest
from pathlib import Path

from verified_evidence import render


class EvidenceTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.driver = "verify/demo.test.cpp"
        self.header = "daily/header.hpp"
        sha = "a" * 40
        files = {}
        for p in [self.driver, self.header, ".verify-helper/config.toml"]:
            q = self.root / p
            q.parent.mkdir(parents=True, exist_ok=True)
            q.write_bytes(p.encode())
            files[p] = hashlib.sha256(q.read_bytes()).hexdigest()
        self.row = dict(problem="aplusb", observed_revision=sha, canonical_output=2,
                        official_checker=1, headers=[self.header], include_profile="repository")
        self.manifest = dict(schema=1, files_sha256=files, observed_revisions=[sha],
                             fixture_revision="b" * 40, drivers={self.driver: self.row},
                             absent_includes={self.driver: {"quoted": ["verify/alias.hpp"]}},
                             system_include_sentinels=["vector"],
                             problems={"aplusb": dict(directory="sample/aplusb", cases=3,
                                                      case_set_sha256="c" * 64)})

    def status(self):
        return render(self.manifest, self.root)[self.driver]

    def test_only_explicit_driver(self):
        (self.root / "verify/unseen.test.cpp").touch()
        self.assertEqual(render(self.manifest, self.root), {self.driver: "verified"})

    def test_header_changed_deleted_and_replaced(self):
        q = self.root / self.header
        q.write_text("different")
        self.assertEqual(self.status(), "stale")
        q.unlink()
        self.assertEqual(self.status(), "stale")
        q.symlink_to(self.root / self.driver)
        self.assertEqual(self.status(), "stale")

    def test_lookup_shadow_and_config(self):
        shadow = self.root / "verify/alias.hpp"
        shadow.touch()
        self.assertEqual(self.status(), "stale")
        shadow.unlink()
        (self.root / ".verify-helper/config.toml").write_text("other flags")
        self.assertEqual(self.status(), "stale")

    def test_system_shadow_relevant_profile(self):
        (self.root / "vector").touch()
        self.assertEqual(self.status(), "stale")
        self.row["include_profile"] = "acl"
        self.assertEqual(self.status(), "verified")

    def test_incomplete_and_empty(self):
        self.row["canonical_output"] = 1
        with self.assertRaises(ValueError):
            self.status()
        self.row["canonical_output"] = self.row["official_checker"] = 0
        self.manifest["problems"]["aplusb"]["cases"] = 0
        with self.assertRaises(ValueError):
            self.status()

    def test_traversal(self):
        self.manifest["system_include_sentinels"] = ["../escape"]
        with self.assertRaises(ValueError):
            self.status()


if __name__ == "__main__":
    unittest.main()
