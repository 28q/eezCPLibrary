---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DiagonalRectangleSuccessor.hpp
    title: "\u5BFE\u89D2\u7DDA\u9577\u3068\u9AD8\u3055\u306E\u9806\u3067\u6A2A\u9577\
      \u6574\u6570\u9577\u65B9\u5F62\u306E\u76F4\u5F8C\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExteriorCheeseMelting.hpp
    title: "\u5916\u90E8\u306E\u7A7A\u9818\u57DF\u306B\u4E8C\u8FBA\u4EE5\u4E0A\u63A5\
      \u3059\u308B\u30BB\u30EB\u3092\u53CD\u5FA9\u524A\u9664\u3059\u308B\u6642\u523B\
      \u884C\u5217"
  - icon: ':warning:'
    path: daily/algorithm/OrbitingRainClouds.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u4E0A\u306E\u5E73\u884C\u79FB\u52D5\u3059\u308B\
      \u70B9\u96C6\u5408\u306E\u52A0\u7B97\u30FB\u5BFE\u89D2\u8FD1\u508D\u52A0\u7B97\
      \u30FB\u518D\u914D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/PrefixEntryBallPushes.hpp
    title: "\u884C\u30FB\u5217\u306E\u63A5\u982D\u8F9E\u306E\u6700\u521D\u306E 0 \u3092\
      \ 1 \u306B\u3059\u308B\u64CD\u4F5C\u306B\u3088\u308B\u884C\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/RoomSwitchIllumination.hpp
    title: "\u6709\u5411\u8FBA\u306B\u3088\u308B\u9802\u70B9\u6709\u52B9\u5316\u3068\
      4\u8FD1\u508D\u5230\u9054\u53EF\u80FD\u6027\u306E\u9589\u5305"
  - icon: ':warning:'
    path: daily/algorithm/SelectiveExitBarriers.hpp
    title: "\u4E00\u65B9\u306E\u9802\u70B9\u96C6\u5408\u3060\u3051\u3092\u51FA\u53E3\
      \u3078\u9023\u7D50\u3067\u304D\u308B\u969C\u5BB3\u30BB\u30EB\u914D\u7F6E"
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
