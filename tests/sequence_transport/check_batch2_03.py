"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_03.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_03.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_03.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_03.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug=="abc239_f" and sample["Output"].split()!=["-1"]:
                tokens=iter(map(int,sample["Input"].split()))
                n,m=next(tokens),next(tokens); degree=[next(tokens) for _ in range(n)]
                edges=[(next(tokens)-1,next(tokens)-1) for _ in range(m)]
                extra=list(map(int,output.split())); assert len(extra)==2*(n-1-m)
                edges+=list(zip([v-1 for v in extra[::2]],[v-1 for v in extra[1::2]]))
                actual=[0]*n;g=[[] for _ in range(n)]
                for u,v in edges:
                    assert 0<=u<n and 0<=v<n
                    actual[u]+=1;actual[v]+=1;g[u].append(v);g[v].append(u)
                seen={0};pending=[0]
                while pending:
                    for v in g[pending.pop()]:
                        if v not in seen:seen.add(v);pending.append(v)
                assert actual==degree and len(seen)==n
            elif slug=="abc299_e" and sample["Output"].split()[0]=="Yes":
                tokens=iter(map(int,sample["Input"].split()));n,m=next(tokens),next(tokens)
                g=[[] for _ in range(n)]
                for _ in range(m):
                    u,v=next(tokens)-1,next(tokens)-1;g[u].append(v);g[v].append(u)
                ans=output.split();assert len(ans)==2 and ans[0]=="Yes" and len(ans[1])==n
                assert set(ans[1])<={"0","1"} and "1" in ans[1]
                todo=[i for i in range(n) if ans[1][i]=="1"];dist={i:0 for i in todo}
                for u in todo:
                    for v in g[u]:
                        if v not in dist:dist[v]=dist[u]+1;todo.append(v)
                for _ in range(next(tokens)):
                    u,k=next(tokens)-1,next(tokens);assert dist.get(u)==k
            elif slug == "abc189_f":
                assert abs(float(output) - float(sample["Output"])) <= 1e-6 * max(1., abs(float(sample["Output"])))
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
