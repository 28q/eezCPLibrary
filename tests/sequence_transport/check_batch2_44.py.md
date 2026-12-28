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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_44.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_44.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_44.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_44.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug in {\"cf639b\"\
    ,\"cf767c\",\"cf963b\"}:\n                raw=list(map(int,sample[\"Input\"].split()));n=raw[0];tokens=output.split();expected=sample[\"\
    Output\"].split()\n                if expected[0] in {\"NO\",\"-1\"}:assert tokens==expected\n\
    \                elif slug==\"cf639b\":\n                    _,d,h=raw;g=[[] for\
    \ _ in range(n)];e=list(map(int,tokens));assert len(e)==2*(n-1)\n            \
    \        for x,y in zip(e[::2],e[1::2]):\n                        assert 1<=x<=n\
    \ and 1<=y<=n and x!=y;g[x-1].append(y-1);g[y-1].append(x-1)\n               \
    \     def dist(s):\n                        a=[-1]*n;a[s]=0;q=[s]\n          \
    \              for u in q:\n                            for v in g[u]:\n     \
    \                           if a[v]<0:a[v]=a[u]+1;q.append(v)\n              \
    \          assert min(a)>=0;return a\n                    a=dist(0);assert max(a)==h\
    \ and max(dist(a.index(h)))==d\n                elif slug==\"cf767c\":\n     \
    \               u,v=[int(x)-1 for x in tokens];p=[x-1 for x in raw[1::2]];w=raw[2::2]\n\
    \                    assert 0<=u<n and 0<=v<n and u!=v and p[u]!=-1 and p[v]!=-1\n\
    \                    sums={}\n                    for i,x in enumerate(w):\n \
    \                       while p[i]!=-1 and i not in {u,v}:i=p[i]\n           \
    \             sums[i]=sums.get(i,0)+x\n                    assert len(sums)==3\
    \ and len(set(sums.values()))==1\n                else:\n                    assert\
    \ tokens[0]==\"YES\";o=[int(x)-1 for x in tokens[1:]];assert sorted(o)==list(range(n))\n\
    \                    g=[set() for _ in range(n)]\n                    for i,j\
    \ in enumerate(raw[1:]):\n                        if j:g[i].add(j-1);g[j-1].add(i)\n\
    \                    for i in o:\n                        assert len(g[i])%2==0\n\
    \                        for j in g[i]:g[j].remove(i)\n            else:\n   \
    \             assert output.split() == sample[\"Output\"].split(), (slug, i, output)\n\
    \    print(sum(map(len, fixtures.values())), \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_44.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_44.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_44.py
- /library/tests/sequence_transport/check_batch2_44.py.html
title: tests/sequence_transport/check_batch2_44.py
---
