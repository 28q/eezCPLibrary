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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_29.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_29.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_29.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_29.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug==\"abc131_e\"\
    :\n                n,k=map(int,sample[\"Input\"].split()); vals=list(map(int,output.split()));\
    \ ref=list(map(int,sample[\"Output\"].split()))\n                if ref==[-1]:\n\
    \                    assert vals==ref\n                    continue\n        \
    \        assert vals[0]>=0 and len(vals)==1+2*vals[0]\n                from collections\
    \ import deque\n                g=[set() for _ in range(n)]\n                for\
    \ a,b in zip(vals[1::2],vals[2::2]):\n                    a-=1;b-=1;assert 0<=a<n\
    \ and 0<=b<n and a!=b and b not in g[a]\n                    g[a].add(b);g[b].add(a)\n\
    \                total=0\n                for s in range(n):\n               \
    \     q=deque([s]);d=[-1]*n;d[s]=0\n                    while q:\n           \
    \             u=q.popleft()\n                        for v in g[u]:\n        \
    \                    if d[v]<0:d[v]=d[u]+1;q.append(v)\n                    assert\
    \ -1 not in d\n                    total+=d.count(2)\n                assert total==2*k\n\
    \            else:\n                assert output.split() == sample[\"Output\"\
    ].split(), (slug, i, output)\n    print(sum(map(len, fixtures.values())), \"official\
    \ samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_29.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_29.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_29.py
- /library/tests/sequence_transport/check_batch2_29.py.html
title: tests/sequence_transport/check_batch2_29.py
---
