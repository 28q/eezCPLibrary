---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BrickFloorTileDistance.hpp
    title: "\u4E92\u3044\u9055\u3044\u306E\u6A2A\u9577\u30BF\u30A4\u30EB\u3067\u8FBA\
      \u3092\u6E21\u308B\u6700\u5C11\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ConnectedRedSelections.hpp
    title: "\u969C\u5BB3\u30BB\u30EB\u3092\u907F\u3051\u3066\u3061\u3087\u3046\u3069\
      K\u30BB\u30EB\u3092\u8FBA\u9023\u7D50\u306B\u9078\u3076\u65B9\u6CD5\u3092\u6570\
      \u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EarliestBingoDraw.hpp
    title: "\u30BB\u30EB\u306E\u9010\u6B21\u30DE\u30FC\u30AF\u3067\u884C\u30FB\u5217\
      \u30FB\u5BFE\u89D2\u7DDA\u304C\u521D\u3081\u3066\u5168\u9078\u629E\u3068\u306A\
      \u308B\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/ExpectedMarkedBounds.hpp
    title: "K\u30BB\u30EB\u3092\u5747\u7B49\u306B\u9078\u3076\u3068\u304D\u306E\u6700\
      \u5C0F\u5916\u63A5\u77E9\u5F62\u306E\u671F\u5F85\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/algorithm/FallingBlockLayerTimes.hpp
    title: "\u7E26\u306B\u843D\u3061\u308B\u30D6\u30ED\u30C3\u30AF\u304C\u5168\u5217\
      \u305D\u308D\u3063\u3066\u6D88\u3048\u308B\u6642\u523B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HalfTurnRowColumnOrder.hpp
    title: "\u884C\u30FB\u5217\u3092\u4E26\u3079\u66FF\u3048\u3066180\u5EA6\u56DE\u8EE2\
      \u3067\u4E00\u81F4\u3059\u308B\u6587\u5B57\u76E4\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MarkedLatticeSquares.hpp
    title: "\u50BE\u304D\u81EA\u7531\u30674\u9802\u70B9\u3059\u3079\u3066\u5370\u306E\
      \u683C\u5B50\u6B63\u65B9\u5F62\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NoRepeatMonotonePaths.hpp
    title: "\u540C\u3058\u5024\u306E\u30BB\u30EB\u3092\u4E8C\u5EA6\u8E0F\u307E\u306A\
      \u3044\u53F3\u4E0B\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeDisjointSquares.hpp
    title: "\u540C\u3058\u8FBA\u9577\u306E\u6B63\u65B9\u5F62\u30923\u500B\u91CD\u306D\
      \u305A\u9078\u3093\u3067\u5408\u8A08\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoRookReachCount.hpp
    title: "\u758E\u306A\u969C\u5BB3\u7269\u4ED8\u304D\u5DE8\u5927\u683C\u5B50\u3067\
      \u53F3\u30FB\u4E0B\u65B9\u5411\u76F4\u90322\u56DE\u4EE5\u5185\u306E\u5230\u9054\
      \u30BB\u30EB\u6570"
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
    \ daily/algorithm/FallingBlockLayerTimes.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/FallingBlockLayerTimes.hpp\"\n#include \"../daily/algorithm/BrickFloorTileDistance.hpp\"\
    \n#include \"../daily/algorithm/MarkedLatticeSquares.hpp\"\n#include \"../daily/algorithm/NoRepeatMonotonePaths.hpp\"\
    \n#include \"../daily/algorithm/EarliestBingoDraw.hpp\"\n#include \"../daily/algorithm/ConnectedRedSelections.hpp\"\
    \n#include \"../daily/algorithm/ExpectedMarkedBounds.hpp\"\n#include \"../daily/algorithm/HalfTurnRowColumnOrder.hpp\"\
    \n#include \"../daily/algorithm/TwoRookReachCount.hpp\"\n#include \"../daily/algorithm/ThreeDisjointSquares.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nnamespace {\nint get()\
    \ {\n  int x;\n  std::cin >> x;\n  return x;\n}\nstd::int64_t big() {\n  std::int64_t\
    \ x;\n  std::cin >> x;\n  return x;\n}\nMatrix mat(int h, int w) {\n  Matrix a(h,\
    \ std::vector<std::int32_t>(w));\n  for (auto &row : a) {\n    for (auto &v :\
    \ row) {\n      v = get();\n    }\n  }\n  return a;\n}\nBits chars(int h) {\n\
    \  Bits a(h);\n  for (auto &row : a) {\n    std::cin >> row;\n  }\n  return a;\n\
    }\n} // namespace\nint main(int argc, char **argv) {\n  if (argc != 2) {\n   \
    \ return 1;\n  }\n  std::string s = argv[1];\n  if (s == \"abc391_d\") {\n   \
    \ int p = get(), w = get();\n    std::vector<std::pair<int, std::int64_t>> a(p);\n\
    \    for (auto &x : a) {\n      x = {get() - 1, big()};\n    }\n    auto t = falling_block_layer_times(w,\
    \ a);\n    int q = get();\n    while (q--) {\n      auto now = big();\n      int\
    \ id = get() - 1;\n      std::cout << (!t[id] || *t[id] > now ? \"Yes\" : \"No\"\
    ) << '\\n';\n    }\n  } else if (s == \"abc347_f\") {\n    int n = get(), k =\
    \ get();\n    std::cout << three_disjoint_squares(mat(n, n), k)->sum;\n  } else\
    \ if (s == \"abc297_f\") {\n    int h = get(), w = get(), k = get();\n    std::cout\
    \ << expected_marked_bounds(h, w, k);\n  } else if (s == \"abc211_e\") {\n   \
    \ int n = get(), k = get();\n    auto b = chars(n);\n    for (auto &row : b) {\n\
    \      for (char &x : row) {\n        x = x == '.' ? '1' : '0';\n      }\n   \
    \ }\n    std::cout << connected_red_selections(b, k);\n  } else if (s == \"abc275_c\"\
    ) {\n    auto b = chars(9);\n    for (auto &row : b) {\n      for (char &x : row)\
    \ {\n        x = x == '#' ? '1' : '0';\n      }\n    }\n    std::cout << marked_lattice_squares(b);\n\
    \  } else if (s == \"abc293_c\") {\n    int h = get(), w = get();\n    std::cout\
    \ << no_repeat_monotone_paths(mat(h, w));\n  } else if (s == \"abc355_c\") {\n\
    \    int n = get(), t = get();\n    std::vector<Cell> ds;\n    while (t--) {\n\
    \      int x = get() - 1;\n      ds.push_back({x / n, x % n});\n    }\n    auto\
    \ b = earliest_bingo_draw(n, ds);\n    std::cout << (b ? static_cast<std::int64_t>(b->turn)\
    \ : -1);\n  } else if (s == \"arc095_c\") {\n    int h = get();\n    get();\n\
    \    std::cout << (half_turn_row_column_order(chars(h)) ? \"YES\" : \"NO\");\n\
    \  } else if (s == \"abc359_c\") {\n    auto x = big(), y = big(), t = big(),\
    \ u = big();\n    std::cout << brick_floor_tile_distance(x, y, t, u);\n  } else\
    \ if (s == \"abc186_f\") {\n    int h = get(), w = get(), m = get();\n    std::vector<Cell>\
    \ b;\n    while (m--) {\n      b.push_back({get() - 1, get() - 1});\n    }\n \
    \   std::cout << two_rook_reach_count(h, w, b);\n  } else {\n    return 1;\n \
    \ }\n}\n"
  dependsOn:
  - daily/algorithm/FallingBlockLayerTimes.hpp
  - daily/algorithm/BrickFloorTileDistance.hpp
  - daily/algorithm/MarkedLatticeSquares.hpp
  - daily/algorithm/NoRepeatMonotonePaths.hpp
  - daily/algorithm/EarliestBingoDraw.hpp
  - daily/algorithm/ConnectedRedSelections.hpp
  - daily/algorithm/ExpectedMarkedBounds.hpp
  - daily/algorithm/HalfTurnRowColumnOrder.hpp
  - daily/algorithm/TwoRookReachCount.hpp
  - daily/algorithm/ThreeDisjointSquares.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_12_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_12_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_12_samples.cpp
- /library/tests/sequence_grid2_12_samples.cpp.html
title: tests/sequence_grid2_12_samples.cpp
---
