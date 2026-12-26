---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllIncreasingGridWalks.hpp
    title: "4\u8FD1\u508D\u3092\u72ED\u7FA9\u5897\u52A0\u3067\u9032\u3080\u4EFB\u610F\
      \u59CB\u7D42\u70B9\u306E\u5168\u7D4C\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/CandyCrossTotals.hpp
    title: "\u884C\u3068\u5217\u306E\u548C\u96C6\u5408\u306B\u3061\u3087\u3046\u3069\
      K\u500B\u306E\u98F4\u304C\u3042\u308B\u4EA4\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ClearDiamondCenters.hpp
    title: "\u969C\u5BB3\u3092\u542B\u307E\u305A\u76E4\u306B\u53CE\u307E\u308B\u83F1\
      \u5F62\u306E\u4E2D\u5FC3\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LadderRowConfigurations.hpp
    title: "\u96A3\u308A\u5408\u3046\u6A2A\u68D2\u3092\u7F6E\u304B\u306A\u3044\u3042\
      \u307F\u3060\u304F\u3058\u306E\u5230\u7740\u5217\u5225\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MainStreetGridFare.hpp
    title: "\u4E00\u5B9A\u9593\u9694\u306E\u5927\u901A\u308A\u3060\u3051\u5B89\u3044\
      \u7121\u9650\u683C\u5B50\u306E\u6700\u5C11\u904B\u8CC3"
  - icon: ':warning:'
    path: daily/algorithm/MitmGridXorPaths.hpp
    title: "\u7D4C\u8DEF\u5168\u4F53\u306EXOR\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\
      \u53F3\u4E0B\u6B69\u884C\u3092\u534A\u5206\u305A\u3064\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicInkRectangle.hpp
    title: "\u7121\u9650\u306B\u53CD\u5FA9\u3059\u308B\u4E8C\u5024\u30BF\u30A4\u30EB\
      \u306E\u6307\u5B9A\u77E9\u5F62\u306B\u3042\u308B\u30A4\u30F3\u30AF\u7DCF\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/RookStoneCut.hpp
    title: "\u540C\u884C\u30FB\u540C\u5217\u3078\u8DF3\u3079\u308B\u8DB3\u5834\u304B\
      \u3089\u6700\u5C11\u4F55\u500B\u3092\u5916\u305B\u3070\u4E8C\u5730\u70B9\u3092\
      \u5206\u96E2\u3067\u304D\u308B\u304B"
  - icon: ':warning:'
    path: daily/algorithm/SmallTatamiCount.hpp
    title: "1\u7573\u3068\u534A\u7573\u306E\u679A\u6570\u3092\u6307\u5B9A\u3057\u3066\
      \u6577\u304D\u8A70\u3081\u308B\u65B9\u6CD5\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SparseThreeWindowHistogram.hpp
    title: "\u758E\u306A\u9ED2\u30BB\u30EB\u76E4\u30673\xD73\u7A93\u4E2D\u306E\u9ED2\
      \u30BB\u30EB\u6570\u5206\u5E03\u3092\u6C42\u3081\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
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
    \ daily/algorithm/PeriodicInkRectangle.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/PeriodicInkRectangle.hpp\"\n#include \"../daily/algorithm/CandyCrossTotals.hpp\"\
    \n#include \"../daily/algorithm/SparseThreeWindowHistogram.hpp\"\n#include \"\
    ../daily/algorithm/MainStreetGridFare.hpp\"\n#include \"../daily/algorithm/MitmGridXorPaths.hpp\"\
    \n#include \"../daily/algorithm/SmallTatamiCount.hpp\"\n#include \"../daily/algorithm/ClearDiamondCenters.hpp\"\
    \n#include \"../daily/algorithm/AllIncreasingGridWalks.hpp\"\n#include \"../daily/algorithm/LadderRowConfigurations.hpp\"\
    \n#include \"../daily/algorithm/RookStoneCut.hpp\"\n#include <iostream>\nusing\
    \ namespace eez::daily::board;\nnamespace {\nint get() {\n  int x;\n  std::cin\
    \ >> x;\n  return x;\n}\nstd::int64_t big() {\n  std::int64_t x;\n  std::cin >>\
    \ x;\n  return x;\n}\nMatrix mat(int h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n\
    \  for (auto &row : a) {\n    for (auto &v : row) {\n      v = get();\n    }\n\
    \  }\n  return a;\n}\nBits chars(int h) {\n  Bits a(h);\n  for (auto &row : a)\
    \ {\n    std::cin >> row;\n  }\n  return a;\n}\n} // namespace\nint main(int argc,\
    \ char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string s = argv[1];\n\
    \  if (s == \"abc331_d\") {\n    int n = get(), q = get();\n    auto b = chars(n);\n\
    \    for (auto &r : b) {\n      for (auto &x : r) {\n        x = x == 'B' ? '1'\
    \ : '0';\n      }\n    }\n    PeriodicInkRectangle t(b);\n    while (q--) {\n\
    \      auto i = big(), j = big(), u = big(), v = big();\n      std::cout << t.count(i,\
    \ j, u + 1, v + 1) << '\\n';\n    }\n  } else if (s == \"abc023_c\") {\n    int\
    \ h = get(), w = get(), k = get(), n = get();\n    std::vector<Cell> b;\n    while\
    \ (n--) {\n      b.push_back({get() - 1, get() - 1});\n    }\n    std::cout <<\
    \ candy_cross_totals(h, w, b, k);\n  } else if (s == \"arc061_b\") {\n    int\
    \ h = get(), w = get(), n = get();\n    std::vector<Cell> b;\n    while (n--)\
    \ {\n      b.push_back({get() - 1, get() - 1});\n    }\n    for (auto x : sparse_three_window_histogram(h,\
    \ w, b)) {\n      std::cout << x << '\\n';\n    }\n  } else if (s == \"abc258_f\"\
    ) {\n    int count = get();\n    while (count--) {\n      auto b = big(), k =\
    \ big(), x = big(), y = big(), u = big(), v = big();\n      std::cout << main_street_grid_fare(b,\
    \ k, x, y, u, v) << '\\n';\n    }\n  } else if (s == \"abc271_f\") {\n    int\
    \ n = get();\n    std::cout << mitm_grid_xor_paths(mat(n, n), 0);\n  } else if\
    \ (s == \"abc196_d\") {\n    int h = get(), w = get(), a = get(), b = get();\n\
    \    std::cout << small_tatami_count(h, w, a, b);\n  } else if (s == \"abc018_3\"\
    ) {\n    int h = get();\n    get();\n    int k = get();\n    auto b = chars(h);\n\
    \    for (auto &row : b) {\n      for (auto &x : row) {\n        x = x == 'o'\
    \ ? '1' : '0';\n      }\n    }\n    std::cout << clear_diamond_centers(b, k -\
    \ 1).size();\n  } else if (s == \"abc037_d\") {\n    int h = get(), w = get();\n\
    \    std::cout << all_increasing_grid_walks(mat(h, w), 1000000007).total;\n  }\
    \ else if (s == \"abc113_d\") {\n    int h = get(), w = get(), k = get();\n  \
    \  std::cout << ladder_row_configurations(h, w, 0, 1000000007)[k - 1];\n  } else\
    \ if (s == \"arc074_d\") {\n    int h = get();\n    get();\n    auto x = rook_stone_cut(chars(h));\n\
    \    std::cout << (x ? static_cast<int>(x->size()) : -1);\n  } else {\n    return\
    \ 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/PeriodicInkRectangle.hpp
  - daily/algorithm/CandyCrossTotals.hpp
  - daily/algorithm/SparseThreeWindowHistogram.hpp
  - daily/algorithm/MainStreetGridFare.hpp
  - daily/algorithm/MitmGridXorPaths.hpp
  - daily/algorithm/SmallTatamiCount.hpp
  - daily/algorithm/ClearDiamondCenters.hpp
  - daily/algorithm/AllIncreasingGridWalks.hpp
  - daily/algorithm/LadderRowConfigurations.hpp
  - daily/algorithm/RookStoneCut.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_13_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_13_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_13_samples.cpp
- /library/tests/sequence_grid2_13_samples.cpp.html
title: tests/sequence_grid2_13_samples.cpp
---
