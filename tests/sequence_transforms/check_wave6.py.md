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
  code: "#!/usr/bin/env python3\n\"\"\"Verify wave VI's fixed operations, exact public\
    \ guide examples and joint use.\"\"\"\nimport os\nfrom pathlib import Path\nimport\
    \ platform\nimport shlex\nimport subprocess\nimport sys\nimport tempfile\n\nsys.dont_write_bytecode\
    \ = True\nfrom check_batch2 import examples\n\nROOT = Path(__file__).resolve().parents[2]\n\
    MODULES = {\n    \"algorithm/RowColumnTogglePlan\": \"daily_row_column_toggle_plan\"\
    ,\n    \"algorithm/LengthCappedRangeIncrement\": \"daily_length_capped_range_increment\"\
    ,\n    \"string/BinaryAdjacentSwapFlip\": \"daily_binary_adjacent_swap_flip\"\
    ,\n}\nQUALITY = [\"string/PalindromeAdjacentSwaps\", \"algorithm/AdjacentTripleRotation\"\
    ,\n           \"algorithm/SingleRailwayStack\", \"algorithm/SingleElementRelocation\"\
    ]\nJOINT = r'''\n#include \"daily/algorithm/RowColumnTogglePlan.hpp\"\n#include\
    \ \"daily/algorithm/LengthCappedRangeIncrement.hpp\"\n#include \"daily/algorithm/FixedStrideSwapPlan.hpp\"\
    \n#include \"daily/string/PalindromeAdjacentSwaps.hpp\"\n#include \"daily/string/BinaryAdjacentSwapFlip.hpp\"\
    \n#include <cassert>\n#include <cstddef>\n#include <vector>\nint main() {\n  \
    \  using namespace eez::daily;\n    std::vector<int> p{0,0,0},q{1,1,1};\n    assert(length_capped_range_increment_count(p,q,2)->decimal()==\"\
    2\");\n    assert(right_capped_range_increment_count(p,q,std::vector<std::size_t>{1,3,3})->lo==2);\n\
    \    using F=RowColumnTogglePlan;\n    F::Board a{\"000\", \"011\"}, b{\"111\"\
    , \"011\"};\n    auto row=F::solve(a,b);\n    assert(row && row->moves==1 && row->apply_to(a)==b);\n\
    \    assert(binary_adjacent_swap_flip_plan(\"10010\",\"01000\",2,5)->cost==7);\n\
    \    auto palindrome=palindrome_adjacent_swaps(\"aabb\");\n    assert(palindrome\
    \ && FixedStrideSwapPlan::build(std::vector<std::size_t>{0,1,2,3},palindrome->source_indices,1)->count()==palindrome->swaps);\n\
    }\n'''\n\n\ndef main():\n    cc = shlex.split(os.environ.get(\"CXX\", \"g++\"\
    ))\n    flags = [\"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\", \"-Werror\"\
    , \"-pedantic-errors\",\n             \"-D_GLIBCXX_ASSERTIONS\", \"-I\", str(ROOT)]\n\
    \    if platform.machine().lower() in (\"amd64\", \"x86_64\", \"i386\", \"i686\"\
    ):\n        flags += [\"-mno-avx\", \"-mno-avx2\"]\n    with tempfile.TemporaryDirectory(prefix=\"\
    eez-wave6-\") as tmp:\n        d = Path(tmp)\n        def check(src, run=True):\n\
    \            exe = d / \"check\"\n            subprocess.run(cc + flags + [str(src),\
    \ \"-o\", str(exe)], check=True)\n            if run:\n                subprocess.run([str(exe)],\
    \ check=True)\n\n        for test in list(MODULES.values()) + [\"daily_palindrome_swap_composition\"\
    , \"daily_sequence_judge_samples\"]:\n            print(\"Checking\", test, flush=True)\n\
    \            check(ROOT / \"tests\" / (test + \".cpp\"))\n        cnt = 0\n  \
    \      for name in list(MODULES) + QUALITY:\n            guide = (ROOT / \"docs\"\
    \ / (name + \".md\")).read_text(encoding=\"utf-8\")\n            assert \"documentation_of:\
    \ ../../daily/\" + name + \".hpp\" in guide, name\n            blocks = examples(guide)\n\
    \            assert blocks, name\n            for code in blocks:\n          \
    \      src = d / \"guide.cpp\"\n                src.write_text(code, encoding=\"\
    utf-8\")\n                check(src)\n                cnt += 1\n        src =\
    \ d / \"joint.cpp\"\n        src.write_text(JOINT, encoding=\"utf-8\")\n     \
    \   check(src)\n        check(ROOT / \"benchmarks/binary_adjacent_swap_flip.cpp\"\
    , run=False)\n    print(f\"Passed: {len(MODULES)} new header oracles, composition/judge\
    \ adapters, \"\n          f\"{cnt} actual guide examples, joint TU, optional benchmark\
    \ build.\")\n\n\nif __name__==\"__main__\":\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transforms/check_wave6.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/check_wave6.py
layout: document
redirect_from:
- /library/tests/sequence_transforms/check_wave6.py
- /library/tests/sequence_transforms/check_wave6.py.html
title: tests/sequence_transforms/check_wave6.py
---
