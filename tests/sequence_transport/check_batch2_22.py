"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_22.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_22.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_22.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_22.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug in {"cf1388d", "cf1294f", "cf1217d"}:
                answer = list(map(int, output.split()))
                assert answer[0] == int(sample["Output"].split()[0])
                args = list(map(int, sample["Input"].split()))
                n, vals = args[0], answer[1:]
                if slug == "cf1388d":
                    assert sorted(vals) == list(range(1,n+1))
                    money, parents = [0]+args[1:n+1], [0]+args[n+1:]
                    points = 0
                    for x in vals:
                        points += money[x]
                        if parents[x] != -1:
                            money[parents[x]] += money[x]
                    assert points == answer[0]
                elif slug == "cf1294f":
                    assert len(set(vals)) == 3 and len(vals) == 3 and min(vals)>=1 and max(vals)<=n
                    adj = [[] for _ in range(n+1)]
                    for v,u in zip(args[1::2],args[2::2]):
                        adj[v].append(u); adj[u].append(v)
                    lengths = []
                    for a,b in zip(vals,vals[1:]+vals[:1]):
                        q, d = [a], {a:0}
                        for v in q:
                            for u in adj[v]:
                                if u not in d:
                                    d[u]=d[v]+1; q.append(u)
                        lengths.append(d[b])
                    assert sum(lengths) == 2*answer[0]
                else:
                    m=args[1]; assert len(vals)==m and min(vals)>=1 and max(vals)<=answer[0]
                    for day in set(vals):
                        adj,deg = [[] for _ in range(n+1)], [0]*(n+1)
                        for a,b,d in zip(args[2::2],args[3::2],vals):
                            if d==day:
                                adj[a].append(b);deg[b]+=1
                        queue = [i for i in range(1,n+1) if not deg[i]]
                        for a in queue:
                            for b in adj[a]:
                                deg[b]-=1
                                if not deg[b]: queue.append(b)
                        assert len(queue)==n
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
