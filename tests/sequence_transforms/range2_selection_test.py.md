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
  code: "\"\"\"Exercise selection against real Git revisions in a disposable tiny\
    \ fixture.\"\"\"\nfrom pathlib import Path\nimport json\nimport subprocess\nimport\
    \ sys\nimport tempfile\nsource=Path(__file__).with_name(\"range2_select.py\")\n\
    with tempfile.TemporaryDirectory() as t:\n    root=Path(t)\n    def run(*args):return\
    \ subprocess.check_output(args,cwd=root,text=True,stderr=subprocess.DEVNULL).strip()\n\
    \    def write(path,content):\n        p=root/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(content)\n\
    \    run(\"git\",\"init\",\"-q\");run(\"git\",\"config\",\"user.name\",\"fixture\"\
    );run(\"git\",\"config\",\"user.email\",\"fixture@example.invalid\")\n    write(\"\
    tests/sequence_transforms/range2_select.py\",source.read_text())\n    libpath=\"\
    daily/algorithm/\";manifest=\".verify-helper/docs/static/_data/sequence_operations/range2_\"\
    \n    for i in (1,2):\n        write(libpath+f\"H{i}.hpp\",'#include \"sub/Helper.inc\"\
    \\n' if i==1 else \"// independent\\n\")\n        write(manifest+f\"0{i}.json\"\
    ,json.dumps([{\"id\":f\"op{i}\",\"path\":libpath+f\"H{i}.hpp\"}]))\n    write(libpath+\"\
    sub/Helper.inc\",'#include \"Nested.inc\"\\n')\n    write(libpath+\"sub/Nested.inc\"\
    ,\"// dependency\\n\")\n    section=\".verify-helper/docs/static/_data/sequence_operation_sections/range.json\"\
    \n    groups=[{\"id\":\"category1\",\"label\":\"A\",\"ids\":[\"op1\"]},{\"id\"\
    :\"category2\",\"label\":\"B\",\"ids\":[\"op2\"]}]\n    write(section,json.dumps(groups))\n\
    \    run(\"git\",\"add\",\".\");run(\"git\",\"commit\",\"-qm\",\"base\");base=run(\"\
    git\",\"rev-parse\",\"HEAD\")\n    def check(path,expected,delete=False):\n  \
    \      if path==section:\n            groups[1][\"label\"]=\"B2\"\n          \
    \  write(section,json.dumps(groups))\n        elif delete:(root/path).unlink()\n\
    \        else:\n            p=root/path\n            write(path,(p.read_text()\
    \ if p.exists() else \"\")+(\"\\n\" if path.endswith(\".json\") else \"# fixture\
    \ edit\\n\"))\n        run(\"git\",\"add\",\"-A\");run(\"git\",\"commit\",\"-qm\"\
    ,\"change\")\n        got=json.loads(run(sys.executable,\"tests/sequence_transforms/range2_select.py\"\
    ,base));assert got==expected,(path,got,expected)\n        run(\"git\",\"switch\"\
    ,\"--detach\",\"-q\",base)\n    check(libpath+\"sub/Nested.inc\",[\"01\"])\n \
    \   check(\"tests/sequence_transforms/range2_02_samples.cpp\",[\"02\"])\n    check(\"\
    docs/algorithm/H2.md\",[\"02\"])\n    check(\"docs/algorithm/Unrelated.md\",[])\n\
    \    check(manifest+\"02.json\",[\"02\"])\n    check(section,[\"02\"])\n    check(libpath+\"\
    sub/Nested.inc\",[\"01\",\"02\"],delete=True)\n    check(\"tests/sequence_transforms/range2_examples.py\"\
    ,[\"01\",\"02\"])\n    assert json.loads(run(sys.executable,\"tests/sequence_transforms/range2_select.py\"\
    ,\"all\"))==[\"01\",\"02\"]\nprint(\"9 selector fixtures passed, including a deleted\
    \ transitive dependency\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transforms/range2_selection_test.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_selection_test.py
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_selection_test.py
- /library/tests/sequence_transforms/range2_selection_test.py.html
title: tests/sequence_transforms/range2_selection_test.py
---
