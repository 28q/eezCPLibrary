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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_36.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_36.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_36.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_36.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug in {\"cf1559d2\"\
    ,\"cf1602d\",\"cf1899f\"}:\n                def verify(raw):\n               \
    \     it=iter(map(int,sample[\"Input\"].split())); ans=iter(map(int,raw.split()));\
    \ n=next(it); key=[]\n                    if slug==\"cf1602d\":\n            \
    \            a=[0]+[next(it) for _ in range(n)]; b=[0]+[next(it) for _ in range(n)];\
    \ k=next(ans);key.append(k)\n                        if k!=-1:\n             \
    \               v=n\n                            for _ in range(k):\n        \
    \                        j=next(ans);assert v-a[v]<=j<=v;v=j+b[j]\n          \
    \                  assert v==0\n                    elif slug==\"cf1559d2\":\n\
    \                        m,x=next(it),next(it)\n                        def forest(count):\n\
    \                            p=list(range(n))\n                            def\
    \ lead(v):\n                                while p[v]!=v:v=p[v]\n           \
    \                     return v\n                            def link(a,b):\n \
    \                               u,v=lead(a-1),lead(b-1);assert u!=v;p[u]=v\n \
    \                           for _ in range(count):link(next(it),next(it))\n  \
    \                          return link\n                        a,b=forest(m),forest(x);k=next(ans);key.append(k)\n\
    \                        for _ in range(k):\n                            u,v=next(ans),next(ans);assert\
    \ 1<=u<=n and 1<=v<=n;a(u,v);b(u,v)\n                    else:\n             \
    \           for _ in range(n):\n                            v,q=next(it),next(it);adj=[set()\
    \ for _ in range(v)]\n                            def add(u,w):\n            \
    \                    assert 0<=u<v and 0<=w<v and u!=w and w not in adj[u];adj[u].add(w);adj[w].add(u)\n\
    \                            def dist(s):\n                                d={s:0};path=[s]\n\
    \                                for u in path:\n                            \
    \        for w in adj[u]:\n                                        if w not in\
    \ d:d[w]=d[u]+1;path.append(w)\n                                return d\n   \
    \                         for _ in range(v-1):add(next(ans)-1,next(ans)-1)\n \
    \                           assert len(dist(0))==v\n                         \
    \   for _ in range(q):\n                                desired=next(it);u,j,k=next(ans),next(ans),next(ans)\n\
    \                                if u!=-1:\n                                 \
    \   u-=1;j-=1;k-=1;assert 0<=u<v and j in adj[u] and k not in adj[u];adj[u].remove(j);adj[j].remove(u);add(u,k)\n\
    \                                else:assert j==k==-1\n                      \
    \          assert len(dist(0))==v;ls=[i for i,a in enumerate(adj) if len(a)==1]\n\
    \                                assert any(dist(i)[j]==desired for i in ls for\
    \ j in ls if i!=j)\n                                key.append(desired)\n    \
    \                assert next(it,None) is None and next(ans,None) is None;return\
    \ key\n                assert verify(output)==verify(sample[\"Output\"])\n   \
    \         else:\n                assert output.split() == sample[\"Output\"].split(),\
    \ (slug, i, output)\n    print(sum(map(len, fixtures.values())), \"official samples\
    \ passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_36.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_36.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_36.py
- /library/tests/sequence_transport/check_batch2_36.py.html
title: tests/sequence_transport/check_batch2_36.py
---
