---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DoubleArmElbowPlots.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u3067\u76F4\u4EA4\u3059\u308B\u9577\u3055\u6BD4\
      \ 1:2 \u306E\u9023\u7D9A\u533A\u9593\u306E\u7D44\u6570"
  - icon: ':warning:'
    path: daily/algorithm/LipschitzRaiseClosure.hpp
    title: "\u96A3\u540C\u58EB\u306E\u9AD8\u4F4E\u5DEE\u30921\u4EE5\u5185\u306B\u6291\
      \u3048\u308B\u6700\u5C11\u304B\u3055\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PascalSumTrail.hpp
    title: "\u4E8C\u9805\u4FC2\u6570\u306E\u548C\u3092\u6307\u5B9A\u3057\u305F\u30D1\
      \u30B9\u30AB\u30EB\u4E09\u89D2\u5F62\u306E\u81EA\u5DF1\u56DE\u907F\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RectangularHoleSurvival.hpp
    title: "\u9577\u65B9\u5F62\u7981\u6B62\u9818\u57DF\u4ED8\u304D\u306E\u53F3\u4E0B\
      \u30E9\u30F3\u30C0\u30E0\u30A6\u30A9\u30FC\u30AF\u5230\u9054\u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/RowRangeRectangle.hpp
    title: "\u5404\u884C\u306E\u5024\u306E\u632F\u5E45\u304C\u4E0A\u9650\u5185\u3068\
      \u306A\u308B\u6700\u5927\u77E9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/SightlineEliminationRounds.hpp
    title: "\u4E0A\u4E0B\u5DE6\u53F3\u306E\u6700\u5BC4\u308A\u6B8B\u5B58\u30BB\u30EB\
      \u306E\u5E73\u5747\u672A\u6E80\u3092\u540C\u6642\u524A\u9664\u3059\u308B\u53CD\
      \u5FA9\u306E\u91CD\u307F\u548C\u7D2F\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/SingleDepotCoverRadius.hpp
    title: "\u4E00\u3064\u306E\u70B9\u8FFD\u52A0\u306B\u3088\u308B\u6700\u8FD1\u508D\
      \u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u6700\u5927\u5024\u306E\u6700\
      \u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SupportedLetterAssembly.hpp
    title: "\u76F4\u4E0B\u306E\u30E9\u30D9\u30EB\u304B\u3089\u306E\u534A\u9806\u5E8F\
      \u5236\u7D04\u4ED8\u304D\u30E9\u30D9\u30EB\u914D\u7F6E\u9806"
  - icon: ':warning:'
    path: daily/algorithm/TriangularPaintingDuel.hpp
    title: "\u4E09\u89D2\u683C\u5B50\u4E0A\u306E\u672A\u8A2A\u554F\u96A3\u63A5\u30BB\
      \u30EB\u3092\u9078\u629E\u3059\u308B\u96F6\u548C\u30B2\u30FC\u30E0\u306E\u5F97\
      \u70B9\u5DEE"
  - icon: ':warning:'
    path: daily/algorithm/VisitedCellSkipWalk.hpp
    title: "\u901A\u904E\u6E08\u307F\u306E\u9023\u7D9A\u533A\u9593\u3092\u98DB\u3073\
      \u8D8A\u3048\u308B\u65B9\u4F4D\u547D\u4EE4\u6B69\u884C"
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
    \ daily/algorithm/SingleDepotCoverRadius.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/SingleDepotCoverRadius.hpp\"\n#include \"../daily/algorithm/VisitedCellSkipWalk.hpp\"\
    \n#include \"../daily/algorithm/RowRangeRectangle.hpp\"\n#include \"../daily/algorithm/SightlineEliminationRounds.hpp\"\
    \n#include \"../daily/algorithm/SupportedLetterAssembly.hpp\"\n#include \"../daily/algorithm/LipschitzRaiseClosure.hpp\"\
    \n#include \"../daily/algorithm/DoubleArmElbowPlots.hpp\"\n#include \"../daily/algorithm/PascalSumTrail.hpp\"\
    \n#include \"../daily/algorithm/RectangularHoleSurvival.hpp\"\n#include \"../daily/algorithm/TriangularPaintingDuel.hpp\"\
    \n#include <iostream>\n#include <set>\nusing namespace eez::daily::board;\nusing\
    \ std::cin;\nusing std::cout;\nMatrix mat(int h, int w) {\n  Matrix a(h, std::vector<int>(w));\n\
    \  for (auto &r : a) {\n    for (int &x : r) {\n      cin >> x;\n    }\n  }\n\
    \  return a;\n}\nBits rows(int h) {\n  Bits a(h);\n  for (auto &r : a) {\n   \
    \ cin >> r;\n  }\n  return a;\n}\nbool path_ok(int n, const std::vector<Cell>\
    \ &p) {\n  if (p.empty() || p.size() > 500 || p[0] != Cell{0, 0}) {\n    return\
    \ false;\n  }\n  std::array<std::array<std::int64_t, 501>, 501> tri{};\n  for\
    \ (int r = 0; r <= 500; ++r) {\n    tri[r][0] = tri[r][r] = 1;\n    for (int c\
    \ = 1; c < r; ++c) {\n      tri[r][c] = std::min<std::int64_t>(2000000000, tri[r\
    \ - 1][c - 1] + tri[r - 1][c]);\n    }\n  }\n  std::set<std::pair<int, int>> seen;\n\
    \  std::int64_t sum = 0;\n  for (std::size_t i = 0; i < p.size(); ++i) {\n   \
    \ auto [r, c] = p[i];\n    if (r < 0 || r > 500 || c < 0 || c > r || !seen.emplace(r,\
    \ c).second) {\n      return false;\n    }\n    if (i) {\n      int y = r - p[i\
    \ - 1].r, x = c - p[i - 1].c;\n      if (std::abs(x) > 1 || std::abs(y) > 1 ||\
    \ std::abs(x - y) > 1) {\n        return false;\n      }\n    }\n    sum += tri[r][c];\n\
    \  }\n  return sum == n;\n}\nbool wall_ok(const Bits &a, const std::string &s)\
    \ {\n  std::set<char> letters;\n  for (const auto &row : a) {\n    for (char v\
    \ : row) {\n      letters.insert(v);\n    }\n  }\n  if (s.size() != letters.size()\
    \ || std::set<char>(s.begin(), s.end()) != letters) {\n    return false;\n  }\n\
    \  std::set<char> laid;\n  for (char v : s) {\n    for (int r = 0; r + 1 < int(a.size());\
    \ ++r) {\n      for (std::size_t c = 0; c < a[r].size(); ++c) {\n        if (a[r][c]\
    \ == v && a[r + 1][c] != v && !laid.count(a[r + 1][c])) {\n          return false;\n\
    \        }\n      }\n    }\n    laid.insert(v);\n  }\n  return true;\n}\nint main(int\
    \ argc, char **argv) {\n  if (argc != 2) {\n    return 2;\n  }\n  std::string\
    \ n = argv[1];\n  int h, w;\n  if (n == \"pascal_walk\") {\n    int target;\n\
    \    cin >> target;\n    std::vector<Cell> official;\n    int r, c;\n    while\
    \ (cin >> r >> c) {\n      official.push_back({r - 1, c - 1});\n    }\n    if\
    \ (path_ok(target, official) && path_ok(target, pascal_sum_trail(target))) {\n\
    \      cout << \"OK\";\n    }\n  } else if (n == \"painters_duel\") {\n    int\
    \ s, y, x, z, v, m;\n    cin >> s >> y >> x >> z >> v >> m;\n    std::vector<Cell>\
    \ b(m);\n    for (auto &q : b) {\n      cin >> q.r >> q.c;\n      --q.r;\n   \
    \   --q.c;\n    }\n    cout << triangular_painting_duel(s, {y - 1, x - 1}, {z\
    \ - 1, v - 1}, b);\n  } else if (n == \"wandering_robot\") {\n    int l, u, r,\
    \ d;\n    long double ref;\n    cin >> w >> h >> l >> u >> r >> d >> ref;\n  \
    \  if (std::abs(rectangular_hole_survival(h, w, {u - 1, l - 1}, {d - 1, r - 1})\
    \ - ref) <= 1e-6L) {\n      cout << \"OK\";\n    }\n  } else if (n == \"wiggle_walk\"\
    ) {\n    int k, r, c;\n    std::string s;\n    cin >> k >> h >> w >> r >> c >>\
    \ s;\n    if (k != int(s.size())) {\n      return 2;\n    }\n    auto p = visited_cell_skip_walk(h,\
    \ w, {r - 1, c - 1}, s);\n    if (p) {\n      cout << p->r + 1 << ' ' << p->c\
    \ + 1;\n    }\n  } else {\n    cin >> h >> w;\n    if (n == \"parcels\") {\n \
    \     cout << single_depot_cover_radius(rows(h)).radius;\n    } else if (n ==\
    \ \"stable_wall\") {\n      auto a = rows(h);\n      auto p = supported_letter_assembly(a);\n\
    \      std::string ref;\n      cin >> ref;\n      if (ref == \"-1\" ? !p : (p\
    \ && wall_ok(a, *p) && wall_ok(a, ref))) {\n        cout << \"OK\";\n      }\n\
    \    } else if (n == \"circuit_board\") {\n      int k;\n      cin >> k;\n   \
    \   cout << row_range_rectangle(mat(h, w), k);\n    } else if (n == \"rabbit_house\"\
    ) {\n      cout << lipschitz_raise_closure(mat(h, w)).added;\n    } else if (n\
    \ == \"square_dance\") {\n      cout << sightline_elimination_rounds(mat(h, w)).total;\n\
    \    } else if (n == \"l_shaped_plots\") {\n      auto b = mat(h, w);\n      Bits\
    \ a(h, std::string(w, '0'));\n      for (int r = 0; r < h; ++r) {\n        for\
    \ (int c = 0; c < w; ++c) {\n          a[r][c] += b[r][c];\n        }\n      }\n\
    \      cout << double_arm_elbow_plots(a);\n    } else {\n      return 2;\n   \
    \ }\n  }\n}\n"
  dependsOn:
  - daily/algorithm/SingleDepotCoverRadius.hpp
  - daily/algorithm/VisitedCellSkipWalk.hpp
  - daily/algorithm/RowRangeRectangle.hpp
  - daily/algorithm/SightlineEliminationRounds.hpp
  - daily/algorithm/SupportedLetterAssembly.hpp
  - daily/algorithm/LipschitzRaiseClosure.hpp
  - daily/algorithm/DoubleArmElbowPlots.hpp
  - daily/algorithm/PascalSumTrail.hpp
  - daily/algorithm/RectangularHoleSurvival.hpp
  - daily/algorithm/TriangularPaintingDuel.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_28_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_28_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_28_samples.cpp
- /library/tests/sequence_grid2_28_samples.cpp.html
title: tests/sequence_grid2_28_samples.cpp
---
