"""PR preview only: index real authored operation guides before verification-helper publishes its metadata.

Never called by Verify or deployment. Do not infer verification or transitive bundles from a C++ header.
"""
import json
import re
from pathlib import Path
import sys
import yaml


def split(text):
    if not text.startswith("---\n"):
        raise ValueError("missing YAML front matter")
    head, sep, body = text[4:].partition("\n---\n")
    if not sep:
        raise ValueError("unterminated YAML front matter")
    return yaml.safe_load(head), body


def render(meta, body):
    return "---\n" + yaml.safe_dump(meta, allow_unicode=True, sort_keys=False) + "---\n" + body


def main(root, preview):
    named = {row["path"] for file in (root/".verify-helper/docs/static/_data/sequence_operations").glob("*.json")
             for row in json.loads(file.read_text())}
    index = preview/"index.md"
    top, content = split(index.read_text())
    cats = top["data"]["libraryCategories"]
    by_cat = {c["name"]:c["pages"] for c in cats}
    listed = {p["path"] for c in cats for p in c["pages"]}
    sources = {}
    for doc in (root/"docs").rglob("*.md"):
        raw = doc.read_text()
        match = re.search(r"^documentation_of:\s*([^\n]+)$", raw[:1500], re.M)
        if not match:
            continue
        h = (doc.parent/match.group(1).strip().strip("\"'")).resolve()
        if not h.is_relative_to(root) or h.relative_to(root).as_posix() not in named:
            continue
        head, body = split(raw)
        sources[h.relative_to(root).as_posix()] = head.get("title",h.stem),body
    added = 0
    for target in sorted(named):
        title, body = sources[target]
        page = preview/(target+".md")
        if not page.exists():
            code = (root/target).read_text()
            data = {"path":target, "_pathExtension":"hpp", "code":code,
                    "bundledCode":"// Verification-helper bundle is not available in this PR preview.",
                    "attributes":{}, "dependsOn":[], "requiredBy":[], "verifiedWith":[]}
            page.parent.mkdir(parents=True, exist_ok=True)
            page.write_text(render({"layout":"document","title":title,"documentation_of":target,"data":data},body))
            added += 1
        if target not in listed:
            category = target.rsplit("/",1)[0]
            if category not in by_cat:
                pages = []
                by_cat[category] = pages
                cats.append({"name":category,"pages":pages})
            by_cat[category].append({"path":target,"title":title,"icon":":warning:"})
    index.write_text(render(top,content))
    print(f"Preview-only: {added} missing detail pages materialized from {len(named)} authored headers")


if __name__ == "__main__":
    main(Path.cwd().resolve(), Path(sys.argv[1]).resolve())
