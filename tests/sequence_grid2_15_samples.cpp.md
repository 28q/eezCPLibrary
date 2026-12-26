---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ChooseBroadcastSites.hpp
    title: "\u5019\u88DC\u5730\u70B9\u3092\u6307\u5B9A\u6570\u3060\u3051\u8D77\u52D5\
      \u3057\u3066\u5168\u3066\u306E\u5BFE\u8C61\u30BB\u30EB\u306B\u5C4A\u304F\u6700\
      \u5C11\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/FiveDistrictBalance.hpp
    title: "\u659C\u3081\u5883\u754C\u3067\u5206\u3051\u305F5\u5730\u533A\u306E\u4EBA\
      \u53E3\u5DEE\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NearestFareTaxi.hpp
    title: "\u8FD1\u3044\u4E57\u5BA2\u3092\u5EA7\u6A19\u9806\u306B\u9078\u3076\u30BF\
      \u30AF\u30B7\u30FC\u306E\u71C3\u6599\u3068\u914D\u9054\u9806\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/PreferenceClassSeating.hpp
    title: "\u597D\u304D\u306A\u96A3\u4EBA\u30FB\u7A7A\u304D\u96A3\u5E2D\u30FB\u5EA7\
      \u6A19\u306E\u9806\u306B\u6559\u5BA4\u306E\u5E2D\u3092\u6C7A\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RotatingSandStencil.hpp
    title: "\u6E26\u5DFB\u304D\u306B\u9032\u3080\u7802\u306E\u5206\u914D\u30D1\u30BF\
      \u30FC\u30F3\u3092\u56DE\u8EE2\u3057\u76E4\u5916\u6D41\u51FA\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ScentedIceMaze.hpp
    title: "\u9999\u308A\u3067\u958B\u304F\u901A\u8DEF\u3068\u76F4\u9032\u3092\u5F37\
      \u5236\u3059\u308B\u6C37\u5E8A\u306E\u8FF7\u8DEF\u3092\u89E3\u304F"
  - icon: ':warning:'
    path: daily/algorithm/SingleWallOpeningSizes.hpp
    title: "\u5404\u58C1\u3092\u72EC\u7ACB\u306B1\u500B\u3060\u3051\u958B\u3044\u305F\
      \u3068\u304D\u305D\u306E\u4F4D\u7F6E\u304B\u3089\u5C4A\u304F\u5E83\u3055\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StackedFiveMaze.hpp
    title: "5\u5C64\u3092\u4E26\u3079\u66FF\u3048\u30FB\u56DE\u8EE2\u3057\u3066\u7ACB\
      \u65B9\u8FF7\u8DEF\u306E\u5BFE\u89D2\u9593\u8DDD\u96E2\u3092\u6700\u5C0F\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StockedSquareCover.hpp
    title: "\u5404\u8FBA\u9577\u306E\u5728\u5EAB\u304C\u9650\u3089\u308C\u308B\u6B63\
      \u65B9\u5F62\u7D19\u3067\u5370\u3060\u3051\u3092\u8986\u3046\u6700\u5C11\u679A\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/TimedBulbGarden.hpp
    title: "\u5B9A\u6642\u306B\u57CB\u3081\u76F4\u3059\u96FB\u7403\u304C\u5341\u5B57\
      \u8FD1\u508D\u3092\u6D88\u3059\u76E4\u306E\u5DE8\u5927\u6642\u523B\u72B6\u614B"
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
    \ daily/algorithm/StackedFiveMaze.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/StackedFiveMaze.hpp\"\n#include \"../daily/algorithm/FiveDistrictBalance.hpp\"\
    \n#include \"../daily/algorithm/RotatingSandStencil.hpp\"\n#include \"../daily/algorithm/NearestFareTaxi.hpp\"\
    \n#include \"../daily/algorithm/PreferenceClassSeating.hpp\"\n#include \"../daily/algorithm/ChooseBroadcastSites.hpp\"\
    \n#include \"../daily/algorithm/SingleWallOpeningSizes.hpp\"\n#include \"../daily/algorithm/StockedSquareCover.hpp\"\
    \n#include \"../daily/algorithm/TimedBulbGarden.hpp\"\n#include \"../daily/algorithm/ScentedIceMaze.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nnamespace {\nint get()\
    \ {\n  int x;\n  std::cin >> x;\n  return x;\n}\nMatrix mat(int h, int w) {\n\
    \  Matrix a(h, std::vector<std::int32_t>(w));\n  for (auto &row : a) {\n    for\
    \ (auto &v : row) {\n      v = get();\n    }\n  }\n  return a;\n}\nBits chars(int\
    \ h) {\n  Bits v(h);\n  for (auto &s : v) {\n    std::cin >> s;\n  }\n  return\
    \ v;\n}\nBits ints(int h, int w) {\n  Bits g(h, std::string(w, '0'));\n  for (auto\
    \ &row : g) {\n    for (auto &c : row) {\n      c += get();\n    }\n  }\n  return\
    \ g;\n}\n} // namespace\nint main(int argc, char **argv) {\n  if (argc != 2) {\n\
    \    return 1;\n  }\n  std::string s = argv[1];\n  if (s == \"boj16985\") {\n\
    \    std::vector<Bits> g;\n    for (int i = 0; i < 5; ++i) {\n      g.push_back(ints(5,\
    \ 5));\n    }\n    auto v = stacked_five_maze(g);\n    std::cout << (v ? v->distance\
    \ : -1);\n  } else if (s == \"boj17779\") {\n    int n = get();\n    std::cout\
    \ << five_district_balance(mat(n, n)).gap;\n  } else if (s == \"boj20057\") {\n\
    \    int n = get();\n    std::cout << rotating_sand_stencil(mat(n, n)).lost;\n\
    \  } else if (s == \"boj19238\") {\n    int n = get(), m = get(), f = get();\n\
    \    auto b = ints(n, n);\n    Cell st{get() - 1, get() - 1};\n    std::vector<std::pair<Cell,\
    \ Cell>> trips;\n    while (m--) {\n      Cell a{get() - 1, get() - 1}, z{get()\
    \ - 1, get() - 1};\n      trips.push_back({a, z});\n    }\n    auto x = nearest_fare_taxi(b,\
    \ st, f, trips);\n    std::cout << (x ? x->fuel : -1);\n  } else if (s == \"boj21608\"\
    ) {\n    int n = get();\n    std::vector<int> order;\n    std::vector<std::vector<int>>\
    \ likes(n * n);\n    for (int i = 0; i < n * n; ++i) {\n      int v = get() -\
    \ 1;\n      order.push_back(v);\n      for (int j = 0; j < 4; ++j) {\n       \
    \ likes[v].push_back(get() - 1);\n      }\n    }\n    std::cout << preference_class_seating(n,\
    \ order, likes).score;\n  } else if (s == \"boj17142\") {\n    int n = get(),\
    \ m = get();\n    auto x = choose_broadcast_sites(mat(n, n), m);\n    std::cout\
    \ << (x ? x->time : -1);\n  } else if (s == \"boj16946\") {\n    int h = get();\n\
    \    get();\n    auto x = single_wall_opening_sizes(chars(h));\n    for (auto\
    \ const &row : x) {\n      for (auto v : row) {\n        std::cout << v % 10;\n\
    \      }\n      std::cout << '\\n';\n    }\n  } else if (s == \"boj17136\") {\n\
    \    auto x = stocked_square_cover(ints(10, 10), {5, 5, 5, 5, 5});\n    std::cout\
    \ << (x ? int(x->size()) : -1);\n  } else if (s == \"boj16918\") {\n    int h\
    \ = get();\n    get();\n    int n = get();\n    auto b = chars(h);\n    for (auto\
    \ &row : b) {\n      for (auto &c : row) {\n        c = c == 'O' ? '1' : '0';\n\
    \      }\n    }\n    for (auto row : timed_bulb_garden(b, n)) {\n      for (auto\
    \ c : row) {\n        std::cout << (c == '1' ? 'O' : '.');\n      }\n      std::cout\
    \ << '\\n';\n    }\n  } else if (s == \"dream\") {\n    int h = get(), w = get();\n\
    \    std::cout << scented_ice_maze(mat(h, w)).value_or(-1);\n  } else {\n    return\
    \ 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/StackedFiveMaze.hpp
  - daily/algorithm/FiveDistrictBalance.hpp
  - daily/algorithm/RotatingSandStencil.hpp
  - daily/algorithm/NearestFareTaxi.hpp
  - daily/algorithm/PreferenceClassSeating.hpp
  - daily/algorithm/ChooseBroadcastSites.hpp
  - daily/algorithm/SingleWallOpeningSizes.hpp
  - daily/algorithm/StockedSquareCover.hpp
  - daily/algorithm/TimedBulbGarden.hpp
  - daily/algorithm/ScentedIceMaze.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_15_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_15_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_15_samples.cpp
- /library/tests/sequence_grid2_15_samples.cpp.html
title: tests/sequence_grid2_15_samples.cpp
---
