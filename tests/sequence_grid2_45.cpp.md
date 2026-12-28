---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingFootCliff.hpp
    title: "\u5DE6\u53F3\u306E\u8DB3\u3092\u4EA4\u4E92\u306B\u7F6E\u304F\u8DB3\u5834\
      \u76E4\u306E\u6700\u5C0F\u6240\u8981\u6642\u9593\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EdgeAttachedSquareArtwork.hpp
    title: "\u6307\u5B9A\u30BF\u30A4\u30EB\u306E\u96A3\u306B\u9806\u756A\u306B\u63A5\
      \u7740\u3057\u3066\u5916\u67A0\u3068\u91CD\u306A\u308A\u3092\u8ABF\u3079\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HorizontalRunFallScore.hpp
    title: "\u540C\u5024\u306E\u6C34\u5E73\u30E9\u30F3\u306E\u4E00\u6589\u6D88\u53BB\
      \u3068\u843D\u4E0B\u3067\u751F\u3058\u308B\u9023\u9396\u5F97\u70B9\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaxMonotoneDecimalWord.hpp
    title: "\u6570\u5B57\u30BB\u30EB\u3092\u53F3\u4E0B\u306B\u305F\u3069\u3063\u3066\
      \u8AAD\u3081\u308B\u6700\u5927\u306E\u5341\u9032\u6574\u6570\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/NthTogglingGridWalk.hpp
    title: "\u901A\u904E\u3067\u77E2\u5370\u304C\u53CD\u8EE2\u3059\u308B\u6563\u6B69\
      \u306E\u7B2CN\u56DE\u306E\u51FA\u53E3\u3068\u7D4C\u8DEF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RelativeTurnOverrideRoute.hpp
    title: "\u30BB\u30EB\u65E2\u5B9A\u306E\u76F8\u5BFE\u65CB\u56DE\u3092\u4E0A\u66F8\
      \u304D\u3057\u3066\u30B4\u30FC\u30EB\u3078\u9032\u3080\u6700\u5B89\u7D4C\u8DEF\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatingFramePalette.hpp
    title: "\u5916\u5468\u304B\u3089\u5468\u671F\u7684\u306B\u5857\u308B\u683C\u5B50\
      \u306E\u70B9\u8272\u3068\u8272\u5225\u306E\u7DCF\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StackedPieceMassAudit.hpp
    title: "\u6A39\u72B6\u306B\u7A4D\u3093\u3060\u30D4\u30FC\u30B9\u306E\u7D2F\u7A4D\
      \u91CD\u5FC3\u304C\u652F\u6301\u7AEF\u306E\u5185\u5074\u304B\u3092\u691C\u7B97\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TargetColorFloodFive.hpp
    title: "\u5DE6\u4E0A\u306E\u9023\u7D50\u6210\u5206\u3092\u4E94\u56DE\u5857\u308A\
      \u66FF\u3048\u6307\u5B9A\u8272\u306B\u306A\u308B\u6700\u5927\u9762\u7A4D\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnstackAndPileCubes.hpp
    title: "\u4E0A\u306E\u7A4D\u6728\u3092\u500B\u5225\u306B\u5E8A\u3078\u623B\u3057\
      \u3066\u304B\u3089\u6307\u5B9A\u306E\u5C71\u9802\u306B\u8F09\u305B\u308B"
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
    \ daily/algorithm/NthTogglingGridWalk.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/NthTogglingGridWalk.hpp\"\n#include \"../daily/algorithm/RepeatingFramePalette.hpp\"\
    \n#include \"../daily/algorithm/UnstackAndPileCubes.hpp\"\n#include \"../daily/algorithm/MaxMonotoneDecimalWord.hpp\"\
    \n#include \"../daily/algorithm/AlternatingFootCliff.hpp\"\n#include \"../daily/algorithm/RelativeTurnOverrideRoute.hpp\"\
    \n#include \"../daily/algorithm/EdgeAttachedSquareArtwork.hpp\"\n#include \"../daily/algorithm/StackedPieceMassAudit.hpp\"\
    \n#include \"../daily/algorithm/TargetColorFloodFive.hpp\"\n#include \"../daily/algorithm/HorizontalRunFallScore.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily::board;\nint checks;\nvoid ck(bool b) {\n  assert(b);\n  ++checks;\n\
    }\nint main() {\n  std::mt19937 gen(45281);\n  auto R = [&](int n) { return int(gen()\
    \ % n); };\n  for (int k = 0; k < 700; ++k) {\n    int h = 1 + R(4), w = 1 + R(5);\n\
    \    Bits b(h, std::string(w, '0'));\n    for (auto &r : b) {\n      for (char\
    \ &x : r) {\n        x += R(2);\n      }\n    }\n    auto a = b;\n    for (int\
    \ n = 1; n <= 18; ++n) {\n      Cell p{0, 0};\n      std::vector<Cell> path;\n\
    \      while (p.r < h && p.c < w) {\n        path.push_back(p);\n        char\
    \ &x = a[p.r][p.c];\n        if (x == '0') {\n          x = '1';\n          ++p.r;\n\
    \        } else {\n          x = '0';\n          ++p.c;\n        }\n      }\n\
    \      auto z = nth_toggling_grid_walk(b, n);\n      ck(z.exit == p && z.path\
    \ == path);\n    }\n  }\n  for (int h = 1; h <= 16; ++h) {\n    for (int w = 1;\
    \ w <= 17; ++w) {\n      for (int k = 1; k <= 6; ++k) {\n        RepeatingFramePalette\
    \ z(h, w, k);\n        std::vector<std::int64_t> s(k);\n        for (int dep =\
    \ 0; 2 * dep < std::min(h, w); ++dep) {\n          for (int r = dep; r < h - dep;\
    \ ++r) {\n            for (int c = dep; c < w - dep; ++c) {\n              if\
    \ (r == dep || r == h - 1 - dep || c == dep || c == w - 1 - dep) {\n         \
    \       ck(z.color({r, c}) == dep % k);\n                ++s[dep % k];\n     \
    \         }\n            }\n          }\n        }\n        ck(s == z.counts());\n\
    \      }\n    }\n  }\n  for (int t = 0; t < 200; ++t) {\n    int n = 1 + R(12);\n\
    \    UnstackAndPileCubes z(n);\n    std::vector<std::vector<int>> s;\n    for\
    \ (int i = 0; i < n; ++i) {\n      s.push_back({i});\n    }\n    auto find = [&](int\
    \ x) {\n      for (int i = 0; i < int(s.size()); ++i) {\n        for (int j =\
    \ 0; j < int(s[i].size()); ++j) {\n          if (s[i][j] == x) {\n           \
    \ return std::pair{i, j};\n          }\n        }\n      }\n      return std::pair{-1,\
    \ -1};\n    };\n    for (int i = 0; i < 100; ++i) {\n      int a = R(n), b = R(n\
    \ + 1) - 1;\n      z.move(a, b);\n      auto [u, j] = find(a);\n      auto [v,\
    \ l] = find(b);\n      if (!(a == b || (b == -1 && j == 0) || (u == v && j > l)))\
    \ {\n        std::vector<int> ab(s[u].begin() + j + 1, s[u].end());\n        s[u].resize(j);\n\
    \        for (int x : ab) {\n          s.push_back({x});\n        }\n        if\
    \ (b < 0) {\n          s.push_back({a});\n        } else {\n          s[find(b).first].push_back(a);\n\
    \        }\n        std::erase_if(s, [](auto const &x) { return x.empty(); });\n\
    \      }\n      auto p = z.piles(), q = s;\n      std::sort(p.begin(), p.end());\n\
    \      std::sort(q.begin(), q.end());\n      ck(p == q);\n    }\n  }\n  for (int\
    \ t = 0; t < 1800; ++t) {\n    int h = 1 + R(4), w = 1 + R(4);\n    Bits b(h,\
    \ std::string(w, '.'));\n    for (auto &r : b) {\n      for (auto &c : r) {\n\
    \        if (R(4)) {\n          c = char('0' + R(10));\n        }\n      }\n \
    \   }\n    int best = -1;\n    auto dfs = [&](auto &&self, int r, int c, int x)\
    \ -> void {\n      if (r >= h || c >= w || b[r][c] == '.') {\n        return;\n\
    \      }\n      x = x * 10 + (b[r][c] - '0');\n      best = std::max(best, x);\n\
    \      self(self, r + 1, c, x);\n      self(self, r, c + 1, x);\n    };\n    for\
    \ (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n        dfs(dfs,\
    \ r, c, 0);\n      }\n    }\n    auto z = max_monotone_decimal_word(b);\n    ck(best\
    \ < 0 ? !z : z == std::to_string(best));\n  }\n  for (int t = 0; t < 650; ++t)\
    \ {\n    int h = 1 + R(4), w = 2 + R(3), n = h * w;\n    Bits b(h, std::string(w,\
    \ 'X'));\n    for (auto &r : b) {\n      for (auto &v : r) {\n        if (R(4))\
    \ {\n          v = char('1' + R(9));\n        }\n      }\n    }\n    b[h - 1][0]\
    \ = 'S';\n    b[0][w - 1] = 'T';\n    std::vector<int> d(2 * n, 99999);\n    d[2\
    \ * ((h - 1) * w)] = d[2 * ((h - 1) * w) + 1] = 0;\n    for (int pass = 0; pass\
    \ < 2 * n; ++pass) {\n      for (int u = 0; u < n; ++u) {\n        for (int v\
    \ = 0; v < n; ++v) {\n          if (b[v / w][v % w] == 'X' || b[u / w][u % w]\
    \ == 'X' || u % w == v % w ||\n              std::abs(u / w - v / w) + std::abs(u\
    \ % w - v % w) > 3) {\n            continue;\n          }\n          int src =\
    \ 2 * u + (u % w > v % w), dst = 2 * v + (u % w < v % w);\n          char x =\
    \ b[v / w][v % w];\n          d[dst] = std::min(d[dst], d[src] + (x <= '9' ? x\
    \ - '0' : 0));\n        }\n      }\n    }\n    ck(alternating_foot_cliff(b).value_or(99999)\
    \ == std::min(d[2 * (w - 1)], d[2 * (w - 1) + 1]));\n  }\n  for (int t = 0; t\
    \ < 500; ++t) {\n    int h = 1 + R(4), w = 1 + R(4), n = h * w, s = R(n), e =\
    \ R(n), d0 = R(4);\n    Matrix a(h, std::vector<int>(w));\n    for (auto &r :\
    \ a) {\n      for (auto &v : r) {\n        v = R(5);\n      }\n    }\n    std::array<int,\
    \ 4> cost{};\n    for (int &v : cost) {\n      v = R(7);\n    }\n    std::vector<int>\
    \ d(4 * n, 99999);\n    d[4 * s + d0] = 0;\n    for (int pass = 0; pass < 4 *\
    \ n; ++pass) {\n      for (int p = 0; p < n; ++p) {\n        for (int v = 0; v\
    \ < n; ++v) {\n          int rr = v / w - p / w, cc = v % w - p % w;\n       \
    \   if (std::abs(rr) + std::abs(cc) != 1) {\n            continue;\n         \
    \ }\n          int f = rr == -1 ? 0 : cc == 1 ? 1 : rr == 1 ? 2 : 3;\n       \
    \   for (int u = 0; u < 4; ++u) {\n            int rot = (f + 4 - u) % 4;\n  \
    \          d[v * 4 + f] =\n                std::min(d[v * 4 + f], d[p * 4 + u]\
    \ + (rot == a[p / w][p % w] ? 0 : cost[rot]));\n          }\n        }\n     \
    \ }\n    }\n    ck(relative_turn_override_route(a, {s / w, s % w}, {e / w, e %\
    \ w}, d0, cost) ==\n       *std::min_element(d.begin() + 4 * e, d.begin() + 4\
    \ * e + 4));\n  }\n  for (int t = 0; t < 2000; ++t) {\n    std::vector<std::pair<int,\
    \ int>> ops;\n    std::vector<Cell> v{{0, 0}};\n    constexpr int dr[] = {0, 1,\
    \ 0, -1}, dc[] = {-1, 0, 1, 0};\n    int h = 1, w = 1, n = 1 + R(12);\n    bool\
    \ ok = true;\n    for (int i = 1; i < n; ++i) {\n      int j = R(i), d = R(4);\n\
    \      ops.emplace_back(j, d);\n      Cell p{v[j].r + dr[d], v[j].c + dc[d]};\n\
    \      for (auto q : v) {\n        ok &= q != p;\n        h = std::max(h, 1 +\
    \ std::abs(q.r - p.r));\n        w = std::max(w, 1 + std::abs(q.c - p.c));\n \
    \     }\n      v.push_back(p);\n    }\n    auto z = edge_attached_square_artwork(ops);\n\
    \    ck(ok ? (z && z->tiles == v && z->height == h && z->width == w) : !z);\n\
    \  }\n  for (int t = 0; t < 1000; ++t) {\n    int h = 1 + R(8), w = 1 + R(8);\n\
    \    Bits b(h, std::string(w, '.'));\n    std::vector<std::pair<int, int>> span;\n\
    \    for (int r = 0; r < h; ++r) {\n      int pivot = r ? span.back().first +\
    \ R(span.back().second - span.back().first) : R(w),\n          l = R(pivot + 1),\
    \ e = pivot + 1 + R(w - pivot);\n      span.emplace_back(l, e);\n      for (int\
    \ c = l; c < e; ++c) {\n        b[r][c] = char('A' + r);\n      }\n    }\n   \
    \ bool good = true;\n    auto z = stacked_piece_mass_audit(b);\n    for (int r\
    \ = 0; r < h; ++r) {\n      auto [l, e] = span[r];\n      if (r + 1 < h) {\n \
    \       l = std::max(l, span[r + 1].first);\n        e = std::min(e, span[r +\
    \ 1].second);\n      }\n      int mass = 0, sum = 0;\n      for (int u = 0; u\
    \ <= r; ++u) {\n        for (int c = span[u].first; c < span[u].second; ++c) {\n\
    \          ++mass;\n          sum += 2 * c + 1;\n        }\n      }\n      bool\
    \ stable = 2 * l * mass < sum && sum < 2 * e * mass;\n      ck(z.pieces[r].mass\
    \ == mass && z.pieces[r].twice_moment == sum &&\n         z.pieces[r].stable ==\
    \ stable);\n      good &= stable;\n    }\n    ck(z.stable == good);\n  }\n  auto\
    \ component = [](const Matrix &g) {\n    int h = g.size(), w = g.front().size();\n\
    \    std::set<int> a{0};\n    for (int round = 0; round < h * w; ++round) {\n\
    \      for (int p = 0; p < h * w; ++p) {\n        if (g[p / w][p % w] == g[0][0])\
    \ {\n          for (int q : a) {\n            if (std::abs(p / w - q / w) + std::abs(p\
    \ % w - q % w) == 1) {\n              a.insert(p);\n              break;\n   \
    \         }\n          }\n        }\n      }\n    }\n    return a;\n  };\n  for\
    \ (int t = 0; t < 20; ++t) {\n    int h = 1 + R(2), w = 1 + R(3), target = 1 +\
    \ R(6);\n    Matrix a(h, std::vector<int>(w));\n    for (auto &r : a) {\n    \
    \  for (auto &x : r) {\n        x = 1 + R(6);\n      }\n    }\n    auto paint\
    \ = [&](Matrix b, int c) {\n      for (int p : component(b)) {\n        b[p /\
    \ w][p % w] = c;\n      }\n      return b;\n    };\n    int best = 0;\n    auto\
    \ dfs = [&](auto &&self, const Matrix &b, int d) -> void {\n      if (d == 4)\
    \ {\n        best = std::max(best, int(component(paint(b, target)).size()));\n\
    \      } else {\n        for (int c = 1; c <= 6; ++c) {\n          self(self,\
    \ paint(b, c), d + 1);\n        }\n      }\n    };\n    dfs(dfs, a, 0);\n    auto\
    \ z = target_color_flood_five(a, target);\n    for (int c : z.colors) {\n    \
    \  a = paint(a, c);\n    }\n    ck(z.cells == best && a[0][0] == target && int(component(a).size())\
    \ == best);\n  }\n  for (int t = 0; t < 2000; ++t) {\n    int h = 1 + R(6), w\
    \ = 1 + R(6), k = 1 + R(4);\n    Matrix a(h, std::vector<int>(w));\n    for (auto\
    \ &r : a) {\n      for (auto &v : r) {\n        v = 1 + R(4);\n      }\n    }\n\
    \    auto ans = horizontal_run_fall_score(a, k);\n    long long sum = 0;\n   \
    \ std::vector<std::int64_t> scores;\n    for (;;) {\n      Matrix dead(h, std::vector<int>(w));\n\
    \      for (int r = 0; r < h; ++r) {\n        for (int c = 0; c + k <= w; ++c)\
    \ {\n          if (a[r][c] && std::count(a[r].begin() + c, a[r].begin() + c +\
    \ k, a[r][c]) == k) {\n            std::fill(dead[r].begin() + c, dead[r].begin()\
    \ + c + k, 1);\n          }\n        }\n      }\n      int gain = 0;\n      for\
    \ (int r = 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n         \
    \ if (dead[r][c]) {\n            gain += a[r][c];\n            a[r][c] = 0;\n\
    \          }\n        }\n      }\n      if (!gain) {\n        break;\n      }\n\
    \      sum += gain;\n      scores.push_back(gain);\n      for (int i = 0; i <\
    \ h; ++i) {\n        for (int r = 1; r < h; ++r) {\n          for (int c = 0;\
    \ c < w; ++c) {\n            if (!a[r][c]) {\n              std::swap(a[r - 1][c],\
    \ a[r][c]);\n            }\n          }\n        }\n      }\n    }\n    ck(ans.board\
    \ == a && ans.rounds == scores && ans.total == sum);\n  }\n  std::cout << checks\
    \ << \" independent grid checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/NthTogglingGridWalk.hpp
  - daily/algorithm/RepeatingFramePalette.hpp
  - daily/algorithm/UnstackAndPileCubes.hpp
  - daily/algorithm/MaxMonotoneDecimalWord.hpp
  - daily/algorithm/AlternatingFootCliff.hpp
  - daily/algorithm/RelativeTurnOverrideRoute.hpp
  - daily/algorithm/EdgeAttachedSquareArtwork.hpp
  - daily/algorithm/StackedPieceMassAudit.hpp
  - daily/algorithm/TargetColorFloodFive.hpp
  - daily/algorithm/HorizontalRunFallScore.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_45.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_45.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_45.cpp
- /library/tests/sequence_grid2_45.cpp.html
title: tests/sequence_grid2_45.cpp
---
