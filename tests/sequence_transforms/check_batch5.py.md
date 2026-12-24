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
  code: "#!/usr/bin/env python3\n\"\"\"Check four named sequence transformations,\
    \ not a general operation language.\"\"\"\nimport os\nfrom pathlib import Path\n\
    import platform\nimport shlex\nimport subprocess\nimport sys\nimport tempfile\n\
    \nfrom check_batch2 import examples  # Handles C++ fences and rejects Liquid delimiters.\n\
    \nROOT = Path(__file__).resolve().parents[2]\nMODULES = {\n    \"StrictNeighborAbsorption\"\
    : \"daily_strict_neighbor_absorption\",\n    \"HalvingMultisetTransform\": \"\
    daily_halving_multiset_transform\",\n    \"SuffixFrontRotationWalks\": \"daily_suffix_front_rotation_walks\"\
    ,\n    \"CircularFixedMaskWindowFlips\": \"daily_circular_fixed_mask_window_flips\"\
    ,\n}\n\n\ndef main():\n    flags = [\"-std=c++20\", \"-O2\", \"-pedantic-errors\"\
    , \"-Wall\", \"-Wextra\", \"-Werror\", \"-I\", str(ROOT)]\n    if platform.machine().lower()\
    \ in {\"x86_64\", \"amd64\", \"i386\", \"i686\"}:\n        flags.extend([\"-mno-avx\"\
    , \"-mno-avx2\"])\n    compiler = shlex.split(os.environ.get(\"CXX\", \"c++\"\
    ))\n    flags.extend(shlex.split(os.environ.get(\"CXXFLAGS\", \"\")))\n    with\
    \ tempfile.TemporaryDirectory() as raw:\n        temp = Path(raw)\n        exe\
    \ = temp / \"test\"\n        def compile_and_run(source, run=True):\n        \
    \    subprocess.run([*compiler, *flags, str(source), \"-o\", str(exe)], check=True)\n\
    \            if run:\n                subprocess.run([str(exe)], check=True)\n\
    \n        example_count = 0\n        for name, test in MODULES.items():\n    \
    \        print(f\"Checking {name}\", flush=True)\n            compile_and_run(ROOT\
    \ / \"tests\" / (test + \".cpp\"))\n            guide = (ROOT / \"docs\" / \"\
    algorithm\" / (name + \".md\")).read_text()\n            if f\"documentation_of:\
    \ ../../daily/algorithm/{name}.hpp\" not in guide.splitlines():\n            \
    \    raise ValueError(f\"missing or incorrect documentation_of: {name}\")\n  \
    \          blocks = examples(guide)\n            if not blocks:\n            \
    \    raise ValueError(f\"missing a standalone C++ example: {name}\")\n       \
    \     for example in blocks:\n                source = temp / f\"{name}.cpp\"\n\
    \                source.write_text(example)\n                compile_and_run(source)\n\
    \                example_count += 1\n\n        compile_and_run(ROOT / \"verification/cf733c_strict_absorption.cpp\"\
    , run=False)\n        subprocess.run([sys.executable, str(ROOT / \"verification/check_cf733c_strict_absorption.py\"\
    ),\n                        str(exe)], check=True)\n        joint = temp / \"\
    all.cpp\"\n        joint.write_text(\"\".join(f'#include \"daily/algorithm/{name}.hpp\"\
    \\n' for name in MODULES) + r\"\"\"\n#include <cassert>\n#include <string>\n#include\
    \ <vector>\nint main() {\n    using namespace eez::daily;\n    std::vector<std::uint64_t>\
    \ p{1,2}, merged{3}, half{0,1}, flipped{2,1};\n    assert(strict_neighbor_absorption_count(p,merged)==1);\n\
    \    assert(halving_multiset_min_operations(p,half)==2);\n    assert(circular_fixed_mask_window_count(p,flipped,3,2)==1);\n\
    \    assert(SuffixFrontRotationWalks(std::string(\"ab\"),std::string(\"ba\")).ways_exactly(1)==1);\n\
    }\n\"\"\")\n        compile_and_run(joint)\n        print(f\"Passed {len(MODULES)}\
    \ oracles, {example_count} guide examples, CF733C stdout, joint TU.\")\n\n\nif\
    \ __name__ == \"__main__\":\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transforms/check_batch5.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/check_batch5.py
layout: document
redirect_from:
- /library/tests/sequence_transforms/check_batch5.py
- /library/tests/sequence_transforms/check_batch5.py.html
title: tests/sequence_transforms/check_batch5.py
---
