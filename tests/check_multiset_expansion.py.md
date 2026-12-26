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
  code: "\"\"\"Compile and run the authored examples and independent tests for expanded\
    \ bag operations.\"\"\"\nimport json\nimport os\nfrom pathlib import Path\nimport\
    \ re\nimport subprocess\nimport tempfile\n\nroot = Path(__file__).resolve().parents[1]\n\
    flags = [os.environ.get(\"CXX\", \"g++\"), \"-std=c++20\", \"-O2\", \"-Wall\"\
    , \"-Wextra\", \"-Werror\", \"-pedantic-errors\", \"-I\", str(root)]\nmeta = root\
    \ / \".verify-helper/docs/static/_data\"\ncards = [r for p in sorted((meta / \"\
    sequence_operations\").glob(\"*.json\")) for r in json.loads(p.read_text())]\n\
    all_ids = [r[\"id\"] for r in cards]\nassert len(all_ids) == len(set(all_ids))\n\
    sections = json.loads((meta / \"sequence_operation_sections/multiset.json\").read_text())\n\
    members = [i for s in sections for i in s[\"ids\"]]\nassert len(members) == len(set(members))\
    \ and set(members) == {r[\"id\"] for r in cards if r[\"family\"] == \"multiset\"\
    }\nwith tempfile.TemporaryDirectory() as d:\n    work = Path(d)\n    exe = work\
    \ / \"run\"\n    def run(src):\n        subprocess.run([*flags,str(src),\"-o\"\
    ,str(exe)],check=True)\n        subprocess.run([str(exe)],check=True)\n    examples\
    \ = []\n    for p in sorted((meta / \"sequence_operations\").glob(\"multiset2_*.json\"\
    )):\n        for r in json.loads(p.read_text()):\n            h = Path(r[\"path\"\
    ]); assert (root/h).is_file()\n            guide = (root / \"docs\" / h.relative_to(\"\
    daily\").with_suffix(\".md\")).read_text()\n            assert \"{{\" not in guide\
    \ and \"{%\" not in guide and r[\"title\"] in guide\n            snippets = re.findall(r\"\
    ^~~~cpp\\n(.*?)^~~~\\s*$\", guide, re.M|re.S)\n            assert snippets\n \
    \           for snippet in snippets:\n                example = work / \"example.cpp\"\
    ; example.write_text(snippet)\n                run(example); examples.append(r[\"\
    id\"])\n    assert examples\n    print(f\"{len(examples)} examples passed\",flush=True)\n\
    \    for p in sorted((root / \"tests\").glob(\"multiset_expansion_*.cpp\")): run(p)\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/check_multiset_expansion.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/check_multiset_expansion.py
layout: document
redirect_from:
- /library/tests/check_multiset_expansion.py
- /library/tests/check_multiset_expansion.py.html
title: tests/check_multiset_expansion.py
---
