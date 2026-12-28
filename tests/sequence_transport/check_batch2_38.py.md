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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_38.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_38.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_38.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_38.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug in {\"gcj2012r1coutofgas\"\
    ,\"gs2020dbeautyoftree\"}:\n                import math\n                a,b=output.split(),sample[\"\
    Output\"].split();assert len(a)==len(b)\n                for x,y in zip(a,b):\n\
    \                    if x==y:continue\n                    assert math.isclose(float(x),float(y),rel_tol=1e-7,abs_tol=1e-7),(slug,i,x,y)\n\
    \            elif slug==\"gcj2016r1cslides\":\n                def verify(raw):\n\
    \                    ans=iter(raw.split()); it=iter(map(int,sample[\"Input\"].split()));\
    \ verdict=[]\n                    for c in range(1,next(it)+1):\n            \
    \            n,m=next(it),next(it);assert next(ans)==\"Case\" and next(ans)==f\"\
    #{c}:\";tag=next(ans);verdict.append(tag)\n                        if tag==\"\
    IMPOSSIBLE\":continue\n                        assert tag==\"POSSIBLE\";g=[];deg=[0]*n\n\
    \                        for _ in range(n):\n                            row=next(ans);assert\
    \ len(row)==n and set(row)<={\"0\",\"1\"};adj=[j for j,x in enumerate(row) if\
    \ x==\"1\"];g.append(adj)\n                            for j in adj:deg[j]+=1\n\
    \                        seq=[j for j,d in enumerate(deg) if not d];counts=[0]*n;counts[0]=1\n\
    \                        for v in seq:\n                            for j in g[v]:\n\
    \                                counts[j]+=counts[v];deg[j]-=1\n            \
    \                    if not deg[j]:seq.append(j)\n                        assert\
    \ len(seq)==n and counts[-1]==m\n                    assert next(ans,None) is\
    \ None and next(it,None) is None;return verdict\n                assert verify(output)==verify(sample[\"\
    Output\"])\n            else:\n                assert output.split()==sample[\"\
    Output\"].split(),(slug,i,output)\n    print(sum(map(len, fixtures.values())),\
    \ \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_38.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_38.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_38.py
- /library/tests/sequence_transport/check_batch2_38.py.html
title: tests/sequence_transport/check_batch2_38.py
---
