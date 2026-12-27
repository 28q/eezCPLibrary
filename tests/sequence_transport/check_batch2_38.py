"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_38.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_38.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_38.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_38.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug in {"gcj2012r1coutofgas","gs2020dbeautyoftree"}:
                import math
                a,b=output.split(),sample["Output"].split();assert len(a)==len(b)
                for x,y in zip(a,b):
                    if x==y:continue
                    assert math.isclose(float(x),float(y),rel_tol=1e-7,abs_tol=1e-7),(slug,i,x,y)
            elif slug=="gcj2016r1cslides":
                def verify(raw):
                    ans=iter(raw.split()); it=iter(map(int,sample["Input"].split())); verdict=[]
                    for c in range(1,next(it)+1):
                        n,m=next(it),next(it);assert next(ans)=="Case" and next(ans)==f"#{c}:";tag=next(ans);verdict.append(tag)
                        if tag=="IMPOSSIBLE":continue
                        assert tag=="POSSIBLE";g=[];deg=[0]*n
                        for _ in range(n):
                            row=next(ans);assert len(row)==n and set(row)<={"0","1"};adj=[j for j,x in enumerate(row) if x=="1"];g.append(adj)
                            for j in adj:deg[j]+=1
                        seq=[j for j,d in enumerate(deg) if not d];counts=[0]*n;counts[0]=1
                        for v in seq:
                            for j in g[v]:
                                counts[j]+=counts[v];deg[j]-=1
                                if not deg[j]:seq.append(j)
                        assert len(seq)==n and counts[-1]==m
                    assert next(ans,None) is None and next(it,None) is None;return verdict
                assert verify(output)==verify(sample["Output"])
            else:
                assert output.split()==sample["Output"].split(),(slug,i,output)
    print(sum(map(len, fixtures.values())), "official samples passed")
