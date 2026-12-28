"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_41.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_41.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_41.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_41.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug in ("cf1325f","cf1819c"):
                from math import isqrt
                values=list(map(int,sample["Input"].split())); n=values[0]
                pairs=values[2:] if slug=="cf1325f" else values[1:]
                adj=[set() for _ in range(n)]
                for a,b in zip(pairs[::2],pairs[1::2]):
                    adj[a-1].add(b-1);adj[b-1].add(a-1)
                tokens=output.split()
                if slug=="cf1819c":
                    assert tokens[0].lower()==sample["Output"].split()[0].lower()
                    if tokens[0].lower()=="yes":
                        p=[int(x)-1 for x in tokens[1:]]
                        assert sorted(p)==list(range(n))
                        assert all(b in adj[a] or adj[a]&adj[b] for a,b in zip(p,p[1:]+p[:1]))
                else:
                    k=1+isqrt(n-1); assert tokens[0] in ("1","2")
                    p=[int(x)-1 for x in tokens[(1 if tokens[0]=="1" else 2):]]
                    assert len(set(p))==len(p) and all(0<=v<n for v in p)
                    if tokens[0]=="1":
                        assert len(p)==k and not any(b in adj[a] for a in p for b in p)
                    else:
                        assert len(p)==int(tokens[1]) and len(p)>=k and all(b in adj[a] for a,b in zip(p,p[1:]+p[:1]))
            elif slug=="cf280c":
                assert abs(float(output)-float(sample["Output"]))<1e-9
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
