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
  code: "\"\"\"Compile the actual fences from each public guide and replay its example.\"\
    \"\"\nimport json\nimport os\nimport pathlib\nimport re\nimport subprocess\nimport\
    \ tempfile\n\nroot = pathlib.Path(__file__).resolve().parents[1]\nrows = json.loads((root\
    \ / \".verify-helper/docs/static/_data/sequence_operations/grid_01.json\").read_text())\n\
    assert len(rows) == len({row[\"id\"] for row in rows}) == 10\nwith tempfile.TemporaryDirectory()\
    \ as tmp:\n    for row in rows:\n        header = pathlib.Path(row[\"path\"])\n\
    \        guide = (root / \"docs/algorithm\" / header.with_suffix(\".md\").name).read_text()\n\
    \        fences = re.findall(r\"^~~~cpp\\n(.*?)^~~~$\", guide, re.M | re.S)\n\
    \        assert len(fences) == 1 and header.name in fences[0]\n        example\
    \ = pathlib.Path(tmp) / \"example.cpp\"\n        exe = pathlib.Path(tmp) / \"\
    example\"\n        example.write_text(fences[0])\n        subprocess.run([os.environ.get(\"\
    CXX\", \"g++\"), \"-std=c++20\", \"-O1\", \"-Wall\", \"-Wextra\", \"-Werror\"\
    , \"-pedantic-errors\", \"-mno-avx\", \"-I\", str(root), str(example), \"-o\"\
    , str(exe)], check=True)\n        subprocess.run([str(exe)], check=True)\nprint(\"\
    10 published guide examples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_grid_01_examples.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_01_examples.py
layout: document
redirect_from:
- /library/tests/sequence_grid_01_examples.py
- /library/tests/sequence_grid_01_examples.py.html
title: tests/sequence_grid_01_examples.py
---
