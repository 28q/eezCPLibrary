---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingWalkExit.hpp
    title: "\u5357\u6771\u306E\u77E2\u5370\u3092\u53CD\u8EE2\u3057\u306A\u304C\u3089\
      \u6B69\u304F\u7B2C K \u56DE\u306E\u51FA\u53E3\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BoundaryMaxColorHistogram.hpp
    title: "\u4E0A\u30FB\u5DE6\u306E\u6700\u5927\u8272\u3092\u4F1D\u64AD\u3059\u308B\
      \u5DE8\u5927\u76E4\u306E\u8272\u5225\u9762\u7A4D\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrthoconvexAltitudePartition.hpp
    title: "\u884C\u3068\u5217\u3067\u9023\u7D9A\u306A\u4E8C\u5730\u57DF\u306B\u5206\
      \u3051\u3066\u6700\u5927\u6A19\u9AD8\u5DEE\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedPatrolUnitSquares.hpp
    title: "\u540C\u3058\u6563\u6B69\u3092 K \u65E5\u7D9A\u3051\u3066\u56DB\u9802\u70B9\
      \u3092\u901A\u3063\u305F\u5358\u4F4D\u533A\u753B\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleCellEmblemRepair.hpp
    title: "\u4E00\u30DE\u30B9\u3060\u3051\u5857\u308A\u66FF\u3048\u3066 2\xD72 \u7D0B\
      \u7AE0\u306E\u51FA\u73FE\u3092\u6700\u591A\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SlipperySteppingRows.hpp
    title: "\u4E00\u884C\u98DB\u3070\u3057\u56DE\u6570\u3092\u5236\u9650\u3057\u3066\
      \u6ED1\u308B\u77F3\u306E\u5DDD\u3092\u6700\u5C11\u5371\u967A\u3067\u6E21\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SmokeBlockedDeliveryTours.hpp
    title: "\u914D\u9054\u6E08\u307F\u306E\u5BB6\u304C\u901A\u884C\u3092\u585E\u3050\
      \u76F4\u9032\u5DE1\u56DE\u306E\u9806\u5E8F\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SparseAxisSwitchMansion.hpp
    title: "\u5168\u6249\u306E\u958B\u304F\u8EF8\u3092\u5207\u308A\u66FF\u3048\u3089\
      \u308C\u308B\u5DE8\u5927\u5C4B\u6577\u3092\u6700\u77ED\u3067\u629C\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareRampartInventory.hpp
    title: "\u5468\u7E01\u3060\u3051\u304C\u901A\u308B\u6B63\u65B9\u5F62\u57CE\u58C1\
      \u3092\u307E\u3068\u3081\u3066\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TriangularNailUnion.hpp
    title: "\u4E09\u89D2\u683C\u5B50\u306B\u91CD\u306D\u305F\u540C\u5411\u304D\u306E\
      \u6B63\u4E09\u89D2\u5F62\u304C\u8986\u3046\u91D8\u3092\u6570\u3048\u308B"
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
    \ daily/algorithm/SingleCellEmblemRepair.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/SingleCellEmblemRepair.hpp\"\n#include \"../daily/algorithm/TriangularNailUnion.hpp\"\
    \n#include \"../daily/algorithm/SparseAxisSwitchMansion.hpp\"\n#include \"../daily/algorithm/SquareRampartInventory.hpp\"\
    \n#include \"../daily/algorithm/OrthoconvexAltitudePartition.hpp\"\n#include \"\
    ../daily/algorithm/AlternatingWalkExit.hpp\"\n#include \"../daily/algorithm/BoundaryMaxColorHistogram.hpp\"\
    \n#include \"../daily/algorithm/SlipperySteppingRows.hpp\"\n#include \"../daily/algorithm/SmokeBlockedDeliveryTours.hpp\"\
    \n#include \"../daily/algorithm/RepeatedPatrolUnitSquares.hpp\"\n#include <iostream>\n\
    #include <random>\nusing namespace eez::daily::board;\nnamespace {\nint checks\
    \ = 0;\nvoid ck(bool v) {\n  if (!v) {\n    throw std::runtime_error(\"comparison\
    \ \" + std::to_string(checks));\n  }\n  ++checks;\n}\nstd::mt19937 rng(1252525);\n\
    int pick(int n) { return rng() % n; }\nint L1(int i, int j, int w) { return std::abs(i\
    \ / w - j / w) + std::abs(i % w - j % w); }\nvoid emblems() {\n  for (int trial\
    \ = 0; trial < 850; ++trial) {\n    int h = 1 + pick(5), w = 1 + pick(5);\n  \
    \  Bits a(h, std::string(w, 'J')), p(2, \"JJ\");\n    for (auto *b : {&a, &p})\
    \ {\n      for (auto &row : *b) {\n        for (char &c : row) {\n          c\
    \ = \"JOI\"[pick(3)];\n        }\n      }\n    }\n    auto count = [&]() {\n \
    \     int n = 0;\n      for (int r = 0; r + 1 < h; ++r) {\n        for (int c\
    \ = 0; c + 1 < w; ++c) {\n          n += a[r].substr(c, 2) == p[0] && a[r + 1].substr(c,\
    \ 2) == p[1];\n        }\n      }\n      return n;\n    };\n    int old = count(),\
    \ best = old;\n    for (auto &row : a) {\n      for (char &c : row) {\n      \
    \  char was = c;\n        for (char x : std::string(\"JOI\")) {\n          c =\
    \ x;\n          best = std::max(best, count());\n        }\n        c = was;\n\
    \      }\n    }\n    auto z = single_cell_emblem_repair(a, p);\n    ck(z.before\
    \ == old && z.best == best);\n    if (z.edit) {\n      auto [u, x] = *z.edit;\n\
    \      a[u.r][u.c] = x;\n    }\n    ck(count() == best);\n  }\n}\nvoid triangle()\
    \ {\n  for (int it = 0; it < 800; ++it) {\n    int n = 1 + pick(12);\n    std::vector<std::array<int,\
    \ 3>> t;\n    std::set<std::pair<int, int>> all;\n    for (int i = 0, m = pick(15);\
    \ i < m; ++i) {\n      int r = pick(n), c = pick(r + 1), k = pick(n - r);\n  \
    \    t.push_back({r, c, k});\n      for (int j = 0; j <= k; ++j) {\n        for\
    \ (int u = 0; u <= j; ++u) {\n          all.emplace(r + j, c + u);\n        }\n\
    \      }\n    }\n    ck(triangular_nail_union(n, t) == int(all.size()));\n  }\n\
    }\nvoid mansion() {\n  for (int it = 0; it < 700; ++it) {\n    int h = 1 + pick(6),\
    \ w = 1 + pick(7), N = h * w;\n    std::vector<Cell> s;\n    std::vector<int>\
    \ sw(N), d(2 * N, -1), q{0};\n    d[0] = 0;\n    for (int i = 0; i < N; ++i) {\n\
    \      if (pick(4) == 0) {\n        sw[i] = 1;\n        s.push_back({i / w, i\
    \ % w});\n      }\n    }\n    for (std::size_t z = 0; z < q.size(); ++z) {\n \
    \     int x = q[z], v = x / 2, b = x % 2;\n      auto put = [&](int i) {\n   \
    \     if (d[i] < 0) {\n          d[i] = d[x] + 1;\n          q.push_back(i);\n\
    \        }\n      };\n      if (sw[v]) {\n        put(x ^ 1);\n      }\n     \
    \ for (int j = 0; j < N; ++j) {\n        if (L1(v, j, w) == 1 && (b ? v / w ==\
    \ j / w : v % w == j % w)) {\n          put(2 * j + b);\n        }\n      }\n\
    \    }\n    int x = d[2 * N - 2], y = d[2 * N - 1];\n    ck(sparse_axis_switch_mansion(h,\
    \ w, s) == (x < 0 ? y : y < 0 ? x : std::min(x, y)));\n  }\n}\nvoid rampart()\
    \ {\n  for (int it = 0; it < 600; ++it) {\n    int h = 1 + pick(7), w = 1 + pick(7);\n\
    \    Bits a(h, std::string(w, '0'));\n    for (auto &row : a) {\n      for (auto\
    \ &c : row) {\n        c = '0' + (pick(4) == 0);\n      }\n    }\n    for (int\
    \ l = 1; l <= std::min(h, w) + 1; ++l) {\n      int n = 0;\n      for (int r =\
    \ 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n          for (int\
    \ k = l; r + k <= h && c + k <= w; ++k) {\n            bool ok = true;\n     \
    \       for (int i = 0; i < k; ++i) {\n              ok = ok && a[r][c + i] ==\
    \ '0' && a[r + k - 1][c + i] == '0' && a[r + i][c] == '0' &&\n               \
    \    a[r + i][c + k - 1] == '0';\n            }\n            n += ok;\n      \
    \    }\n        }\n      }\n      ck(square_rampart_inventory(a, l) == n);\n \
    \   }\n  }\n}\nvoid altitudes() {\n  for (int it = 0; it < 600; ++it) {\n    int\
    \ h = 1 + pick(3), w = 1 + pick(3), n = h * w;\n    Matrix a(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        x = pick(15)\
    \ - 7;\n      }\n    }\n    auto ans = orthoconvex_altitude_partition(a);\n  \
    \  if (n == 1) {\n      ck(!ans);\n      continue;\n    }\n    int best = 1000;\n\
    \    for (int m = 1; m + 1 < (1 << n); ++m) {\n      int range = 0;\n      bool\
    \ valid = true;\n      for (int k = 0; k < 2 && valid; ++k) {\n        int cnt\
    \ = 0, visited = 0, lo = 99, hi = -99;\n        for (int i = 0; i < n; ++i) {\n\
    \          if (((m >> i) & 1) == k) {\n            if (!cnt) {\n             \
    \ visited = 1 << i;\n            }\n            ++cnt;\n            lo = std::min(lo,\
    \ int(a[i / w][i % w]));\n            hi = std::max(hi, int(a[i / w][i % w]));\n\
    \          }\n        }\n        for (int z = 0; z < n; ++z) {\n          for\
    \ (int i = 0; i < n; ++i) {\n            if ((visited >> i) & 1) {\n         \
    \     for (int j = 0; j < n; ++j) {\n                if ((((m >> j) & 1) == k)\
    \ && L1(i, j, w) == 1) {\n                  visited |= 1 << j;\n             \
    \   }\n              }\n            }\n          }\n        }\n        valid =\
    \ std::popcount(unsigned(visited)) == cnt;\n        for (int i = 0; i < n; ++i)\
    \ {\n          for (int j = i + 1; j < n; ++j) {\n            if ((visited >>\
    \ i & 1) && (visited >> j & 1) && (i % w == j % w || i / w == j / w)) {\n    \
    \          int step = i / w == j / w ? 1 : w;\n              for (int v = i; v\
    \ <= j; v += step) {\n                valid = valid && (visited >> v & 1);\n \
    \             }\n            }\n          }\n        }\n        range = std::max(range,\
    \ hi - lo);\n      }\n      if (valid) {\n        best = std::min(best, range);\n\
    \      }\n    }\n    ck(ans == best);\n  }\n}\nvoid rotors() {\n  for (int it\
    \ = 0; it < 320; ++it) {\n    int h = 1 + pick(5), w = 1 + pick(5);\n    Bits\
    \ a(h, std::string(w, '0'));\n    for (auto &row : a) {\n      for (auto &c :\
    \ row) {\n        c += pick(2);\n      }\n    }\n    auto b = a;\n    for (int\
    \ t = 1; t <= 32; ++t) {\n      int r = 0, c = 0;\n      while (r < h && c < w)\
    \ {\n        bool e = b[r][c] == '1';\n        b[r][c] = e ? '0' : '1';\n    \
    \    if (e) {\n          ++c;\n        } else {\n          ++r;\n        }\n \
    \     }\n      ck(alternating_walk_exit(a, t) == Cell{r, c});\n    }\n  }\n}\n\
    void boundary() {\n  for (int it = 0; it < 700; ++it) {\n    int h = 1 + pick(8),\
    \ w = 1 + pick(8);\n    std::vector<int> a(h), b(w);\n    for (auto &x : a) {\n\
    \      x = pick(15) - 7;\n    }\n    for (auto &x : b) {\n      x = pick(15) -\
    \ 7;\n    }\n    a[0] = b[0];\n    Matrix board(h, std::vector<std::int32_t>(w));\n\
    \    std::map<int, std::int64_t> f;\n    for (int r = 0; r < h; ++r) {\n     \
    \ for (int c = 0; c < w; ++c) {\n        int x = r && c ? std::max(board[r - 1][c],\
    \ board[r][c - 1]) : r ? a[r] : b[c];\n        board[r][c] = x;\n        ++f[x];\n\
    \      }\n    }\n    ck(boundary_max_color_histogram(a, b) == f);\n  }\n}\nvoid\
    \ stepping() {\n  for (int it = 0; it < 650; ++it) {\n    int n = pick(8), k =\
    \ pick(5);\n    using P = std::pair<int, int>;\n    std::vector<std::vector<P>>\
    \ a(n), p;\n    for (auto &row : a) {\n      for (int j = 0, z = pick(4); j <\
    \ z; ++j) {\n        int pos = pick(9) - 4, s = pick(5);\n        row.emplace_back(pos,\
    \ s);\n      }\n    }\n    p.push_back({{0, 0}});\n    p.insert(p.end(), a.begin(),\
    \ a.end());\n    p.push_back({{0, 0}});\n    std::optional<std::int64_t> want;\n\
    \    auto dfs = [&](auto &&self, int r, int i, int b, std::int64_t v) -> void\
    \ {\n      if (r == n + 1) {\n        if (!want || v < *want) {\n          want\
    \ = v;\n        }\n        return;\n      }\n      for (int t = r + 1; t <= std::min(n\
    \ + 1, r + 2); ++t) {\n        if (t == r + 1 || b < k) {\n          for (int\
    \ j = 0; j < int(p[t].size()); ++j) {\n            auto [x, s] = p[r][i];\n  \
    \          auto [y, z] = p[t][j];\n            self(self, t, j, b + (t == r +\
    \ 2), v + ((r && t <= n) ? std::abs(x - y) * (s + z) : 0));\n          }\n   \
    \     }\n      }\n    };\n    dfs(dfs, 0, 0, 0, 0);\n    ck(slippery_stepping_rows(a,\
    \ k) == want);\n  }\n}\nvoid smoke() {\n  for (int it = 0; it < 400; ++it) {\n\
    \    int h = 1 + pick(3), w = 1 + pick(4), home = pick(h * w);\n    Bits a(h,\
    \ std::string(w, '.'));\n    std::vector<int> p;\n    for (int i = 0; i < h *\
    \ w; ++i) {\n      if (i != home && p.size() < 7 && pick(3) == 0) {\n        p.push_back(i);\n\
    \        a[i / w][i % w] = 'H';\n      }\n    }\n    a[home / w][home % w] = 'C';\n\
    \    int want = 0;\n    do {\n      bool ok = true;\n      std::set<int> visited;\n\
    \      int last = home;\n      auto go = [&](int t) {\n        if (t % w != last\
    \ % w && t / w != last / w) {\n          ok = false;\n          return;\n    \
    \    }\n        int r = last / w, c = last % w;\n        int dr = (t / w > r)\
    \ - (t / w < r), dc = (t % w > c) - (t % w < c);\n        while (r != t / w ||\
    \ c != t % w) {\n          r += dr;\n          c += dc;\n          if (visited.contains(r\
    \ * w + c)) {\n            ok = false;\n          }\n        }\n        last =\
    \ t;\n      };\n      for (int i : p) {\n        go(i);\n        visited.insert(i);\n\
    \      }\n      go(home);\n      want += ok;\n    } while (std::next_permutation(p.begin(),\
    \ p.end()));\n    ck(smoke_blocked_delivery_tours(a) == std::uint64_t(want));\n\
    \  }\n}\nvoid squares() {\n  for (int it = 0; it < 2500; ++it) {\n    std::string\
    \ s;\n    for (int i = 0, n = pick(17); i < n; ++i) {\n      s += \"NESW\"[pick(4)];\n\
    \    }\n    int k = pick(15), x = 0, y = 0;\n    std::set<std::pair<int, int>>\
    \ points{{0, 0}};\n    for (int d = 0; d < k; ++d) {\n      for (char c : s) {\n\
    \        x += (c == 'E') - (c == 'W');\n        y += (c == 'N') - (c == 'S');\n\
    \        points.emplace(x, y);\n      }\n    }\n    int cnt = 0;\n    for (auto\
    \ [i, j] : points) {\n      cnt += points.contains({i + 1, j}) && points.contains({i,\
    \ j + 1}) &&\n             points.contains({i + 1, j + 1});\n    }\n    ck(repeated_patrol_unit_squares(s,\
    \ k) == cnt);\n  }\n  ck(repeated_patrol_unit_squares(\"ENW\", 1000000000000LL)\
    \ == 1000000000000LL);\n}\n} // namespace\nint main() {\n  emblems();\n  triangle();\n\
    \  mansion();\n  rampart();\n  altitudes();\n  rotors();\n  boundary();\n  stepping();\n\
    \  smoke();\n  squares();\n  std::cout << checks << \" independent checks\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/SingleCellEmblemRepair.hpp
  - daily/algorithm/TriangularNailUnion.hpp
  - daily/algorithm/SparseAxisSwitchMansion.hpp
  - daily/algorithm/SquareRampartInventory.hpp
  - daily/algorithm/OrthoconvexAltitudePartition.hpp
  - daily/algorithm/AlternatingWalkExit.hpp
  - daily/algorithm/BoundaryMaxColorHistogram.hpp
  - daily/algorithm/SlipperySteppingRows.hpp
  - daily/algorithm/SmokeBlockedDeliveryTours.hpp
  - daily/algorithm/RepeatedPatrolUnitSquares.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_25.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_25.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_25.cpp
- /library/tests/sequence_grid2_25.cpp.html
title: tests/sequence_grid2_25.cpp
---
