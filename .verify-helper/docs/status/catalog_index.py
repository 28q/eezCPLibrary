"""Generate static, version-matched dashboard payloads before Jekyll.

Input: the verification helper's actual homepage inventory (including its order),
the authored guide tables and the current evidence-based badge map.  Do not use
the filesystem as the inventory: that can expose unbuilt or private files.
"""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import yaml

COMPACT = Path("assets/catalog-index.json")
RICH = Path("assets/catalog-guides.json")
NON_LIB_DIRS = frozenset(("verify", "verification", "tests", "benchmarks"))


def encode(obj):
    return (json.dumps(obj, ensure_ascii=False, separators=(",", ":")) + "\n").encode("utf-8")


def load(path):
    return json.loads(path.read_bytes())


def inventory(markdown):
    raw = markdown.decode("utf-8").replace("\r\n", "\n")
    if not raw.startswith("---\n"):
        raise ValueError("missing index.md YAML front matter")
    header, end, _body = raw[4:].partition("\n---\n")
    if not end:
        raise ValueError("unterminated index.md YAML front matter")
    return yaml.safe_load(header)["data"]


def card_order(data):
    secondary = []
    for group in data["libraryCategories"]:
        if group["name"].split("/", 1)[0] in NON_LIB_DIRS:
            secondary.append(group)
        else:
            for item in group["pages"]:
                yield item, "library", group["name"].lower()
    for group in secondary + data["verificationCategories"]:
        for item in group["pages"]:
            yield item, "verification", "verification"


def make(index_md, data_dir, statuses):
    data = inventory(index_md)
    labels = load(data_dir / "verification_labels.json")
    guides = {**load(data_dir / "fps_search.json"), **load(data_dir / "problems.json")}
    rows, details, seen = [], {}, set()
    for item, kind, category in card_order(data):
        path = item["path"]
        if path in seen:
            raise ValueError("duplicate dashboard path: " + path)
        seen.add(path)
        state = statuses.get(path)
        status = labels.get(state, labels["unverified"])["key"]
        guide = guides.get(path) if kind == "library" else None
        tags, examples = None, None
        if guide is not None:
            examples = guide.get("examples")
            raw_tags = guide.get("tags", "")
            # A few historical guides use arrays. The previous Liquid escape
            # filter stringified these as Ruby arrays (not space-joined tags).
            if isinstance(raw_tags, list):
                raw_tags = json.dumps(raw_tags, ensure_ascii=False)
            tags = " ".join([raw_tags, *(examples or {})])
            problem = guide.get("problem") or ""
            summary = guide.get("summary") or ""
            details[path] = [
                guide.get("statement") or summary or problem, problem, summary,
                guide.get("search_how") or guide.get("how") or "", guide.get("cost") or "",
                *(" ".join(guide.get(key) or []) for key in ("given", "find", "constraints"))]
        rows.append([path, item["title"], kind, status, category, tags, examples])
    ops, op_details = [], {}
    for batch in sorted((data_dir / "sequence_operations").glob("*.json")):
        for op in load(batch):
            ident = op["id"]
            if ident in op_details:
                raise ValueError("duplicate operation id: " + ident)
            ops.append([ident, op["family"], op["title"], op["path"], op["aliases"], op.get("anchor")])
            op_details[ident] = [op["problem"], op["result"]]
    # Keep captions for the initial viewport without eagerly fetching all guide
    # text. Existing empty-query order is stable non-helper-first for libraries,
    # and stable operation groups (by first-seen header) for problems.
    groups = {}
    for ident, _family, _title, path, _aliases, _anchor in ops:
        groups.setdefault(path, []).append(ident)
    libraries = sorted((row for row in rows if row[2] == "library"),
                       key=lambda r: r[5] is None and r[0] not in groups)
    preview_ids = [ident for group in groups.values() for ident in group][:48]
    preview = {"cards": {r[0]: [details[r[0]][0], details[r[0]][4]]
                         for r in libraries[:48] if r[0] in details},
               "operations": {key: op_details[key] for key in preview_ids}}
    compact = {"v": 1, "labels": labels, "cards": rows, "operations": ops, "preview": preview}
    rich = {"v": 1, "cards": details, "operations": op_details}
    # Same revision pair after every deterministic rebuild; refuse to join
    # a cached catalog from one release to guide text from another.
    digest = sha256(encode(compact))
    digest.update(encode(rich))
    compact["rev"] = rich["rev"] = digest.hexdigest()
    return {COMPACT: encode(compact), RICH: encode(rich)}


def write_preview(preview):
    files = make((preview / "index.md").read_bytes(), preview / "_data",
                 load(preview / "_data/verify_status.json"))
    for dest, raw in files.items():
        path = preview / dest
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(raw)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("preview", type=Path, help="final overlaid Jekyll source tree")
    write_preview(parser.parse_args().preview)
