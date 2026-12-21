"""Render pinned local Library Checker evidence; do not execute drivers or edit oj-verify's cache."""
import argparse
import hashlib
import json
import os
import re
from functools import lru_cache
from pathlib import Path, PurePosixPath


def no_duplicate_keys(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate key: {key}")
        result[key] = value
    return result


def require(ok, message):
    if not ok:
        raise ValueError(f"invalid verification manifest: {message}")


def hex_digest(value, length):
    return isinstance(value, str) and re.fullmatch(f"[0-9a-f]{{{length}}}", value) is not None


def relative(value):
    require(isinstance(value, str) and value and "\\" not in value and "\x00" not in value, "path")
    path = PurePosixPath(value)
    require(not path.is_absolute() and path.parts and str(path) == value
            and not any(x in (".", "..", ".git") for x in path.parts), "repository path")
    return path


def render(manifest, root):
    require(manifest.get("schema") == 1, "schema")
    root = Path(root).resolve(strict=True)
    blobs = manifest["files_sha256"]
    problems = manifest["problems"]
    drivers = manifest["drivers"]
    revs = manifest["observed_revisions"]
    require(isinstance(revs, list) and revs and all(hex_digest(x, 40) for x in revs), "revisions")
    require(hex_digest(manifest["fixture_revision"], 40), "fixture revision")
    require(isinstance(blobs, dict) and blobs and isinstance(drivers, dict) and drivers, "files/drivers")

    @lru_cache(maxsize=None)
    def locate(name):
        parts = relative(name).parts
        q = root
        for part in parts:
            q = q / part
            if q.is_symlink():
                return None  # No traversal through replaced files/directories.
        return q

    @lru_cache(maxsize=None)
    def matches(name):
        q = locate(name)
        expected = blobs[name]
        require(hex_digest(expected, 64), "file digest")
        if q is None:
            return False
        try:
            return q.is_file() and hashlib.sha256(q.read_bytes()).hexdigest() == expected
        except OSError:
            return False

    @lru_cache(maxsize=None)
    def absent(name):
        q = locate(name)
        return q is not None and not os.path.lexists(q)

    config = ".verify-helper/config.toml"
    complete_config = config in blobs and matches(config)
    # An -I <repository> search can also shadow headers reached from the toolchain.
    system_search_unchanged = all(absent(h) for h in manifest["system_include_sentinels"])
    states = {}
    for p, row in drivers.items():
        require(str(relative(p)).startswith("verify/") and p.endswith(".test.cpp"), "driver path")
        require(row["observed_revision"] in revs, "driver revision")
        problem = row["problem"]
        require(re.fullmatch(r"[a-z0-9_]+", problem) and problem in problems, "problem")
        official = problems[problem]
        require(hex_digest(official["case_set_sha256"], 64), "case-set digest")
        require(relative(official["directory"]).name == problem, "official fixture directory")
        a, b = row["canonical_output"], row["official_checker"]
        n = official["cases"]
        require(type(n) is int and n > 0 and type(a) is int and type(b) is int
                and a >= 0 and b >= 0 and a + b == n, "complete nonempty suite")
        headers = row["headers"]
        require(isinstance(headers, list) and len(headers) == len(set(headers))
                and p not in headers and all(h in blobs for h in [p, *headers]), "dependency closure")
        profile = row["include_profile"]
        require(profile in ("repository", "acl"), "include profile")
        current = (complete_config and (profile != "repository" or system_search_unchanged)
                   and all(matches(h) for h in [p, *headers]))
        # Negative include lookups also matter, e.g. if a new local header starts
        # shadowing a previous search result. Inspect names only, never execute code.
        negative = manifest["absent_includes"]
        for f in [p, *headers]:
            entry = negative.get(f, {})
            for group in (["quoted", "root"] if profile == "repository" else ["quoted"]):
                current = current and all(absent(h) for h in entry.get(group, []))
        states[p] = "verified" if current else "stale"
    return states


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--root", type=Path, default=Path("."))
    ap.add_argument("--manifest", type=Path, required=True)
    ap.add_argument("--output", type=Path, required=True)
    a = ap.parse_args()
    with a.manifest.open(encoding="utf-8") as f:
        states = render(json.load(f, object_pairs_hook=no_duplicate_keys), a.root)
    a.output.parent.mkdir(parents=True, exist_ok=True)
    a.output.write_text(json.dumps(states, sort_keys=True, ensure_ascii=False, indent=2) + "\n",
                        encoding="utf-8")
    print(f"Local official-fixture evidence: {sum(s == 'verified' for s in states.values())}"
          f" current, {sum(s == 'stale' for s in states.values())} stale drivers.")


if __name__ == "__main__":
    main()
