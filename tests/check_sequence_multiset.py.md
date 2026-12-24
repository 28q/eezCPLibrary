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
  code: "\"\"\"Compile each published example as a standalone TU; run the independent\
    \ oracles.\"\"\"\nimport json\nimport os\nimport re\nimport subprocess\nimport\
    \ tempfile\nfrom pathlib import Path\n\nROOT = Path(__file__).resolve().parent.parent\n\
    CXX = os.environ.get(\"CXX\", \"g++\")\nflags = [CXX, \"-std=c++20\", \"-O2\"\
    , \"-Wall\", \"-Wextra\", \"-Werror\", \"-pedantic-errors\", \"-I\", str(ROOT)]\n\
    with tempfile.TemporaryDirectory() as tmp:\n    program = Path(tmp) / \"check\"\
    \n    def run(source):\n        subprocess.run([*flags, str(source), \"-o\", str(program)],\
    \ check=True)\n        subprocess.run([program], check=True)\n    examples = 0\n\
    \    for manifest in sorted((ROOT / \".verify-helper/docs/static/_data/sequence_operations\"\
    ).glob(\"multiset_*.json\")):\n        for row in json.loads(manifest.read_text()):\n\
    \            header = Path(row[\"path\"])\n            guide = ROOT / \"docs\"\
    \ / header.relative_to(\"daily\").with_suffix(\".md\")\n            authored =\
    \ guide.read_text()\n            assert \"{{\" not in authored and \"{%\" not\
    \ in authored, (\"Liquid token in guide\", guide)\n            for line in authored.splitlines():\n\
    \                if line.lstrip().startswith(\"|\"):\n                    assert\
    \ not re.search(r\"\\$[^$]*[|][^$]*\\$\", line), (\"math pipe in table\", guide)\n\
    \            snippets = re.findall(r\"^~~~cpp\\n(.*?)^~~~\\s*$\", authored, re.S\
    \ | re.M)\n            assert snippets, guide\n            for cpp in snippets:\n\
    \                example = Path(tmp) / \"example.cpp\"\n                example.write_text(cpp)\n\
    \                run(example)\n                examples += 1\n    assert examples\n\
    \    print(f\"{examples} documented examples passed\", flush=True)\n    for oracle\
    \ in sorted((ROOT / \"tests\").glob(\"sequence_operations_multiset_*.cpp\")):\n\
    \        run(oracle)\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/check_sequence_multiset.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/check_sequence_multiset.py
layout: document
redirect_from:
- /library/tests/check_sequence_multiset.py
- /library/tests/check_sequence_multiset.py.html
title: tests/check_sequence_multiset.py
---
