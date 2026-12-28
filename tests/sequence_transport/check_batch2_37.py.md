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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_37.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_37.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_37.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_37.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug in {\"cf1141g\"\
    ,\"cf405e\",\"cf721c\",\"cf1385e\"}:\n                from collections import\
    \ Counter\n                def verify(raw):\n                    it=iter(map(int,sample[\"\
    Input\"].split()));ans=iter(raw.split());n=next(it);result=[]\n              \
    \      def read():return int(next(ans))\n                    def edge(x,y):return\
    \ tuple(sorted((x,y)))\n                    if slug==\"cf1141g\":\n          \
    \              k=next(it);c=read();seen=[[] for _ in range(n)]\n             \
    \           for _ in range(n-1):\n                            u,v=next(it)-1,next(it)-1;x=read();assert\
    \ 1<=x<=c;seen[u].append(x);seen[v].append(x)\n                        assert\
    \ sum(len(set(t))!=len(t) for t in seen)<=k;result.append(c)\n               \
    \     elif slug==\"cf405e\":\n                        m=next(it);edges=Counter(edge(next(it),next(it))\
    \ for _ in range(m))\n                        if raw.split()==[\"No\",\"solution\"\
    ]:return -1\n                        covered=Counter()\n                     \
    \   for _ in range(m//2):\n                            u,v,w=read(),read(),read();assert\
    \ u!=w;covered[edge(u,v)]+=1;covered[edge(v,w)]+=1\n                        assert\
    \ covered==edges;result.append(m//2)\n                    elif slug==\"cf721c\"\
    :\n                        m,limit=next(it),next(it);roads={(next(it),next(it)):next(it)\
    \ for _ in range(m)};k=read();seq=[read() for _ in range(k)]\n               \
    \         assert seq[0]==1 and seq[-1]==n and len(set(seq))==k and sum(roads[p]\
    \ for p in zip(seq,seq[1:]))<=limit;result.append(k)\n                    else:\n\
    \                        for _ in range(n):\n                            v,m=next(it),next(it);r=[(next(it),next(it),next(it))\
    \ for _ in range(m)];x=next(ans);assert x in {\"YES\",\"NO\"};result.append(x)\n\
    \                            if x==\"NO\":continue\n                         \
    \   arcs=[(read(),read()) for _ in range(m)]\n                            assert\
    \ Counter(edge(a,b) for a,b in arcs)==Counter(edge(a,b) for _,a,b in r) and not\
    \ (Counter((a,b) for fixed,a,b in r if fixed)-Counter(arcs))\n               \
    \             deg=[0]*v;g=[[] for _ in deg]\n                            for a,b\
    \ in arcs:deg[b-1]+=1;g[a-1].append(b-1)\n                            q=[a for\
    \ a,d in enumerate(deg) if not d]\n                            for a in q:\n \
    \                               for b in g[a]:\n                             \
    \       deg[b]-=1\n                                    if not deg[b]:q.append(b)\n\
    \                            assert len(q)==v\n                    assert next(it,None)\
    \ is None and next(ans,None) is None;return result\n                assert verify(output)==verify(sample[\"\
    Output\"])\n            else:\n                assert output.split() == sample[\"\
    Output\"].split(), (slug,i,output)\n    print(sum(map(len, fixtures.values())),\
    \ \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_37.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_37.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_37.py
- /library/tests/sequence_transport/check_batch2_37.py.html
title: tests/sequence_transport/check_batch2_37.py
---
