---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ExactExitArrowDesign.hpp
    title: "\u76E4\u5916\u3078\u306E\u6709\u5411\u9077\u79FB\u3092\u6301\u3064\u9802\
      \u70B9\u6570\u3092\u6307\u5B9A\u3057\u305F\u6A5F\u80FD\u30B0\u30E9\u30D5\u69CB\
      \u6210"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingSpiralShortcuts.hpp
    title: "\u6642\u8A08\u56DE\u308A\u306E\u87BA\u65CB\u756A\u53F7\u3092\u5897\u52A0\
      \u3055\u305B\u306A\u304C\u3089\u6307\u5B9A\u624B\u6570\u3067\u4E2D\u592E\u3078\
      \u5230\u9054"
  - icon: ':warning:'
    path: daily/algorithm/OneClickMineLayout.hpp
    title: "\u516B\u8FD1\u508D\u969C\u5BB3\u7269\u6570\u304C0\u306E\u70B9\u304B\u3089\
      \u306E\u518D\u5E30\u958B\u793A\u3067\u5168\u5B89\u5168\u30BB\u30EB\u3092\u958B\
      \u793A\u3059\u308B\u4E8C\u5024\u76E4\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/RecedingCavePaddling.hpp
    title: "\u6642\u9593\u306B\u4F9D\u5B58\u3059\u308B\u901A\u904E\u6761\u4EF6\u3068\
      \u79FB\u52D5\u8CBB\u7528\u3092\u6301\u3064\u683C\u5B50\u306E\u6700\u77ED\u5230\
      \u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/RoundedDiskRasterGap.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u6574\u6570\u4E38\u3081\u306B\u3088\u308B\u5186\
      \u76E4\u683C\u5B50\u70B9\u96C6\u5408\u306E\u5BFE\u79F0\u5DEE\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ShortestMazeLoot.hpp
    title: "\u6700\u77ED\u8DDD\u96E2\u3092\u4FDD\u3064\u683C\u5B50\u8DEF\u306E\u6700\
      \u5927\u56DE\u53CE\u91CD\u307F"
  - icon: ':warning:'
    path: daily/algorithm/StackedFilledTriangles.hpp
    title: "\u4E0A\u4E0B\u306B\u63A5\u7D9A\u3059\u308B K \u500B\u306E\u5145\u586B\u4E8C\
      \u7B49\u8FBA\u4E09\u89D2\u5F62\u306E\u6700\u5927\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/algorithm/TimedIntersectionCorners.hpp
    title: "\u5468\u671F\u6642\u9593\u5236\u7D04\u4ED8\u304D\u8FBA\u3068\u56FA\u5B9A\
      \u8CBB\u7528\u8FBA\u306E\u683C\u5B50\u6700\u77ED\u5230\u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/TwoByTwoPatternTiling.hpp
    title: "\u6307\u5B9A\u30BB\u30EB\u3092\u91CD\u306A\u3089\u306A\u30442\xD72\u30BF\
      \u30A4\u30EB\u3060\u3051\u3067\u6B63\u78BA\u306B\u8986\u3046"
  - icon: ':warning:'
    path: daily/algorithm/WeightedWordSubgridDensity.hpp
    title: "\u90E8\u5206\u77E9\u5F62\u5185\u306E\u6307\u5B9A\u6587\u5B57\u5217\u51FA\
      \u73FE\u9577\u5408\u8A08\u3068\u534A\u5468\u9577\u306E\u6BD4\u306E\u6700\u5927\
      \u5316"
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
    \ daily/algorithm/TimedIntersectionCorners.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/TimedIntersectionCorners.hpp\"\n#include \"\
    ../daily/algorithm/RecedingCavePaddling.hpp\"\n#include \"../daily/algorithm/TwoByTwoPatternTiling.hpp\"\
    \n#include \"../daily/algorithm/OneClickMineLayout.hpp\"\n#include \"../daily/algorithm/IncreasingSpiralShortcuts.hpp\"\
    \n#include \"../daily/algorithm/RoundedDiskRasterGap.hpp\"\n#include \"../daily/algorithm/ExactExitArrowDesign.hpp\"\
    \n#include \"../daily/algorithm/ShortestMazeLoot.hpp\"\n#include \"../daily/algorithm/WeightedWordSubgridDensity.hpp\"\
    \n#include \"../daily/algorithm/StackedFilledTriangles.hpp\"\n#include <iostream>\n\
    #include <set>\nusing namespace eez::daily::board;\nusing std::cin;\nusing std::cout;\n\
    Matrix matrix(int h, int w) {\n  Matrix a(h, std::vector<int>(w));\n  for (auto\
    \ &row : a) {\n    for (auto &x : row) {\n      cin >> x;\n    }\n  }\n  return\
    \ a;\n}\nBits rows(int h) {\n  Bits a(h);\n  for (auto &r : a) {\n    cin >> r;\n\
    \  }\n  return a;\n}\nbool click(const Bits &a, int m) {\n  int h = a.size(),\
    \ w = a[0].size(), p = -1, mines = 0;\n  for (int i = 0; i < h * w; ++i) {\n \
    \   char x = a[i / w][i % w];\n    if (x == 'c') {\n      if (p != -1) {\n   \
    \     return false;\n      }\n      p = i;\n    } else if (x == '*') {\n     \
    \ ++mines;\n    } else if (x != '.') {\n      return false;\n    }\n  }\n  if\
    \ (p == -1 || mines != m) {\n    return false;\n  }\n  std::set<int> seen{p};\n\
    \  std::vector<int> q{p};\n  for (std::size_t t = 0; t < q.size(); ++t) {\n  \
    \  int v = q[t];\n    std::vector<int> near;\n    bool iszero = true;\n    for\
    \ (int r = std::max(0, v / w - 1); r < std::min(h, v / w + 2); ++r) {\n      for\
    \ (int c = std::max(0, v % w - 1); c < std::min(w, v % w + 2); ++c) {\n      \
    \  near.push_back(r * w + c);\n        if (a[r][c] == '*') {\n          iszero\
    \ = false;\n        }\n      }\n    }\n    if (iszero) {\n      for (int i : near)\
    \ {\n        if (seen.insert(i).second) {\n          q.push_back(i);\n       \
    \ }\n      }\n    }\n  }\n  return int(seen.size()) == h * w - m;\n}\nbool escape(const\
    \ Bits &a, int k) {\n  int h = a.size(), w = a[0].size(), good = 0;\n  for (int\
    \ i = 0; i < h * w; ++i) {\n    int r = i / w, c = i % w;\n    std::set<std::pair<int,\
    \ int>> seen;\n    while (r >= 0 && c >= 0 && r < h && c < w && seen.emplace(r,\
    \ c).second) {\n      char x = a[r][c];\n      auto d = std::string(\"NESW\").find(x);\n\
    \      if (d == std::string::npos) {\n        return false;\n      }\n      r\
    \ += detail::dr[d];\n      c += detail::dc[d];\n    }\n    if (r < 0 || c < 0\
    \ || r >= h || c >= w) {\n      ++good;\n    }\n  }\n  return good == k;\n}\n\
    bool spiral(int n, int k, const std::vector<std::pair<int, int>> &p) {\n  Matrix\
    \ a(n, std::vector<int>(n, -1));\n  std::vector<Cell> cells(n * n + 1);\n  int\
    \ r = 0, c = 0, d = 1;\n  for (int i = 1; i <= n * n; ++i) {\n    cells[i] = {r,\
    \ c};\n    a[r][c] = i;\n    int y = r + detail::dr[d], x = c + detail::dc[d];\n\
    \    if (y < 0 || x < 0 || y >= n || x >= n || a[y][x] != -1) {\n      d = (d\
    \ + 1) % 4;\n    }\n    r += detail::dr[d];\n    c += detail::dc[d];\n  }\n  int\
    \ prev = 1, steps = n * n - 1;\n  for (auto [u, v] : p) {\n    if (u < prev ||\
    \ u >= v || v > n * n) {\n      return false;\n    }\n    auto b = cells[u], e\
    \ = cells[v];\n    if (std::abs(b.r - e.r) + std::abs(b.c - e.c) != 1) {\n   \
    \   return false;\n    }\n    steps -= v - u - 1;\n    prev = v;\n  }\n  return\
    \ steps == k;\n}\nint main(int ac, char **av) {\n  if (ac != 2) {\n    return\
    \ 2;\n  }\n  std::string n = av[1];\n  int h, w, k;\n  if (n == \"pixelated_circle\"\
    ) {\n    cin >> k;\n    cout << rounded_disk_raster_gap(k);\n  } else if (n ==\
    \ \"spiraling_into_control\") {\n    cin >> h >> k;\n    std::string s;\n    cin\
    \ >> s;\n    auto p = increasing_spiral_shortcuts(h, k);\n    if (s == \"IMPOSSIBLE\"\
    ) {\n      if (!p) {\n        cout << \"OK\";\n      }\n    } else {\n      int\
    \ cnt = std::stoi(s);\n      std::vector<std::pair<int, int>> official(cnt);\n\
    \      for (auto &v : official) {\n        cin >> v.first >> v.second;\n     \
    \ }\n      if (p && spiral(h, k, official) && spiral(h, k, *p)) {\n        cout\
    \ << \"OK\";\n      }\n    }\n  } else if (n == \"tide_goes_in_tide_goes_out\"\
    ) {\n    cin >> k >> h >> w;\n    auto a = matrix(h, w), b = matrix(h, w);\n \
    \   auto p = receding_cave_paddling(k, a, b);\n    if (p) {\n      cout << *p;\n\
    \    }\n  } else {\n    cin >> h >> w;\n    if (n == \"crossing_the_road\") {\n\
    \      std::vector<std::vector<CornerSignal>> g(h, std::vector<CornerSignal>(w));\n\
    \      for (auto &row : g) {\n        for (auto &s : row) {\n          cin >>\
    \ s.north_south >> s.east_west >> s.phase;\n        }\n      }\n      cout <<\
    \ timed_intersection_corners(g);\n    } else if (n == \"square_tiles\") {\n  \
    \    auto a = rows(h), bits = a;\n      for (auto &row : bits) {\n        for\
    \ (char &x : row) {\n          x = x == '#' ? '1' : '0';\n        }\n      }\n\
    \      auto p = two_by_two_pattern_tiling(bits);\n      if (!p) {\n        cout\
    \ << \"Impossible\";\n      } else {\n        for (auto [r, c] : *p) {\n     \
    \     a[r][c] = a[r + 1][c + 1] = '/';\n          a[r][c + 1] = a[r + 1][c] =\
    \ '\\\\';\n        }\n        for (auto &row : a) {\n          cout << row <<\
    \ '\\n';\n        }\n      }\n    } else if (n == \"minesweeper_master\") {\n\
    \      cin >> k;\n      auto p = one_click_mine_layout(h, w, k);\n      std::string\
    \ s;\n      cin >> s;\n      if (s == \"Impossible\") {\n        if (!p) {\n \
    \         cout << \"OK\";\n        }\n      } else {\n        auto a = rows(h\
    \ - 1);\n        a.insert(a.begin(), s);\n        if (p && click(*p, k) && click(a,\
    \ k)) {\n          cout << \"OK\";\n        }\n      }\n    } else if (n == \"\
    grid_escape\") {\n      cin >> k;\n      auto p = exact_exit_arrow_design(h, w,\
    \ k);\n      std::string v;\n      cin >> v;\n      if (v == \"IMPOSSIBLE\") {\n\
    \        if (!p) {\n          cout << \"OK\";\n        }\n      } else {\n   \
    \     auto ref = rows(h);\n        if (p && escape(ref, k) && escape(*p, k)) {\n\
    \          cout << \"OK\";\n        }\n      }\n    } else if (n == \"dragon_maze\"\
    ) {\n      Cell s, t;\n      cin >> s.r >> s.c >> t.r >> t.c;\n      auto a =\
    \ shortest_maze_loot(matrix(h, w), s, t);\n      if (a) {\n        cout << a->reward;\n\
    \      } else {\n        cout << \"Mission Impossible.\";\n      }\n    } else\
    \ if (n == \"funniest_word_search\") {\n      cin >> k;\n      auto a = rows(h),\
    \ words = rows(k);\n      auto z = weighted_word_subgrid_density(a, words);\n\
    \      cout << z.numerator << '/' << z.denominator << ' ' << z.count;\n    } else\
    \ if (n == \"christmas_tree\") {\n      cin >> k;\n      auto a = rows(h);\n \
    \     for (auto &row : a) {\n        for (char &x : row) {\n          x = x ==\
    \ '#' ? '1' : '0';\n        }\n      }\n      cout << stacked_filled_triangles(a,\
    \ k);\n    } else {\n      return 2;\n    }\n  }\n}\n"
  dependsOn:
  - daily/algorithm/TimedIntersectionCorners.hpp
  - daily/algorithm/RecedingCavePaddling.hpp
  - daily/algorithm/TwoByTwoPatternTiling.hpp
  - daily/algorithm/OneClickMineLayout.hpp
  - daily/algorithm/IncreasingSpiralShortcuts.hpp
  - daily/algorithm/RoundedDiskRasterGap.hpp
  - daily/algorithm/ExactExitArrowDesign.hpp
  - daily/algorithm/ShortestMazeLoot.hpp
  - daily/algorithm/WeightedWordSubgridDensity.hpp
  - daily/algorithm/StackedFilledTriangles.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_30_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_30_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_30_samples.cpp
- /library/tests/sequence_grid2_30_samples.cpp.html
title: tests/sequence_grid2_30_samples.cpp
---
