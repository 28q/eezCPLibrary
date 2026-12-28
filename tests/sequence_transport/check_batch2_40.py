"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_40.json"
cxx = os.environ.get("CXX", "g++")
with tempfile.TemporaryDirectory() as tmp:
    cases = []
    calls = []
    for i, row in enumerate(json.loads(manifest.read_text())):
        guide = root / "docs/algorithm" / (Path(row["path"]).stem + ".md")
        snippets = re.findall(r"~~~cpp\n(.*?)\n~~~", guide.read_text(), re.S)
        assert len(snippets) == 1, guide
        cases.append(snippets[0].replace("int main() {",f"void example_{i}() {{"))
        calls.append(f"example_{i}();")
    examples = Path(tmp) / "examples.cpp"
    examples.write_text("\n".join([*cases, "int main(){" + "".join(calls) + "}"]))
    for src in (examples, root/"tests/sequence_transport/batch2_40.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_40.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_40.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug == "uva11167":
                inp = iter(map(int,sample["Input"].split()))
                actual = iter(output.splitlines())
                expected = [s for s in sample["Output"].splitlines() if s.startswith("Case")]
                for header in expected:
                    n,m = next(inp),next(inp)
                    jobs=[(next(inp),next(inp),next(inp)) for _ in range(n)]
                    assert next(actual) == header
                    if header.endswith("No"): continue
                    load = {}
                    for amt,start,end in jobs:
                        line = next(actual)
                        intervals = [(int(a),int(b)) for a,b in re.findall(r"\((\d+),(\d+)\)",line)]
                        assert int(line.split()[0]) == len(intervals) and sum(b-a for a,b in intervals)==amt
                        assert all(start<=a<b<=end for a,b in intervals)
                        assert all(p[1]<=q[0] for p,q in zip(intervals,intervals[1:]))
                        for a,b in intervals:
                            for h in range(a,b): load[h]=1+load.get(h,0)
                    assert max(load.values(),default=0)<=m
                assert next(actual,None) is None
            elif slug == "firetrucksarered" and sample["Output"].strip() != "impossible":
                data = iter(map(int,sample["Input"].split())); n=next(data)
                labels=[{next(data) for _ in range(next(data))} for _ in range(n)]
                adj=[[] for _ in range(n)]; lines=output.splitlines()
                assert len(lines)==n-1
                for row in lines:
                    a,b,x=map(int,row.split());a-=1;b-=1
                    assert 0<=a<n and 0<=b<n and x in labels[a] and x in labels[b]
                    adj[a].append(b);adj[b].append(a)
                seen={0};stack=[0]
                while stack:
                    for b in adj[stack.pop()]:
                        if b not in seen: seen.add(b);stack.append(b)
                assert len(seen)==n
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
