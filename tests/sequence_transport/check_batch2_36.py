"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_36.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_36.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_36.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_36.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug in {"cf1559d2","cf1602d","cf1899f"}:
                def verify(raw):
                    it=iter(map(int,sample["Input"].split())); ans=iter(map(int,raw.split())); n=next(it); key=[]
                    if slug=="cf1602d":
                        a=[0]+[next(it) for _ in range(n)]; b=[0]+[next(it) for _ in range(n)]; k=next(ans);key.append(k)
                        if k!=-1:
                            v=n
                            for _ in range(k):
                                j=next(ans);assert v-a[v]<=j<=v;v=j+b[j]
                            assert v==0
                    elif slug=="cf1559d2":
                        m,x=next(it),next(it)
                        def forest(count):
                            p=list(range(n))
                            def lead(v):
                                while p[v]!=v:v=p[v]
                                return v
                            def link(a,b):
                                u,v=lead(a-1),lead(b-1);assert u!=v;p[u]=v
                            for _ in range(count):link(next(it),next(it))
                            return link
                        a,b=forest(m),forest(x);k=next(ans);key.append(k)
                        for _ in range(k):
                            u,v=next(ans),next(ans);assert 1<=u<=n and 1<=v<=n;a(u,v);b(u,v)
                    else:
                        for _ in range(n):
                            v,q=next(it),next(it);adj=[set() for _ in range(v)]
                            def add(u,w):
                                assert 0<=u<v and 0<=w<v and u!=w and w not in adj[u];adj[u].add(w);adj[w].add(u)
                            def dist(s):
                                d={s:0};path=[s]
                                for u in path:
                                    for w in adj[u]:
                                        if w not in d:d[w]=d[u]+1;path.append(w)
                                return d
                            for _ in range(v-1):add(next(ans)-1,next(ans)-1)
                            assert len(dist(0))==v
                            for _ in range(q):
                                desired=next(it);u,j,k=next(ans),next(ans),next(ans)
                                if u!=-1:
                                    u-=1;j-=1;k-=1;assert 0<=u<v and j in adj[u] and k not in adj[u];adj[u].remove(j);adj[j].remove(u);add(u,k)
                                else:assert j==k==-1
                                assert len(dist(0))==v;ls=[i for i,a in enumerate(adj) if len(a)==1]
                                assert any(dist(i)[j]==desired for i in ls for j in ls if i!=j)
                                key.append(desired)
                    assert next(it,None) is None and next(ans,None) is None;return key
                assert verify(output)==verify(sample["Output"])
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
