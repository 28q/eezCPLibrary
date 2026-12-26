---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColumnMajorStarPacking.hpp
    title: "\u30BB\u30EB\u53CD\u8EE2\u3054\u3068\u306B\u661F\u3092\u5217\u512A\u5148\
      \u306E\u5148\u982D\u3078\u8A70\u3081\u308B\u6700\u5C11\u4EA4\u63DB\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DragonCurveUnitSquares.hpp
    title: "\u30C9\u30E9\u30B4\u30F3\u66F2\u7DDA\u306E\u9802\u70B9\u3067\u56F2\u307E\
      \u308C\u308B\u5358\u4F4D\u6B63\u65B9\u5F62\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ForcedOpeningTimesWalk.hpp
    title: "\u8DB3\u8E0F\u307F\u3067\u304D\u306A\u3044\u683C\u5B50\u3067\u89E3\u7981\
      \u6642\u523B\u3092\u6E80\u305F\u3059\u6700\u77ED\u5230\u7740"
  - icon: ':warning:'
    path: daily/algorithm/GrowingFishHunt.hpp
    title: "\u6700\u5BC4\u308A\u306E\u5C0F\u9B5A\u3092\u98DF\u3079\u306A\u304C\u3089\
      \u6210\u9577\u3059\u308B\u6355\u98DF\u8005\u306E\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/MaxClearanceGridRoute.hpp
    title: "\u5371\u967A\u5730\u70B9\u307E\u3067\u306E\u8DDD\u96E2\u306E\u6700\u5C0F\
      \u5024\u3092\u6700\u5927\u5316\u3057\u305F\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/MixedApartmentLights.hpp
    title: "\u70B9\u706F\u5217\u3092\u4E00\u4EBA\u90E8\u5C4B\u3068\u4E8C\u4EBA\u90E8\
      \u5C4B\u306B\u5206\u3051\u308B\u3068\u304D\u306E\u5165\u5C45\u6570\u306E\u5E45"
  - icon: ':warning:'
    path: daily/algorithm/ReflectingLakeHarvest.hpp
    title: "\u5217\u3054\u3068\u306B\u6700\u4E0A\u306E\u9B5A\u3092\u91E3\u308A\u3001\
      \u53CD\u5C04\u79FB\u52D5\u5F8C\u306F\u6700\u5927\u9B5A\u3060\u3051\u6B8B\u3059"
  - icon: ':warning:'
    path: daily/algorithm/ScoredThreeInRow.hpp
    title: "\u4E09\u76EE\u4E26\u3079\u304C\u5F15\u5206\u306A\u3089\u7372\u5F97\u30DE\
      \u30B9\u306E\u5408\u8A08\u3067\u52DD\u8005\u3092\u6C7A\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SeparatedLTrominoes.hpp
    title: "\u9685\u3067\u3082\u63A5\u3057\u306A\u3044L\u578B\u30C8\u30ED\u30DF\u30CE\
      \u306B\u5370\u3092\u5206\u89E3\u3059\u308B"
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
    \ daily/algorithm/DragonCurveUnitSquares.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/DragonCurveUnitSquares.hpp\"\n#include \"../daily/algorithm/GrowingFishHunt.hpp\"\
    \n#include \"../daily/algorithm/ReflectingLakeHarvest.hpp\"\n#include \"../daily/algorithm/ForcedOpeningTimesWalk.hpp\"\
    \n#include \"../daily/algorithm/MaxClearanceGridRoute.hpp\"\n#include \"../daily/algorithm/MixedApartmentLights.hpp\"\
    \n#include \"../daily/algorithm/ColumnMajorStarPacking.hpp\"\n#include \"../daily/algorithm/SeparatedLTrominoes.hpp\"\
    \n#include \"../daily/algorithm/ScoredThreeInRow.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nnamespace {\nint get() {\n  int x;\n  std::cin\
    \ >> x;\n  return x;\n}\nMatrix ints(int h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n\
    \  for (auto &row : a) {\n    for (auto &x : row) {\n      x = get();\n    }\n\
    \  }\n  return a;\n}\nBits strings(int h) {\n  Bits g(h);\n  for (auto &row :\
    \ g) {\n    std::cin >> row;\n    for (char &c : row) {\n      if (c == '.') {\n\
    \        c = '0';\n      } else if (c == '*') {\n        c = '1';\n      }\n \
    \   }\n  }\n  return g;\n}\n} // namespace\nint main(int argc, char **argv) {\n\
    \  if (argc != 2) {\n    return 1;\n  }\n  std::string s = argv[1];\n  if (s ==\
    \ \"abc349e\") {\n    std::array<std::int32_t, 9> a{};\n    for (auto &x : a)\
    \ {\n      x = get();\n    }\n    std::cout << (scored_three_in_row(a).outcome\
    \ == 1 ? \"Takahashi\" : \"Aoki\");\n  } else if (s == \"boj15685\") {\n    int\
    \ n = get();\n    std::vector<DragonStroke> curves;\n    while (n--) {\n     \
    \ int x = get(), y = get(), d = get(), g = get();\n      curves.push_back({{y,\
    \ x}, d, g});\n    }\n    std::cout << dragon_curve_unit_squares(curves);\n  }\
    \ else if (s == \"boj16236\") {\n    int n = get();\n    auto a = ints(n, n);\n\
    \    Cell p{-1, -1};\n    for (int i = 0; i < n; ++i) {\n      for (int j = 0;\
    \ j < n; ++j) {\n        if (a[i][j] == 9) {\n          p = {i, j};\n        \
    \  a[i][j] = 0;\n        }\n      }\n    }\n    std::cout << growing_fish_hunt(a,\
    \ p).time;\n  } else if (s == \"boj17143\") {\n    int h = get(), w = get(), n\
    \ = get();\n    std::vector<LakeFish> fish;\n    constexpr int dirs[] = {-1, 0,\
    \ 2, 1, 3};\n    while (n--) {\n      int r = get() - 1, c = get() - 1, speed\
    \ = get(), d = get(), z = get();\n      fish.push_back({{r, c}, dirs[d], static_cast<std::uint64_t>(speed),\
    \ z});\n    }\n    std::cout << reflecting_lake_harvest(h, w, fish);\n  } else\
    \ if (s == \"lc2577\") {\n    int h = get(), w = get();\n    std::cout << forced_opening_times_walk(ints(h,\
    \ w)).value_or(-1);\n  } else if (s == \"lc2812\") {\n    int h = get(), w = get();\n\
    \    auto a = ints(h, w);\n    Bits g(h, std::string(w, '0'));\n    for (int i\
    \ = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        g[i][j] = char('0'\
    \ + a[i][j]);\n      }\n    }\n    std::cout << max_clearance_grid_route(g).clearance;\n\
    \  } else if (s == \"cf1804D\") {\n    int h = get(), w = get();\n    auto [a,\
    \ b] = mixed_apartment_lights(strings(h), w / 4);\n    std::cout << a << ' ' <<\
    \ b;\n  } else if (s == \"cf1674F\") {\n    int h = get();\n    get();\n    int\
    \ n = get();\n    auto g = strings(h);\n    std::vector<Cell> t;\n    while (n--)\
    \ {\n      int i = get() - 1, j = get() - 1;\n      t.push_back({i, j});\n   \
    \ }\n    for (int k : column_major_star_packing(g, t)) {\n      std::cout << k\
    \ << ' ';\n    }\n  } else if (s == \"cf1722F\") {\n    int n = get();\n    while\
    \ (n--) {\n      int h = get();\n      get();\n      std::cout << (separated_l_trominoes(strings(h))\
    \ ? \"YES\" : \"NO\") << ' ';\n    }\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/DragonCurveUnitSquares.hpp
  - daily/algorithm/GrowingFishHunt.hpp
  - daily/algorithm/ReflectingLakeHarvest.hpp
  - daily/algorithm/ForcedOpeningTimesWalk.hpp
  - daily/algorithm/MaxClearanceGridRoute.hpp
  - daily/algorithm/MixedApartmentLights.hpp
  - daily/algorithm/ColumnMajorStarPacking.hpp
  - daily/algorithm/SeparatedLTrominoes.hpp
  - daily/algorithm/ScoredThreeInRow.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_05_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_05_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_05_samples.cpp
- /library/tests/sequence_grid2_05_samples.cpp.html
title: tests/sequence_grid2_05_samples.cpp
---
