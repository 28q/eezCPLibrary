---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BudgetedMonotonePrize.hpp
    title: "\u4F7F\u7528\u4E88\u7B97\u5225\u306B\u53F3\u4E0B\u7D4C\u8DEF\u306E\u6700\
      \u5927\u8CDE\u91D1\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ChebyshevSensorTiling.hpp
    title: "\u30C1\u30A7\u30D3\u30B7\u30A7\u30D5\u8DDD\u96E2K\u306E\u30BB\u30F3\u30B5\
      \u30FC\u3067\u683C\u5B50\u3092\u8986\u3046\u6700\u5C11\u914D\u7F6E\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ClosedLandComponents.hpp
    title: "\u5916\u5468\u306B\u9054\u3057\u306A\u3044\u9678\u5730\u3060\u3051\u306E\
      \u6210\u5206\u30FB\u9762\u7A4D\u30FB\u6240\u5C5E\u3092\u307E\u3068\u3081\u3066\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EmptyPointFrame.hpp
    title: "\u56DB\u9685\u4EE5\u5916\u306B\u70B9\u3092\u542B\u307E\u306A\u3044\u6700\
      \u5927\u306E\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualDisjointClearSquares.hpp
    title: "\u969C\u5BB3\u7269\u76E4\u306B\u7F6E\u3051\u308B\u540C\u3058\u5927\u304D\
      \u3055\u306E\u975E\u4EA4\u5DEE\u6B63\u65B9\u5F62\u4E8C\u500B\u3092\u6700\u5927\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FenceSpanSquare.hpp
    title: "\u65E2\u8A2D\u306E\u6C34\u5E73\u30FB\u5782\u76F4\u67F5\u3092\u9593\u5F15\
      \u3044\u3066\u4F5C\u308C\u308B\u6700\u5927\u306E\u6B63\u65B9\u5F62\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FreeSquareRectangleTiling.hpp
    title: "\u5207\u65AD\u65B9\u5411\u306B\u5236\u7D04\u3092\u8AB2\u3055\u305A\u9577\
      \u65B9\u5F62\u3092\u6700\u5C11\u679A\u6570\u306E\u6B63\u65B9\u5F62\u3067\u6577\
      \u304D\u8A70\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OccludedGuardSight.hpp
    title: "\u906E\u853D\u7269\u30FB\u4ED6\u306E\u756A\u4EBA\u3067\u6B62\u307E\u308B\
      \u56DB\u65B9\u306E\u8996\u7DDA\u304B\u3089\u6B7B\u89D2\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RookBishopQueenCapture.hpp
    title: "\u5473\u65B9\u306E\u30EB\u30FC\u30AF\u30FB\u30D3\u30B7\u30E7\u30C3\u30D7\
      \u3067\u9759\u6B62\u3057\u305F\u30AF\u30A4\u30FC\u30F3\u3092\u53D6\u308B\u6700\
      \u5C11\u624B\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SouthEastJumpGain.hpp
    title: "\u53F3\u30FB\u4E0B\u3078\u306E\u4EFB\u610F\u9577\u30B8\u30E3\u30F3\u30D7\
      \u3092\u4E00\u56DE\u4EE5\u4E0A\u884C\u3046\u6700\u5927\u5DEE\u76CA\u3092\u6C42\
      \u3081\u308B"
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
    \ daily/algorithm/ChebyshevSensorTiling.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/ChebyshevSensorTiling.hpp\"\n#include \"../daily/algorithm/BudgetedMonotonePrize.hpp\"\
    \n#include \"../daily/algorithm/EqualDisjointClearSquares.hpp\"\n#include \"../daily/algorithm/OccludedGuardSight.hpp\"\
    \n#include \"../daily/algorithm/ClosedLandComponents.hpp\"\n#include \"../daily/algorithm/FreeSquareRectangleTiling.hpp\"\
    \n#include \"../daily/algorithm/EmptyPointFrame.hpp\"\n#include \"../daily/algorithm/SouthEastJumpGain.hpp\"\
    \n#include \"../daily/algorithm/FenceSpanSquare.hpp\"\n#include \"../daily/algorithm/RookBishopQueenCapture.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::board;\nint checks;\nvoid test(bool x) {\n  assert(x);\n\
    \  ++checks;\n}\nint main() {\n  std::mt19937 g(420081);\n  for (int t = 0; t\
    \ < 700; ++t) {\n    int h = 1 + g() % 5, w = 1 + g() % 5, n = h * w;\n    Bits\
    \ a(h, std::string(w, '0')), b(h, std::string(w, '.'));\n    Matrix cost(h, std::vector<int>(w)),\
    \ pr = cost;\n    for (int i = 0; i < n; ++i) {\n      a[i / w][i % w] += g()\
    \ % 2;\n      b[i / w][i % w] = \".#G.\"[g() % 4];\n      cost[i / w][i % w] =\
    \ g() % 3;\n      pr[i / w][i % w] = int(g() % 11) - 5;\n    }\n    int top =\
    \ g() % 11;\n    std::vector<std::optional<std::int64_t>> bs(top + 1);\n    auto\
    \ brute = [&](auto &&self, int r, int c, int fee, int prize) -> void {\n     \
    \ fee += cost[r][c];\n      prize += pr[r][c];\n      if (fee > top) {\n     \
    \   return;\n      }\n      if (r == h - 1 && c == w - 1) {\n        for (int\
    \ k = fee; k <= top; ++k) {\n          if (!bs[k] || prize > *bs[k]) {\n     \
    \       bs[k] = prize;\n          }\n        }\n        return;\n      }\n   \
    \   if (r + 1 < h) {\n        self(self, r + 1, c, fee, prize);\n      }\n   \
    \   if (c + 1 < w) {\n        self(self, r, c + 1, fee, prize);\n      }\n   \
    \ };\n    brute(brute, 0, 0, 0, 0);\n    test(budgeted_monotone_prize(cost, pr,\
    \ top) == bs);\n    auto sight = occluded_guard_sight(b);\n    int num = 0;\n\
    \    for (int i = 0; i < n; ++i) {\n      int bits = 0;\n      for (int j = 0;\
    \ j < n; ++j) {\n        if (b[j / w][j % w] == 'G' && b[i / w][i % w] == '.'\
    \ &&\n            (j / w == i / w || j % w == i % w)) {\n          int step =\
    \ j / w == i / w ? (i > j ? 1 : -1) : (i > j ? w : -w);\n          bool ok = true;\n\
    \          for (int p = j + step; p != i; p += step) {\n            ok &= b[p\
    \ / w][p % w] == '.';\n          }\n          if (ok) {\n            bits |= 1\
    \ << (j / w == i / w ? (i > j ? 1 : 3) : (i > j ? 2 : 0));\n          }\n    \
    \    }\n      }\n      test(sight.directions[i / w][i % w] == bits);\n      num\
    \ += b[i / w][i % w] == '.' && !bits;\n    }\n    test(sight.blind == num);\n\
    \    auto clear = [&](Cell p, int s) {\n      if (p.r < 0 || p.c < 0 || p.r +\
    \ s > h || p.c + s > w) {\n        return false;\n      }\n      for (int i =\
    \ p.r; i < p.r + s; ++i) {\n        for (int j = p.c; j < p.c + s; ++j) {\n  \
    \        if (a[i][j] != '1') {\n            return false;\n          }\n     \
    \   }\n      }\n      return true;\n    };\n    int best = 0;\n    for (int s\
    \ = 1; s <= std::min(h, w); ++s) {\n      for (int i = 0; i < n; ++i) {\n    \
    \    if (clear({i / w, i % w}, s)) {\n          for (int j = 0; j < i; ++j) {\n\
    \            if ((std::abs(i / w - j / w) >= s || std::abs(i % w - j % w) >= s)\
    \ &&\n                clear({j / w, j % w}, s)) {\n              best = s;\n \
    \           }\n          }\n        }\n      }\n    }\n    auto square = equal_disjoint_clear_squares(a);\n\
    \    test((square ? square->side : 0) == best);\n    if (square) {\n      test(clear(square->a,\
    \ best) && clear(square->b, best) &&\n           (std::abs(square->a.r - square->b.r)\
    \ >= best ||\n            std::abs(square->a.c - square->b.c) >= best));\n   \
    \ }\n    auto closed = closed_land_components(a);\n    std::set<int> ids;\n  \
    \  int total = 0;\n    for (int i = 0; i < n; ++i) {\n      int expected = 0;\n\
    \      if (a[i / w][i % w] == '1') {\n        std::set<int> q{i};\n        for\
    \ (int round = 0; round < n; ++round) {\n          for (int p : q) {\n       \
    \     for (int x = 0; x < n; ++x) {\n              if (a[x / w][x % w] == '1'\
    \ &&\n                  std::abs(p / w - x / w) + std::abs(p % w - x % w) == 1)\
    \ {\n                q.insert(x);\n              }\n            }\n          }\n\
    \        }\n        bool edge = false;\n        for (int p : q) {\n          edge\
    \ |= p / w == 0 || p / w == h - 1 || p % w == 0 || p % w == w - 1;\n        }\n\
    \        if (!edge) {\n          expected = q.size();\n        }\n      }\n  \
    \    int id = closed.label[i / w][i % w];\n      test((id < 0 ? 0 : closed.area.at(id))\
    \ == expected);\n      if (id >= 0) {\n        ids.insert(id);\n        ++total;\n\
    \      }\n    }\n    test(total == closed.total && ids.size() == closed.area.size());\n\
    \    int radius = g() % 4;\n    ChebyshevSensorTiling grid(h, w, radius);\n  \
    \  std::set<int> touched;\n    for (int rr = 0; rr < grid.rows(); ++rr) {\n  \
    \    for (int cc = 0; cc < grid.cols(); ++cc) {\n        auto u = grid.center(rr,\
    \ cc);\n        test(u.r >= 0 && u.r < h && u.c >= 0 && u.c < w);\n        for\
    \ (int t = 0; t < n; ++t) {\n          if (std::max(std::abs(t / w - u.r), std::abs(t\
    \ % w - u.c)) <= radius) {\n            touched.insert(t);\n          }\n    \
    \    }\n      }\n    }\n    test(int(touched.size()) == n);\n    if (n <= 12)\
    \ {\n      int best = n;\n      for (int mask = 0; mask < (1 << n); ++mask) {\n\
    \        if (std::popcount(unsigned(mask)) < best) {\n          int hit = 0;\n\
    \          for (int j = 0; j < n; ++j) {\n            if (mask >> j & 1) {\n \
    \             for (int t = 0; t < n; ++t) {\n                if (std::max(std::abs(j\
    \ / w - t / w), std::abs(j % w - t % w)) <= radius) {\n                  hit |=\
    \ 1 << t;\n                }\n              }\n            }\n          }\n  \
    \        if (hit == (1 << n) - 1) {\n            best = std::popcount(unsigned(mask));\n\
    \          }\n        }\n      }\n      test(grid.count() == best);\n    }\n \
    \   int val = -999;\n    for (int i = 0; i < n; ++i) {\n      for (int j = i +\
    \ 1; j < n; ++j) {\n        if (i / w <= j / w && i % w <= j % w) {\n        \
    \  val = std::max(val, pr[j / w][j % w] - pr[i / w][i % w]);\n        }\n    \
    \  }\n    }\n    auto z = south_east_jump_gain(pr);\n    test((z ? z->gain : -999)\
    \ == val);\n    if (z) {\n      test(z->from.r <= z->to.r && z->from.c <= z->to.c\
    \ && z->from != z->to &&\n           pr[z->to.r][z->to.c] - pr[z->from.r][z->from.c]\
    \ == val);\n    }\n  }\n  for (int h = 1; h <= 5; ++h) {\n    for (int w = 1;\
    \ w <= 5; ++w) {\n      std::map<unsigned, int> memo;\n      unsigned full = (1u\
    \ << (h * w)) - 1;\n      auto solve = [&](auto &&self, unsigned mask) -> int\
    \ {\n        if (mask == full) {\n          return 0;\n        }\n        if (memo.contains(mask))\
    \ {\n          return memo[mask];\n        }\n        int p = std::countr_one(mask),\
    \ r = p / w, c = p % w, best = h * w;\n        for (int s = 1; r + s <= h && c\
    \ + s <= w; ++s) {\n          unsigned piece = 0;\n          for (int i = r; i\
    \ < r + s; ++i) {\n            for (int j = c; j < c + s; ++j) {\n           \
    \   piece |= 1u << (i * w + j);\n            }\n          }\n          if (mask\
    \ & piece) {\n            break;\n          }\n          best = std::min(best,\
    \ 1 + self(self, mask | piece));\n        }\n        return memo[mask] = best;\n\
    \      };\n      auto z = free_square_rectangle_tiling(h, w);\n      test(int(z.size())\
    \ == solve(solve, 0));\n      Matrix cnt(h, std::vector<int>(w));\n      for (auto\
    \ p : z) {\n        for (int i = p.at.r; i < p.at.r + p.side; ++i) {\n       \
    \   for (int j = p.at.c; j < p.at.c + p.side; ++j) {\n            ++cnt.at(i).at(j);\n\
    \          }\n        }\n      }\n      for (auto &r : cnt) {\n        for (int\
    \ x : r) {\n          test(x == 1);\n        }\n      }\n    }\n  }\n  for (int\
    \ t = 0; t < 3000; ++t) {\n    std::vector<Cell> pts;\n    std::vector<int> row,\
    \ col;\n    for (int i = 0; i < 5; ++i) {\n      if (g() % 2) {\n        row.push_back(i);\n\
    \      }\n      if (g() % 2) {\n        col.push_back(i - 2);\n      }\n     \
    \ for (int j = 0; j < 6; ++j) {\n        if (g() % 3 == 0) {\n          pts.push_back({i,\
    \ j});\n        }\n      }\n    }\n    int best = 0;\n    for (auto p : pts) {\n\
    \      for (auto q : pts) {\n        if (p.r < q.r && p.c < q.c) {\n         \
    \ int n = 0;\n          bool r = false, s = false;\n          for (auto v : pts)\
    \ {\n            n += p.r <= v.r && v.r <= q.r && p.c <= v.c && v.c <= q.c;\n\
    \            r |= v == Cell{p.r, q.c};\n            s |= v == Cell{q.r, p.c};\n\
    \          }\n          if (n == 4 && r && s) {\n            best = std::max(best,\
    \ (q.r - p.r) * (q.c - p.c));\n          }\n        }\n      }\n    }\n    auto\
    \ f = empty_point_frame(pts);\n    test((f ? f->area : 0) == std::uint64_t(best));\n\
    \    int bestf = 0;\n    for (int i : row) {\n      for (int j : row) {\n    \
    \    for (int a : col) {\n          for (int b : col) {\n            if (i < j\
    \ && a < b && j - i == b - a) {\n              bestf = std::max(bestf, b - a);\n\
    \            }\n          }\n        }\n      }\n    }\n    auto v = fence_span_square(row,\
    \ col);\n    test((v ? v->side : 0) == bestf);\n  }\n  for (int t = 0; t < 4000;\
    \ ++t) {\n    int u = g() % 64, v = g() % 64, w = g() % 64;\n    if (u == v ||\
    \ u == w || v == w) {\n      continue;\n    }\n    Cell r{u / 8, u % 8}, b{v /\
    \ 8, v % 8}, q{w / 8, w % 8};\n    auto legal = [](Cell s, Cell dst, Cell block,\
    \ bool rook) {\n      for (int x = -1; x <= 1; ++x) {\n        for (int y = -1;\
    \ y <= 1; ++y) {\n          if ((!x && !y) || (rook != (x * y == 0))) {\n    \
    \        continue;\n          }\n          for (Cell p{s.r + x, s.c + y}; p.r\
    \ >= 0 && p.r < 8 && p.c >= 0 && p.c < 8 && p != block;\n               p = {p.r\
    \ + x, p.c + y}) {\n            if (p == dst) {\n              return true;\n\
    \            }\n          }\n        }\n      }\n      return false;\n    };\n\
    \    bool direct = legal(r, q, b, true) || legal(b, q, r, false);\n    auto trace\
    \ = rook_bishop_queen_capture(r, b, q);\n    test(trace.size() == (direct ? 1u\
    \ : 2u));\n    for (auto move : trace) {\n      test(legal(move.rook ? r : b,\
    \ move.to, move.rook ? b : r, move.rook));\n      (move.rook ? r : b) = move.to;\n\
    \    }\n    test(r == q || b == q);\n  }\n  std::cout << checks << \" independent\
    \ grid comparisons\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ChebyshevSensorTiling.hpp
  - daily/algorithm/BudgetedMonotonePrize.hpp
  - daily/algorithm/EqualDisjointClearSquares.hpp
  - daily/algorithm/OccludedGuardSight.hpp
  - daily/algorithm/ClosedLandComponents.hpp
  - daily/algorithm/FreeSquareRectangleTiling.hpp
  - daily/algorithm/EmptyPointFrame.hpp
  - daily/algorithm/SouthEastJumpGain.hpp
  - daily/algorithm/FenceSpanSquare.hpp
  - daily/algorithm/RookBishopQueenCapture.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_42.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_42.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_42.cpp
- /library/tests/sequence_grid2_42.cpp.html
title: tests/sequence_grid2_42.cpp
---
