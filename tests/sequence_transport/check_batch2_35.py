"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_35.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_35.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_35.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_35.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug in {"cf629e","cf772a"}:
                import math
                actual=list(map(float,output.split())); expected=list(map(float,sample["Output"].split()))
                assert len(actual)==len(expected) and all(math.isclose(a,b,rel_tol=1e-7,abs_tol=1e-7) for a,b in zip(actual,expected))
            elif slug in {"cf733f","cf827b","cf796d","cf781c","cf1927f"}:
                def validate(raw):
                    it=iter(map(int,sample["Input"].split())); ans=iter(map(int,raw.split())); n=next(it)
                    def take_edges(k): return [(next(it)-1,next(it)-1) for _ in range(k)]
                    def dist(g,seed):
                        q=list(seed);ds={v:0 for v in q}
                        for v in q:
                            for u in g[v]:
                                if u not in ds: ds[u]=ds[v]+1;q.append(u)
                        return ds
                    fixed=[]
                    if slug=="cf1927f":
                        for _ in range(n):
                            nn,m=next(it),next(it)
                            weight={tuple(sorted((next(it),next(it)))):next(it) for _ in range(m)}
                            w,k=next(ans),next(ans); vs=[next(ans) for _ in range(k)]
                            assert k>=3 and len(set(vs))==k and w==min(weight[tuple(sorted((vs[j-1],vs[j])))] for j in range(k))
                            fixed.append(w)
                    elif slug=="cf781c":
                        m,k=next(it),next(it);e={tuple(sorted(pair)) for pair in take_edges(m)};seen=set()
                        for _ in range(k):
                            c=next(ans); assert 1<=c<=(2*n+k-1)//k
                            vs=[next(ans)-1 for _ in range(c)]
                            assert all(0<=v<n for v in vs) and all(tuple(sorted(pair)) in e for pair in zip(vs,vs[1:]))
                            seen.update(vs)
                        assert len(seen)==n
                    elif slug=="cf796d":
                        k,d=next(it),next(it);s=[next(it)-1 for _ in range(k)];e=take_edges(n-1);count=next(ans)
                        removed={next(ans)-1 for _ in range(count)}; assert len(removed)==count and all(0<=i<n-1 for i in removed)
                        g=[[] for _ in range(n)]
                        for i,(u,v) in enumerate(e):
                            if i not in removed:g[u].append(v);g[v].append(u)
                        ds=dist(g,set(s)); assert len(ds)==n and max(ds.values())<=d; fixed=[count]
                    elif slug=="cf827b":
                        k=next(it);dia=next(ans);g=[[] for _ in range(n)]
                        for _ in range(n-1):
                            a,b=next(ans)-1,next(ans)-1;assert 0<=a<n and 0<=b<n
                            g[a].append(b);g[b].append(a)
                        ds=dist(g,[0]);assert len(ds)==n and sum(len(r)==1 for r in g)==k
                        ds=dist(g,[max(ds,key=ds.get)]);assert max(ds.values())==dia;fixed=[dia]
                    else:
                        m=next(it);cost=[next(it) for _ in range(m)];unit=[next(it) for _ in range(m)];e=take_edges(m);budget=next(it);total=next(ans)
                        g=[[] for _ in range(n)];seen=set();price=spent=0
                        for _ in range(n-1):
                            idx,p=next(ans)-1,next(ans);assert 0<=idx<m and idx not in seen and p<=cost[idx]
                            seen.add(idx);price+=p;spent+=(cost[idx]-p)*unit[idx];u,v=e[idx];g[u].append(v);g[v].append(u)
                        assert len(dist(g,[0]))==n and total==price and spent<=budget;fixed=[total]
                    assert next(ans,None) is None
                    return fixed
                assert validate(output)==validate(sample["Output"])
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
