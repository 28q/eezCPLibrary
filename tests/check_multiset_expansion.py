"""Compile and run the authored examples and independent tests for expanded bag operations."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
flags = [os.environ.get("CXX", "g++"), "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic-errors", "-I", str(root)]
meta = root / ".verify-helper/docs/static/_data"
cards = [r for p in sorted((meta / "sequence_operations").glob("*.json")) for r in json.loads(p.read_text())]
all_ids = [r["id"] for r in cards]
assert len(all_ids) == len(set(all_ids))
sections = json.loads((meta / "sequence_operation_sections/multiset.json").read_text())
members = [i for s in sections for i in s["ids"]]
assert len(members) == len(set(members)) and set(members) == {r["id"] for r in cards if r["family"] == "multiset"}
with tempfile.TemporaryDirectory() as d:
    work = Path(d)
    exe = work / "run"
    def run(src):
        subprocess.run([*flags,str(src),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)
    examples = []
    for p in sorted((meta / "sequence_operations").glob("multiset2_*.json")):
        for r in json.loads(p.read_text()):
            h = Path(r["path"]); assert (root/h).is_file()
            guide = (root / "docs" / h.relative_to("daily").with_suffix(".md")).read_text()
            assert "{{" not in guide and "{%" not in guide and r["title"] in guide
            snippets = re.findall(r"^~~~cpp\n(.*?)^~~~\s*$", guide, re.M|re.S)
            assert snippets
            for snippet in snippets:
                example = work / "example.cpp"; example.write_text(snippet)
                run(example); examples.append(r["id"])
    assert examples
    print(f"{len(examples)} examples passed",flush=True)
    for p in sorted((root / "tests").glob("multiset_expansion_*.cpp")): run(p)
