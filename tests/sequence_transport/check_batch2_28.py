"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_28.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_28.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_28.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_28.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug=="cf500d":
                import math
                actual=list(map(float,output.split())); expected=list(map(float,sample["Output"].split()))
                assert len(actual)==len(expected) and all(math.isclose(a,b,rel_tol=1e-7,abs_tol=1e-7) for a,b in zip(actual,expected))
            elif slug=="cf1340d":
                a=iter(map(int,sample["Input"].split()));n=next(a)
                e={tuple(sorted((next(a),next(a)))) for _ in range(n-1)}
                b=list(map(int,output.split()));z=list(zip(b[1::2],b[2::2]))
                assert len(b)==1+2*b[0] and 0<b[0]<=10**6 and len(set(z))==len(z)
                assert z[0]==(1,0) and z[-1][0]==1 and set(v for v,t in z)==set(range(1,n+1))
                assert min(t for _,t in z)>=0 and max(t for _,t in z)==max(map(int,sample["Output"].split()[2::2]))
                for (v,t),(w,r) in zip(z,z[1:]):
                    assert (v==w and r<t) or (tuple(sorted((v,w))) in e and r==t+1)
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
