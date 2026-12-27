---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingWalkExit.hpp
    title: "\u5357\u6771\u306E\u77E2\u5370\u3092\u53CD\u8EE2\u3057\u306A\u304C\u3089\
      \u6B69\u304F\u7B2C K \u56DE\u306E\u51FA\u53E3\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BoundaryMaxColorHistogram.hpp
    title: "\u4E0A\u30FB\u5DE6\u306E\u6700\u5927\u8272\u3092\u4F1D\u64AD\u3059\u308B\
      \u5DE8\u5927\u76E4\u306E\u8272\u5225\u9762\u7A4D\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrthoconvexAltitudePartition.hpp
    title: "\u884C\u3068\u5217\u3067\u9023\u7D9A\u306A\u4E8C\u5730\u57DF\u306B\u5206\
      \u3051\u3066\u6700\u5927\u6A19\u9AD8\u5DEE\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedPatrolUnitSquares.hpp
    title: "\u540C\u3058\u6563\u6B69\u3092 K \u65E5\u7D9A\u3051\u3066\u56DB\u9802\u70B9\
      \u3092\u901A\u3063\u305F\u5358\u4F4D\u533A\u753B\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleCellEmblemRepair.hpp
    title: "\u4E00\u30DE\u30B9\u3060\u3051\u5857\u308A\u66FF\u3048\u3066 2\xD72 \u7D0B\
      \u7AE0\u306E\u51FA\u73FE\u3092\u6700\u591A\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SlipperySteppingRows.hpp
    title: "\u4E00\u884C\u98DB\u3070\u3057\u56DE\u6570\u3092\u5236\u9650\u3057\u3066\
      \u6ED1\u308B\u77F3\u306E\u5DDD\u3092\u6700\u5C11\u5371\u967A\u3067\u6E21\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SmokeBlockedDeliveryTours.hpp
    title: "\u914D\u9054\u6E08\u307F\u306E\u5BB6\u304C\u901A\u884C\u3092\u585E\u3050\
      \u76F4\u9032\u5DE1\u56DE\u306E\u9806\u5E8F\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SparseAxisSwitchMansion.hpp
    title: "\u5168\u6249\u306E\u958B\u304F\u8EF8\u3092\u5207\u308A\u66FF\u3048\u3089\
      \u308C\u308B\u5DE8\u5927\u5C4B\u6577\u3092\u6700\u77ED\u3067\u629C\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareRampartInventory.hpp
    title: "\u5468\u7E01\u3060\u3051\u304C\u901A\u308B\u6B63\u65B9\u5F62\u57CE\u58C1\
      \u3092\u307E\u3068\u3081\u3066\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TriangularNailUnion.hpp
    title: "\u4E09\u89D2\u683C\u5B50\u306B\u91CD\u306D\u305F\u540C\u5411\u304D\u306E\
      \u6B63\u4E09\u89D2\u5F62\u304C\u8986\u3046\u91D8\u3092\u6570\u3048\u308B"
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
