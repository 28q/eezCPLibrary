---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ChooseBroadcastSites.hpp
    title: "\u5019\u88DC\u304B\u3089 M \u59CB\u70B9\u3092\u9078\u3076\u591A\u59CB\u70B9\
      \u5230\u9054\u6642\u523B\u6700\u5927\u5024\u306E\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/FiveDistrictBalance.hpp
    title: "\u659C\u3081\u5E73\u884C\u56DB\u8FBA\u5F62\u3068\u5916\u50744\u533A\u753B\
      \u3078\u306E\u91CD\u307F\u683C\u5B50\u5206\u5272\u306E\u6700\u5927\u6700\u5C0F\
      \u5DEE\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/NearestFareTaxi.hpp
    title: "\u6700\u5BC4\u308A\u59CB\u70B9\u3092\u9078\u3076\u6307\u5B9A\u70B9\u5BFE\
      \u8A2A\u554F\u306E\u6B8B\u91CF\u5236\u7D04\u4ED8\u304D\u30B7\u30DF\u30E5\u30EC\
      \u30FC\u30B7\u30E7\u30F3"
  - icon: ':warning:'
    path: daily/algorithm/PreferenceClassSeating.hpp
    title: "\u96A3\u63A5\u6307\u5B9A\u8981\u7D20\u6570\u30FB\u7A7A\u304D\u8FD1\u508D\
      \u6570\u30FB\u5EA7\u6A19\u9806\u3067\u6C7A\u3081\u308B\u9010\u6B21\u683C\u5B50\
      \u914D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/RotatingSandStencil.hpp
    title: "\u87BA\u65CB\u79FB\u52D5\u306B\u6CBF\u3046\u56DE\u8EE2\u4ED8\u304D\u5C40\
      \u6240\u6574\u6570\u5206\u914D\u306E\u76E4\u5916\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/ScentedIceMaze.hpp
    title: "\u72B6\u614B\u30D3\u30C3\u30C8\u306E\u4ED8\u4E0E\u30FB\u89E3\u9664\u30FB\
      \u9032\u5165\u6761\u4EF6\u3068\u65B9\u5411\u5236\u7D04\u4ED8\u304D\u683C\u5B50\
      \u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SingleWallOpeningSizes.hpp
    title: "\u5404\u58C1\u30BB\u30EB\u3092\u72EC\u7ACB\u306B\u901A\u904E\u53EF\u80FD\
      \u306B\u3057\u305F\u5F8C\u306E\u56DB\u9023\u7D50\u6210\u5206\u30B5\u30A4\u30BA"
  - icon: ':warning:'
    path: daily/algorithm/StackedFiveMaze.hpp
    title: "5\u5C64\u3092\u4E26\u3079\u66FF\u3048\u30FB\u56DE\u8EE2\u3057\u3066\u7ACB\
      \u65B9\u8FF7\u8DEF\u306E\u5BFE\u89D2\u9593\u8DDD\u96E2\u3092\u6700\u5C0F\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StockedSquareCover.hpp
    title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u6B63\u65B9\u5F62\u306B\u3088\u308B\
      \u4E8C\u50241\u30BB\u30EB\u306E\u975E\u91CD\u8907\u5B8C\u5168\u88AB\u8986\u306E\
      \u6700\u5C11\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TimedBulbGarden.hpp
    title: "\u5468\u671F\u7684\u5168\u88DC\u5B8C\u3068\u904E\u53BB\u8FFD\u52A0\u30BB\
      \u30EB\u306E\u5341\u5B57\u8FD1\u508D\u524A\u9664\u306B\u3088\u308B\u4E8C\u5024\
      \u76E4\u306E\u9577\u6642\u9593\u66F4\u65B0"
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
