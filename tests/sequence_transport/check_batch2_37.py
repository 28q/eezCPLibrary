"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_37.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_37.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_37.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_37.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug in {"cf1141g","cf405e","cf721c","cf1385e"}:
                from collections import Counter
                def verify(raw):
                    it=iter(map(int,sample["Input"].split()));ans=iter(raw.split());n=next(it);result=[]
                    def read():return int(next(ans))
                    def edge(x,y):return tuple(sorted((x,y)))
                    if slug=="cf1141g":
                        k=next(it);c=read();seen=[[] for _ in range(n)]
                        for _ in range(n-1):
                            u,v=next(it)-1,next(it)-1;x=read();assert 1<=x<=c;seen[u].append(x);seen[v].append(x)
                        assert sum(len(set(t))!=len(t) for t in seen)<=k;result.append(c)
                    elif slug=="cf405e":
                        m=next(it);edges=Counter(edge(next(it),next(it)) for _ in range(m))
                        if raw.split()==["No","solution"]:return -1
                        covered=Counter()
                        for _ in range(m//2):
                            u,v,w=read(),read(),read();assert u!=w;covered[edge(u,v)]+=1;covered[edge(v,w)]+=1
                        assert covered==edges;result.append(m//2)
                    elif slug=="cf721c":
                        m,limit=next(it),next(it);roads={(next(it),next(it)):next(it) for _ in range(m)};k=read();seq=[read() for _ in range(k)]
                        assert seq[0]==1 and seq[-1]==n and len(set(seq))==k and sum(roads[p] for p in zip(seq,seq[1:]))<=limit;result.append(k)
                    else:
                        for _ in range(n):
                            v,m=next(it),next(it);r=[(next(it),next(it),next(it)) for _ in range(m)];x=next(ans);assert x in {"YES","NO"};result.append(x)
                            if x=="NO":continue
                            arcs=[(read(),read()) for _ in range(m)]
                            assert Counter(edge(a,b) for a,b in arcs)==Counter(edge(a,b) for _,a,b in r) and not (Counter((a,b) for fixed,a,b in r if fixed)-Counter(arcs))
                            deg=[0]*v;g=[[] for _ in deg]
                            for a,b in arcs:deg[b-1]+=1;g[a-1].append(b-1)
                            q=[a for a,d in enumerate(deg) if not d]
                            for a in q:
                                for b in g[a]:
                                    deg[b]-=1
                                    if not deg[b]:q.append(b)
                            assert len(q)==v
                    assert next(it,None) is None and next(ans,None) is None;return result
                assert verify(output)==verify(sample["Output"])
            else:
                assert output.split() == sample["Output"].split(), (slug,i,output)
    print(sum(map(len, fixtures.values())), "official samples passed")
