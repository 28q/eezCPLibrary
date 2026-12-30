---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BinaryImageQuadtree.hpp
    title: "\u4E8C\u5024\u306E\u6B63\u65B9\u5F62\u753B\u50CF\u3092\u4E00\u69D8\u56DB\
      \u5206\u6728\u306B\u5727\u7E2E\u30FB\u5C55\u958B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CheckerPatchRepaints.hpp
    title: "\u6307\u5B9A\u5BF8\u6CD5\u306E\u4E00\u9818\u57DF\u3092\u5E02\u677E\u6A21\
      \u69D8\u306B\u3059\u308B\u6700\u5C11\u5857\u308A\u66FF\u3048"
  - icon: ':warning:'
    path: daily/algorithm/ComfortableCowClosure.hpp
    title: "\u56DB\u8FD1\u508D\u306B\u3061\u3087\u3046\u30693\u70B9\u3092\u6301\u3064\
      \u70B9\u306E\u6B20\u640D\u8FD1\u508D\u3092\u53CD\u5FA9\u8FFD\u52A0\u3059\u308B\
      \u9589\u5305"
  - icon: ':warning:'
    path: daily/algorithm/DisjointPaintCoatGains.hpp
    title: "\u91CD\u306A\u3089\u306A\u3044\u9577\u65B9\u5F62\u3092\u9AD8\u3005\u4E8C\
      \u3064\u91CD\u306D\u5857\u308A\u3057\u3066\u3061\u3087\u3046\u3069 K \u5C64\u3092\
      \u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PopulationBorderAveraging.hpp
    title: "\u8FBA\u9078\u629E\u6761\u4EF6\u4ED8\u304D\u9023\u7D50\u6210\u5206\u306E\
      \u5E8A\u5E73\u5747\u7F6E\u63DB\u306E\u53CD\u5FA9"
  - icon: ':warning:'
    path: daily/algorithm/SharedDoorsForTwo.hpp
    title: "\u4E8C\u59CB\u70B9\u304B\u3089\u76E4\u5916\u3078\u306E\u7D4C\u8DEF\u306E\
      \u5171\u6709\u6709\u6599\u30BB\u30EB\u6570\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SkiWaypointThreshold.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u3092\u9023\u7D50\u3059\u308B\u96A3\
      \u63A5\u7D76\u5BFE\u5DEE\u306E\u6700\u5C0F\u95BE\u5024"
  - icon: ':warning:'
    path: daily/algorithm/SkylineHeightIncreases.hpp
    title: "\u884C\u30FB\u5217\u3054\u3068\u306E\u6700\u5927\u5024\u3092\u4FDD\u3064\
      \u884C\u5217\u306E\u7DCF\u5897\u5206\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/TerritoryExpansionTurns.hpp
    title: "\u901F\u5EA6\u5236\u7D04\u306E\u3042\u308B\u5DE1\u56DE\u591A\u59CB\u70B9\
      BFS\u306B\u3088\u308B\u6700\u7D42\u9818\u57DF\u5272\u5F53"
  - icon: ':warning:'
    path: daily/algorithm/TwoRowClearingDuel.hpp
    title: "\u4E8C\u884C\u683C\u5B50\u306E\u5358\u8ABF\u8DEF\u6D88\u53BB\u30B2\u30FC\
      \u30E0\u306E minimax \u91CD\u307F\u548C"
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
    \ daily/algorithm/BinaryImageQuadtree.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/BinaryImageQuadtree.hpp\"\n#include \"../daily/algorithm/CheckerPatchRepaints.hpp\"\
    \n#include \"../daily/algorithm/SkiWaypointThreshold.hpp\"\n#include \"../daily/algorithm/SharedDoorsForTwo.hpp\"\
    \n#include \"../daily/algorithm/TerritoryExpansionTurns.hpp\"\n#include \"../daily/algorithm/TwoRowClearingDuel.hpp\"\
    \n#include \"../daily/algorithm/SkylineHeightIncreases.hpp\"\n#include \"../daily/algorithm/PopulationBorderAveraging.hpp\"\
    \n#include \"../daily/algorithm/DisjointPaintCoatGains.hpp\"\n#include \"../daily/algorithm/ComfortableCowClosure.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nnamespace {\nint get()\
    \ {\n  int v;\n  std::cin >> v;\n  return v;\n}\nBits chars(int h) {\n  Bits g(h);\n\
    \  for (auto &s : g) {\n    std::cin >> s;\n  }\n  return g;\n}\nMatrix matrix(int\
    \ h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n  for (auto &row\
    \ : a) {\n    for (auto &v : row) {\n      v = get();\n    }\n  }\n  return a;\n\
    }\n} // namespace\nint main(int argc, char **argv) {\n  if (argc != 2) {\n   \
    \ return 1;\n  }\n  std::string s = argv[1];\n  if (s == \"boj1992\") {\n    std::cout\
    \ << binary_image_quadtree(chars(get()));\n  } else if (s == \"boj25682\") {\n\
    \    int h = get();\n    get();\n    int k = get();\n    auto b = chars(h);\n\
    \    for (auto &row : b) {\n      for (char &x : row) {\n        x = x == 'B'\
    \ ? '1' : '0';\n      }\n    }\n    std::cout << checker_patch_repaints(b, k,\
    \ k).edits;\n  } else if (s == \"ski\") {\n    int h = get(), w = get();\n   \
    \ auto terrain = matrix(h, w);\n    std::vector<Cell> points;\n    for (int i\
    \ = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        if (get())\
    \ {\n          points.push_back({i, j});\n        }\n      }\n    }\n    std::cout\
    \ << ski_waypoint_threshold(terrain, points);\n  } else if (s == \"boj9376\")\
    \ {\n    int T = get();\n    while (T--) {\n      int h = get(), w = get();\n\
    \      auto g = chars(h);\n      std::vector<Cell> p;\n      for (int i = 0; i\
    \ < h; ++i) {\n        for (int j = 0; j < w; ++j) {\n          if (g[i][j] ==\
    \ '$') {\n            p.push_back({i, j});\n            g[i][j] = '.';\n     \
    \     }\n        }\n      }\n      std::cout << shared_doors_for_two(g, p[0],\
    \ p[1]).value_or(-1) << '\\n';\n    }\n  } else if (s == \"boj16920\") {\n   \
    \ int h = get(), w = get(), p = get();\n    std::vector<int> speed(p);\n    for\
    \ (auto &x : speed) {\n      x = get();\n    }\n    auto raw = chars(h);\n   \
    \ Matrix a(h, std::vector<std::int32_t>(w));\n    for (int i = 0; i < h; ++i)\
    \ {\n      for (int j = 0; j < w; ++j) {\n        char x = raw[i][j];\n      \
    \  a[i][j] = x == '#' ? -2 : x == '.' ? -1 : x - '1';\n      }\n    }\n    for\
    \ (int v : territory_expansion_turns(a, speed).counts) {\n      std::cout << v\
    \ << ' ';\n    }\n  } else if (s == \"lc2017\") {\n    int h = get(), w = get();\n\
    \    std::cout << two_row_clearing_duel(matrix(h, w)).second_score;\n  } else\
    \ if (s == \"lc807\") {\n    int h = get(), w = get();\n    std::cout << skyline_height_increases(matrix(h,\
    \ w)).total_increase;\n  } else if (s == \"boj16234\") {\n    int n = get(), l\
    \ = get(), r = get();\n    std::cout << population_border_averaging(matrix(n,\
    \ n), l, r).days;\n  } else if (s == \"barn\") {\n    int n = get(), k = get();\n\
    \    Matrix a(200, std::vector<std::int32_t>(200));\n    while (n--) {\n     \
    \ int x1 = get(), y1 = get(), x2 = get(), y2 = get();\n      for (int i = y1;\
    \ i < y2; ++i) {\n        for (int j = x1; j < x2; ++j) {\n          ++a[i][j];\n\
    \        }\n      }\n    }\n    std::cout << disjoint_paint_coat_gains(a, k).exact_cells;\n\
    \  } else if (s == \"cow\") {\n    int n = get();\n    std::vector<Cell> p;\n\
    \    while (n--) {\n      int x = get(), y = get();\n      p.push_back({x, y});\n\
    \    }\n    for (auto v : comfortable_cow_closure(p)) {\n      std::cout << v\
    \ << ' ';\n    }\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/BinaryImageQuadtree.hpp
  - daily/algorithm/CheckerPatchRepaints.hpp
  - daily/algorithm/SkiWaypointThreshold.hpp
  - daily/algorithm/SharedDoorsForTwo.hpp
  - daily/algorithm/TerritoryExpansionTurns.hpp
  - daily/algorithm/TwoRowClearingDuel.hpp
  - daily/algorithm/SkylineHeightIncreases.hpp
  - daily/algorithm/PopulationBorderAveraging.hpp
  - daily/algorithm/DisjointPaintCoatGains.hpp
  - daily/algorithm/ComfortableCowClosure.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_09_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_09_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_09_samples.cpp
- /library/tests/sequence_grid2_09_samples.cpp.html
title: tests/sequence_grid2_09_samples.cpp
---
