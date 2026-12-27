"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_26.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_26.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_26.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_26.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug=="cf858f":
                from collections import Counter
                inp = iter(map(int, sample["Input"].split())); n,m=next(inp),next(inp)
                avail=Counter(tuple(sorted((next(inp),next(inp)))) for _ in range(m))
                out=list(map(int,output.split())); k=out[0]
                assert k==int(sample["Output"].split()[0]) and len(out)==1+3*k
                for j in range(k):
                    a,b,c=out[1+3*j:4+3*j]
                    for edge in (tuple(sorted((a,b))),tuple(sorted((b,c)))):
                        assert avail[edge]>0; avail[edge]-=1
            elif slug=="cf804c":
                inp=iter(map(int,sample["Input"].split())); n,m=next(inp),next(inp)
                out=list(map(int,output.split())); k=out[0]
                assert len(out)==m+1 and all(1<=c<=k for c in out[1:]) and k==int(sample["Output"].split()[0])
                for _ in range(n):
                    bag=[out[next(inp)] for _ in range(next(inp))]
                    assert len(set(bag))==len(bag)
            elif slug=="cf723e":
                from collections import Counter
                inp=iter(map(int,sample["Input"].split())); ref=iter(map(int,sample["Output"].split())); got=iter(map(int,output.split()))
                for _ in range(next(inp)):
                    n,m=next(inp),next(inp); k=next(got); assert k==next(ref)
                    ava=Counter(tuple(sorted((next(inp),next(inp)))) for _ in range(m))
                    bal=[0]*n
                    for _ in range(m):
                        next(ref);next(ref); a,b=next(got),next(got); e=tuple(sorted((a,b)))
                        assert ava[e]>0; ava[e]-=1; bal[a-1]+=1; bal[b-1]-=1
                    assert bal.count(0)==k
                assert next(got,None) is None
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
