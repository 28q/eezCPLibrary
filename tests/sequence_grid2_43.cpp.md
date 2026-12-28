---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingRowShiftPeriod.hpp
    title: "\u5076\u6570\u884C\u3068\u5947\u6570\u884C\u3092\u9006\u65B9\u5411\u3078\
      \u56DE\u3059\u53CD\u5FA9\u306E\u6700\u5C0F\u5468\u671F\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BatchRectangleCoverageDepth.hpp
    title: "\u8907\u6570\u306E\u9589\u9577\u65B9\u5F62\u304C\u5404\u554F\u3044\u5408\
      \u308F\u305B\u70B9\u3092\u4F55\u91CD\u306B\u8986\u3046\u304B\u4E00\u62EC\u8A08\
      \u7B97\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BoundaryPointDispersion.hpp
    title: "\u6B63\u65B9\u5F62\u306E\u5883\u754C\u4E0A\u3067K\u70B9\u9593\u306E\u6700\
      \u5C0F\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u3092\u6700\u5927\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntegerDiskUnionRows.hpp
    title: "\u6574\u6570\u5186\u76E4\u306E\u548C\u96C6\u5408\u306B\u5165\u308B\u683C\
      \u5B50\u70B9\u3092\u91CD\u8907\u306A\u3057\u3067\u884C\u3054\u3068\u306B\u5217\
      \u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/KSmallestRowSelections.hpp
    title: "\u6574\u5217\u3057\u305F\u5404\u884C\u304B\u3089\u4E00\u3064\u305A\u3064\
      \u53D6\u308B\u7DCF\u548C\u306E\u5C0F\u3055\u3044K\u500B\u3092\u91CD\u8907\u8FBC\
      \u307F\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaxCoordinateSteps.hpp
    title: "\u5927\u304D\u3044\u65B9\u306E\u5EA7\u6A19\u3092\u7247\u5074\u306B\u8DB3\
      \u3057\u3066\u6307\u5B9A\u70B9\u3078\u79FB\u308B\u6700\u77ED\u624B\u9806\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumRowChoiceOr.hpp
    title: "\u5404\u5019\u88DC\u884C\u304B\u3089\u4E00\u9805\u3092\u9078\u3093\u3067\
      \u5168\u4F53\u306E\u30D3\u30C3\u30C8OR\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PriorityColorFlood.hpp
    title: "\u540C\u6642\u306B\u5E83\u304C\u308B\u8907\u6570\u306E\u8272\u3092\u5230\
      \u7740\u6642\u523B\u3068\u540C\u7740\u512A\u5148\u9806\u3067\u5857\u308A\u5206\
      \u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RecursiveQuadrantRanks.hpp
    title: "\u56DB\u5206\u5272\u306E\u5927\u5C0F\u9806\u3067\u4E00\u610F\u306B\u6C7A\
      \u307E\u308B\u76E4\u306E\u9806\u4F4D\u3068\u9006\u5EA7\u6A19\u3092\u76F4\u63A5\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoStripDominoTromino.hpp
    title: "\u6B20\u3051\u306E\u3042\u308B\u4E8C\u884C\u5E2F\u3092\u30C9\u30DF\u30CE\
      \u3068L\u30C8\u30ED\u30DF\u30CE\u3067\u6577\u304D\u8A70\u3081\u308B\u6570\u3092\
      \u6C42\u3081\u308B"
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
    \ daily/algorithm/PriorityColorFlood.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/PriorityColorFlood.hpp\"\n#include \"../daily/algorithm/KSmallestRowSelections.hpp\"\
    \n#include \"../daily/algorithm/MinimumRowChoiceOr.hpp\"\n#include \"../daily/algorithm/BoundaryPointDispersion.hpp\"\
    \n#include \"../daily/algorithm/MaxCoordinateSteps.hpp\"\n#include \"../daily/algorithm/IntegerDiskUnionRows.hpp\"\
    \n#include \"../daily/algorithm/AlternatingRowShiftPeriod.hpp\"\n#include \"../daily/algorithm/RecursiveQuadrantRanks.hpp\"\
    \n#include \"../daily/algorithm/TwoStripDominoTromino.hpp\"\n#include \"../daily/algorithm/BatchRectangleCoverageDepth.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::board;\nint times;\nvoid test(bool ok) {\n  assert(ok);\n\
    \  ++times;\n}\nint main() {\n  std::mt19937 g(432119);\n  for (int t = 0; t <\
    \ 550; ++t) {\n    int h = 1 + g() % 6, w = 1 + g() % 6;\n    std::vector<FloodSource>\
    \ s;\n    for (int i = 0; i < 5; ++i) {\n      if (g() % 3) {\n        s.push_back({{int(g()\
    \ % h), int(g() % w)}, int(g() % 11) - 5});\n      }\n    }\n    auto z = priority_color_flood(h,\
    \ w, s);\n    for (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j)\
    \ {\n        int dt = 999, c = 0;\n        for (auto p : s) {\n          int v\
    \ = std::abs(p.at.r - i) + std::abs(p.at.c - j);\n          if (v < dt) {\n  \
    \          dt = v;\n            c = p.color;\n          } else if (v == dt) {\n\
    \            c = std::max(c, p.color);\n          }\n        }\n        test(z.time[i][j]\
    \ == (dt == 999 ? -1 : dt) && z.color[i][j] == c);\n      }\n    }\n    Matrix\
    \ a(h);\n    std::vector<std::vector<std::uint32_t>> b(h);\n    for (int i = 0;\
    \ i < h; ++i) {\n      int n = g() % 5;\n      for (int j = 0; j < n; ++j) {\n\
    \        int x = int(g() % 12) - 4;\n        a[i].push_back(x);\n        b[i].push_back(g()\
    \ % 7 == 0 ? g() : (g() % 64));\n      }\n      std::sort(a[i].begin(), a[i].end());\n\
    \    }\n    std::vector<std::int64_t> all;\n    std::optional<std::uint32_t> best;\n\
    \    auto dfs = [&](auto &&self, int i, int sum, std::uint32_t v) -> void {\n\
    \      if (i == h) {\n        all.push_back(sum);\n        if (!best || v < *best)\
    \ {\n          best = v;\n        }\n        return;\n      }\n      for (std::size_t\
    \ j = 0; j < a[i].size(); ++j) {\n        self(self, i + 1, sum + a[i][j], v |\
    \ b[i][j]);\n      }\n    };\n    dfs(dfs, 0, 0, 0);\n    std::sort(all.begin(),\
    \ all.end());\n    int K = g() % 18;\n    if (int(all.size()) > K) {\n      all.resize(K);\n\
    \    }\n    test(all == k_smallest_row_selections(a, K));\n    auto o = minimum_row_choice_or(b);\n\
    \    test(bool(o) == bool(best));\n    if (o) {\n      std::uint32_t val = 0;\n\
    \      for (int i = 0; i < h; ++i) {\n        val |= b[i].at(o->columns[i]);\n\
    \      }\n      test(val == *best && val == o->mask);\n    }\n    Matrix raw(h,\
    \ std::vector<int>(w));\n    for (auto &r : raw) {\n      for (int &x : r) {\n\
    \        x = g() % 3;\n      }\n    }\n    auto copy = raw;\n    auto per = alternating_row_shift_period(raw);\n\
    \    int pi = 0;\n    for (int k = 1; k <= 3 * w; ++k) {\n      for (int i = 0;\
    \ i < h; ++i) {\n        auto &r = copy[i];\n        if (i % 2) {\n          std::rotate(r.begin(),\
    \ r.end() - 1, r.end());\n        } else {\n          std::rotate(r.begin(), r.begin()\
    \ + 1, r.end());\n        }\n      }\n      if (!pi && raw == copy) {\n      \
    \  pi = k;\n      }\n      test(per.returns_after(k) == (raw == copy));\n    }\n\
    \    test(per.period == pi);\n    std::vector<IntegerRowDisk> disks;\n    for\
    \ (int i = 0; i < 5; ++i) {\n      if (g() % 4) {\n        disks.push_back({int(g()\
    \ % 9) - 4, int(g() % 9) - 4, int(g() % 4)});\n      }\n    }\n    std::set<std::pair<int,\
    \ int>> brute;\n    for (int r = -8; r <= 8; ++r) {\n      for (int c = -8; c\
    \ <= 8; ++c) {\n        for (auto p : disks) {\n          if ((p.x - c) * (p.x\
    \ - c) + (p.y - r) * (p.y - r) <= p.r * p.r) {\n            brute.emplace(r, c);\n\
    \          }\n        }\n      }\n    }\n    auto u = integer_disk_union_rows(disks);\n\
    \    std::set<std::pair<int, int>> set;\n    for (auto &[r, sp] : u.rows) {\n\
    \      int last = -100;\n      for (auto [l, hi] : sp) {\n        test(last +\
    \ 1 < l);\n        for (auto x = l; x <= hi; ++x) {\n          set.emplace(r,\
    \ x);\n        }\n        last = hi;\n      }\n    }\n    test(set == brute &&\
    \ u.count == brute.size());\n    std::vector<ClosedCoverageRect> rs;\n    std::vector<Cell>\
    \ qs;\n    for (int i = 0; i < 15; ++i) {\n      int x = int(g() % 20) - 10, y\
    \ = int(g() % 20) - 10, X = x + g() % 5, Y = y + g() % 5;\n      rs.push_back({x,\
    \ y, X, Y});\n      qs.push_back({int(g() % 25) - 12, int(g() % 25) - 12});\n\
    \    }\n    auto cov = batch_rectangle_coverage_depth(rs, qs);\n    for (int j\
    \ = 0; j < 15; ++j) {\n      int n = 0;\n      for (auto r : rs) {\n        n\
    \ += r.x0 <= qs[j].c && qs[j].c <= r.x1 && r.y0 <= qs[j].r && qs[j].r <= r.y1;\n\
    \      }\n      test(cov[j] == n);\n    }\n  }\n  for (int t = 0; t < 350; ++t)\
    \ {\n    int side = 2 + g() % 4;\n    std::vector<Cell> p;\n    for (int r = 0;\
    \ r <= side; ++r) {\n      for (int c = 0; c <= side; ++c) {\n        if (!r ||\
    \ !c || r == side || c == side) {\n          p.push_back({r, c});\n        }\n\
    \      }\n    }\n    std::shuffle(p.begin(), p.end(), g);\n    p.resize(4 + g()\
    \ % (std::min(11, int(p.size())) - 3));\n    int k = 4 + g() % (p.size() - 3);\n\
    \    int best = 0;\n    for (unsigned m = 0; m < (1u << p.size()); ++m) {\n  \
    \    if (std::popcount(m) == k) {\n        int v = 100;\n        for (std::size_t\
    \ i = 0; i < p.size(); ++i) {\n          if (m >> i & 1) {\n            for (std::size_t\
    \ j = 0; j < i; ++j) {\n              if (m >> j & 1) {\n                v = std::min(v,\
    \ std::abs(p[i].r - p[j].r) + std::abs(p[i].c - p[j].c));\n              }\n \
    \           }\n          }\n        }\n        best = std::max(best, v);\n   \
    \   }\n    }\n    auto z = boundary_point_dispersion(side, p, k);\n    test(z.distance\
    \ == best && int(z.ids.size()) == k);\n    for (int i = 0; i < k; ++i) {\n   \
    \   for (int j = 0; j < i; ++j) {\n        test(std::abs(p[z.ids[i]].r - p[z.ids[j]].r)\
    \ + std::abs(p[z.ids[i]].c - p[z.ids[j]].c) >=\n             best);\n      }\n\
    \    }\n  }\n  for (int sr = 0; sr <= 5; ++sr) {\n    for (int sc = 0; sc <= 5;\
    \ ++sc) {\n      constexpr int N = 28;\n      Matrix d(N, std::vector<int>(N,\
    \ -1));\n      d[sr][sc] = 0;\n      for (int r = sr; r < N; ++r) {\n        for\
    \ (int c = sc; c < N; ++c) {\n          if (d[r][c] >= 0) {\n            int m\
    \ = std::max(r, c);\n            if (!m) {\n              continue;\n        \
    \    }\n            for (auto q : {Cell{r + m, c}, Cell{r, c + m}}) {\n      \
    \        if (q.r < N && q.c < N && (d[q.r][q.c] < 0 || d[q.r][q.c] > d[r][c] +\
    \ 1)) {\n                d[q.r][q.c] = d[r][c] + 1;\n              }\n       \
    \     }\n          }\n        }\n      }\n      for (int i = 0; i < N; ++i) {\n\
    \        for (int j = 0; j < N; ++j) {\n          auto ans = max_coordinate_steps({sr,\
    \ sc}, {i, j});\n          test((ans ? int(ans->size()) - 1 : -1) == d[i][j]);\n\
    \          if (ans) {\n            test(ans->front() == Cell{sr, sc} && ans->back()\
    \ == Cell{i, j});\n            for (std::size_t k = 1; k < ans->size(); ++k) {\n\
    \              auto [x, y] = (*ans)[k - 1];\n              int m = std::max(x,\
    \ y);\n              test((*ans)[k] == Cell{x + m, y} || (*ans)[k] == Cell{x,\
    \ y + m});\n            }\n          }\n        }\n      }\n    }\n  }\n  for\
    \ (int k = 0; k < 7; ++k) {\n    RecursiveQuadrantRanks z(k);\n    std::uint64_t\
    \ rank = 0;\n    auto visit = [&](auto &&self, int r, int c, int n) -> void {\n\
    \      if (n == 1) {\n        test(z.rank({r, c}) == rank && z.cell(rank) == Cell{r,\
    \ c});\n        ++rank;\n        return;\n      }\n      int m = n / 2;\n    \
    \  self(self, r, c + m, m);\n      self(self, r + m, c + m, m);\n      self(self,\
    \ r + m, c, m);\n      self(self, r, c, m);\n    };\n    visit(visit, 0, 0, z.side());\n\
    \  }\n  for (int w = 0; w <= 5; ++w) {\n    std::vector<unsigned> pieces;\n  \
    \  for (int c = 0; c < w; ++c) {\n      pieces.push_back(3u << (2 * c));\n   \
    \   if (c + 1 < w) {\n        for (unsigned p : {5u, 10u, 7u, 11u, 13u, 14u})\
    \ {\n          pieces.push_back(p << (2 * c));\n        }\n      }\n    }\n  \
    \  unsigned full = (1u << (2 * w)) - 1;\n    std::map<unsigned, int> dp{{full,\
    \ 1}};\n    auto solve = [&](auto &&self, unsigned v) -> int {\n      if (dp.contains(v))\
    \ {\n        return dp.at(v);\n      }\n      int n = 0;\n      for (auto p :\
    \ pieces) {\n        if ((p & v) == 0 && (p & (1u << std::countr_one(v)))) {\n\
    \          n += self(self, v | p);\n        }\n      }\n      return dp[v] = n;\n\
    \    };\n    for (unsigned mask = 0; mask <= full; ++mask) {\n      std::vector<int>\
    \ blocked;\n      for (int c = 0; c < w; ++c) {\n        blocked.push_back(mask\
    \ >> (2 * c) & 3);\n      }\n      test(two_strip_domino_tromino(blocked, 1000000007)\
    \ == unsigned(solve(solve, mask)));\n    }\n  }\n  std::cout << times << \" independent\
    \ grid comparisons\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PriorityColorFlood.hpp
  - daily/algorithm/KSmallestRowSelections.hpp
  - daily/algorithm/MinimumRowChoiceOr.hpp
  - daily/algorithm/BoundaryPointDispersion.hpp
  - daily/algorithm/MaxCoordinateSteps.hpp
  - daily/algorithm/IntegerDiskUnionRows.hpp
  - daily/algorithm/AlternatingRowShiftPeriod.hpp
  - daily/algorithm/RecursiveQuadrantRanks.hpp
  - daily/algorithm/TwoStripDominoTromino.hpp
  - daily/algorithm/BatchRectangleCoverageDepth.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_43.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_43.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_43.cpp
- /library/tests/sequence_grid2_43.cpp.html
title: tests/sequence_grid2_43.cpp
---
