"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_24.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_24.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_24.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_24.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug=="abc345_f":
                words = output.split(); example = sample["Output"].split()
                assert words[0].lower()==example[0].lower()
                if words[0].lower()=="yes":
                    nums=list(map(int,sample["Input"].split())); n,m,k=nums[:3]
                    used=list(map(int,words[2:])); assert len(used)==int(words[1])<=m
                    assert len(set(used))==len(used)
                    status=[False]*(n+1)
                    for road in used:
                        assert 1<=road<=m
                        a,b=nums[3+2*(road-1):5+2*(road-1)]
                        status[a]^=True;status[b]^=True
                    assert sum(status)==k
            elif slug=="abc267_f":
                x=list(map(int,sample["Input"].split())); n=x[0]; adj=[[] for _ in range(n)]
                for a,b in zip(x[1:2*n-1:2],x[2:2*n-1:2]):
                    adj[a-1].append(b-1);adj[b-1].append(a-1)
                got=list(map(int,output.split()));assert len(got)==x[2*n-1]
                for j,stop in enumerate(got):
                    s,k=x[2*n+2*j]-1,x[2*n+2*j+1];ds=[-1]*n;ds[s]=0;stack=[s]
                    for v in stack:
                        for u in adj[v]:
                            if ds[u]<0:ds[u]=ds[v]+1;stack.append(u)
                    if stop==-1:assert k not in ds
                    else:assert 1<=stop<=n and ds[stop-1]==k
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
