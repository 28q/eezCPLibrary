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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_35.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_35.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_35.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_35.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug in {\"cf629e\"\
    ,\"cf772a\"}:\n                import math\n                actual=list(map(float,output.split()));\
    \ expected=list(map(float,sample[\"Output\"].split()))\n                assert\
    \ len(actual)==len(expected) and all(math.isclose(a,b,rel_tol=1e-7,abs_tol=1e-7)\
    \ for a,b in zip(actual,expected))\n            elif slug in {\"cf733f\",\"cf827b\"\
    ,\"cf796d\",\"cf781c\",\"cf1927f\"}:\n                def validate(raw):\n   \
    \                 it=iter(map(int,sample[\"Input\"].split())); ans=iter(map(int,raw.split()));\
    \ n=next(it)\n                    def take_edges(k): return [(next(it)-1,next(it)-1)\
    \ for _ in range(k)]\n                    def dist(g,seed):\n                \
    \        q=list(seed);ds={v:0 for v in q}\n                        for v in q:\n\
    \                            for u in g[v]:\n                                if\
    \ u not in ds: ds[u]=ds[v]+1;q.append(u)\n                        return ds\n\
    \                    fixed=[]\n                    if slug==\"cf1927f\":\n   \
    \                     for _ in range(n):\n                            nn,m=next(it),next(it)\n\
    \                            weight={tuple(sorted((next(it),next(it)))):next(it)\
    \ for _ in range(m)}\n                            w,k=next(ans),next(ans); vs=[next(ans)\
    \ for _ in range(k)]\n                            assert k>=3 and len(set(vs))==k\
    \ and w==min(weight[tuple(sorted((vs[j-1],vs[j])))] for j in range(k))\n     \
    \                       fixed.append(w)\n                    elif slug==\"cf781c\"\
    :\n                        m,k=next(it),next(it);e={tuple(sorted(pair)) for pair\
    \ in take_edges(m)};seen=set()\n                        for _ in range(k):\n \
    \                           c=next(ans); assert 1<=c<=(2*n+k-1)//k\n         \
    \                   vs=[next(ans)-1 for _ in range(c)]\n                     \
    \       assert all(0<=v<n for v in vs) and all(tuple(sorted(pair)) in e for pair\
    \ in zip(vs,vs[1:]))\n                            seen.update(vs)\n          \
    \              assert len(seen)==n\n                    elif slug==\"cf796d\"\
    :\n                        k,d=next(it),next(it);s=[next(it)-1 for _ in range(k)];e=take_edges(n-1);count=next(ans)\n\
    \                        removed={next(ans)-1 for _ in range(count)}; assert len(removed)==count\
    \ and all(0<=i<n-1 for i in removed)\n                        g=[[] for _ in range(n)]\n\
    \                        for i,(u,v) in enumerate(e):\n                      \
    \      if i not in removed:g[u].append(v);g[v].append(u)\n                   \
    \     ds=dist(g,set(s)); assert len(ds)==n and max(ds.values())<=d; fixed=[count]\n\
    \                    elif slug==\"cf827b\":\n                        k=next(it);dia=next(ans);g=[[]\
    \ for _ in range(n)]\n                        for _ in range(n-1):\n         \
    \                   a,b=next(ans)-1,next(ans)-1;assert 0<=a<n and 0<=b<n\n   \
    \                         g[a].append(b);g[b].append(a)\n                    \
    \    ds=dist(g,[0]);assert len(ds)==n and sum(len(r)==1 for r in g)==k\n     \
    \                   ds=dist(g,[max(ds,key=ds.get)]);assert max(ds.values())==dia;fixed=[dia]\n\
    \                    else:\n                        m=next(it);cost=[next(it)\
    \ for _ in range(m)];unit=[next(it) for _ in range(m)];e=take_edges(m);budget=next(it);total=next(ans)\n\
    \                        g=[[] for _ in range(n)];seen=set();price=spent=0\n \
    \                       for _ in range(n-1):\n                            idx,p=next(ans)-1,next(ans);assert\
    \ 0<=idx<m and idx not in seen and p<=cost[idx]\n                            seen.add(idx);price+=p;spent+=(cost[idx]-p)*unit[idx];u,v=e[idx];g[u].append(v);g[v].append(u)\n\
    \                        assert len(dist(g,[0]))==n and total==price and spent<=budget;fixed=[total]\n\
    \                    assert next(ans,None) is None\n                    return\
    \ fixed\n                assert validate(output)==validate(sample[\"Output\"])\n\
    \            else:\n                assert output.split() == sample[\"Output\"\
    ].split(), (slug, i, output)\n    print(sum(map(len, fixtures.values())), \"official\
    \ samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_35.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_35.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_35.py
- /library/tests/sequence_transport/check_batch2_35.py.html
title: tests/sequence_transport/check_batch2_35.py
---
