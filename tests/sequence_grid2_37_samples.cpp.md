---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ArrowSlopeHikingTrail.hpp
    title: "\u659C\u9762\u306E\u5411\u304D\u306B\u5F93\u3044\u540C\u3058\u30BB\u30EB\
      \u3092\u4E8C\u5EA6\u8E0F\u307E\u306A\u3044\u6700\u9577\u5C71\u9053\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CollinearResonanceMarks.hpp
    title: "\u540C\u3058\u8A18\u53F7\u306E\u4E8C\u70B9\u3092\u4E00\u9593\u9694\u3060\
      \u3051\u5916\u633F\u3057\u305F\u5171\u9CF4\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ComplementaryPinProfiles.hpp
    title: "\u4E0A\u7AEF\u30FB\u4E0B\u7AEF\u304B\u3089\u4F38\u3073\u308B\u30D4\u30F3\
      \u306E\u5F62\u72B6\u5BFE\u3067\u91CD\u306A\u3089\u306A\u3044\u7D44\u3092\u6570\
      \u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NestedDirectionKeypadCosts.hpp
    title: "\u56FA\u5B9A\u306E\u65B9\u5411\u30AD\u30FC\u76E4\u3092\u591A\u6BB5\u306B\
      \u3064\u306A\u3044\u3060\u3068\u304D\u306E\u6700\u5C11\u62BC\u4E0B\u6570\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneTunnelSavingHistogram.hpp
    title: "\u58C1\u629C\u3051\u79FB\u52D5\u3092\u4E00\u56DE\u8A31\u3059\u3068\u77ED\
      \u7E2E\u3055\u308C\u308B\u59CB\u7D42\u30BB\u30EB\u5BFE\u3092\u6642\u9593\u5DEE\
      \u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RunBoundedHeatRoute.hpp
    title: "\u76F4\u9032\u533A\u9593\u306E\u4E0A\u4E0B\u9650\u3092\u5B88\u3063\u3066\
      \u901A\u904E\u30B3\u30B9\u30C8\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SplitterMirrorIllumination.hpp
    title: "\u53CD\u5C04\u93E1\u3068\u5206\u5C90\u5668\u306E\u76E4\u3067\u5149\u304C\
      \u4E00\u5EA6\u3067\u3082\u5C4A\u304F\u30BB\u30EB\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StackedBrickSupports.hpp
    title: "\u4E09\u6B21\u5143\u30EC\u30F3\u30AC\u3092\u6C88\u964D\u3055\u305B\u3066\
      \u76F4\u63A5\u652F\u6301\u3068\u5B89\u5168\u306A\u53D6\u308A\u9664\u304D\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TurningCostMazeCorridor.hpp
    title: "\u56DE\u982D\u30FB\u524D\u9032\u306B\u5225\u30B3\u30B9\u30C8\u3092\u6301\
      \u3064\u8FF7\u8DEF\u306E\u5168\u6700\u9069\u7D4C\u8DEF\u306E\u901A\u904E\u57DF\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WarehouseBoxChainReplay.hpp
    title: "\u4E0E\u3048\u305F\u79FB\u52D5\u5217\u3067\u5009\u5EAB\u306E\u7BB1\u306E\
      \u9023\u9396\u62BC\u3057\u3092\u518D\u751F\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SplitterMirrorIllumination.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/SplitterMirrorIllumination.hpp\"\n#include\
    \ \"../daily/algorithm/RunBoundedHeatRoute.hpp\"\n#include \"../daily/algorithm/StackedBrickSupports.hpp\"\
    \n#include \"../daily/algorithm/ArrowSlopeHikingTrail.hpp\"\n#include \"../daily/algorithm/CollinearResonanceMarks.hpp\"\
    \n#include \"../daily/algorithm/WarehouseBoxChainReplay.hpp\"\n#include \"../daily/algorithm/TurningCostMazeCorridor.hpp\"\
    \n#include \"../daily/algorithm/OneTunnelSavingHistogram.hpp\"\n#include \"../daily/algorithm/NestedDirectionKeypadCosts.hpp\"\
    \n#include \"../daily/algorithm/ComplementaryPinProfiles.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nusing std::cin;\nusing std::cout;\nstd::vector<std::string>\
    \ read() {\n  int h, w;\n  cin >> h >> w;\n  std::vector<std::string> a(h);\n\
    \  for (auto &r : a) {\n    cin >> r;\n    if (int(r.size()) != w) {\n      throw\
    \ std::invalid_argument(\"fixture\");\n    }\n  }\n  return a;\n}\nint main(int\
    \ ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string n = av[1];\n\
    \  if (n == \"aoc-2023-16\") {\n    cout << splitter_mirror_illumination(read(),\
    \ {0, 0}, 1).count;\n  } else if (n == \"aoc-2023-17\") {\n    Matrix m;\n   \
    \ for (auto &s : read()) {\n      std::vector<int> v;\n      for (char ch : s)\
    \ {\n        v.push_back(ch - '0');\n      }\n      m.push_back(v);\n    }\n \
    \   auto [h, w] = detail::shape(m);\n    cout << *run_bounded_heat_route(m, {0,\
    \ 0}, {h - 1, w - 1}, 1, 3);\n  } else if (n == \"aoc-2023-22\") {\n    int n;\n\
    \    cin >> n;\n    std::vector<std::array<int, 6>> b(n);\n    for (auto &x :\
    \ b) {\n      for (auto &v : x) {\n        cin >> v;\n      }\n    }\n    cout\
    \ << stacked_brick_supports(b).safe.size();\n  } else if (n == \"aoc-2023-23\"\
    ) {\n    auto a = read();\n    auto z = arrow_slope_hiking_trail(a, {0, int(a.front().find('.'))},\n\
    \                                      {int(a.size()) - 1, int(a.back().find('.'))});\n\
    \    if (z) {\n      cout << *z;\n    }\n  } else if (n == \"aoc-2024-8\") {\n\
    \    cout << collinear_resonance_marks(read()).count;\n  } else if (n == \"aoc-2024-15\"\
    ) {\n    auto a = read();\n    std::string commands;\n    cin >> commands;\n \
    \   auto z = warehouse_box_chain_replay(a, commands);\n    std::int64_t sum =\
    \ 0;\n    auto [h, w] = detail::shape(z.board);\n    for (int r = 0; r < h; ++r)\
    \ {\n      for (int c = 0; c < w; ++c) {\n        if (z.board[r][c] == 'O') {\n\
    \          sum += std::int64_t(100) * r + c;\n        }\n      }\n    }\n    cout\
    \ << sum;\n  } else if (n == \"aoc-2024-16\" || n == \"aoc-2024-20\") {\n    auto\
    \ a = read();\n    auto [h, w] = detail::shape(a);\n    Cell s{}, t{};\n    for\
    \ (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n        if (a[r][c]\
    \ == 'S') {\n          s = {r, c};\n          a[r][c] = '.';\n        } else if\
    \ (a[r][c] == 'E') {\n          t = {r, c};\n          a[r][c] = '.';\n      \
    \  }\n      }\n    }\n    if (n == \"aoc-2024-16\") {\n      cout << turning_cost_maze_corridor(a,\
    \ s, t)->cost;\n    } else {\n      auto z = one_tunnel_saving_histogram(a, s,\
    \ t, 2);\n      for (auto [sec, count] : z->counts) {\n        cout << sec <<\
    \ ' ' << count << '\\n';\n      }\n    }\n  } else if (n == \"aoc-2024-21\") {\n\
    \    NestedDirectionKeypadCosts p(2);\n    std::string known;\n    while (cin\
    \ >> known) {\n      cout << p.presses(known) << ' ';\n    }\n  } else if (n ==\
    \ \"aoc-2024-25\") {\n    int t;\n    cin >> t;\n    std::vector<Bits> v;\n  \
    \  while (t--) {\n      auto a = read();\n      for (auto &s : a) {\n        for\
    \ (char &c : s) {\n          c = c == '#' ? '1' : '0';\n        }\n      }\n \
    \     v.push_back(a);\n    }\n    cout << complementary_pin_profiles(v).total;\n\
    \  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/SplitterMirrorIllumination.hpp
  - daily/algorithm/RunBoundedHeatRoute.hpp
  - daily/algorithm/StackedBrickSupports.hpp
  - daily/algorithm/ArrowSlopeHikingTrail.hpp
  - daily/algorithm/CollinearResonanceMarks.hpp
  - daily/algorithm/WarehouseBoxChainReplay.hpp
  - daily/algorithm/TurningCostMazeCorridor.hpp
  - daily/algorithm/OneTunnelSavingHistogram.hpp
  - daily/algorithm/NestedDirectionKeypadCosts.hpp
  - daily/algorithm/ComplementaryPinProfiles.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_37_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_37_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_37_samples.cpp
- /library/tests/sequence_grid2_37_samples.cpp.html
title: tests/sequence_grid2_37_samples.cpp
---
