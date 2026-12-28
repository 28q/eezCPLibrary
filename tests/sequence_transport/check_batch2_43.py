"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_43.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_43.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_43.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_43.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug=="abc240e":
                seq=iter(map(int,sample["Input"].split()));n=next(seq);adj=[[] for _ in range(n)]
                for _ in range(n-1):
                    a=next(seq)-1;b=next(seq)-1;adj[a].append(b);adj[b].append(a)
                p=[-2]*n;p[0]=-1;q=[0]
                for u in q:
                    for v in adj[u]:
                        if p[v]==-2:p[v]=u;q.append(v)
                desc=[{i} for i in range(n)]
                for v in reversed(q[1:]):desc[p[v]].update(desc[v])
                uv=list(map(int,output.split()));assert len(uv)==2*n
                pairs=list(zip(uv[::2],uv[1::2]));width=sum(len(d)==1 for d in desc)
                assert all(1<=l<=r<=width for l,r in pairs)
                for i,(a,b) in enumerate(pairs):
                    for j,(c,d) in enumerate(pairs):
                        if i in desc[j]:assert c<=a and b<=d
                        if desc[i].isdisjoint(desc[j]):assert b<c or d<a
            elif slug=="abc374d":
                x=float(sample["Output"]);assert abs(float(output)-x)<1e-8*max(1,abs(x))
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
