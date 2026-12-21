"""State/precedence regressions. Uses no real drivers or online services."""
import unittest
from build_status import FLAGS, aggregate, display, make_snapshot


class StatusTest(unittest.TestCase):
    def setUp(self):
        self.test = "verify/add.test.cpp"
        self.file = "daily/add.hpp"
        self.b = {self.test: "testblob", self.file: "headerblob", FLAGS: "flagsblob"}
        self.g = {"drivers": {self.test: {"deps": [self.test, self.file, FLAGS], "accepted": False}},
                  "libraries": {self.file: [self.test], "daily/empty.hpp": []}}

    def snapshot(self, outcome=None, prior=None):
        return make_snapshot(self.g, self.b, {self.test: outcome} if outcome else {}, prior or {})

    def test_missing_not_failure(self):
        s = display(self.snapshot(), {}, self.b)
        self.assertEqual(s[self.test], "unverified")
        self.assertEqual(s[self.file], "unverified")
        self.assertEqual(s["daily/empty.hpp"], "untested")

    def test_conflict_and_recovery(self):
        local = {self.test: "verified"}
        failed = self.snapshot("failed")
        self.assertEqual(display(failed, local, self.b)[self.file], "failed")
        self.g["drivers"][self.test]["accepted"] = True
        still = self.snapshot(prior=failed)  # cached acceptance alone cannot clear a known failure
        self.assertEqual(display(still, local, self.b)[self.test], "failed")
        fresh = self.snapshot("verified", still)
        self.assertEqual(display(fresh, local, self.b)[self.test], "verified")

    def test_stale_changes(self):
        prior = self.snapshot("failed")
        self.b[self.file] = "edited"
        preview = display(prior, {}, self.b)
        self.assertEqual(preview[self.test], "stale")
        self.assertNotIn(self.file, preview)  # old include relationships cannot certify a new graph
        fresh_graph = self.snapshot(prior=prior)
        self.assertEqual(display(fresh_graph, {}, self.b)[self.file], "stale")

    def test_new_include_name_cannot_reuse_ci_graph(self):
        prior = self.snapshot("verified")
        self.b["verify/add.hpp"] = "potential-shadow"
        self.assertEqual(display(prior, {}, self.b)[self.test], "stale")
        self.assertNotIn(self.file, display(prior, {}, self.b))
        # A local proof independently rechecked against live include guards may still certify it.
        self.assertEqual(display(prior, {self.test: "verified"}, self.b)[self.test], "verified")

    def test_partial_and_negative(self):
        self.assertEqual(aggregate(["verified", "stale"]), "partial")
        self.assertEqual(aggregate(["verified", "unverified"]), "partial")
        self.assertEqual(aggregate(["verified", "failed"]), "failed")

    def test_local_progress(self):
        for state in ("verified", "stale"):
            self.assertEqual(display(self.snapshot(), {self.test: state}, self.b)[self.file], state)


if __name__ == "__main__":
    unittest.main()
