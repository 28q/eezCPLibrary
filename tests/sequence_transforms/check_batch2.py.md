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
  code: "#!/usr/bin/env python3\n\"\"\"Compile the second group of independent sequence/grid\
    \ operation headers.\"\"\"\nimport os\nfrom pathlib import Path\nimport platform\n\
    import re\nimport shlex\nimport subprocess\nimport sys\nimport tempfile\n\nROOT\
    \ = Path(__file__).resolve().parents[2]\nMODULES = {\n    \"IntervalExtremumOverwrite\"\
    : \"daily_interval_extremum_overwrite\",\n    \"RectangleCornerFlips\": \"daily_rectangle_corner_flips\"\
    ,\n    \"StablePartitionRounds\": \"stable_partition_rounds\",\n    \"TwoRoundSwapPlan\"\
    : \"daily_two_round_swap_plan\",\n    \"AdjacentTripleRotation\": \"daily_adjacent_triple_rotation\"\
    ,\n    \"SingleRailwayStack\": \"single_railway_stack\",\n    \"PancakePrefixRearrangement\"\
    : \"daily_pancake_prefix_rearrangement\",\n    \"ValueGapSwapIndex\": \"daily_value_gap_swap_index\"\
    ,\n    \"ParallelSwapRounds\": \"parallel_swap_rounds\",\n    \"LeafRoutedEdgeSwaps\"\
    : \"daily_leaf_routed_edge_swaps\",\n}\n\n\ndef examples(source):\n    \"\"\"\
    Only fenced C++; closing fence must match the opener's kind and length.\"\"\"\n\
    \    current = None\n    found = []\n    for line in source.splitlines():\n  \
    \      if current is None:\n            match = re.fullmatch(r\" {0,3}(`{3,}|~{3,})([^\\\
    r\\n]*)\", line)\n            if match:\n                current = match[1]\n\
    \                keep = match[2].strip().lower() in {\"cpp\", \"c++\", \"cxx\"\
    }\n                block = []\n        elif re.fullmatch(r\" {0,3}\" + re.escape(current[0])\
    \ + \"{\"\n                          + str(len(current)) + r\",}[ \\t]*\", line):\n\
    \            if keep:\n                code = \"\\n\".join(block) + \"\\n\"\n\
    \                if \"{{\" in code or \"{%\" in code:\n                    raise\
    \ ValueError(\"C++ example contains a Liquid delimiter; rewrite the initializer\"\
    )\n                found.append(code)\n            current = None\n        elif\
    \ keep:\n            block.append(line)\n    if current is not None:\n       \
    \ raise ValueError(\"unclosed Markdown fence\")\n    return found\n\n\ndef joint_source():\n\
    \    inc = \"\".join(f'#include \"daily/algorithm/{h}.hpp\"\\n' for h in MODULES)\n\
    \    return inc + r'''\n#include <cassert>\n#include <string>\n#include <vector>\n\
    int main() {\n    using namespace eez::daily;\n    const std::vector<int> p{0,1,2},\
    \ q{1,2,0};\n    const std::vector<std::pair<int,int>> a{std::pair{0,1}}, b{std::pair{1,2}};\n\
    \    assert(interval_set_to_max_plan(p,p)->empty());\n    const std::vector<std::string>\
    \ grid{\"00\", \"00\"};\n    assert(rectangle_corner_flip_plan(grid,grid)->moves.empty());\n\
    \    assert(StablePartitionRounds::from_sequences(p,q)->min_rounds()==1);\n  \
    \  assert(two_round_swap_plan(p,q,a,b)->count()==2);\n    assert(adjacent_triple_rotation_reachable(p,q));\n\
    \    assert(SingleRailwayStack::solve(p,q).min_peak==2);\n    assert(pancake_prefix_rearrangement(p,q).has_value());\n\
    \    assert(ValueGapSwapIndex(p,1).reachable(q));\n    assert(ParallelSwapRounds::solve(p,q)->rounds.size()==2);\n\
    \    const std::vector<std::pair<int,int>> edges{std::pair{0,1},std::pair{1,2}};\n\
    \    auto leaf=LeafRoutedEdgeSwaps::build(p,q,edges);\n    assert(leaf && leaf->count()<=leaf->component_bound());\n\
    }\n'''\n\n\ndef main():\n    # Both fence dialects occur in this batch; non-C++\
    \ blocks must be ignored.\n    assert examples(\"~~~text\\nnot code\\n~~~\\n```cpp\\\
    nx\\n```\\n~~~c++\\ny\\n~~~\") == [\"x\\n\",\"y\\n\"]\n    for bad in (\"{{\"\
    , \"{%\"):\n        try:\n            examples(\"~~~cpp\\n\" + bad + \"\\n~~~\"\
    )\n        except ValueError:\n            pass\n        else:\n            raise\
    \ AssertionError(\"unsafe Liquid example accepted\")\n\n    cxx = shlex.split(os.environ.get(\"\
    CXX\", \"g++\"))\n    flags = [\"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic-errors\", \"-I\", str(ROOT)]\n    if platform.machine().lower()\
    \ in {\"x86_64\",\"amd64\",\"i386\",\"i686\"}:\n        flags += [\"-mno-avx\"\
    ,\"-mno-avx2\"]\n    with tempfile.TemporaryDirectory() as tmp:\n        d = Path(tmp)\n\
    \        exe = d / \"run\"\n        def build(source, run=True):\n           \
    \ subprocess.run(cxx + flags + [str(source), \"-o\", str(exe)], check=True)\n\
    \            if run:\n                subprocess.run([str(exe)], check=True)\n\
    \n        cnt = 0\n        for header, test in MODULES.items():\n            print(f\"\
    Testing {header}\", flush=True)\n            build(ROOT / \"tests\" / (test +\
    \ \".cpp\"))\n            guide = (ROOT / \"docs\" / \"algorithm\" / (header +\
    \ \".md\")).read_text()\n            if f\"documentation_of: ../../daily/algorithm/{header}.hpp\"\
    \ not in guide:\n                raise ValueError(f\"{header}: missing or incorrect\
    \ documentation_of\")\n            blocks = examples(guide)\n            if not\
    \ blocks:\n                raise ValueError(f\"{header}: no standalone C++ example\"\
    )\n            for code in blocks:\n                source = d / (header + \"\
    -example.cpp\")\n                source.write_text(code)\n                build(source)\n\
    \                cnt += 1\n        print(\"Checking original contest-format adapters:\
    \ ARC136 B, UVa 514 and CSES 1162\", flush=True)\n        build(ROOT / \"tests/daily_sequence_judge_samples.cpp\"\
    )\n        print(\"Checking ABC233 F official samples + independent cap/replay\
    \ cases\", flush=True)\n        build(ROOT / \"verification/abc233f_leaf_routing.cpp\"\
    , run=False)\n        subprocess.run([sys.executable, str(ROOT / \"verification/check_abc233f_leaf_routing.py\"\
    ),\n                        str(exe)], check=True)\n\n        joint = d / \"joint.cpp\"\
    \n        joint.write_text(joint_source())\n        build(joint)\n        # Timing\
    \ is not a portable pass/fail threshold; keep the benchmark buildable.\n     \
    \   build(ROOT / \"benchmarks/pancake_prefix_rearrangement.cpp\", run=False)\n\
    \        print(f\"Passed: {len(MODULES)} oracle programs, {cnt} guide examples,\
    \ \"\n              \"4 judge adapters, joint TU; compiled the optional reproducible\
    \ benchmark.\")\n\n\nif __name__ == \"__main__\":\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transforms/check_batch2.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/check_batch2.py
layout: document
redirect_from:
- /library/tests/sequence_transforms/check_batch2.py
- /library/tests/sequence_transforms/check_batch2.py.html
title: tests/sequence_transforms/check_batch2.py
---
