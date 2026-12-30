---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AxisStrokeOverlapCount.hpp
    title: "\u6C34\u5E73\u30FB\u5782\u76F4\u7DDA\u5206\u306E\u3046\u30612\u672C\u4EE5\
      \u4E0A\u3067\u8986\u308F\u308C\u308B\u683C\u5B50\u70B9\u3092\u91CD\u8907\u306A\
      \u304F\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EmptyBandGalaxyDistances.hpp
    title: "\u7A7A\u884C\u30FB\u7A7A\u5217\u306E\u9593\u9694\u62E1\u5F35\u5F8C\u306E\
      \u5168\u70B9\u5BFE\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u548C"
  - icon: ':warning:'
    path: daily/algorithm/ForestEdgeSightProfile.hpp
    title: "\u884C\u30FB\u5217\u65B9\u5411\u306E\u53EF\u8996\u6027\u3068\u521D\u56DE\
      \u906E\u853D\u8DDD\u96E2\u306E\u7A4D"
  - icon: ':warning:'
    path: daily/algorithm/InfiniteNeighborhoodImage.hpp
    title: "\u7121\u9650\u4E8C\u5024\u683C\u5B50\u306E\u8FD1\u508D\u30D3\u30C3\u30C8\
      \u30D1\u30BF\u30FC\u30F3\u306B\u4F9D\u5B58\u3059\u308B\u540C\u6642\u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/LatticeRopeTrace.hpp
    title: "\u30C1\u30A7\u30D3\u30B7\u30A7\u30D5\u8DDD\u96E2\u5236\u7D04\u3092\u4FDD\
      \u3064\u70B9\u5217\u306E\u79FB\u52D5\u8FFD\u5F93\u3068\u672B\u5C3E\u8ECC\u8DE1"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicBlizzardCrossing.hpp
    title: "\u5468\u671F\u7684\u306B\u79FB\u52D5\u3059\u308B\u969C\u5BB3\u7269\u4ED8\
      \u304D\u683C\u5B50\u306E\u6700\u77ED\u5230\u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/RockShelfSandFill.hpp
    title: "\u683C\u5B50\u4E0A\u306E\u4E0B\u30FB\u5DE6\u4E0B\u30FB\u53F3\u4E0B\u306E\
      \u512A\u5148\u79FB\u52D5\u306B\u3088\u308B\u9010\u6B21\u70B9\u914D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/RotatingPreferenceCrowd.hpp
    title: "\u5DE1\u56DE\u512A\u5148\u65B9\u5411\u3068\u79FB\u52D5\u5148\u885D\u7A81\
      \u7981\u6B62\u306E\u540C\u6642\u79FB\u52D5"
  - icon: ':warning:'
    path: daily/algorithm/SchematicNumberContacts.hpp
    title: "\u8A18\u53F7\u30BB\u30EB\u306E\u516B\u8FD1\u508D\u306B\u63A5\u3059\u308B\
      \u6700\u5927\u6570\u5B57\u30E9\u30F3\u306E\u5BFE\u5FDC\u4ED8\u3051"
  - icon: ':warning:'
    path: daily/algorithm/TransparentDotFolds.hpp
    title: "\u5EA7\u6A19\u306E\u6307\u5B9A\u8EF8\u53CD\u5C04\u3068\u91CD\u8907\u70B9\
      \u306E\u7D71\u5408"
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
    \ daily/algorithm/AxisStrokeOverlapCount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/AxisStrokeOverlapCount.hpp\"\n#include \"../daily/algorithm/TransparentDotFolds.hpp\"\
    \n#include \"../daily/algorithm/InfiniteNeighborhoodImage.hpp\"\n#include \"../daily/algorithm/ForestEdgeSightProfile.hpp\"\
    \n#include \"../daily/algorithm/LatticeRopeTrace.hpp\"\n#include \"../daily/algorithm/RockShelfSandFill.hpp\"\
    \n#include \"../daily/algorithm/RotatingPreferenceCrowd.hpp\"\n#include \"../daily/algorithm/PeriodicBlizzardCrossing.hpp\"\
    \n#include \"../daily/algorithm/SchematicNumberContacts.hpp\"\n#include \"../daily/algorithm/EmptyBandGalaxyDistances.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nusing std::cin;\nusing\
    \ std::cout;\nstd::vector<std::string> read() {\n  int h, w;\n  cin >> h >> w;\n\
    \  std::vector<std::string> a(h);\n  for (auto &r : a) {\n    cin >> r;\n    if\
    \ (int(r.size()) != w) {\n      throw std::invalid_argument(\"fixture\");\n  \
    \  }\n  }\n  return a;\n}\nstd::vector<Cell> points(const std::vector<std::string>\
    \ &a) {\n  auto [h, w] = detail::shape(a);\n  std::vector<Cell> p;\n  for (int\
    \ r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] ==\
    \ '#') {\n        p.push_back({r, c});\n      }\n    }\n  }\n  return p;\n}\n\
    int main(int ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string\
    \ n = av[1];\n  if (n == \"aoc-2021-5\") {\n    int z;\n    cin >> z;\n    std::vector<std::array<int,\
    \ 4>> a;\n    while (z--) {\n      std::array<int, 4> s;\n      for (auto &i :\
    \ s) {\n        cin >> i;\n      }\n      if (s[0] == s[2] || s[1] == s[3]) {\n\
    \        a.push_back(s);\n      }\n    }\n    cout << axis_stroke_overlap_count(a);\n\
    \  } else if (n == \"aoc-2021-13\") {\n    int k;\n    cin >> k;\n    std::vector<Cell>\
    \ a(k);\n    for (auto &p : a) {\n      cin >> p.c >> p.r;\n    }\n    cin >>\
    \ k;\n    std::vector<std::pair<char, int>> f(k);\n    for (auto &[d, t] : f)\
    \ {\n      cin >> d >> t;\n    }\n    auto z = transparent_dot_folds(a, f);\n\
    \    for (auto [r, c] : z.dots) {\n      cout << c << ' ' << r << ' ';\n    }\n\
    \  } else if (n == \"aoc-2021-20\") {\n    std::string t;\n    cin >> t;\n   \
    \ for (auto &c : t) {\n      c = c == '#' ? '1' : '0';\n    }\n    auto z = infinite_neighborhood_image(false,\
    \ points(read()), t, 2);\n    if (!z.background) {\n      cout << z.exceptions.size();\n\
    \    }\n  } else if (n == \"aoc-2022-8\") {\n    Matrix a;\n    for (auto &r :\
    \ read()) {\n      std::vector<int> v;\n      for (char c : r) {\n        v.push_back(c\
    \ - '0');\n      }\n      a.push_back(v);\n    }\n    cout << forest_edge_sight_profile(a).visible;\n\
    \  } else if (n == \"aoc-2022-9\") {\n    std::vector<std::pair<char, int>> moves;\n\
    \    char d;\n    int k;\n    while (cin >> d >> k) {\n      moves.emplace_back(d,\
    \ k);\n    }\n    cout << lattice_rope_trace(2, moves).tail.size();\n  } else\
    \ if (n == \"aoc-2022-14\") {\n    int m;\n    cin >> m;\n    std::vector<std::vector<Cell>>\
    \ a(m);\n    for (auto &v : a) {\n      int k;\n      cin >> k;\n      v.resize(k);\n\
    \      for (auto &p : v) {\n        cin >> p.c >> p.r;\n      }\n    }\n    cout\
    \ << rock_shelf_sand_fill(a, {0, 500}, false).sand.size();\n  } else if (n ==\
    \ \"aoc-2022-23\") {\n    cout << rotating_preference_crowd(points(read()), 10).empty_ground;\n\
    \  } else if (n == \"aoc-2022-24\") {\n    auto z = periodic_blizzard_crossing(read());\n\
    \    if (z) {\n      cout << *z;\n    }\n  } else if (n == \"aoc-2023-3\") {\n\
    \    cout << schematic_number_contacts(read()).sum;\n  } else if (n == \"aoc-2023-11\"\
    ) {\n    auto a = read();\n    for (auto &r : a) {\n      for (auto &ch : r) {\n\
    \        ch = ch == '#' ? '1' : '0';\n      }\n    }\n    cout << empty_band_galaxy_distances(a,\
    \ 2);\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/AxisStrokeOverlapCount.hpp
  - daily/algorithm/TransparentDotFolds.hpp
  - daily/algorithm/InfiniteNeighborhoodImage.hpp
  - daily/algorithm/ForestEdgeSightProfile.hpp
  - daily/algorithm/LatticeRopeTrace.hpp
  - daily/algorithm/RockShelfSandFill.hpp
  - daily/algorithm/RotatingPreferenceCrowd.hpp
  - daily/algorithm/PeriodicBlizzardCrossing.hpp
  - daily/algorithm/SchematicNumberContacts.hpp
  - daily/algorithm/EmptyBandGalaxyDistances.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_36_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_36_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_36_samples.cpp
- /library/tests/sequence_grid2_36_samples.cpp.html
title: tests/sequence_grid2_36_samples.cpp
---
