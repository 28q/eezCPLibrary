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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_27.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_27.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_27.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_27.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug in (\"cf723f\"\
    ,\"cf1515f\"):\n                inp=iter(map(int,sample[\"Input\"].split()));\
    \ n,m=next(inp),next(inp)\n                answer=output.split(); assert answer[0].lower()==sample[\"\
    Output\"].split()[0].lower()\n                if answer[0].lower()==\"no\":\n\
    \                    assert len(answer)==1\n                    continue\n   \
    \             root=list(range(n+1))\n                def find(x):\n          \
    \          while root[x]!=x:\n                        root[x]=root[root[x]];x=root[x]\n\
    \                    return x\n                if slug==\"cf1515f\":\n       \
    \             cost=next(inp); stock=[0]+[next(inp) for _ in range(n)]\n      \
    \              e=[(next(inp),next(inp)) for _ in range(m)]; keys=list(map(int,answer[1:]))\n\
    \                    assert len(keys)==n-1 and len(set(keys))==n-1\n         \
    \           for j in keys:\n                        assert 1<=j<=m\n         \
    \               a,b=map(find,e[j-1]); assert a!=b and stock[a]+stock[b]>=cost\n\
    \                        root[b]=a;stock[a]+=stock[b]-cost\n                else:\n\
    \                    e={tuple(sorted((next(inp),next(inp)))) for _ in range(m)}\n\
    \                    s,t,ds,dt=next(inp),next(inp),next(inp),next(inp)\n     \
    \               a=list(map(int,answer[1:]));assert len(a)==2*(n-1) and a.count(s)<=ds\
    \ and a.count(t)<=dt\n                    for x,y in zip(a[::2],a[1::2]):\n  \
    \                      assert tuple(sorted((x,y))) in e\n                    \
    \    x,y=find(x),find(y);assert x!=y;root[x]=y\n            else:\n          \
    \      assert output.split() == sample[\"Output\"].split(), (slug, i, output)\n\
    \    print(sum(map(len, fixtures.values())), \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_27.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_27.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_27.py
- /library/tests/sequence_transport/check_batch2_27.py.html
title: tests/sequence_transport/check_batch2_27.py
---
