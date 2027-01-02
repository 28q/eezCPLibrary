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
        for field in ("problem", "result"):
            prose = re.sub(r"`[^`]+`", "", op[field])
            # A subscript followed by parentheses becomes an unintended Markdown link.
            assert not re.search(r"\]\s*\(", prose), ("unexpected Markdown link; use inline code for formulas", op["id"], field)
            assert prose.count("$") % 2 == 0, ("unclosed math", op["id"], field)
            prose = re.sub(r"\$[^$]+\$", "", prose)
            assert not re.search(r"\\[A-Za-z]+", prose), ("TeX outside math", op["id"], field)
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

# One explicit home for every operation, including the older 40 named entries.
# The six lane files are separate so a new category never requires changing another lane.
sections = manifests.parent / "sequence_operation_sections"
assigned = {}; declared = set()
for family in sorted(families):
    groups = json.loads((sections / (family + ".json")).read_text())
    assert isinstance(groups, list) and groups, family
    labels = set()
    for group in groups:
        assert {"id", "label", "ids"} <= set(group) <= {"id", "label", "ids", "description"} and slug.fullmatch(group["id"]), group
        if "description" in group:
            assert isinstance(group["description"], str) and group["description"].strip(), group
        pair = (family, group["id"])
        assert pair not in declared and group["label"] not in labels and group["label"].strip(), pair
        assert isinstance(group["ids"], list) and group["ids"], pair
        declared.add(pair); labels.add(group["label"])
        for ident in group["ids"]:
            assert ident not in assigned, ("multiple subcategories", ident)
            assigned[ident] = pair
assert set(assigned) == ids, ("unclassified or stale IDs", sorted(ids-set(assigned)), sorted(set(assigned)-ids))
for op in ops:
    assert assigned[op["id"]][0] == op["family"], op

class Live(HTMLParser):
    def __init__(self):
        super().__init__()
        self.rows, self.ids, self.links = [], set(), {}
        self.entry = None
        self.groups = []
        self.facets, self.row_facets, self.stack = set(), {}, []
        self.catalog_json = None
        self.script = False
        self.code_text, self.current_code = [], None
    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if self.entry and tag == "code": self.current_code = ""
        if "id" in a: self.ids.add(a["id"])
        if tag == "script" and a.get("id") == "sequence-operation-catalog":
            self.script = True
            self.catalog_json = ""
        if tag == "details":
            family, section = self.stack[-1] if self.stack else (None,None)
            if "data-op-family" in a:
                family, section = a["data-op-family"], None
                self.groups.append(family)
            if "data-op-sub" in a:
                section = a["data-op-sub"]
                assert family and (family,section) not in self.facets and a.get("data-op-label")
                self.facets.add((family,section))
            self.stack.append((family,section))
        if tag == "li" and "data-op-id" in a:
            self.entry = a["data-op-id"]
            self.rows.append(self.entry)
            self.row_facets[self.entry] = self.stack[-1] if self.stack else None
        if self.entry and tag == "a": self.links[self.entry] = a["href"]
    def handle_data(self, data):
        if self.script: self.catalog_json += data
        if self.current_code is not None: self.current_code += data
    def handle_endtag(self, tag):
        if tag == "code" and self.current_code is not None:
            self.code_text.append(self.current_code)
            self.current_code = None
        if tag == "details" and self.stack: self.stack.pop()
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
    assert view.facets == declared and view.row_facets == assigned, "rendered subcategory membership"
    expected_code = [text for op in ops for field in ("problem", "result")
                     for text in re.findall(r"`([^`]+)`", op[field])]
    assert sorted(view.code_text) == sorted(expected_code), "catalog code must render as code, not AsciiMath"
    full = Live(); full.feed((site / "index.html").read_text())
    # The homepage no longer embeds the operation catalog; every field,
    # including each href anchor, now round-trips through the two static files.
    assert full.catalog_json is None, "catalog duplicated in the initial HTML"
    sys.path.insert(0, str(Path(__file__).parent / "status"))
    from check_catalog import operations, read_catalog
    embedded = operations(*read_catalog(site))
    assert sorted(embedded, key=lambda x: x["id"]) == sorted(ops, key=lambda x: x["id"])
    anchor_ids = {}
    for path in headers:
        guide = site / (path + ".html")
        assert guide.is_file(), ("operation detail missing from actual Jekyll preview", path)
        html = guide.read_text()
        try:
            compare_examples(documents[(root / path).resolve()].read_text(), html)
        except ValueError as e:
            raise ValueError(f"{path}: {e}") from e
        if any(op.get("anchor") for op in headers[path]):
            actual = Live(); actual.feed(html); anchor_ids[path] = actual.ids
    for op in ops:
        u = urlsplit(view.links[op["id"]])
        assert not u.scheme and not u.netloc and u.path.endswith("/"+op["path"]+".html"), op
        assert unquote(u.fragment) == op.get("anchor", ""), op
        if op.get("anchor"):
            assert op["anchor"] in anchor_ids[op["path"]], op

print(f"{len(ops)} unique operations, {len(headers)} documented headers, {len(families)} families, {len(declared)} subcategories")
