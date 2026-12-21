"""Run against actual Jekyll layouts with synthetic verifier front matter, without building the library."""
import argparse
import json
import shutil
import subprocess
import tempfile
from html.parser import HTMLParser
from pathlib import Path

STATIC = Path(__file__).resolve().parents[2] / "static"
# Legacy flags deliberately disagree with each trusted result, including both fallback directions.
ROWS = (
    ("daily/demo/Bag.hpp", "partial", ":heavy_check_mark:"),
    ("daily/demo/Empty.hpp", "untested", ":x:"),
    ("daily/demo/Outdated.hpp", "stale", ":x:"),
    ("verify/demo/Passed.test.cpp", "verified", ":x:"),
    ("verify/demo/Failed.test.cpp", "failed", ":heavy_check_mark:"),
    ("verify/demo/Missing.test.cpp", None, ":x:"),
    ("verify/demo/NoRecord.test.cpp", None, ":heavy_check_mark:"),
    ("verify/demo/Unknown.test.cpp", "unexpected", ":x:"),
    ("verify/demo/Stale.test.cpp", "stale", ":x:"),
)
KEYS = {"verified", "partial", "failed", "stale", "unverified", "untested"}


def page(root, name, matter):
    path = root / (name + ".md")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("---\n" + json.dumps(matter, ensure_ascii=False) + "\n---\n", encoding="utf-8")


def prepare(root, no_map):
    for directory in ("_includes", "_layouts"):
        shutil.copytree(STATIC / directory, root / directory)
    data = root / "_data"
    data.mkdir()
    shutil.copy(STATIC / "_data/verification_labels.json", data)
    if not no_map:
        (data / "verify_status.json").write_text(json.dumps({p: s for p, s, _ in ROWS if s}))
    (root / "_config.yml").write_text(json.dumps({"title": "eez test", "baseurl": "/eezCPLibrary",
        "github": {"repository_url": "https://example.invalid/eez", "owner_name": "test", "repository_name": "test"}}))
    items = [{"path": p, "title": p, "icon": icon} for p, _, icon in ROWS]
    tests = [i for i in items if i["path"].endswith(".cpp")]
    page(root, "index", {"layout": "toppage", "title": "Index",
         "data": {"libraryCategories": [{"name": "daily/demo", "pages": [i for i in items if i not in tests]}],
                  "verificationCategories": [{"name": "verify/demo", "pages": tests}]}})
    for i in items:
        p, test = i["path"], i in tests
        linked = tests if p == ROWS[0][0] else []
        page(root, p, {"layout": "document", "title": p, "permalink": "/" + p + ".html", "data": {
            "path": p, "_pathExtension": "cpp" if test else "hpp", "isVerificationFile": test,
            "verificationStatus": "TEST_WRONG_ANSWER" if i["icon"] == ":x:" else "TEST_ACCEPTED",
            "_isVerificationFailed": i["icon"] == ":x:", "_verificationStatusIcon": i["icon"],
            "verifiedWith": [it["path"] for it in linked], "_extendedVerifiedWith": linked,
            "dependsOn": [], "requiredBy": [], "attributes": {"links": []}, "code": "", "bundledCode": ""}})


class StatusView(HTMLParser):
    def __init__(self, html):
        super().__init__()
        self.cards, self.filters, self.detail, self.relations = {}, [], [], []
        self.feed(html)

    def handle_starttag(self, tag, attributes):
        a = dict(attributes)
        if "data-library-card" in a:
            self.cards[a["data-path"]] = a["data-status"]
        if a.get("data-filter-group") == "status":
            self.filters.append(a["data-filter-value"])
        classes = a.get("class", "").split()
        if "document-status" in classes:
            self.detail.append(a["data-status"])
            assert "is-" + a["data-status"] in classes
        if "relation-status" in classes:
            self.relations.append(a["data-status"])


def check(root, no_map):
    expected = {p: s if not no_map and s in KEYS else "unverified" for p, s, _ in ROWS}
    index = StatusView((root / "index.html").read_text())
    assert index.cards == expected, (index.cards, expected)
    assert set(index.filters) == KEYS | {"all"}
    for p, status in expected.items():
        html = (root / (p + ".html")).read_text()
        parsed = StatusView(html)
        assert parsed.detail == [status], (p, parsed.detail, status)
        assert "TEST_WRONG_ANSWER" not in html and "TEST_ACCEPTED" not in html
        assert ('>検証ワークフロー ↗</a>' in html) == (status == "failed")
        if p == ROWS[0][0]:
            assert parsed.relations == [expected[path] for path, _, _ in ROWS if path.endswith(".cpp")]
    print(f"PASS index {len(expected)} cards, 7 filters, {len(expected)} detail pages, 6 relation badges (map={'absent' if no_map else 'present'})")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jekyll", default="jekyll", help="Jekyll executable or wrapper")
    args = parser.parse_args()
    for no_map in (False, True):
        with tempfile.TemporaryDirectory() as tmp:
            src, out = Path(tmp, "site"), Path(tmp, "html")
            src.mkdir()
            prepare(src, no_map)
            subprocess.run([args.jekyll, "build", "--safe", "--source", str(src),
                            "--destination", str(out), "--quiet"], cwd=src, check=True)
            check(out, no_map)
