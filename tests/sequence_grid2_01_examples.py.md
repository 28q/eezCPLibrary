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
  code: "\"\"\"Compile the actual user-facing README examples and replay archived\
    \ public samples.\"\"\"\nimport json\nimport os\nimport pathlib\nimport re\nimport\
    \ subprocess\nimport tempfile\n\nroot = pathlib.Path(__file__).resolve().parents[1]\n\
    ops = json.loads((root / \".verify-helper/docs/static/_data/sequence_operations/grid2_01.json\"\
    ).read_text())\nsamples = json.loads((root / \"tests/sequence_grid2_01_samples.json\"\
    ).read_text())\ndocs = [root / \"docs/algorithm\" / pathlib.Path(row[\"path\"\
    ]).with_suffix(\".md\").name for row in ops]\nwith tempfile.TemporaryDirectory()\
    \ as tmp:\n    tmp = pathlib.Path(tmp)\n    def build(src):\n        exe = tmp\
    \ / \"program\"\n        subprocess.run([os.environ.get(\"CXX\", \"g++\"), \"\
    -std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\", \"-Werror\", \"-pedantic-errors\"\
    , \"-mno-avx\", \"-I\", str(root), str(src), \"-o\", str(exe)], check=True)\n\
    \        return exe\n    common, functions = [], []\n    for i,doc in enumerate(docs):\n\
    \        snippet, = re.findall(r\"^~~~cpp\\n(.*?)^~~~$\",doc.read_text(),re.M|re.S)\n\
    \        common += [line for line in snippet.splitlines() if line.startswith(\"\
    #include\")]\n        body = \"\\n\".join(line for line in snippet.splitlines()\
    \ if not line.startswith(\"#include\"))\n        functions.append(body.replace(\"\
    int main()\",f\"void example_{i}()\"))\n    src = tmp / \"docs.cpp\"\n    src.write_text(\"\
    \\n\".join(common+functions+[\"int main() {\",*(f\"example_{i}();\" for i in range(len(docs))),\"\
    }\"]))\n    subprocess.run([build(src)],check=True)\n    exe = build(root / \"\
    tests/sequence_grid2_01_samples.cpp\")\n    n = 0\n    for slug,row in samples.items():\n\
    \        for sin,sout in row[\"cases\"]:\n            got = subprocess.run([exe,slug],check=True,text=True,input=sin+\"\
    \\n\",capture_output=True)\n            assert got.stdout.split() == sout.split(),\
    \ (slug, sin, sout, got.stdout)\n            n += 1\nprint(f\"{len(docs)} actual\
    \ documentation examples and {n} AtCoder official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_grid2_01_examples.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_01_examples.py
layout: document
redirect_from:
- /library/tests/sequence_grid2_01_examples.py
- /library/tests/sequence_grid2_01_examples.py.html
title: tests/sequence_grid2_01_examples.py
---
