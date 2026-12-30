---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingWalkExit.hpp
    title: "\u53F3\u30FB\u4E0B\u306E\u9077\u79FB\u3092\u901A\u904E\u3054\u3068\u306B\
      \u53CD\u8EE2\u3059\u308B\u7B2C K \u56DE\u306E\u51FA\u53E3\u5EA7\u6A19"
  - icon: ':warning:'
    path: daily/algorithm/BoundaryMaxColorHistogram.hpp
    title: "\u5DE6\u3068\u4E0A\u306E\u6700\u5927\u5024\u3092\u4F1D\u64AD\u3055\u305B\
      \u308B\u5DE8\u5927\u6574\u6570\u884C\u5217\u306E\u983B\u5EA6\u5206\u5E03"
  - icon: ':warning:'
    path: daily/algorithm/OrthoconvexAltitudePartition.hpp
    title: "\u884C\u5217\u51F8\u306A\u4E8C\u9818\u57DF\u3078\u306E\u5206\u5272\u3067\
      \u9818\u57DF\u5185\u306E\u6700\u5927\u5024\u5E45\u3092\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedPatrolUnitSquares.hpp
    title: "\u540C\u4E00\u79FB\u52D5\u5217\u3092 K \u56DE\u9023\u7D50\u3057\u305F\u8ECC\
      \u8DE1\u304C\u5168\u9802\u70B9\u3092\u8986\u3046\u5358\u4F4D\u6B63\u65B9\u5F62\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/SingleCellEmblemRepair.hpp
    title: "\u4E00\u70B9\u5909\u66F4\u5F8C\u306E 2\xD72 \u30D1\u30BF\u30FC\u30F3\u4E00\
      \u81F4\u6570\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SlipperySteppingRows.hpp
    title: "\u4E00\u884C\u98DB\u3070\u3057\u306E\u56DE\u6570\u5236\u9650\u3068\u96A3\
      \u63A5\u5217\u5DEE\u306E\u91CD\u307F\u4ED8\u304D\u6700\u77ED\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SmokeBlockedDeliveryTours.hpp
    title: "\u8A2A\u554F\u6E08\u307F\u70B9\u3067\u76F4\u9032\u304C\u906E\u3089\u308C\
      \u308B\u6307\u5B9A\u70B9\u5DE1\u56DE\u9806\u5217\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SparseAxisSwitchMansion.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u3067\u79FB\u52D5\u8EF8\u3092\u5207\u308A\u66FF\
      \u3048\u308B\u5DE8\u5927\u758E\u683C\u5B50\u306E\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SquareRampartInventory.hpp
    title: "\u5916\u5468\u306B\u969C\u5BB3\u7269\u304C\u306A\u3044\u8FBA\u9577 L \u4EE5\
      \u4E0A\u306E\u5168\u6B63\u65B9\u5F62\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TriangularNailUnion.hpp
    title: "\u4E09\u89D2\u683C\u5B50\u4E0A\u306E\u540C\u5411\u304D\u6B63\u4E09\u89D2\
      \u5F62\u306E\u548C\u96C6\u5408\u306E\u683C\u5B50\u70B9\u6570"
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
    \ daily/algorithm/SingleCellEmblemRepair.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/SingleCellEmblemRepair.hpp\"\n#include \"../daily/algorithm/TriangularNailUnion.hpp\"\
    \n#include \"../daily/algorithm/SparseAxisSwitchMansion.hpp\"\n#include \"../daily/algorithm/SquareRampartInventory.hpp\"\
    \n#include \"../daily/algorithm/OrthoconvexAltitudePartition.hpp\"\n#include \"\
    ../daily/algorithm/AlternatingWalkExit.hpp\"\n#include \"../daily/algorithm/BoundaryMaxColorHistogram.hpp\"\
    \n#include \"../daily/algorithm/SlipperySteppingRows.hpp\"\n#include \"../daily/algorithm/SmokeBlockedDeliveryTours.hpp\"\
    \n#include \"../daily/algorithm/RepeatedPatrolUnitSquares.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nint take() {\n  int x;\n  std::cin >> x;\n\
    \  return x;\n}\nstd::string str() {\n  std::string v;\n  std::cin >> v;\n  return\
    \ v;\n}\nBits rows(int h) {\n  Bits a(h);\n  for (auto &row : a) {\n    row =\
    \ str();\n  }\n  return a;\n}\nstd::vector<int> seq(int n) {\n  std::vector<int>\
    \ a(n);\n  for (auto &x : a) {\n    x = take();\n  }\n  return a;\n}\nint main(int\
    \ argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string\
    \ s = argv[1];\n  if (s == \"joi2014ho1\") {\n    int h = take();\n    take();\n\
    \    auto a = rows(h), motif = rows(2);\n    std::cout << single_cell_emblem_repair(a,\
    \ motif).best;\n  } else if (s == \"joi2012ho4\") {\n    int n = take(), m = take();\n\
    \    std::vector<std::array<int, 3>> v(m);\n    for (auto &[r, c, k] : v) {\n\
    \      r = take() - 1;\n      c = take() - 1;\n      k = take();\n    }\n    std::cout\
    \ << triangular_nail_union(n, v);\n  } else if (s == \"joi2013ho3\") {\n    int\
    \ w = take(), h = take(), k = take();\n    std::vector<Cell> p(k);\n    for (auto\
    \ &[r, c] : p) {\n      c = take() - 1;\n      r = take() - 1;\n    }\n    std::cout\
    \ << sparse_axis_switch_mansion(h, w, p);\n  } else if (s == \"joi2015ho_e\")\
    \ {\n    int h = take(), w = take(), l = take(), n = take();\n    Bits a(h, std::string(w,\
    \ '0'));\n    for (int j = 0; j < n; ++j) {\n      int r = take() - 1, c = take()\
    \ - 1;\n      a[r][c] = '1';\n    }\n    std::cout << square_rampart_inventory(a,\
    \ l);\n  } else if (s == \"joi2017ho_c\") {\n    int h = take(), w = take();\n\
    \    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a) {\n \
    \     for (auto &x : row) {\n        x = take();\n      }\n    }\n    std::cout\
    \ << *orthoconvex_altitude_partition(a);\n  } else if (s == \"joi2009ho_d\") {\n\
    \    int h = take(), w = take(), k = take();\n    Bits a(h, std::string(w, '0'));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        x = '0' + take();\n\
    \      }\n    }\n    auto [r, c] = alternating_walk_exit(a, k);\n    std::cout\
    \ << r + 1 << ' ' << c + 1;\n  } else if (s == \"joi2025ho_a\") {\n    int n =\
    \ take();\n    auto l = seq(n), t = seq(n);\n    auto f = boundary_max_color_histogram(l,\
    \ t);\n    std::pair<std::int64_t, int> best{-1, 0};\n    for (auto [c, v] : f)\
    \ {\n      best = std::max(best, {v, c});\n    }\n    std::cout << best.second\
    \ << ' ' << best.first;\n  } else if (s == \"joi2008ho_d\") {\n    int n = take(),\
    \ k = take();\n    std::vector<std::vector<std::pair<int, int>>> a(n);\n    for\
    \ (auto &row : a) {\n      int m = take();\n      for (int i = 0; i < m; ++i)\
    \ {\n        int x = take(), c = take();\n        row.emplace_back(x, c);\n  \
    \    }\n    }\n    auto v = slippery_stepping_rows(a, k);\n    if (!v) {\n   \
    \   return 2;\n    }\n    std::cout << *v;\n  } else if (s == \"joi2010yo_f\"\
    ) {\n    int w = take(), h = take();\n    Bits a(h, std::string(w, '.'));\n  \
    \  for (auto &row : a) {\n      for (char &x : row) {\n        x = std::string(\"\
    .HC\")[take()];\n      }\n    }\n    std::cout << smoke_blocked_delivery_tours(a);\n\
    \  } else if (s == \"joi2016ho_d\") {\n    take();\n    std::int64_t k;\n    std::cin\
    \ >> k;\n    std::cout << repeated_patrol_unit_squares(str(), k);\n  } else {\n\
    \    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/SingleCellEmblemRepair.hpp
  - daily/algorithm/TriangularNailUnion.hpp
  - daily/algorithm/SparseAxisSwitchMansion.hpp
  - daily/algorithm/SquareRampartInventory.hpp
  - daily/algorithm/OrthoconvexAltitudePartition.hpp
  - daily/algorithm/AlternatingWalkExit.hpp
  - daily/algorithm/BoundaryMaxColorHistogram.hpp
  - daily/algorithm/SlipperySteppingRows.hpp
  - daily/algorithm/SmokeBlockedDeliveryTours.hpp
  - daily/algorithm/RepeatedPatrolUnitSquares.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_25_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_25_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_25_samples.cpp
- /library/tests/sequence_grid2_25_samples.cpp.html
title: tests/sequence_grid2_25_samples.cpp
---
