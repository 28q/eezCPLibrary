---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColorClusterGravityChains.hpp
    title: "\u540C\u5024\u56DB\u9023\u7D50\u6210\u5206\u306E\u30B5\u30A4\u30BA\u95BE\
      \u5024\u4ED8\u304D\u540C\u6642\u524A\u9664\u30FB\u5217\u5727\u7E2E"
  - icon: ':warning:'
    path: daily/algorithm/DescendingTokenCollectors.hpp
    title: "\u4E09\u5217\u306E\u6307\u5B9A\u6E90\u306B\u3088\u308B\u8DDD\u96E2\u5236\
      \u7D04\u4ED8\u304D\u540C\u6642\u524A\u9664\u306E\u6700\u5927\u524A\u9664\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DisjointCrossProduct.hpp
    title: "\u91CD\u306A\u3089\u306A\u3044\u5341\u5B57\u5F62\u4E8C\u679A\u306E\u9762\
      \u7A4D\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctAlphabetWalk.hpp
    title: "\u4E00\u5EA6\u8AAD\u3093\u3060\u82F1\u5B57\u3092\u518D\u3073\u8AAD\u307E\
      \u305A\u306B\u6B69\u3051\u308B\u6700\u5927\u9577"
  - icon: ':warning:'
    path: daily/algorithm/FallingMazeShelter.hpp
    title: "\u6642\u523B\u3054\u3068\u306B\u4E00\u884C\u4E0B\u964D\u3059\u308B\u969C\
      \u5BB3\u7269\u3092\u907F\u3051\u308B\u683C\u5B50\u5230\u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/OneWayPipeTilts.hpp
    title: "\u4E8C\u30BB\u30EB\u5E45\u306E\u5411\u304D\u4ED8\u304D\u5358\u8ABF\u79FB\
      \u52D5\u306B\u3088\u308B\u683C\u5B50\u7D4C\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OrthogonalPegSolitaire.hpp
    title: "\u96A3\u306E\u30D4\u30F3\u3092\u98DB\u3073\u8D8A\u3048\u3066\u6D88\u3059\
      \u6700\u5C11\u6B8B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PriorityScentWalkers.hpp
    title: "\u6709\u52B9\u671F\u9650\u4ED8\u304D\u30BB\u30EB\u5370\u3068\u65B9\u5411\
      \u512A\u5148\u9806\u3092\u7528\u3044\u305F\u8907\u6570\u70B9\u306E\u5408\u6D41\
      \u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeRectangleSumProduct.hpp
    title: "\u6570\u5B57\u76E4\u3092\u4E09\u9577\u65B9\u5F62\u306B\u5207\u3063\u3066\
      \u4E09\u3064\u306E\u548C\u306E\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedElbowPacking.hpp
    title: "\u4E2D\u5FC3\u3092\u4E8C\u91CD\u306B\u8A55\u4FA1\u3059\u308BL\u5B57\u90E8\
      \u54C1\u3092\u8A70\u3081\u308B"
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
    \ daily/algorithm/OneWayPipeTilts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/OneWayPipeTilts.hpp\"\n#include \"../daily/algorithm/FallingMazeShelter.hpp\"\
    \n#include \"../daily/algorithm/OrthogonalPegSolitaire.hpp\"\n#include \"../daily/algorithm/DisjointCrossProduct.hpp\"\
    \n#include \"../daily/algorithm/DescendingTokenCollectors.hpp\"\n#include \"../daily/algorithm/ThreeRectangleSumProduct.hpp\"\
    \n#include \"../daily/algorithm/ColorClusterGravityChains.hpp\"\n#include \"../daily/algorithm/WeightedElbowPacking.hpp\"\
    \n#include \"../daily/algorithm/DistinctAlphabetWalk.hpp\"\n#include \"../daily/algorithm/PriorityScentWalkers.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nnamespace {\nint get()\
    \ {\n  int x;\n  std::cin >> x;\n  return x;\n}\nBits rows(int h) {\n  Bits a(h);\n\
    \  for (auto &x : a) {\n    std::cin >> x;\n  }\n  return a;\n}\nMatrix mat(int\
    \ h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n  for (auto &row\
    \ : a) {\n    for (auto &x : row) {\n      x = get();\n    }\n  }\n  return a;\n\
    }\nBits digits(const Matrix &a) {\n  Bits b;\n  for (auto &row : a) {\n    std::string\
    \ s;\n    for (int x : row) {\n      s += char('0' + x);\n    }\n    b.push_back(s);\n\
    \  }\n  return b;\n}\n} // namespace\nint main(int argc, char **argv) {\n  if\
    \ (argc != 2) {\n    return 1;\n  }\n  std::string s = argv[1];\n  if (s == \"\
    pipe\") {\n    int n = get();\n    std::cout << one_way_pipe_tilts(digits(mat(n,\
    \ n)));\n  } else if (s == \"fall\") {\n    auto a = rows(8);\n    for (auto &row\
    \ : a) {\n      for (auto &c : row) {\n        c = c == '#' ? '1' : '0';\n   \
    \   }\n    }\n    std::cout << falling_maze_shelter(a, {7, 0}, {0, 7});\n  } else\
    \ if (s == \"peg\") {\n    for (int t = get(); t > 0; --t) {\n      auto [n, k]\
    \ = orthogonal_peg_solitaire(rows(5));\n      std::cout << n << ' ' << k << '\\\
    n';\n    }\n  } else if (s == \"plus\") {\n    int h = get();\n    get();\n  \
    \  auto a = rows(h);\n    for (auto &row : a) {\n      for (auto &c : row) {\n\
    \        c = c == '#' ? '1' : '0';\n      }\n    }\n    std::cout << disjoint_cross_product(a);\n\
    \  } else if (s == \"def\") {\n    int h = get(), w = get(), d = get();\n    std::cout\
    \ << descending_token_collectors(digits(mat(h, w)), d).count;\n  } else if (s\
    \ == \"three\") {\n    int h = get();\n    get();\n    std::cout << three_rectangle_sum_product(rows(h)).value();\n\
    \  } else if (s == \"puyo\") {\n    std::cout << color_cluster_gravity_chains(rows(12)).first;\n\
    \  } else if (s == \"elbow\") {\n    int h = get(), w = get();\n    std::cout\
    \ << weighted_elbow_packing(mat(h, w));\n  } else if (s == \"alpha\") {\n    int\
    \ h = get();\n    get();\n    std::cout << distinct_alphabet_walk(rows(h), {0,\
    \ 0});\n  } else if (s == \"scent\") {\n    int n = get(), m = get(), k = get();\n\
    \    auto a = mat(n, n);\n    std::vector<ScentWalker> x(m);\n    int cv[] = {-1,\
    \ 0, 2, 3, 1};\n    for (int i = 0; i < n; ++i) {\n      for (int j = 0; j < n;\
    \ ++j) {\n        if (a[i][j]) {\n          x[a[i][j] - 1].cell = {i, j};\n  \
    \      }\n      }\n    }\n    for (auto &y : x) {\n      y.facing = cv[get()];\n\
    \    }\n    for (auto &y : x) {\n      for (int d = 1; d <= 4; ++d) {\n      \
    \  for (int &z : y.order[cv[d]]) {\n          z = cv[get()];\n        }\n    \
    \  }\n    }\n    std::cout << priority_scent_walkers(n, n, x, k, 1000);\n  } else\
    \ {\n    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/OneWayPipeTilts.hpp
  - daily/algorithm/FallingMazeShelter.hpp
  - daily/algorithm/OrthogonalPegSolitaire.hpp
  - daily/algorithm/DisjointCrossProduct.hpp
  - daily/algorithm/DescendingTokenCollectors.hpp
  - daily/algorithm/ThreeRectangleSumProduct.hpp
  - daily/algorithm/ColorClusterGravityChains.hpp
  - daily/algorithm/WeightedElbowPacking.hpp
  - daily/algorithm/DistinctAlphabetWalk.hpp
  - daily/algorithm/PriorityScentWalkers.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_18_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_18_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_18_samples.cpp
- /library/tests/sequence_grid2_18_samples.cpp.html
title: tests/sequence_grid2_18_samples.cpp
---
