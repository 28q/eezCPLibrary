---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CarvedCubeLines.hpp
    title: "\u7ACB\u65B9\u4F53\u3092\u5F6B\u3063\u3066\u68D2\u304C\u901A\u308B\u8EF8\
      \u5E73\u884C\u306E\u7A74\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ColoredHopscotchPaths.hpp
    title: "\u8272\u3092\u5909\u3048\u3066\u53F3\u4E0B\u3078\u8DF3\u3076\u7D4C\u8DEF\
      \u306E\u7DCF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ExpandingRobotFootprint.hpp
    title: "\u5468\u671F\u3054\u3068\u306B\u56DB\u65B9\u3078\u5E83\u304C\u308B\u30ED\
      \u30DC\u30C3\u30C8\u7FA4\u306E\u5230\u9054\u9818\u57DF"
  - icon: ':warning:'
    path: daily/algorithm/InvertedGravityRescue.hpp
    title: "\u8DB3\u5834\u3067\u91CD\u529B\u3092\u53CD\u8EE2\u3057\u76EE\u7684\u5730\
      \u3092\u901A\u904E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaximalTwoColorPatches.hpp
    title: "\u4E8C\u8272\u306E\u9023\u7D50\u6210\u5206\u6761\u4EF6\u3092\u6E80\u305F\
      \u3059\u6975\u5927\u9577\u65B9\u5F62\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NearRegularOneBoard.hpp
    title: "\u884C\u548C\u3068\u5217\u548C\u306E\u3070\u3089\u3064\u304D\u304C\u6700\
      \u5C0F\u306E\u914D\u7F6E\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OddEvenSquareFlips.hpp
    title: "\u5076\u6570\u8FBA\u306E\u5168\u6B63\u65B9\u5F62\u306E1\u306E\u500B\u6570\
      \u3092\u5947\u6570\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicGrassTollRoute.hpp
    title: "\u4E00\u5B9A\u6B69\u6570\u3054\u3068\u306B\u7740\u5730\u6599\u91D1\u3092\
      \u6255\u3046\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RoutedBorderHerd.hpp
    title: "\u6771\u5357\u306E\u6A19\u8B58\u3092\u53CD\u8EE2\u3057\u305F\u5F8C\u306E\
      \u51FA\u53E3\u6599\u91D1\u306E\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/TwoRowToggleCorridor.hpp
    title: "\u4E8C\u6BB5\u306E\u8FF7\u8DEF\u306E\u958B\u9589\u5F8C\u306B\u5BFE\u89D2\
      \u306E\u7AEF\u70B9\u304C\u3064\u306A\u304C\u308B\u304B"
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
    \ daily/algorithm/ColoredHopscotchPaths.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/ColoredHopscotchPaths.hpp\"\n#include \"../daily/algorithm/InvertedGravityRescue.hpp\"\
    \n#include \"../daily/algorithm/ExpandingRobotFootprint.hpp\"\n#include \"../daily/algorithm/RoutedBorderHerd.hpp\"\
    \n#include \"../daily/algorithm/CarvedCubeLines.hpp\"\n#include \"../daily/algorithm/MaximalTwoColorPatches.hpp\"\
    \n#include \"../daily/algorithm/PeriodicGrassTollRoute.hpp\"\n#include \"../daily/algorithm/TwoRowToggleCorridor.hpp\"\
    \n#include \"../daily/algorithm/NearRegularOneBoard.hpp\"\n#include \"../daily/algorithm/OddEvenSquareFlips.hpp\"\
    \n#include <iostream>\n#include <numeric>\nusing namespace eez::daily::board;\n\
    namespace {\nint get() {\n  int x;\n  std::cin >> x;\n  return x;\n}\nBits rows(int\
    \ h) {\n  Bits a(h);\n  for (auto &row : a) {\n    std::cin >> row;\n  }\n  return\
    \ a;\n}\nMatrix nums(int h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n\
    \  for (auto &row : a) {\n    for (auto &x : row) {\n      std::cin >> x;\n  \
    \  }\n  }\n  return a;\n}\n} // namespace\nint main(int argc, char **argv) {\n\
    \  if (argc != 2) {\n    return 1;\n  }\n  std::string s = argv[1];\n  if (s ==\
    \ \"hop\") {\n    int h = get(), w = get();\n    get();\n    std::cout << colored_hopscotch_paths(nums(h,\
    \ w), 1000000007);\n  } else if (s == \"gravity\") {\n    int h = get(), w = get();\n\
    \    auto a = rows(h);\n    Cell p{-1, -1}, q = p;\n    for (int r = 0; r < h;\
    \ ++r) {\n      for (int c = 0; c < w; ++c) {\n        if (a[r][c] == 'C') {\n\
    \          p = {r, c};\n        }\n        if (a[r][c] == 'D') {\n          q\
    \ = {r, c};\n        }\n        a[r][c] = a[r][c] == '#' ? '1' : '0';\n      }\n\
    \    }\n    std::cout << inverted_gravity_rescue(a, p, q);\n  } else if (s ==\
    \ \"rep\") {\n    int n = get(), d = get();\n    auto a = expanding_robot_footprint(rows(n),\
    \ d);\n    int k = 0;\n    for (auto &row : a) {\n      k += std::count(row.begin(),\
    \ row.end(), '1');\n    }\n    std::cout << k;\n  } else if (s == \"flow\") {\n\
    \    int n = get();\n    Bits g(n);\n    std::vector<int> r(n), b(n);\n    for\
    \ (int i = 0; i < n; ++i) {\n      std::cin >> g[i];\n      r[i] = get();\n  \
    \  }\n    for (int &x : b) {\n      x = get();\n    }\n    RoutedBorderHerd h(g,\
    \ r, b);\n    std::cout << h.total() << '\\n';\n    for (int j = get(); j > 0;\
    \ --j) {\n      int x = get(), y = get();\n      std::cout << h.flip({x - 1, y\
    \ - 1}) << '\\n';\n    }\n  } else if (s == \"cheese\") {\n    int n = get(),\
    \ q = get();\n    CarvedCubeLines b(n);\n    while (q--) {\n      int x = get(),\
    \ y = get(), z = get();\n      std::cout << b.erase(x, y, z) << '\\n';\n    }\n\
    \  } else if (s == \"pcl\") {\n    std::cout << maximal_two_color_patches(rows(get())).size();\n\
    \  } else if (s == \"visit\") {\n    int n = get(), t = get();\n    std::cout\
    \ << periodic_grass_toll_route(nums(n, n), {0, 0}, {n - 1, n - 1}, t, 3);\n  }\
    \ else if (s == \"neko\") {\n    int w = get(), q = get();\n    TwoRowToggleCorridor\
    \ c(w);\n    while (q--) {\n      int x = get(), y = get();\n      std::cout <<\
    \ (c.toggle({x - 1, y - 1}) ? \"Yes\" : \"No\") << '\\n';\n    }\n  } else if\
    \ (s == \"balance\") {\n    for (int t = get(); t > 0; --t) {\n      int n = get(),\
    \ k = get();\n      auto [s0, b] = near_regular_one_board(n, k);\n      std::vector<int>\
    \ r(n), c(n);\n      for (int i = 0; i < n; ++i) {\n        for (int j = 0; j\
    \ < n; ++j) {\n          char x = b.at(i).at(j);\n          if (x != '0' && x\
    \ != '1') {\n            return 2;\n          }\n          r[i] += x - '0';\n\
    \          c[j] += x - '0';\n        }\n      }\n      auto span = [](auto &v)\
    \ {\n        auto [l, h] = std::minmax_element(v.begin(), v.end());\n        return\
    \ *h - *l;\n      };\n      int x = span(r), y = span(c);\n      if (std::accumulate(r.begin(),\
    \ r.end(), 0) != k || s0 != x * x + y * y ||\n          s0 != (k % n ? 2 : 0))\
    \ {\n        return 2;\n      }\n    }\n    std::cout << \"VALID\";\n  } else\
    \ if (s == \"odd\") {\n    int n = get();\n    get();\n    std::cout << odd_even_square_flips(rows(n));\n\
    \  } else {\n    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/ColoredHopscotchPaths.hpp
  - daily/algorithm/InvertedGravityRescue.hpp
  - daily/algorithm/ExpandingRobotFootprint.hpp
  - daily/algorithm/RoutedBorderHerd.hpp
  - daily/algorithm/CarvedCubeLines.hpp
  - daily/algorithm/MaximalTwoColorPatches.hpp
  - daily/algorithm/PeriodicGrassTollRoute.hpp
  - daily/algorithm/TwoRowToggleCorridor.hpp
  - daily/algorithm/NearRegularOneBoard.hpp
  - daily/algorithm/OddEvenSquareFlips.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_17_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_17_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_17_samples.cpp
- /library/tests/sequence_grid2_17_samples.cpp.html
title: tests/sequence_grid2_17_samples.cpp
---
