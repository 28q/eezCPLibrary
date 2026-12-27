"""Compile the actual guide examples, then run independent operation-level oracles."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
manifest = root / ".verify-helper/docs/static/_data/sequence_operations/transport2_21.json"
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
    for src in (examples, root/"tests/sequence_transport/batch2_21.cpp"):
        exe = Path(tmp)/"check"
        subprocess.run([cxx,"-I",str(root),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic",str(src),"-o",str(exe)], check=True)
        subprocess.run([str(exe)],check=True)

    official = Path(tmp) / "official"
    subprocess.run([cxx, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-I", str(root), str(root / "tests/sequence_transport/official2_21.cpp"),
                    "-o", str(official)], check=True)
    fixtures = json.loads((root / "tests/sequence_transport/official2_21.json").read_text())
    for slug, samples in fixtures.items():
        for i, sample in enumerate(samples, 1):
            output = subprocess.run([str(official), slug], input=sample["Input"], text=True,
                                    capture_output=True, check=True).stdout
            if slug == "cf1325c":
                nums = list(map(int, sample["Input"].split()))
                n, nums = nums[0], nums[1:]
                adj = [[] for _ in range(n)]
                def score(text):
                    lab = list(map(int, text.split()))
                    assert sorted(lab) == list(range(n-1))
                    for a in adj:
                        a.clear()
                    for a, b, v in zip(nums[::2], nums[1::2], lab):
                        adj[a-1].append((b-1, v)); adj[b-1].append((a-1, v))
                    best = 0
                    for start in range(n):
                        stack = [(start, -1, set())]
                        while stack:
                            u, p, seen = stack.pop()
                            mex = 0
                            while mex in seen:
                                mex += 1
                            best = max(best, mex)
                            stack.extend((v,u,seen | {z}) for v,z in adj[u] if v != p)
                    return best
                assert score(output) == score(sample["Output"])
            elif slug == "cf981c":
                # Multiple valid decompositions: check every selected path, not the textual order.
                tokens = output.split()
                assert tokens[0].lower() == sample["Output"].split()[0].lower()
                if tokens[0].lower() == "yes":
                    nums = list(map(int, sample["Input"].split())); n = nums[0]
                    used = set(); paths = []; k = int(tokens[1]); assert len(tokens) == 2+2*k
                    adj = [[] for _ in range(n+1)]
                    for a,b in zip(nums[1::2],nums[2::2]):
                        adj[a].append(b); adj[b].append(a)
                    for a,b in zip(map(int,tokens[2::2]),map(int,tokens[3::2])):
                        assert 1 <= a <= n and 1 <= b <= n and a != b
                        stack = [(a,0,[a])]
                        while stack:
                            v,p,path = stack.pop()
                            if v == b:
                                break
                            stack.extend((w,v,path+[w]) for w in adj[v] if w != p)
                        for x,y in zip(path,path[1:]):
                            edge = tuple(sorted((x,y))); assert edge not in used; used.add(edge)
                        assert all(set(path) & old for old in paths); paths.append(set(path))
                    assert len(used) == n-1
            else:
                assert output.split() == sample["Output"].split(), (slug, i, output)
    print(sum(map(len, fixtures.values())), "official samples passed")
