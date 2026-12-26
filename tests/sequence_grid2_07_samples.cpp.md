---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AirPurifierDustSteps.hpp
    title: "\u5FAE\u5875\u3092\u540C\u6642\u62E1\u6563\u3057\u4E0A\u4E0B\u4E8C\u3064\
      \u306E\u5FAA\u74B0\u8DEF\u3067\u53D6\u308A\u9664\u304F"
  - icon: ':warning:'
    path: daily/algorithm/BlockedRoomLampSight.hpp
    title: "\u969C\u5BB3\u7269\u3067\u906E\u3089\u308C\u308B\u56DB\u65B9\u5411\u706F\
      \u306E\u7167\u660E\u57DF\u3068\u8FFD\u52A0\u706F\u306E\u6700\u9069\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/FenceClearRectangle.hpp
    title: "\u5185\u90E8\u306B\u969C\u5BB3\u7269\u3092\u8A31\u3059\u9577\u65B9\u5F62\
      \u306E\u67F5\u3092\u6700\u5927\u9762\u7A4D\u3067\u7F6E\u304F"
  - icon: ':warning:'
    path: daily/algorithm/LadderIdentityRepairs.hpp
    title: "\u3042\u307F\u3060\u304F\u3058\u306B\u6A2A\u68D2\u3092\u9AD8\u30053\u672C\
      \u8DB3\u3057\u3066\u6052\u7B49\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RotatingDiscErasure.hpp
    title: "\u5186\u76E4\u3092\u56DE\u3057\u3066\u96A3\u63A5\u7B49\u5024\u3092\u6D88\
      \u3057\u3001\u6D88\u3048\u306A\u3044\u3068\u304D\u5E73\u5747\u3078\u8FD1\u4ED8\
      \u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThawingSwanMeeting.hpp
    title: "\u6C37\u304C\u6BCE\u65E5\u5CB8\u304B\u3089\u878D\u3051\u308B\u6E56\u3067\
      \u4E8C\u7FBD\u306E\u767D\u9CE5\u304C\u51FA\u4F1A\u3046\u6700\u521D\u306E\u65E5"
  - icon: ':warning:'
    path: daily/algorithm/VacantRectangleSizeInventory.hpp
    title: "\u5168\u30B5\u30A4\u30BA\u306E\u9577\u65B9\u5F62\u30B9\u30BF\u30F3\u30D7\
      \u3092\u7A7A\u304D\u30DE\u30B9\u306B\u7F6E\u304F\u65B9\u6CD5\u6570"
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
    \ daily/algorithm/VacantRectangleSizeInventory.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/VacantRectangleSizeInventory.hpp\"\n#include\
    \ \"../daily/algorithm/FenceClearRectangle.hpp\"\n#include \"../daily/algorithm/BlockedRoomLampSight.hpp\"\
    \n#include \"../daily/algorithm/ThawingSwanMeeting.hpp\"\n#include \"../daily/algorithm/AirPurifierDustSteps.hpp\"\
    \n#include \"../daily/algorithm/LadderIdentityRepairs.hpp\"\n#include \"../daily/algorithm/RotatingDiscErasure.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nnamespace {\nint read()\
    \ {\n  int v;\n  std::cin >> v;\n  return v;\n}\nBits strings(int h) {\n  Bits\
    \ g(h);\n  for (auto &s : g) {\n    std::cin >> s;\n  }\n  return g;\n}\nMatrix\
    \ board(int h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n  for (auto\
    \ &row : a) {\n    for (auto &v : row) {\n      v = read();\n    }\n  }\n  return\
    \ a;\n}\n} // namespace\nint main(int argc, char **argv) {\n  if (argc != 2) {\n\
    \    return 1;\n  }\n  std::string s = argv[1];\n  int h = read(), w = read();\n\
    \  if (s == \"cses1148\" || s == \"fort\") {\n    auto g = strings(h);\n    for\
    \ (auto &row : g) {\n      for (char &c : row) {\n        c = c == '.' ? '0' :\
    \ '1';\n      }\n    }\n    if (s == \"cses1148\") {\n      for (const auto &row\
    \ : vacant_rectangle_size_inventory(g)) {\n        for (auto x : row) {\n    \
    \      std::cout << x << ' ';\n        }\n      }\n    } else {\n      auto a\
    \ = fence_clear_rectangle(g);\n      std::cout << (a ? a->area : 0);\n    }\n\
    \  } else if (s == \"abc129_d\") {\n    std::cout << blocked_room_lamp_sight(strings(h)).gain;\n\
    \  } else if (s == \"abc182_e\") {\n    int n = read(), m = read();\n    Bits\
    \ g(h, std::string(w, '.'));\n    while (n--) {\n      int r = read() - 1, c =\
    \ read() - 1;\n      g[r][c] = 'L';\n    }\n    while (m--) {\n      int r = read()\
    \ - 1, c = read() - 1;\n      g[r][c] = '#';\n    }\n    auto p = blocked_room_lamp_sight(g);\n\
    \    int count = 0;\n    for (auto &row : p.lit) {\n      count += int(std::count(row.begin(),\
    \ row.end(), '1'));\n    }\n    std::cout << count;\n  } else if (s == \"boj3197\"\
    ) {\n    auto g = strings(h);\n    std::vector<Cell> swans;\n    for (int i =\
    \ 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        if (g[i][j] ==\
    \ 'L') {\n          swans.push_back({i, j});\n        }\n        g[i][j] = g[i][j]\
    \ == 'X' ? '1' : '0';\n      }\n    }\n    std::cout << thawing_swan_meeting(g,\
    \ swans[0], swans[1]);\n  } else if (s == \"boj17144\") {\n    int t = read();\n\
    \    auto a = board(h, w);\n    int f = -1;\n    for (int i = 0; i < h; ++i) {\n\
    \      if (a[i][0] == -1) {\n        if (f < 0) {\n          f = i;\n        }\n\
    \        a[i][0] = 0;\n      }\n    }\n    std::int64_t sum = 0;\n    for (auto\
    \ &row : air_purifier_dust_steps(a, f, t)) {\n      for (auto v : row) {\n   \
    \     sum += v;\n      }\n    }\n    std::cout << sum;\n  } else if (s == \"boj15684\"\
    ) {\n    int height = read(), tracks = h, bar = w;\n    Bits g(height, std::string(tracks\
    \ - 1, '0'));\n    while (bar--) {\n      int r = read() - 1, c = read() - 1;\n\
    \      g[r][c] = '1';\n    }\n    auto p = ladder_identity_repairs(g);\n    std::cout\
    \ << (p ? int(p->size()) : -1);\n  } else if (s == \"boj17822\") {\n    int t\
    \ = read();\n    auto a = board(h, w);\n    std::vector<std::pair<int, std::int64_t>>\
    \ ops;\n    while (t--) {\n      int x = read(), d = read(), k = read();\n   \
    \   ops.push_back({x, d ? -k : k});\n    }\n    std::int64_t sum = 0;\n    for\
    \ (auto &row : rotating_disc_erasure(a, ops)) {\n      for (auto v : row) {\n\
    \        sum += v;\n      }\n    }\n    std::cout << sum;\n  } else {\n    return\
    \ 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/VacantRectangleSizeInventory.hpp
  - daily/algorithm/FenceClearRectangle.hpp
  - daily/algorithm/BlockedRoomLampSight.hpp
  - daily/algorithm/ThawingSwanMeeting.hpp
  - daily/algorithm/AirPurifierDustSteps.hpp
  - daily/algorithm/LadderIdentityRepairs.hpp
  - daily/algorithm/RotatingDiscErasure.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_07_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_07_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_07_samples.cpp
- /library/tests/sequence_grid2_07_samples.cpp.html
title: tests/sequence_grid2_07_samples.cpp
---
