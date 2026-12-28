"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_44.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_44.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_44.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_44.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug in {"cf639b","cf767c","cf963b"}:
                raw=list(map(int,sample["Input"].split()));n=raw[0];tokens=output.split();expected=sample["Output"].split()
                if expected[0] in {"NO","-1"}:assert tokens==expected
                elif slug=="cf639b":
                    _,d,h=raw;g=[[] for _ in range(n)];e=list(map(int,tokens));assert len(e)==2*(n-1)
                    for x,y in zip(e[::2],e[1::2]):
                        assert 1<=x<=n and 1<=y<=n and x!=y;g[x-1].append(y-1);g[y-1].append(x-1)
                    def dist(s):
                        a=[-1]*n;a[s]=0;q=[s]
                        for u in q:
                            for v in g[u]:
                                if a[v]<0:a[v]=a[u]+1;q.append(v)
                        assert min(a)>=0;return a
                    a=dist(0);assert max(a)==h and max(dist(a.index(h)))==d
                elif slug=="cf767c":
                    u,v=[int(x)-1 for x in tokens];p=[x-1 for x in raw[1::2]];w=raw[2::2]
                    assert 0<=u<n and 0<=v<n and u!=v and p[u]!=-1 and p[v]!=-1
                    sums={}
                    for i,x in enumerate(w):
                        while p[i]!=-1 and i not in {u,v}:i=p[i]
                        sums[i]=sums.get(i,0)+x
                    assert len(sums)==3 and len(set(sums.values()))==1
                else:
                    assert tokens[0]=="YES";o=[int(x)-1 for x in tokens[1:]];assert sorted(o)==list(range(n))
                    g=[set() for _ in range(n)]
                    for i,j in enumerate(raw[1:]):
                        if j:g[i].add(j-1);g[j-1].add(i)
                    for i in o:
                        assert len(g[i])%2==0
                        for j in g[i]:g[j].remove(i)
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
