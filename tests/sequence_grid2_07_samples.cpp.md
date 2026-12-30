---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AirPurifierDustSteps.hpp
    title: "\u683C\u5B50\u4E0A\u306E\u540C\u6642\u8FD1\u508D\u62E1\u6563\u3068\u4E8C\
      \u9589\u8DEF\u306E\u30B7\u30D5\u30C8\u64CD\u4F5C"
  - icon: ':warning:'
    path: daily/algorithm/BlockedRoomLampSight.hpp
    title: "\u969C\u5BB3\u7269\u4ED8\u304D\u56DB\u65B9\u5411\u53EF\u8996\u9818\u57DF\
      \u3068\u8FFD\u52A0\u4E00\u59CB\u70B9\u306E\u6700\u5927\u5897\u5206"
  - icon: ':warning:'
    path: daily/algorithm/FenceClearRectangle.hpp
    title: "\u5916\u5468\u304C\u5168\u3066\u7A7A\u304D\u30BB\u30EB\u3068\u306A\u308B\
      \u6700\u5927\u9762\u7A4D\u9577\u65B9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/LadderIdentityRepairs.hpp
    title: "\u96A3\u63A5\u4EA4\u63DB\u3092\u9AD8\u30053\u500B\u8FFD\u52A0\u3057\u3066\
      \u9806\u5217\u3092\u6052\u7B49\u306B\u3059\u308B\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/RotatingDiscErasure.hpp
    title: "\u884C\u306E\u5FAA\u74B0\u30B7\u30D5\u30C8\u30FB\u96A3\u63A5\u7B49\u5024\
      \u524A\u9664\u30FB\u5E73\u5747\u3078\u306E\u5358\u4F4D\u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/ThawingSwanMeeting.hpp
    title: "\u56DB\u8FD1\u508D\u306E\u7A7A\u9818\u57DF\u306E\u53CD\u5FA9\u62E1\u5F35\
      \u3067\u6307\u5B9A\u4E8C\u30BB\u30EB\u304C\u9023\u7D50\u3059\u308B\u6700\u65E9\
      \u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/VacantRectangleSizeInventory.hpp
    title: "\u969C\u5BB3\u7269\u3092\u542B\u307E\u306A\u3044\u5168\u9AD8\u3055\u30FB\
      \u5E45\u306E\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u306E\u500B\u6570"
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
