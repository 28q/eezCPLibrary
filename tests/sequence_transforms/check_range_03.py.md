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
  code: "\"\"\"Compile every copied guide example (one header per TU), then the independent\
    \ oracle.\"\"\"\nimport json\nimport os\nfrom pathlib import Path\nimport re\n\
    import subprocess\nimport tempfile\n\nroot = Path(__file__).resolve().parents[2]\n\
    catalog = root / \".verify-helper/docs/static/_data/sequence_operations/range_03.json\"\
    \nrows = json.loads(catalog.read_text())\nflags = [os.getenv(\"CXX\", \"c++\"\
    ), \"-std=c++20\", \"-Wall\", \"-Wextra\", \"-Werror\", \"-pedantic\", \"-O2\"\
    , \"-I\", str(root)]\nwith tempfile.TemporaryDirectory() as temporary:\n    d\
    \ = Path(temporary)\n    assert len(rows) == len({row[\"id\"] for row in rows})\
    \ == 10\n    for row in rows:\n        path = Path(row[\"path\"])\n        assert\
    \ (root / path).is_file()\n        text = (root / \"docs\" / path.relative_to(\"\
    daily\").with_suffix(\".md\")).read_text()\n        snippets = re.findall(r\"\
    ^~~~cpp\\n(.*?)^~~~$\", text, re.M | re.S)\n        assert snippets, path\n  \
    \      for snippet in snippets:\n            assert \"{{\" not in snippet and\
    \ \"{%\" not in snippet, f\"Liquid would modify C++ in {path}\"\n            (d/\"\
    example.cpp\").write_text(snippet)\n            subprocess.run([*flags, str(d/\"\
    example.cpp\"), \"-o\", str(d/\"ex\")], check=True)\n            subprocess.run([str(d/\"\
    ex\")], check=True)\n    subprocess.run([*flags, str(root/\"tests/sequence_transforms/range_03.cpp\"\
    ), \"-o\", str(d/\"test\")], check=True)\n    subprocess.run([str(d/\"test\")],\
    \ check=True)\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transforms/check_range_03.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/check_range_03.py
layout: document
redirect_from:
- /library/tests/sequence_transforms/check_range_03.py
- /library/tests/sequence_transforms/check_range_03.py.html
title: tests/sequence_transforms/check_range_03.py
---
