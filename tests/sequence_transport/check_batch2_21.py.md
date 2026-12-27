---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: py
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/python.py\"\
    , line 96, in bundle\n    raise NotImplementedError\nNotImplementedError\n"
  code: "\"\"\"Compile the actual guide examples, then run independent operation-level\
    \ oracles.\"\"\"\nimport json\nimport os\nfrom pathlib import Path\nimport re\n\
    import subprocess\nimport tempfile\n\nroot = Path(__file__).resolve().parents[2]\n\
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_21.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_21.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_21.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_21.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug == \"cf1325c\"\
    :\n                nums = list(map(int, sample[\"Input\"].split()))\n        \
    \        n, nums = nums[0], nums[1:]\n                adj = [[] for _ in range(n)]\n\
    \                def score(text):\n                    lab = list(map(int, text.split()))\n\
    \                    assert sorted(lab) == list(range(n-1))\n                \
    \    for a in adj:\n                        a.clear()\n                    for\
    \ a, b, v in zip(nums[::2], nums[1::2], lab):\n                        adj[a-1].append((b-1,\
    \ v)); adj[b-1].append((a-1, v))\n                    best = 0\n             \
    \       for start in range(n):\n                        stack = [(start, -1, set())]\n\
    \                        while stack:\n                            u, p, seen\
    \ = stack.pop()\n                            mex = 0\n                       \
    \     while mex in seen:\n                                mex += 1\n         \
    \                   best = max(best, mex)\n                            stack.extend((v,u,seen\
    \ | {z}) for v,z in adj[u] if v != p)\n                    return best\n     \
    \           assert score(output) == score(sample[\"Output\"])\n            elif\
    \ slug == \"cf981c\":\n                # Multiple valid decompositions: check\
    \ every selected path, not the textual order.\n                tokens = output.split()\n\
    \                assert tokens[0].lower() == sample[\"Output\"].split()[0].lower()\n\
    \                if tokens[0].lower() == \"yes\":\n                    nums =\
    \ list(map(int, sample[\"Input\"].split())); n = nums[0]\n                   \
    \ used = set(); paths = []; k = int(tokens[1]); assert len(tokens) == 2+2*k\n\
    \                    adj = [[] for _ in range(n+1)]\n                    for a,b\
    \ in zip(nums[1::2],nums[2::2]):\n                        adj[a].append(b); adj[b].append(a)\n\
    \                    for a,b in zip(map(int,tokens[2::2]),map(int,tokens[3::2])):\n\
    \                        assert 1 <= a <= n and 1 <= b <= n and a != b\n     \
    \                   stack = [(a,0,[a])]\n                        while stack:\n\
    \                            v,p,path = stack.pop()\n                        \
    \    if v == b:\n                                break\n                     \
    \       stack.extend((w,v,path+[w]) for w in adj[v] if w != p)\n             \
    \           for x,y in zip(path,path[1:]):\n                            edge =\
    \ tuple(sorted((x,y))); assert edge not in used; used.add(edge)\n            \
    \            assert all(set(path) & old for old in paths); paths.append(set(path))\n\
    \                    assert len(used) == n-1\n            else:\n            \
    \    assert output.split() == sample[\"Output\"].split(), (slug, i, output)\n\
    \    print(sum(map(len, fixtures.values())), \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_21.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_21.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_21.py
- /library/tests/sequence_transport/check_batch2_21.py.html
title: tests/sequence_transport/check_batch2_21.py
---
