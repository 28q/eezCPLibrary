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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_34.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_34.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_34.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_34.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug == \"cf685b\"\
    :\n                nums = list(map(int, sample[\"Input\"].split())); n, q = nums[:2]\n\
    \                p = [-1] + [v-1 for v in nums[2:n+1]]; query = [v-1 for v in\
    \ nums[n+1:]]\n                def valid(raw):\n                    cs = [v-1\
    \ for v in map(int, raw.split())]\n                    assert len(cs) == q\n \
    \                   for root, center in zip(query, cs):\n                    \
    \    nodes = {root}\n                        for v in range(n):\n            \
    \                if p[v] in nodes: nodes.add(v)\n                        assert\
    \ center in nodes\n                        rem = nodes - {center}\n          \
    \              while rem:\n                            component = {next(iter(rem))};\
    \ todo = list(component)\n                            while todo:\n          \
    \                      v = todo.pop()\n                                for w in\
    \ tuple(rem-component):\n                                    if p[w] == v or p[v]\
    \ == w: component.add(w);todo.append(w)\n                            assert 2*len(component)\
    \ <= len(nodes); rem -= component\n                valid(output); valid(sample[\"\
    Output\"])\n            elif slug == \"cf698b\":\n                src = list(map(int,sample[\"\
    Input\"].split()))[1:]; n=len(src)\n                def valid(raw):\n        \
    \            cost,*to=map(int,raw.split())\n                    assert len(to)==n\
    \ and all(1<=v<=n for v in to)\n                    assert cost==sum(a!=b for\
    \ a,b in zip(src,to))\n                    roots=[i for i in range(n) if to[i]==i+1];\
    \ assert len(roots)==1\n                    for i in range(n):\n             \
    \           for _ in range(n): i=to[i]-1\n                        assert i==roots[0]\n\
    \                    return cost\n                assert valid(output)==valid(sample[\"\
    Output\"])\n            else:\n                assert output.split() == sample[\"\
    Output\"].split(), (slug, i, output)\n    print(sum(map(len, fixtures.values())),\
    \ \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_34.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_34.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_34.py
- /library/tests/sequence_transport/check_batch2_34.py.html
title: tests/sequence_transport/check_batch2_34.py
---
