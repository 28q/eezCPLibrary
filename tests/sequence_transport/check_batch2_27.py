"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_27.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_27.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_27.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_27.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug in ("cf723f","cf1515f"):
                inp=iter(map(int,sample["Input"].split())); n,m=next(inp),next(inp)
                answer=output.split(); assert answer[0].lower()==sample["Output"].split()[0].lower()
                if answer[0].lower()=="no":
                    assert len(answer)==1
                    continue
                root=list(range(n+1))
                def find(x):
                    while root[x]!=x:
                        root[x]=root[root[x]];x=root[x]
                    return x
                if slug=="cf1515f":
                    cost=next(inp); stock=[0]+[next(inp) for _ in range(n)]
                    e=[(next(inp),next(inp)) for _ in range(m)]; keys=list(map(int,answer[1:]))
                    assert len(keys)==n-1 and len(set(keys))==n-1
                    for j in keys:
                        assert 1<=j<=m
                        a,b=map(find,e[j-1]); assert a!=b and stock[a]+stock[b]>=cost
                        root[b]=a;stock[a]+=stock[b]-cost
                else:
                    e={tuple(sorted((next(inp),next(inp)))) for _ in range(m)}
                    s,t,ds,dt=next(inp),next(inp),next(inp),next(inp)
                    a=list(map(int,answer[1:]));assert len(a)==2*(n-1) and a.count(s)<=ds and a.count(t)<=dt
                    for x,y in zip(a[::2],a[1::2]):
                        assert tuple(sorted((x,y))) in e
                        x,y=find(x),find(y);assert x!=y;root[x]=y
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
