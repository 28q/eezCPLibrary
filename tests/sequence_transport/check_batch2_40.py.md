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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_40.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_40.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_40.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_40.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug == \"uva11167\"\
    :\n                inp = iter(map(int,sample[\"Input\"].split()))\n          \
    \      actual = iter(output.splitlines())\n                expected = [s for s\
    \ in sample[\"Output\"].splitlines() if s.startswith(\"Case\")]\n            \
    \    for header in expected:\n                    n,m = next(inp),next(inp)\n\
    \                    jobs=[(next(inp),next(inp),next(inp)) for _ in range(n)]\n\
    \                    assert next(actual) == header\n                    if header.endswith(\"\
    No\"): continue\n                    load = {}\n                    for amt,start,end\
    \ in jobs:\n                        line = next(actual)\n                    \
    \    intervals = [(int(a),int(b)) for a,b in re.findall(r\"\\((\\d+),(\\d+)\\\
    )\",line)]\n                        assert int(line.split()[0]) == len(intervals)\
    \ and sum(b-a for a,b in intervals)==amt\n                        assert all(start<=a<b<=end\
    \ for a,b in intervals)\n                        assert all(p[1]<=q[0] for p,q\
    \ in zip(intervals,intervals[1:]))\n                        for a,b in intervals:\n\
    \                            for h in range(a,b): load[h]=1+load.get(h,0)\n  \
    \                  assert max(load.values(),default=0)<=m\n                assert\
    \ next(actual,None) is None\n            elif slug == \"firetrucksarered\" and\
    \ sample[\"Output\"].strip() != \"impossible\":\n                data = iter(map(int,sample[\"\
    Input\"].split())); n=next(data)\n                labels=[{next(data) for _ in\
    \ range(next(data))} for _ in range(n)]\n                adj=[[] for _ in range(n)];\
    \ lines=output.splitlines()\n                assert len(lines)==n-1\n        \
    \        for row in lines:\n                    a,b,x=map(int,row.split());a-=1;b-=1\n\
    \                    assert 0<=a<n and 0<=b<n and x in labels[a] and x in labels[b]\n\
    \                    adj[a].append(b);adj[b].append(a)\n                seen={0};stack=[0]\n\
    \                while stack:\n                    for b in adj[stack.pop()]:\n\
    \                        if b not in seen: seen.add(b);stack.append(b)\n     \
    \           assert len(seen)==n\n            else:\n                assert output.split()\
    \ == sample[\"Output\"].split(), (slug, i, output)\n    print(sum(map(len, fixtures.values())),\
    \ \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_40.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_40.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_40.py
- /library/tests/sequence_transport/check_batch2_40.py.html
title: tests/sequence_transport/check_batch2_40.py
---
