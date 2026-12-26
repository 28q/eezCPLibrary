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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_03.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_03.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_03.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_03.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug==\"abc239_f\"\
    \ and sample[\"Output\"].split()!=[\"-1\"]:\n                tokens=iter(map(int,sample[\"\
    Input\"].split()))\n                n,m=next(tokens),next(tokens); degree=[next(tokens)\
    \ for _ in range(n)]\n                edges=[(next(tokens)-1,next(tokens)-1) for\
    \ _ in range(m)]\n                extra=list(map(int,output.split())); assert\
    \ len(extra)==2*(n-1-m)\n                edges+=list(zip([v-1 for v in extra[::2]],[v-1\
    \ for v in extra[1::2]]))\n                actual=[0]*n;g=[[] for _ in range(n)]\n\
    \                for u,v in edges:\n                    assert 0<=u<n and 0<=v<n\n\
    \                    actual[u]+=1;actual[v]+=1;g[u].append(v);g[v].append(u)\n\
    \                seen={0};pending=[0]\n                while pending:\n      \
    \              for v in g[pending.pop()]:\n                        if v not in\
    \ seen:seen.add(v);pending.append(v)\n                assert actual==degree and\
    \ len(seen)==n\n            elif slug==\"abc299_e\" and sample[\"Output\"].split()[0]==\"\
    Yes\":\n                tokens=iter(map(int,sample[\"Input\"].split()));n,m=next(tokens),next(tokens)\n\
    \                g=[[] for _ in range(n)]\n                for _ in range(m):\n\
    \                    u,v=next(tokens)-1,next(tokens)-1;g[u].append(v);g[v].append(u)\n\
    \                ans=output.split();assert len(ans)==2 and ans[0]==\"Yes\" and\
    \ len(ans[1])==n\n                assert set(ans[1])<={\"0\",\"1\"} and \"1\"\
    \ in ans[1]\n                todo=[i for i in range(n) if ans[1][i]==\"1\"];dist={i:0\
    \ for i in todo}\n                for u in todo:\n                    for v in\
    \ g[u]:\n                        if v not in dist:dist[v]=dist[u]+1;todo.append(v)\n\
    \                for _ in range(next(tokens)):\n                    u,k=next(tokens)-1,next(tokens);assert\
    \ dist.get(u)==k\n            elif slug == \"abc189_f\":\n                assert\
    \ abs(float(output) - float(sample[\"Output\"])) <= 1e-6 * max(1., abs(float(sample[\"\
    Output\"])))\n            else:\n                assert output.split() == sample[\"\
    Output\"].split(), (slug, i, output)\n    print(sum(map(len, fixtures.values())),\
    \ \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_03.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_03.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_03.py
- /library/tests/sequence_transport/check_batch2_03.py.html
title: tests/sequence_transport/check_batch2_03.py
---
