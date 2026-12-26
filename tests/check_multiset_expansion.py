"""Compile and run the authored examples and independent tests for expanded bag operations."""
import json
import math
import os
from pathlib import Path
import re
import sys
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
batch = sys.argv[1] if len(sys.argv)>1 else None
if batch and not re.fullmatch(r"[0-9]{2}",batch): raise ValueError(batch)
with tempfile.TemporaryDirectory() as d:
    work = Path(d)
    exe = work / "run"
    def run(src):
        subprocess.run([*flags,str(src),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)
    examples = []
    for p in sorted((meta / "sequence_operations").glob("multiset2_*.json")):
        if batch and p.stem[-2:]!=batch:continue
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
    for p in sorted((root / "tests").glob("multiset_expansion_[0-9][0-9].cpp")):
        if not batch or p.stem[-2:]==batch:run(p)
    for fixture in sorted((root / "tests").glob("multiset_expansion_[0-9][0-9]_samples.json")):
        if batch and fixture.stem.split("_")[2]!=batch:continue
        src=fixture.with_suffix(".cpp")
        subprocess.run([*flags,str(src),"-o",str(exe)],check=True)
        samples=0
        for task,record in json.loads(fixture.read_text()).items():
            for case,answer in record["cases"]:
                actual=subprocess.run([str(exe),task],input=case,capture_output=True,text=True,check=True).stdout
                if record.get("validator") == "three-counter-witness":
                    words = case.split()
                    n, *stock = map(int, words[:4])
                    out, expected = actual.split(), answer.split()
                    assert out and out[0] == expected[0], (task,case,actual)
                    if out[0] == "No":
                        assert len(out) == 1
                    else:
                        assert len(stock)==3 and len(out)==n+1 and len(words)==n+4
                        for pair, dest in zip(words[4:], out[1:]):
                            assert len(dest)==1 and dest in pair, (task,case,actual)
                            source = next(c for c in pair if c != dest)
                            stock[ord(source)-65] -= 1
                            stock[ord(dest)-65] += 1
                            assert min(stock)>=0, (task,case,actual)
                elif "rel_tol" in record:
                    assert len(actual.split())==1 and math.isclose(float(actual),float(answer),rel_tol=record["rel_tol"]),(task,case,actual,answer)
                else:
                    assert actual.split()==answer.split(),(task,case,actual,answer)
                samples+=1
        print(f"{samples} official input/output fixtures passed ({fixture.stem})",flush=True)
