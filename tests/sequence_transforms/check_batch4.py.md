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
  code: "#!/usr/bin/env python3\n\"\"\"Compile the fixed-operation group, each real\
    \ guide example and a joint C++20 TU.\"\"\"\nimport os\nfrom pathlib import Path\n\
    import platform\nimport re\nimport shlex\nimport subprocess\nimport tempfile\n\
    \nROOT = Path(__file__).resolve().parents[2]\n# Four new public headers; UnitRangeAdditionTransform\
    \ is an extension, not a new header.\nMODULES = {\n    \"algorithm/StockedRangeChminPlan\"\
    : [\"daily_stocked_range_chmin_plan\"],\n    \"algorithm/EqualRunErasure\": [\"\
    daily_equal_run_erasure\"],\n    \"string/WeightedBinaryPairFlips\": [\"daily_weighted_binary_pair_flips\"\
    ],\n    \"string/ParallelBinaryTraffic\": [\"daily_parallel_binary_traffic\"],\n\
    \    \"algorithm/UnitRangeAdditionTransform\": [\"daily_unit_range_addition_transform\"\
    , \"daily_fixed_step_range_addition\"],\n}\n\n\ndef cpp_examples(source):\n  \
    \  opened = None\n    for line in source.splitlines():\n        if opened is None:\n\
    \            m = re.fullmatch(r\" {0,3}(`{3,}|~{3,})([^\\r\\n]*)\", line)\n  \
    \          if m:\n                opened, lang, part = m[1], m[2].strip().lower(),\
    \ []\n        elif re.fullmatch(r\" {0,3}\" + re.escape(opened[0]) + \"{\" + str(len(opened))\
    \ + r\",}[ \\t]*\", line):\n            if lang in (\"cpp\", \"c++\", \"cxx\"\
    ):\n                code = \"\\n\".join(part) + \"\\n\"\n                if \"\
    {{\" in code or \"{%\" in code:\n                    raise ValueError(\"A C++\
    \ example contains a Liquid delimiter\")\n                yield code\n       \
    \     opened = None\n        else:\n            part.append(line)\n    if opened\
    \ is not None:\n        raise ValueError(\"Unclosed Markdown code block\")\n\n\
    \ndef joint():\n    return ''.join(f'#include \"daily/{stem}.hpp\"\\n' for stem\
    \ in MODULES) + r'''\n#include <cassert>\n#include <string>\n#include <vector>\n\
    int main() {\n    using namespace eez::daily;\n    const std::vector<int> a{3,3,3},\
    \ b{2,1,2}, tools{2,1};\n    auto stocked=stocked_range_chmin_plan(a,b,tools);\n\
    \    assert(stocked.minimum_operations()==2 && stocked.steps[0].tool_id==0);\n\
    \    assert(stocked_range_chmax_plan(b,a,std::vector<int>{3}).minimum_operations()==1);\n\
    \    auto erase=equal_run_erasure_plan(std::string(\"babb\"),std::string(\"bb\"\
    ));\n    assert(erase && erase->minimum==2);\n    auto pair=weighted_binary_pair_flip_plan(\"\
    1100\",\"0011\",2,1);\n    assert(pair && pair->cost==2);\n    auto traffic=ParallelBinaryTraffic::solve(\"\
    1100\",\"0011\");\n    assert(traffic && traffic->rounds()==3 && traffic->unit_swaps()==4);\n\
    \    assert(traffic->can_finish_in(4) && !traffic->can_finish_in(5));\n    auto\
    \ lit=fixed_step_range_addition_count(a,b,-1,FixedStepRangeAdditionMode::literal_only);\n\
    \    assert(lit && lit->decimal()==\"2\");\n    assert(unit_range_addition_count(a,b)->decimal()==\"\
    2\");\n}\n'''\n\n\ndef main():\n    cxx = shlex.split(os.environ.get(\"CXX\",\
    \ \"g++\"))\n    flags = [\"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\", \"\
    -Werror\", \"-pedantic-errors\", \"-D_GLIBCXX_ASSERTIONS\", \"-I\", str(ROOT)]\n\
    \    if platform.machine().lower() in (\"amd64\", \"x86_64\", \"i386\", \"i686\"\
    ):\n        flags += [\"-mno-avx\", \"-mno-avx2\"]\n    count = examples = 0\n\
    \    with tempfile.TemporaryDirectory(prefix=\"eez-fixed-operations-iv-\") as\
    \ tmp:\n        out = Path(tmp)\n        def check(src):\n            exe = out\
    \ / \"test\"\n            subprocess.run(cxx + flags + [str(src), \"-o\", str(exe)],\
    \ check=True)\n            subprocess.run([str(exe)], check=True)\n        for\
    \ stem, tests in MODULES.items():\n            for test in tests:\n          \
    \      print(f\"Testing {test}\", flush=True)\n                check(ROOT / \"\
    tests\" / (test + \".cpp\"))\n                count += 1\n            guide =\
    \ (ROOT / \"docs\" / (stem + \".md\")).read_text(encoding=\"utf-8\")\n       \
    \     if f\"documentation_of: ../../daily/{stem}.hpp\" not in guide:\n       \
    \         raise ValueError(\"Invalid documentation_of in \" + stem)\n        \
    \    blocks = list(cpp_examples(guide))\n            if not blocks:\n        \
    \        raise ValueError(\"Missing C++ example in \" + stem)\n            for\
    \ code in blocks:\n                src = out / \"guide.cpp\"\n               \
    \ src.write_text(code, encoding=\"utf-8\")\n                check(src)\n     \
    \           examples += 1\n        src = out / \"joint.cpp\"\n        src.write_text(joint(),\
    \ encoding=\"utf-8\")\n        check(src)\n    print(f\"Passed {count} oracle\
    \ programs, {examples} actual guide examples and one joint TU.\")\n\n\nif __name__\
    \ == \"__main__\":\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transforms/check_batch4.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/check_batch4.py
layout: document
redirect_from:
- /library/tests/sequence_transforms/check_batch4.py
- /library/tests/sequence_transforms/check_batch4.py.html
title: tests/sequence_transforms/check_batch4.py
---
