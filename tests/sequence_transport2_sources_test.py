"""Reject normalized contest ID collisions between this transport expansion and the catalog."""
import json
from pathlib import Path
import re
import unicodedata

root = Path(__file__).resolve().parents[1]
folder = root / ".verify-helper/docs/static/_data/sequence_operations"
def tag(alias):
    s = re.sub("[^a-z0-9]", "", unicodedata.normalize("NFKC", alias).casefold())
    s = re.sub("^leetcode", "lc", s)
    return s if re.fullmatch(r"(?:(?:abc|agc|arc|ahc)\d+[a-z]|(?:lc|uva|cses)\d+|cf\d+[a-z]\d*|usaco\d{4}[a-z0-9]+)", s) else None
assert tag("ABC164 E") == tag("ＡＢＣ１６４Ｅ") == tag("ABC164E")
assert tag("LeetCode 882") == tag("LC-882")
assert tag("CSES 1195") == tag("CSES1195")
records = {}
for path in folder.glob("*.json"):
    for row in json.loads(path.read_text()):
        for key in {tag(x) for x in row["aliases"]} - {None}:
            records.setdefault(key, []).append((row["id"],path.stem.startswith("transport2_")))
for key, rows in records.items():
    if any(is_new for _,is_new in rows):
        assert len(rows)==1, ("duplicate normalized source id", key, rows)
print("contest ID cross-check passed")
