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
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_41.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_41.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_41.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_41.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug in (\"cf1325f\"\
    ,\"cf1819c\"):\n                from math import isqrt\n                values=list(map(int,sample[\"\
    Input\"].split())); n=values[0]\n                pairs=values[2:] if slug==\"\
    cf1325f\" else values[1:]\n                adj=[set() for _ in range(n)]\n   \
    \             for a,b in zip(pairs[::2],pairs[1::2]):\n                    adj[a-1].add(b-1);adj[b-1].add(a-1)\n\
    \                tokens=output.split()\n                if slug==\"cf1819c\":\n\
    \                    assert tokens[0].lower()==sample[\"Output\"].split()[0].lower()\n\
    \                    if tokens[0].lower()==\"yes\":\n                        p=[int(x)-1\
    \ for x in tokens[1:]]\n                        assert sorted(p)==list(range(n))\n\
    \                        assert all(b in adj[a] or adj[a]&adj[b] for a,b in zip(p,p[1:]+p[:1]))\n\
    \                else:\n                    k=1+isqrt(n-1); assert tokens[0] in\
    \ (\"1\",\"2\")\n                    p=[int(x)-1 for x in tokens[(1 if tokens[0]==\"\
    1\" else 2):]]\n                    assert len(set(p))==len(p) and all(0<=v<n\
    \ for v in p)\n                    if tokens[0]==\"1\":\n                    \
    \    assert len(p)==k and not any(b in adj[a] for a in p for b in p)\n       \
    \             else:\n                        assert len(p)==int(tokens[1]) and\
    \ len(p)>=k and all(b in adj[a] for a,b in zip(p,p[1:]+p[:1]))\n            elif\
    \ slug==\"cf280c\":\n                assert abs(float(output)-float(sample[\"\
    Output\"]))<1e-9\n            else:\n                assert output.split() ==\
    \ sample[\"Output\"].split(), (slug, i, output)\n    print(sum(map(len, fixtures.values())),\
    \ \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_41.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_41.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_41.py
- /library/tests/sequence_transport/check_batch2_41.py.html
title: tests/sequence_transport/check_batch2_41.py
---
