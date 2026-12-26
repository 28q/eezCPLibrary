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
  code: "\"\"\"Compile and run the exact C++ snippets linked from the chooser.\"\"\
    \"\nimport json\nimport os\nfrom pathlib import Path\nimport re\nimport subprocess\n\
    import tempfile\nimport sys\n\nroot = Path(__file__).resolve().parents[2]\nbatch\
    \ = sys.argv[1] if len(sys.argv) > 1 else \"01\"\nmanifest = root / f\".verify-helper/docs/static/_data/sequence_operations/range2_{batch}.json\"\
    \nwith tempfile.TemporaryDirectory() as tmp:\n    for entry in json.loads(manifest.read_text()):\n\
    \        guide = root / \"docs/algorithm\" / (Path(entry[\"path\"]).stem + \"\
    .md\")\n        examples = re.findall(r\"^~~~cpp\\n(.*?)^~~~\", guide.read_text(),\
    \ re.M | re.S)\n        assert examples, guide\n        for code in examples:\n\
    \            out = Path(tmp) / \"example\"\n            subprocess.run([os.environ.get(\"\
    CXX\", \"g++\"), \"-std=c++20\", \"-Wall\", \"-Wextra\", \"-Werror\", \"-pedantic-errors\"\
    , \"-I\", str(root), \"-x\", \"c++\", \"-\", \"-o\", str(out)], input=code, text=True,\
    \ check=True)\n            subprocess.run([str(out)], check=True)\nprint(\"All\
    \ catalog-linked guide examples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transforms/range2_examples.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_examples.py
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_examples.py
- /library/tests/sequence_transforms/range2_examples.py.html
title: tests/sequence_transforms/range2_examples.py
---
