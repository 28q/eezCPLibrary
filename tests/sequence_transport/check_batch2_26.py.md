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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_26.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_26.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_26.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_26.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug==\"cf858f\"\
    :\n                from collections import Counter\n                inp = iter(map(int,\
    \ sample[\"Input\"].split())); n,m=next(inp),next(inp)\n                avail=Counter(tuple(sorted((next(inp),next(inp))))\
    \ for _ in range(m))\n                out=list(map(int,output.split())); k=out[0]\n\
    \                assert k==int(sample[\"Output\"].split()[0]) and len(out)==1+3*k\n\
    \                for j in range(k):\n                    a,b,c=out[1+3*j:4+3*j]\n\
    \                    for edge in (tuple(sorted((a,b))),tuple(sorted((b,c)))):\n\
    \                        assert avail[edge]>0; avail[edge]-=1\n            elif\
    \ slug==\"cf804c\":\n                inp=iter(map(int,sample[\"Input\"].split()));\
    \ n,m=next(inp),next(inp)\n                out=list(map(int,output.split()));\
    \ k=out[0]\n                assert len(out)==m+1 and all(1<=c<=k for c in out[1:])\
    \ and k==int(sample[\"Output\"].split()[0])\n                for _ in range(n):\n\
    \                    bag=[out[next(inp)] for _ in range(next(inp))]\n        \
    \            assert len(set(bag))==len(bag)\n            elif slug==\"cf723e\"\
    :\n                from collections import Counter\n                inp=iter(map(int,sample[\"\
    Input\"].split())); ref=iter(map(int,sample[\"Output\"].split())); got=iter(map(int,output.split()))\n\
    \                for _ in range(next(inp)):\n                    n,m=next(inp),next(inp);\
    \ k=next(got); assert k==next(ref)\n                    ava=Counter(tuple(sorted((next(inp),next(inp))))\
    \ for _ in range(m))\n                    bal=[0]*n\n                    for _\
    \ in range(m):\n                        next(ref);next(ref); a,b=next(got),next(got);\
    \ e=tuple(sorted((a,b)))\n                        assert ava[e]>0; ava[e]-=1;\
    \ bal[a-1]+=1; bal[b-1]-=1\n                    assert bal.count(0)==k\n     \
    \           assert next(got,None) is None\n            else:\n               \
    \ assert output.split() == sample[\"Output\"].split(), (slug, i, output)\n   \
    \ print(sum(map(len, fixtures.values())), \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_26.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_26.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_26.py
- /library/tests/sequence_transport/check_batch2_26.py.html
title: tests/sequence_transport/check_batch2_26.py
---
