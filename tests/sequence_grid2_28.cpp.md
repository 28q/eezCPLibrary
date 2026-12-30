---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DoubleArmElbowPlots.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u3067\u76F4\u4EA4\u3059\u308B\u9577\u3055\u6BD4\
      \ 1:2 \u306E\u9023\u7D9A\u533A\u9593\u306E\u7D44\u6570"
  - icon: ':warning:'
    path: daily/algorithm/LipschitzRaiseClosure.hpp
    title: "\u96A3\u540C\u58EB\u306E\u9AD8\u4F4E\u5DEE\u30921\u4EE5\u5185\u306B\u6291\
      \u3048\u308B\u6700\u5C11\u304B\u3055\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PascalSumTrail.hpp
    title: "\u4E8C\u9805\u4FC2\u6570\u306E\u548C\u3092\u6307\u5B9A\u3057\u305F\u30D1\
      \u30B9\u30AB\u30EB\u4E09\u89D2\u5F62\u306E\u81EA\u5DF1\u56DE\u907F\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RectangularHoleSurvival.hpp
    title: "\u9577\u65B9\u5F62\u7981\u6B62\u9818\u57DF\u4ED8\u304D\u306E\u53F3\u4E0B\
      \u30E9\u30F3\u30C0\u30E0\u30A6\u30A9\u30FC\u30AF\u5230\u9054\u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/RowRangeRectangle.hpp
    title: "\u5404\u884C\u306E\u5024\u306E\u632F\u5E45\u304C\u4E0A\u9650\u5185\u3068\
      \u306A\u308B\u6700\u5927\u77E9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/SightlineEliminationRounds.hpp
    title: "\u4E0A\u4E0B\u5DE6\u53F3\u306E\u6700\u5BC4\u308A\u6B8B\u5B58\u30BB\u30EB\
      \u306E\u5E73\u5747\u672A\u6E80\u3092\u540C\u6642\u524A\u9664\u3059\u308B\u53CD\
      \u5FA9\u306E\u91CD\u307F\u548C\u7D2F\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/SingleDepotCoverRadius.hpp
    title: "\u4E00\u3064\u306E\u70B9\u8FFD\u52A0\u306B\u3088\u308B\u6700\u8FD1\u508D\
      \u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u6700\u5927\u5024\u306E\u6700\
      \u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SupportedLetterAssembly.hpp
    title: "\u76F4\u4E0B\u306E\u30E9\u30D9\u30EB\u304B\u3089\u306E\u534A\u9806\u5E8F\
      \u5236\u7D04\u4ED8\u304D\u30E9\u30D9\u30EB\u914D\u7F6E\u9806"
  - icon: ':warning:'
    path: daily/algorithm/TriangularPaintingDuel.hpp
    title: "\u4E09\u89D2\u683C\u5B50\u4E0A\u306E\u672A\u8A2A\u554F\u96A3\u63A5\u30BB\
      \u30EB\u3092\u9078\u629E\u3059\u308B\u96F6\u548C\u30B2\u30FC\u30E0\u306E\u5F97\
      \u70B9\u5DEE"
  - icon: ':warning:'
    path: daily/algorithm/VisitedCellSkipWalk.hpp
    title: "\u901A\u904E\u6E08\u307F\u306E\u9023\u7D9A\u533A\u9593\u3092\u98DB\u3073\
      \u8D8A\u3048\u308B\u65B9\u4F4D\u547D\u4EE4\u6B69\u884C"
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
    \ daily/algorithm/SingleDepotCoverRadius.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/SingleDepotCoverRadius.hpp\"\n#include \"../daily/algorithm/VisitedCellSkipWalk.hpp\"\
    \n#include \"../daily/algorithm/RowRangeRectangle.hpp\"\n#include \"../daily/algorithm/SightlineEliminationRounds.hpp\"\
    \n#include \"../daily/algorithm/SupportedLetterAssembly.hpp\"\n#include \"../daily/algorithm/LipschitzRaiseClosure.hpp\"\
    \n#include \"../daily/algorithm/DoubleArmElbowPlots.hpp\"\n#include \"../daily/algorithm/PascalSumTrail.hpp\"\
    \n#include \"../daily/algorithm/RectangularHoleSurvival.hpp\"\n#include \"../daily/algorithm/TriangularPaintingDuel.hpp\"\
    \n#include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid ck(bool\
    \ b) {\n  if (!b) {\n    throw std::runtime_error(\"mismatch at \" + std::to_string(checks));\n\
    \  }\n  ++checks;\n}\nstd::mt19937 rng(281234);\nint rd(int n) { return rng()\
    \ % n; }\nvoid numeric() {\n  for (int it = 0; it < 2000; ++it) {\n    int h =\
    \ 1 + rd(6), w = 1 + rd(6), n = h * w, k = rd(9);\n    Matrix a(h, std::vector<int>(w));\n\
    \    Bits b(h, std::string(w, '0'));\n    for (int i = 0; i < n; ++i) {\n    \
    \  a[i / w][i % w] = 1 + rd(14);\n      b[i / w][i % w] += rd(2);\n    }\n   \
    \ auto distance = [&](int i, int j) { return std::abs(i / w - j / w) + std::abs(i\
    \ % w - j % w); };\n    int rad = 1000;\n    for (int pos = 0; pos < n; ++pos)\
    \ {\n      int bad = 0;\n      for (int i = 0; i < n; ++i) {\n        int v =\
    \ distance(pos, i);\n        for (int j = 0; j < n; ++j) {\n          if (b[j\
    \ / w][j % w] == '1') {\n            v = std::min(v, distance(i, j));\n      \
    \    }\n        }\n        bad = std::max(bad, v);\n      }\n      rad = std::min(rad,\
    \ bad);\n    }\n    auto p = single_depot_cover_radius(b);\n    ck(p.radius ==\
    \ rad);\n    for (int i = 0; i < n; ++i) {\n      int v = 1000;\n      for (int\
    \ j = 0; j < n; ++j) {\n        if (b[j / w][j % w] == '1' || (p.added && *p.added\
    \ == Cell{j / w, j % w})) {\n          v = std::min(v, distance(i, j));\n    \
    \    }\n      }\n      ck(v <= p.radius);\n    }\n    int rect = 0;\n    for (int\
    \ r = 0; r < h; ++r) {\n      for (int y = r; y < h; ++y) {\n        for (int\
    \ c = 0; c < w; ++c) {\n          for (int x = c; x < w; ++x) {\n            bool\
    \ ok = true;\n            for (int i = r; i <= y; ++i) {\n              auto [mn,\
    \ mx] = std::minmax_element(a[i].begin() + c, a[i].begin() + x + 1);\n       \
    \       ok &= (*mx - *mn <= k);\n            }\n            if (ok) {\n      \
    \        rect = std::max(rect, (y - r + 1) * (x - c + 1));\n            }\n  \
    \        }\n        }\n      }\n    }\n    ck(row_range_rectangle(a, k) == rect);\n\
    \    Matrix orig = a;\n    auto raised = lipschitz_raise_closure(a);\n    std::int64_t\
    \ add = 0;\n    bool changed;\n    do {\n      changed = false;\n      for (int\
    \ i = 0; i < n; ++i) {\n        for (int j = 0; j < n; ++j) {\n          if (distance(i,\
    \ j) == 1 && a[j / w][j % w] + 1 < a[i / w][i % w]) {\n            ++a[j / w][j\
    \ % w];\n            ++add;\n            changed = true;\n          }\n      \
    \  }\n      }\n    } while (changed);\n    ck(raised.heights == a && raised.added\
    \ == add);\n    a = orig;\n    std::vector<std::int64_t> sums;\n    while (true)\
    \ {\n      std::int64_t sum = 0;\n      std::vector<int> lost;\n      for (int\
    \ i = 0; i < n; ++i) {\n        int v = a[i / w][i % w];\n        if (v == 0)\
    \ {\n          continue;\n        }\n        sum += v;\n        int tot = 0, cnt\
    \ = 0;\n        for (int d = 0; d < 4; ++d) {\n          for (int step = 1;; ++step)\
    \ {\n            int r = i / w + detail::dr[d] * step, c = i % w + detail::dc[d]\
    \ * step;\n            if (r < 0 || r >= h || c < 0 || c >= w) {\n           \
    \   break;\n            }\n            if (a[r][c]) {\n              tot += a[r][c];\n\
    \              ++cnt;\n              break;\n            }\n          }\n    \
    \    }\n        if (tot > v * cnt) {\n          lost.push_back(i);\n        }\n\
    \      }\n      sums.push_back(sum);\n      if (lost.empty()) {\n        break;\n\
    \      }\n      for (int i : lost) {\n        a[i / w][i % w] = 0;\n      }\n\
    \    }\n    auto game = sightline_elimination_rounds(orig);\n    ck(game.sums\
    \ == sums &&\n       game.total == std::accumulate(sums.begin(), sums.end(), std::int64_t{}));\n\
    \    std::int64_t elbows = 0;\n    for (int r = 0; r < h; ++r) {\n      for (int\
    \ c = 0; c < w; ++c) {\n        for (int u : {-1, 1}) {\n          for (int v\
    \ : {-1, 1}) {\n            for (int x = 2; x <= w; ++x) {\n              for\
    \ (int y = 2; y <= h; ++y) {\n                if (x != 2 * y && y != 2 * x) {\n\
    \                  continue;\n                }\n                bool all = true;\n\
    \                for (int j = 0; j < x && all; ++j) {\n                  int e\
    \ = c + v * j;\n                  all = e >= 0 && e < w && b[r][e] == '1';\n \
    \               }\n                for (int i = 0; i < y && all; ++i) {\n    \
    \              int e = r + u * i;\n                  all = e >= 0 && e < h &&\
    \ b[e][c] == '1';\n                }\n                elbows += all;\n       \
    \       }\n            }\n          }\n        }\n      }\n    }\n    ck(double_arm_elbow_plots(b)\
    \ == elbows);\n  }\n}\nvoid walks() {\n  for (int it = 0; it < 8000; ++it) {\n\
    \    int h = 1 + rd(9), w = 1 + rd(9);\n    Cell a{rd(h), rd(w)}, p = a;\n   \
    \ std::set<std::pair<int, int>> vis{{a.r, a.c}};\n    std::string s;\n    bool\
    \ ok = true;\n    int L = rd(15);\n    for (int t = 0; t < L; ++t) {\n      int\
    \ d = rd(4);\n      s += \"NESW\"[d];\n      if (!ok) {\n        continue;\n \
    \     }\n      do {\n        p.r += detail::dr[d];\n        p.c += detail::dc[d];\n\
    \      } while (vis.count({p.r, p.c}));\n      ok = p.r >= 0 && p.r < h && p.c\
    \ >= 0 && p.c < w;\n      if (ok) {\n        vis.emplace(p.r, p.c);\n      }\n\
    \    }\n    auto q = visited_cell_skip_walk(h, w, a, s);\n    ck(bool(q) == ok\
    \ && (!q || *q == p));\n  }\n  for (int it = 0; it < 2500; ++it) {\n    int h\
    \ = 1 + rd(9), w = 1 + rd(9);\n    int a = rd(h), b = rd(w), c = a + rd(h - a),\
    \ d = b + rd(w - b);\n    std::vector<double> dp(h * w);\n    dp[0] = 1;\n   \
    \ for (int i = 0; i < h * w; ++i) {\n      int r = i / w, x = i % w;\n      if\
    \ (a <= r && r <= c && b <= x && x <= d) {\n        dp[i] = 0;\n        continue;\n\
    \      }\n      if (r + 1 < h) {\n        dp[i + w] += dp[i] * (x + 1 == w ? 1.\
    \ : 0.5);\n      }\n      if (x + 1 < w) {\n        dp[i + 1] += dp[i] * (r +\
    \ 1 == h ? 1. : 0.5);\n      }\n    }\n    ck(std::abs(rectangular_hole_survival(h,\
    \ w, {a, b}, {c, d}) - dp.back()) < 1e-12L);\n  }\n  for (int it = 0; it < 3000;\
    \ ++it) {\n    int h = 1 + rd(4), w = 1 + rd(4);\n    Bits a(h, std::string(w,\
    \ 'A'));\n    std::set<char> vs;\n    for (auto &r : a) {\n      for (char &c\
    \ : r) {\n        c += rd(5);\n        vs.insert(c);\n      }\n    }\n    std::string\
    \ order(vs.begin(), vs.end());\n    std::optional<std::string> best;\n    do {\n\
    \      bool possible = true;\n      Bits filled(h, std::string(w, '.'));\n   \
    \   for (char z : order) {\n        for (int r = 0; r < h; ++r) {\n          for\
    \ (int c = 0; c < w; ++c) {\n            if (a[r][c] == z) {\n              filled[r][c]\
    \ = z;\n            }\n          }\n        }\n        for (int r = 0; r + 1 <\
    \ h; ++r) {\n          for (int c = 0; c < w; ++c) {\n            if (filled[r][c]\
    \ != '.' && filled[r + 1][c] == '.') {\n              possible = false;\n    \
    \        }\n          }\n        }\n      }\n      if (possible) {\n        best\
    \ = order;\n        break;\n      }\n    } while (std::next_permutation(order.begin(),\
    \ order.end()));\n    ck(best == supported_letter_assembly(a));\n  }\n}\nvoid\
    \ triangles() {\n  std::int64_t C[64][64] = {};\n  for (int r = 0; r < 64; ++r)\
    \ {\n    C[r][0] = C[r][r] = 1;\n    for (int c = 1; c < r; ++c) {\n      C[r][c]\
    \ = std::min<std::int64_t>(2000000000, C[r - 1][c - 1] + C[r - 1][c]);\n    }\n\
    \  }\n  for (int it = 0; it < 6000; ++it) {\n    int target = it < 1000 ? it +\
    \ 1 : (it == 1000 ? 1000000000 : 1 + rd(1000000000));\n    auto p = pascal_sum_trail(target);\n\
    \    bool ok = !p.empty() && p.front() == Cell{0, 0} && p.size() <= 500;\n   \
    \ std::set<std::pair<int, int>> t;\n    std::int64_t sum = 0;\n    for (std::size_t\
    \ k = 0; k < p.size(); ++k) {\n      auto [r, c] = p[k];\n      if (r < 0 || r\
    \ >= 64 || c < 0 || c > r) {\n        ok = false;\n        break;\n      }\n \
    \     ok &= t.emplace(r, c).second;\n      if (k) {\n        int x = c - p[k -\
    \ 1].c, y = r - p[k - 1].r;\n        ok &= std::max({std::abs(x), std::abs(y),\
    \ std::abs(x - y)}) == 1;\n      }\n      sum += C[r][c];\n    }\n    ck(ok &&\
    \ sum == target);\n  }\n  for (int it = 0; it < 1400; ++it) {\n    int s = 2 +\
    \ rd(2), n = s * s, ia = rd(n), ib = rd(n - 1);\n    if (ib >= ia) {\n      ++ib;\n\
    \    }\n    std::vector<Cell> cells;\n    for (int r = 0; r < s; ++r) {\n    \
    \  for (int c = 0; c <= 2 * r; ++c) {\n        cells.push_back({r, c});\n    \
    \  }\n    }\n    std::vector<Cell> blocks;\n    std::vector<int> used(n);\n  \
    \  used[ia] = used[ib] = 1;\n    for (int i = 0; i < n; ++i) {\n      if (!used[i]\
    \ && rd(3) == 0) {\n        used[i] = 1;\n        blocks.push_back(cells[i]);\n\
    \      }\n    }\n    auto neighbors = [&](int i, int j) {\n      auto [r, c] =\
    \ cells[i];\n      auto [v, d] = cells[j];\n      if (r == v) {\n        return\
    \ std::abs(c - d) == 1;\n      }\n      if (r > v) {\n        return (d % 2 ==\
    \ 0) && r == v + 1 && c == d + 1;\n      }\n      return (c % 2 == 0) && v ==\
    \ r + 1 && d == c + 1;\n    };\n    auto f = [&](auto &&self, int a, int b, bool\
    \ second, bool prev) -> int {\n      int v = second ? 100 : -100;\n      bool\
    \ move = false;\n      for (int i = 0; i < n; ++i) {\n        if (!used[i] &&\
    \ neighbors(second ? b : a, i)) {\n          move = true;\n          used[i] =\
    \ 1;\n          int t = second ? -1 + self(self, a, i, false, false) : 1 + self(self,\
    \ i, b, true, false);\n          used[i] = 0;\n          if (second) {\n     \
    \       v = std::min(v, t);\n          } else {\n            v = std::max(v, t);\n\
    \          }\n        }\n      }\n      return move ? v : (prev ? 0 : self(self,\
    \ a, b, !second, true));\n    };\n    ck(triangular_painting_duel(s, cells[ia],\
    \ cells[ib], blocks) == f(f, ia, ib, false, false));\n  }\n}\n} // namespace\n\
    int main() {\n  numeric();\n  walks();\n  triangles();\n  ck(row_range_rectangle({{INT32_MIN,\
    \ INT32_MAX}}, INT64_MAX) == 2);\n  ck(lipschitz_raise_closure({{INT32_MAX, INT32_MIN}}).added\
    \ == 4294967294LL);\n  std::cout << checks << \" independent board comparisons\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/SingleDepotCoverRadius.hpp
  - daily/algorithm/VisitedCellSkipWalk.hpp
  - daily/algorithm/RowRangeRectangle.hpp
  - daily/algorithm/SightlineEliminationRounds.hpp
  - daily/algorithm/SupportedLetterAssembly.hpp
  - daily/algorithm/LipschitzRaiseClosure.hpp
  - daily/algorithm/DoubleArmElbowPlots.hpp
  - daily/algorithm/PascalSumTrail.hpp
  - daily/algorithm/RectangularHoleSurvival.hpp
  - daily/algorithm/TriangularPaintingDuel.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_28.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_28.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_28.cpp
- /library/tests/sequence_grid2_28.cpp.html
title: tests/sequence_grid2_28.cpp
---
