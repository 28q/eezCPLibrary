"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_34.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_34.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_34.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_34.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug == "cf685b":
                nums = list(map(int, sample["Input"].split())); n, q = nums[:2]
                p = [-1] + [v-1 for v in nums[2:n+1]]; query = [v-1 for v in nums[n+1:]]
                def valid(raw):
                    cs = [v-1 for v in map(int, raw.split())]
                    assert len(cs) == q
                    for root, center in zip(query, cs):
                        nodes = {root}
                        for v in range(n):
                            if p[v] in nodes: nodes.add(v)
                        assert center in nodes
                        rem = nodes - {center}
                        while rem:
                            component = {next(iter(rem))}; todo = list(component)
                            while todo:
                                v = todo.pop()
                                for w in tuple(rem-component):
                                    if p[w] == v or p[v] == w: component.add(w);todo.append(w)
                            assert 2*len(component) <= len(nodes); rem -= component
                valid(output); valid(sample["Output"])
            elif slug == "cf698b":
                src = list(map(int,sample["Input"].split()))[1:]; n=len(src)
                def valid(raw):
                    cost,*to=map(int,raw.split())
                    assert len(to)==n and all(1<=v<=n for v in to)
                    assert cost==sum(a!=b for a,b in zip(src,to))
                    roots=[i for i in range(n) if to[i]==i+1]; assert len(roots)==1
                    for i in range(n):
                        for _ in range(n): i=to[i]-1
                        assert i==roots[0]
                    return cost
                assert valid(output)==valid(sample["Output"])
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
