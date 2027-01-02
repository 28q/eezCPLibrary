"""CI: audit static dashboard route/guide data and adapt it for existing rank tests."""
import argparse
import gzip
import json
from pathlib import Path
import yaml


def read(path):
    return json.loads(path.read_bytes())


def read_catalog(site):
    compact = read(site / "assets/catalog-index.json")
    rich = read(site / "assets/catalog-guides.json")
    assert compact["v"] == rich["v"] == 1
    assert len(compact["rev"]) == 64 and compact["rev"] == rich["rev"], "catalog revision mismatch"
    return compact, rich


def records(compact, rich):
    """The same inputs consumed by check-search.cjs/test-home-facets.cjs."""
    result = []
    for path, title, kind, status, category, tags, examples in compact["cards"]:
        attrs = {"data-path": path, "data-title": title, "data-kind": kind,
                 "data-status": status, "data-category": category}
        statement = None
        if tags is not None:
            attrs["data-tags"] = tags
            statement, *fields = rich["cards"][path]
            names = ("problem", "summary", "how", "cost", "given", "find", "constraints")
            assert len(fields) == len(names), path
            attrs.update({"data-guide-" + name: content for name, content in zip(names, fields)})
        if examples is not None:
            attrs["data-guide-examples"] = json.dumps(examples, ensure_ascii=False)
        result.append([attrs, statement])
    return result


def operations(compact, rich):
    result = []
    for ident, family, title, path, aliases, anchor in compact["operations"]:
        problem, answer = rich["operations"][ident]
        op = dict(id=ident, family=family, title=title, path=path, aliases=aliases, problem=problem, result=answer)
        if anchor is not None:
            op["anchor"] = anchor
        result.append(op)
    return result


def check(site, source):
    compact, rich = read_catalog(site)
    labels = read(source / "_data/verification_labels.json")
    statuses = read(source / "_data/verify_status.json")
    assert compact["labels"] == labels
    # Independent source of truth, not for example the first 48 HTML cards
    # or lists returned from the index generator being tested.
    top = yaml.safe_load((source / "index.md").read_text().split("\n---\n", 1)[0])["data"]
    expected, vrows = {}, {}
    for category in top["libraryCategories"]:
        name = category["name"].lower()
        is_test = name.split("/")[0] in {"tests", "benchmarks", "verify", "verification"}
        for item in category["pages"]:
            p = item["path"]
            assert p not in expected and p not in vrows, p
            (vrows if is_test else expected)[p] = (item["title"], "verification" if is_test else "library",
                                                    "verification" if is_test else name)
    for category in top["verificationCategories"]:
        for item in category["pages"]:
            p = item["path"]
            assert p not in expected and p not in vrows, p
            vrows[p] = (item["title"], "verification", "verification")
    expected.update(vrows)
    paths = [row[0] for row in compact["cards"]]
    assert paths == list(expected), "missing, duplicated or reordered dashboard path"
    guides = {**read(source / "_data/fps_search.json"), **read(source / "_data/problems.json")}
    guided = set()
    for p, title, kind, status, cat, tags, examples in compact["cards"]:
        assert (title, kind, cat) == expected[p], p
        assert status == labels.get(statuses.get(p), labels["unverified"])["key"], p
        # These links have moved out of the HTML; the all-pages HTML auditor
        # no longer sees them. Verify the .html target of every client row.
        assert not p.startswith("/") and ".." not in p.split("/"), p
        assert (site / (p + ".html")).is_file(), f"missing catalog route: {p}"
        if kind == "library" and p in guides:
            g = guides[p]
            guided.add(p)
            tag = g.get("tags", "")
            if isinstance(tag, list):
                tag = json.dumps(tag, ensure_ascii=False)
            assert tags == " ".join([tag, *(g.get("examples") or {})]), p
            assert examples == g.get("examples"), p
            assert rich["cards"][p] == [
                g.get("statement") or g.get("summary") or g["problem"],
                g["problem"], g.get("summary", ""), g.get("search_how") or g["how"], g["cost"],
                *(" ".join(g.get(field, [])) for field in ("given", "find", "constraints"))], p
        else:
            assert tags is None and examples is None, p
    assert set(rich["cards"]) == guided
    pc, po = compact["preview"]["cards"], compact["preview"]["operations"]
    assert len(pc) <= 48 and len(po) <= 48, "landing preview includes too much rich data"
    for path, pair in pc.items():
        assert pair == [rich["cards"][path][0], rich["cards"][path][4]], path
    for ident, pair in po.items():
        assert pair == rich["operations"][ident], ident
    ops = operations(compact, rich)
    authored = [row for batch in sorted((source / "_data/sequence_operations").glob("*.json"))
                for row in read(batch)]
    assert ops == authored, "missing, changed or reordered operation; includes aliases and anchors"
    ids = {op["id"] for op in ops}
    assert len(ids) == len(ops) and ids == set(rich["operations"])
    # Sanity limit is in compressed bytes per row, not a fixed catalog size:
    # growing a healthy catalog should not fail the build.
    for file in ("catalog-index.json", "catalog-guides.json"):
        raw = (site / "assets" / file).read_bytes()
        size = len(gzip.compress(raw, mtime=0))
        print(f"{file}: {len(raw):,} bytes, {size:,} gzip; revision {compact['rev'][:12]}")
        if file == "catalog-index.json":
            assert size <= 16384 + 82 * (len(paths) + len(ops)), "unexpectedly large title index"
    print(f"Dashboard index: {len(paths)} ordered routes, {len(guided)} guides, {len(ops)} operations")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("site", type=Path)
    p.add_argument("source", type=Path)
    args = p.parse_args()
    check(args.site, args.source)
