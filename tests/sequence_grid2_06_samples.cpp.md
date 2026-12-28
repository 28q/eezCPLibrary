---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DiagonalRectangleSuccessor.hpp
    title: "\u5BFE\u89D2\u7DDA\u9577\u3068\u9AD8\u3055\u306E\u9806\u3067\u6A2A\u9577\
      \u6574\u6570\u9577\u65B9\u5F62\u306E\u76F4\u5F8C\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExteriorCheeseMelting.hpp
    title: "\u5916\u6C17\u306B\u4E8C\u8FBA\u4EE5\u4E0A\u89E6\u308C\u305F\u30C1\u30FC\
      \u30BA\u3092\u540C\u6642\u306B\u878D\u304B\u3059"
  - icon: ':warning:'
    path: daily/algorithm/OrbitingRainClouds.hpp
    title: "\u96F2\u3092\u74B0\u72B6\u79FB\u52D5\u3057\u5BFE\u89D2\u306E\u6C34\u3092\
      \u8907\u88FD\u3057\u3066\u518D\u751F\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PrefixEntryBallPushes.hpp
    title: "\u5DE6\u307E\u305F\u306F\u4E0A\u306E\u7AEF\u304B\u3089\u7403\u3092\u62BC\
      \u3057\u8FBC\u3093\u3067\u6307\u5B9A\u76E4\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RoomSwitchIllumination.hpp
    title: "\u8A2A\u554F\u3057\u305F\u90E8\u5C4B\u306E\u30B9\u30A4\u30C3\u30C1\u3067\
      \u5230\u9054\u7BC4\u56F2\u3092\u62E1\u3052\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SelectiveExitBarriers.hpp
    title: "\u826F\u3044\u99D2\u3060\u3051\u304C\u51FA\u53E3\u3078\u5C4A\u304F\u3088\
      \u3046\u7A7A\u304D\u5E8A\u3092\u585E\u3050"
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
    \ daily/algorithm/DiagonalRectangleSuccessor.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/DiagonalRectangleSuccessor.hpp\"\n#include\
    \ \"../daily/algorithm/SelectiveExitBarriers.hpp\"\n#include \"../daily/algorithm/PrefixEntryBallPushes.hpp\"\
    \n#include \"../daily/algorithm/RoomSwitchIllumination.hpp\"\n#include \"../daily/algorithm/ExteriorCheeseMelting.hpp\"\
    \n#include \"../daily/algorithm/OrbitingRainClouds.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nnamespace {\nint get() {\n  int x;\n  std::cin\
    \ >> x;\n  return x;\n}\nBits read(int h) {\n  Bits g(h);\n  for (auto &row :\
    \ g) {\n    std::cin >> row;\n  }\n  return g;\n}\n} // namespace\nint main(int\
    \ argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string\
    \ id = argv[1];\n  if (id == \"aoj1186\") {\n    int h = get(), w = get();\n \
    \   auto [u, v] = diagonal_rectangle_successor(h, w);\n    std::cout << u << \"\
    \ \" << v;\n  } else if (id == \"cf1365D\" || id == \"cf2090B\") {\n    int n\
    \ = get();\n    while (n--) {\n      int h = get();\n      get();\n      auto\
    \ g = read(h);\n      bool ok =\n          id == \"cf1365D\" ? bool(selective_exit_barriers(g))\
    \ : bool(prefix_entry_ball_pushes(g));\n      std::cout << (ok ? \"YES\" : \"\
    NO\") << ' ';\n    }\n  } else if (id == \"boj2638\") {\n    int h = get(), w\
    \ = get();\n    Bits g(h, std::string(w, '0'));\n    for (auto &row : g) {\n \
    \     for (char &c : row) {\n        c = char('0' + get());\n      }\n    }\n\
    \    int hours = 0;\n    for (auto &row : exterior_cheese_melting(g)) {\n    \
    \  for (int t : row) {\n        hours = std::max(hours, t);\n      }\n    }\n\
    \    std::cout << hours;\n  } else if (id == \"boj21610\") {\n    int n = get(),\
    \ m = get();\n    Matrix a(n, std::vector<std::int32_t>(n));\n    for (auto &row\
    \ : a) {\n      for (auto &v : row) {\n        v = get();\n      }\n    }\n  \
    \  constexpr int dr[] = {0, 0, -1, -1, -1, 0, 1, 1, 1}, dc[] = {0, -1, -1, 0,\
    \ 1, 1, 1, 0, -1};\n    std::vector<std::pair<std::int64_t, std::int64_t>> moves;\n\
    \    while (m--) {\n      int d = get(), s = get();\n      moves.push_back({dr[d]\
    \ * s, dc[d] * s});\n    }\n    auto res = orbiting_rain_clouds(a, {{n - 1, 0},\
    \ {n - 1, 1}, {n - 2, 0}, {n - 2, 1}}, moves);\n    std::int64_t total = 0;\n\
    \    for (auto &row : res.water) {\n      for (auto v : row) {\n        total\
    \ += v;\n      }\n    }\n    std::cout << total;\n  } else if (id == \"uslights\"\
    ) {\n    int n = get(), m = get();\n    std::vector<std::pair<Cell, Cell>> edges;\n\
    \    while (m--) {\n      int a = get() - 1, b = get() - 1, c = get() - 1, d =\
    \ get() - 1;\n      edges.push_back({{a, b}, {c, d}});\n    }\n    auto out =\
    \ room_switch_illumination(n, n, edges);\n    int cnt = 0;\n    for (auto &row\
    \ : out.lit) {\n      cnt += int(std::count(row.begin(), row.end(), '1'));\n \
    \   }\n    std::cout << cnt;\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/DiagonalRectangleSuccessor.hpp
  - daily/algorithm/SelectiveExitBarriers.hpp
  - daily/algorithm/PrefixEntryBallPushes.hpp
  - daily/algorithm/RoomSwitchIllumination.hpp
  - daily/algorithm/ExteriorCheeseMelting.hpp
  - daily/algorithm/OrbitingRainClouds.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_06_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_06_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_06_samples.cpp
- /library/tests/sequence_grid2_06_samples.cpp.html
title: tests/sequence_grid2_06_samples.cpp
---
