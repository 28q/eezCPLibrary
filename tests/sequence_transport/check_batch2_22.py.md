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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_22.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_22.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_22.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_22.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug in {\"cf1388d\"\
    , \"cf1294f\", \"cf1217d\"}:\n                answer = list(map(int, output.split()))\n\
    \                assert answer[0] == int(sample[\"Output\"].split()[0])\n    \
    \            args = list(map(int, sample[\"Input\"].split()))\n              \
    \  n, vals = args[0], answer[1:]\n                if slug == \"cf1388d\":\n  \
    \                  assert sorted(vals) == list(range(1,n+1))\n               \
    \     money, parents = [0]+args[1:n+1], [0]+args[n+1:]\n                    points\
    \ = 0\n                    for x in vals:\n                        points += money[x]\n\
    \                        if parents[x] != -1:\n                            money[parents[x]]\
    \ += money[x]\n                    assert points == answer[0]\n              \
    \  elif slug == \"cf1294f\":\n                    assert len(set(vals)) == 3 and\
    \ len(vals) == 3 and min(vals)>=1 and max(vals)<=n\n                    adj =\
    \ [[] for _ in range(n+1)]\n                    for v,u in zip(args[1::2],args[2::2]):\n\
    \                        adj[v].append(u); adj[u].append(v)\n                \
    \    lengths = []\n                    for a,b in zip(vals,vals[1:]+vals[:1]):\n\
    \                        q, d = [a], {a:0}\n                        for v in q:\n\
    \                            for u in adj[v]:\n                              \
    \  if u not in d:\n                                    d[u]=d[v]+1; q.append(u)\n\
    \                        lengths.append(d[b])\n                    assert sum(lengths)\
    \ == 2*answer[0]\n                else:\n                    m=args[1]; assert\
    \ len(vals)==m and min(vals)>=1 and max(vals)<=answer[0]\n                   \
    \ for day in set(vals):\n                        adj,deg = [[] for _ in range(n+1)],\
    \ [0]*(n+1)\n                        for a,b,d in zip(args[2::2],args[3::2],vals):\n\
    \                            if d==day:\n                                adj[a].append(b);deg[b]+=1\n\
    \                        queue = [i for i in range(1,n+1) if not deg[i]]\n   \
    \                     for a in queue:\n                            for b in adj[a]:\n\
    \                                deg[b]-=1\n                                if\
    \ not deg[b]: queue.append(b)\n                        assert len(queue)==n\n\
    \            else:\n                assert output.split() == sample[\"Output\"\
    ].split(), (slug, i, output)\n    print(sum(map(len, fixtures.values())), \"official\
    \ samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_22.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_22.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_22.py
- /library/tests/sequence_transport/check_batch2_22.py.html
title: tests/sequence_transport/check_batch2_22.py
---
