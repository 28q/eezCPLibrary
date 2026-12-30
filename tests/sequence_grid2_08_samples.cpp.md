---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ArrowBeltFates.hpp
    title: "\u683C\u5B50\u306E\u65B9\u5411\u4ED8\u304D\u6A5F\u80FD\u30B0\u30E9\u30D5\
      \u306E\u5230\u9054\u51FA\u53E3\u30FB\u9589\u8DEF\u60C5\u5831"
  - icon: ':warning:'
    path: daily/algorithm/BrokenMineralCave.hpp
    title: "\u884C\u65B9\u5411\u306E\u5148\u982D\u30BB\u30EB\u524A\u9664\u3068\u975E\
      \u652F\u6301\u56DB\u9023\u7D50\u6210\u5206\u306E\u843D\u4E0B"
  - icon: ':warning:'
    path: daily/algorithm/CappedStraightStrokeRoute.hpp
    title: "\u58C1\u3092\u8D8A\u3048\u305A\u4E00\u624B\u3067 K \u30DE\u30B9\u307E\u3067\
      \u76F4\u9032\u3059\u308B\u6700\u77ED\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/IceBlockFirestorm.hpp
    title: "\u4E8C\u51AA\u30B5\u30A4\u30BA\u90E8\u5206\u6B63\u65B9\u5F62\u306E\u56DE\
      \u8EE2\u3068\u6B63\u8FD1\u508D\u6570\u306B\u3088\u308B\u6E1B\u7B97\u53CD\u5FA9"
  - icon: ':warning:'
    path: daily/algorithm/IcebergSplitYear.hpp
    title: "\u6B63\u30BB\u30EB\u306E\u5024\u3092\u96F6\u8FD1\u508D\u6570\u3060\u3051\
      \u6E1B\u3089\u3059\u53CD\u5FA9\u306E\u521D\u56DE\u6210\u5206\u5206\u88C2\u6642\
      \u523B"
  - icon: ':warning:'
    path: daily/algorithm/MountableMirrorRoute.hpp
    title: "\u9650\u5B9A\u30BB\u30EB\u3067\u306E\u307F 90 \u5EA6\u65B9\u5411\u8EE2\
      \u63DB\u3067\u304D\u308B\u6700\u5C11\u8EE2\u63DB\u6570\u306E\u683C\u5B50\u7D4C\
      \u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/StayOrStepRewardTour.hpp
    title: "K \u6B69\u306E\u79FB\u52D5\u307E\u305F\u306F\u5F85\u6A5F\u306B\u3088\u308B\
      \u683C\u5B50\u4E0A\u306E\u6700\u5927\u91CD\u307F\u548C"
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
    \ daily/algorithm/ArrowBeltFates.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/ArrowBeltFates.hpp\"\n#include \"../daily/algorithm/StayOrStepRewardTour.hpp\"\
    \n#include \"../daily/algorithm/MountableMirrorRoute.hpp\"\n#include \"../daily/algorithm/CappedStraightStrokeRoute.hpp\"\
    \n#include \"../daily/algorithm/IcebergSplitYear.hpp\"\n#include \"../daily/algorithm/BrokenMineralCave.hpp\"\
    \n#include \"../daily/algorithm/IceBlockFirestorm.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nnamespace {\nint get() {\n  int v;\n  std::cin\
    \ >> v;\n  return v;\n}\nBits chars(int h) {\n  Bits g(h);\n  for (auto &s : g)\
    \ {\n    std::cin >> s;\n  }\n  return g;\n}\nMatrix nums(int h, int w) {\n  Matrix\
    \ a(h, std::vector<std::int32_t>(w));\n  for (auto &r : a) {\n    for (auto &v\
    \ : r) {\n      v = get();\n    }\n  }\n  return a;\n}\n} // namespace\nint main(int\
    \ argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string\
    \ id = argv[1];\n  if (id == \"boj2151\" || id == \"boj6087\") {\n    int a =\
    \ get(), h = id == \"boj2151\" ? a : get(), w = a;\n    auto g = chars(h);\n \
    \   std::vector<Cell> doors;\n    char marker = id == \"boj2151\" ? '#' : 'C';\n\
    \    for (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n    \
    \    auto &c = g[i][j];\n        if (c == marker) {\n          doors.push_back({i,\
    \ j});\n          c = '.';\n        } else if (c == '*') {\n          c = '#';\n\
    \        } else if (id == \"boj6087\") {\n          c = '!';\n        }\n    \
    \  }\n    }\n    auto p = mountable_mirror_route(g, doors[0], doors[1]);\n   \
    \ std::cout << (p ? int(p->size()) : -1);\n  } else if (id == \"boj2573\") {\n\
    \    int h = get(), w = get();\n    std::cout << iceberg_split_year(nums(h, w)).value_or(0);\n\
    \  } else if (id == \"boj2933\") {\n    int h = get();\n    get();\n    auto g\
    \ = chars(h);\n    for (auto &row : g) {\n      for (auto &v : row) {\n      \
    \  v = v == 'x' ? '1' : '0';\n      }\n    }\n    int k = get();\n    std::vector<int>\
    \ throws(k);\n    for (auto &v : throws) {\n      v = h - get();\n    }\n    for\
    \ (auto row : broken_mineral_cave(g, throws)) {\n      for (auto &x : row) {\n\
    \        x = x == '1' ? 'x' : '.';\n      }\n      std::cout << row << '\\n';\n\
    \    }\n  } else if (id == \"boj20058\") {\n    int n = 1 << get(), q = get();\n\
    \    auto a = nums(n, n);\n    std::vector<int> levels(q);\n    for (auto &d :\
    \ levels) {\n      d = get();\n    }\n    auto v = ice_block_firestorm(a, levels);\n\
    \    std::cout << v.total << ' ' << v.largest;\n  } else if (id == \"abc170_f\"\
    ) {\n    int h = get();\n    get();\n    int k = get(), r = get() - 1, c = get()\
    \ - 1, i = get() - 1, j = get() - 1;\n    auto g = chars(h);\n    for (auto &s\
    \ : g) {\n      for (char &ch : s) {\n        if (ch == '@') {\n          ch =\
    \ '#';\n        }\n      }\n    }\n    auto p = capped_straight_stroke_route(g,\
    \ {r, c}, {i, j}, k);\n    std::cout << (p ? int(p->size()) - 1 : -1);\n  } else\
    \ if (id == \"abc265_c\") {\n    int h = get();\n    get();\n    auto f = arrow_belt_fates(chars(h))[0][0];\n\
    \    if (f.period) {\n      std::cout << -1;\n    } else {\n      std::cout <<\
    \ f.anchor.r + 1 << ' ' << f.anchor.c + 1;\n    }\n  } else if (id == \"abc358_g\"\
    ) {\n    int h = get(), w = get(), k = get(), i = get() - 1, j = get() - 1;\n\
    \    std::cout << stay_or_step_reward_tour(nums(h, w), {i, j}, k);\n  } else {\n\
    \    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/ArrowBeltFates.hpp
  - daily/algorithm/StayOrStepRewardTour.hpp
  - daily/algorithm/MountableMirrorRoute.hpp
  - daily/algorithm/CappedStraightStrokeRoute.hpp
  - daily/algorithm/IcebergSplitYear.hpp
  - daily/algorithm/BrokenMineralCave.hpp
  - daily/algorithm/IceBlockFirestorm.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_08_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_08_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_08_samples.cpp
- /library/tests/sequence_grid2_08_samples.cpp.html
title: tests/sequence_grid2_08_samples.cpp
---
