"""Check authored catalog before Jekyll; optionally check the actual rendered page."""
from collections import defaultdict
from html.parser import HTMLParser
import json
from pathlib import Path
import re
import sys
from urllib.parse import urlsplit, unquote

sys.path.insert(0, str(Path(__file__).parent / "tests/sequence-operations"))
from rendered_guides import compare_examples, source_examples, self_test
self_test()

root = Path(__file__).resolve().parents[2]
manifests = root / ".verify-helper/docs/static/_data/sequence_operations"
families = {"perm", "range", "text", "multiset", "grid", "transport"}
keys = {"id", "family", "title", "problem", "result", "path", "aliases"}
slug = re.compile(r"[a-z0-9]+(?:-[a-z0-9]+)*\Z")
documents = {}
for file in (root / "docs").rglob("*.md"):
    content = file.read_text()
    match = re.search(r"^documentation_of:\s*([^\n]+)$", content[:1300], re.M)
    if match:
        target = (file.parent / match.group(1).strip().strip("\"'")).resolve()
        documents[target] = file

ops, ids, locations, titles = [], set(), set(), set()
headers = defaultdict(list)
for path in sorted(manifests.glob("*.json")):
    data = json.loads(path.read_text())
    assert isinstance(data, list) and data, path
    for op in data:
        assert isinstance(op, dict) and keys <= set(op) <= keys | {"anchor"}, (path, op)
        assert all(isinstance(op[k], str) and op[k].strip() for k in keys - {"aliases"}), op
        assert slug.fullmatch(op["id"]) and op["id"] not in ids, op["id"]
        assert op["title"] not in titles, op["title"]
        assert op["family"] in families, op
        assert re.fullmatch(r"(?:daily|fast)/[A-Za-z0-9_./-]+\.hpp", op["path"]), op
        assert ".." not in op["path"].split("/") and (root / op["path"]).is_file(), op
        assert (root / op["path"]).resolve() in documents, op["path"]
        assert isinstance(op["aliases"], list) and op["aliases"] and all(isinstance(x, str) and x.strip() for x in op["aliases"]), op["id"]
        anchor = op.get("anchor", "")
        loc = (op["path"], anchor)
        assert loc not in locations, loc
        if "anchor" in op:
            assert slug.fullmatch(anchor), op
            source = documents[(root / op["path"]).resolve()].read_text()
            pattern = r"""(?:\bid=["']%s["']|\{[^}\n]*#%s(?:\s|\}))""" % (re.escape(anchor), re.escape(anchor))
            assert len(re.findall(pattern, source)) == 1, ("missing or repeated guide anchor", loc)
        headers[loc[0]].append(op)
        locations.add(loc); ids.add(op["id"]); titles.add(op["title"]); ops.append(op)
for path, group in headers.items():
    if len(group) > 1:
        assert all("anchor" in row for row in group), ("shared guide requires per-family anchor", path)
    assert len({row["family"] for row in group}) == 1, ("choose one category for a shared header", path)

class Live(HTMLParser):
    def __init__(self):
        super().__init__()
        self.rows, self.ids, self.links = [], set(), {}
        self.entry = None
        self.groups = []
        self.catalog_json = None
        self.script = False
    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if "id" in a: self.ids.add(a["id"])
        if tag == "script" and a.get("id") == "sequence-operation-catalog":
            self.script = True
            self.catalog_json = ""
        if tag == "details" and "data-op-family" in a: self.groups.append(a["data-op-family"])
        if tag == "li" and "data-op-id" in a:
            self.entry = a["data-op-id"]
            self.rows.append(self.entry)
        if self.entry and tag == "a": self.links[self.entry] = a["href"]
    def handle_data(self, data):
        if self.script: self.catalog_json += data
    def handle_endtag(self, tag):
        if tag == "li": self.entry = None
        if tag == "script": self.script = False

for path in headers:
    authored = documents[(root / path).resolve()]
    try:
        source_examples(authored.read_text())
    except ValueError as e:
        raise ValueError(f"{authored}: {e}") from e

if len(sys.argv) > 1:
    site = Path(sys.argv[1])
    view = Live(); view.feed((site / "sequence-operations/index.html").read_text())
    assert set(view.rows) == ids and len(view.rows) == len(ids), (len(view.rows), len(ids))
    assert set(view.groups) == {op["family"] for op in ops}, view.groups
    full = Live(); full.feed((site / "index.html").read_text())
    embedded = json.loads(full.catalog_json)
    assert sorted(embedded, key=lambda x: x["id"]) == sorted(ops, key=lambda x: x["id"])
    for path in headers:
        guide = site / (path + ".html")
        if guide.exists():
            try:
                compare_examples(documents[(root / path).resolve()].read_text(), guide.read_text())
            except ValueError as e:
                raise ValueError(f"{path}: {e}") from e
    for op in ops:
        u = urlsplit(view.links[op["id"]])
        assert not u.scheme and not u.netloc and u.path.endswith("/"+op["path"]+".html"), op
        assert unquote(u.fragment) == op.get("anchor", ""), op
        guide = site / (op["path"]+".html")
        # On PR preview, new headers may be unavailable on gh-pages.
        # Source and authored anchors are always checked above.
        if guide.exists() and op.get("anchor"):
            actual = Live(); actual.feed(guide.read_text()); assert op["anchor"] in actual.ids, op
print(f"{len(ops)} unique operations, {len(headers)} documented headers, {len(families)} supported families")
