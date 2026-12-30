---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AisleFamilySeatPacking.hpp
    title: "\u4E88\u7D04\u6E08\u307F\u30BB\u30EB\u3092\u907F\u3051\u308B\u56FA\u5B9A\
      4\u30BB\u30EB\u30D1\u30BF\u30FC\u30F3\u306E\u975E\u91CD\u8907\u6700\u5927\u914D\
      \u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/AnchoredXorOrderStatistic.hpp
    title: "\u5DE6\u4E0A\u3092\u5171\u6709\u3059\u308B\u5168\u77E9\u5F62\u306EXOR\u5024\
      \u304B\u3089\u7B2CK\u4F4D\u3068\u5EA7\u6A19\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ComponentBoundaryRecolor.hpp
    title: "\u6307\u5B9A\u3057\u305F\u540C\u8272\u6210\u5206\u306E\u5883\u754C\u30BB\
      \u30EB\u3060\u3051\u3092\u5225\u306E\u8272\u306B\u5857\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DynamicCornerSquareMultiset.hpp
    title: "\u70B9\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u3092\u631F\u307F\u3001\u6307\
      \u5B9A\u9802\u70B9\u3092\u6301\u3064\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u306E\
      \u9078\u3073\u65B9\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParallelDiagonalOrdering.hpp
    title: "\u5E73\u884C\u306A\u659C\u3081\u5217\u305D\u308C\u305E\u308C\u3092\u6307\
      \u5B9A\u65B9\u5411\u3078\u72EC\u7ACB\u306B\u6574\u5217\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SharedLineStoneRemoval.hpp
    title: "\u540C\u884C\u30FB\u540C\u5217\u30B0\u30E9\u30D5\u306E\u9023\u7D50\u6210\
      \u5206\u3054\u3068\u306E\u4E00\u70B9\u3092\u6B8B\u3059\u6700\u5927\u524A\u9664\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/SmoothPatchAverageFilter.hpp
    title: "\u96A3\u63A5\u6FC3\u5EA6\u5DEE\u306E\u95BE\u5024\u3092\u6E80\u305F\u3059\
      3\xD73\u9818\u57DF\u3060\u3051\u3067\u753B\u50CF\u3092\u5E73\u6ED1\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareSumBudgetWindow.hpp
    title: "\u5408\u8A08\u304C\u4E88\u7B97\u3092\u8D85\u3048\u306A\u3044\u975E\u8CA0\
      \u6B63\u65B9\u5F62\u306E\u6700\u5927\u8FBA\u9577"
  - icon: ':warning:'
    path: daily/algorithm/UniformRowsAfterColumnFlips.hpp
    title: "\u5217\u53CD\u8EE2\u3067\u5168\u30BB\u30EB\u304C\u540C\u3058\u5024\u306B\
      \u306A\u308B\u884C\u306E\u672C\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ValueTollFallingPath.hpp
    title: "\u51FA\u767A\u30BB\u30EB\u5024\u3068\u6B21\u306E\u5217\u3067\u901A\u884C\
      \u6599\u304C\u6C7A\u307E\u308B\u6700\u5B89\u964D\u4E0B\u8DEF"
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
    \ daily/algorithm/SquareSumBudgetWindow.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/SquareSumBudgetWindow.hpp\"\n#include \"../daily/algorithm/ValueTollFallingPath.hpp\"\
    \n#include \"../daily/algorithm/ComponentBoundaryRecolor.hpp\"\n#include \"../daily/algorithm/ParallelDiagonalOrdering.hpp\"\
    \n#include \"../daily/algorithm/UniformRowsAfterColumnFlips.hpp\"\n#include \"\
    ../daily/algorithm/SmoothPatchAverageFilter.hpp\"\n#include \"../daily/algorithm/SharedLineStoneRemoval.hpp\"\
    \n#include \"../daily/algorithm/AisleFamilySeatPacking.hpp\"\n#include \"../daily/algorithm/AnchoredXorOrderStatistic.hpp\"\
    \n#include \"../daily/algorithm/DynamicCornerSquareMultiset.hpp\"\n#include <iostream>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily::board;\nnamespace\
    \ {\nint checks = 0;\nvoid ck(bool b) {\n  if (!b) {\n    throw std::logic_error(\"\
    case \" + std::to_string(checks));\n  }\n  ++checks;\n}\nstd::mt19937 rng(3216);\n\
    int rd(int n) { return rng() % n; }\nvoid raster() {\n  for (int it = 0; it <\
    \ 1200; ++it) {\n    int h = 1 + rd(6), w = 1 + rd(6);\n    Matrix a(h, std::vector<int>(w));\n\
    \    for (auto &row : a) {\n      for (int &v : row) {\n        v = rd(8);\n \
    \     }\n    }\n    int K = rd(40) - 2, best = 0;\n    for (int r = 0; r < h;\
    \ ++r) {\n      for (int c = 0; c < w; ++c) {\n        for (int z = 1; r + z <=\
    \ h && c + z <= w; ++z) {\n          int sum = 0;\n          for (int i = r; i\
    \ < r + z; ++i) {\n            for (int j = c; j < c + z; ++j) {\n           \
    \   sum += a[i][j];\n            }\n          }\n          if (sum <= K) {\n \
    \           best = std::max(best, z);\n          }\n        }\n      }\n    }\n\
    \    auto p = square_sum_budget_window(a, K);\n    ck(best == p.size && bool(best)\
    \ == bool(p.first));\n    if (best) {\n      auto [r, c] = *p.first;\n      int\
    \ sum = 0;\n      for (int i = 0; i < best; ++i) {\n        for (int j = 0; j\
    \ < best; ++j) {\n          sum += a[r + i][c + j];\n        }\n      }\n    \
    \  ck(sum <= K);\n    }\n    bool u = rd(2), l = rd(2);\n    auto sorted = parallel_diagonal_ordering(a,\
    \ l, u);\n    auto slow = a;\n    for (int t = 0; t < h * w; ++t) {\n      for\
    \ (int r = 1; r < h; ++r) {\n        for (int c = 1; c < w; ++c) {\n         \
    \ auto &x = slow[r - 1][c - 1];\n          auto &y = slow[r][c];\n          if\
    \ ((r >= c ? l : u) ? x < y : x > y) {\n            std::swap(x, y);\n       \
    \   }\n        }\n      }\n    }\n    ck(slow == sorted);\n    int threshold =\
    \ rd(9);\n    auto filtered = smooth_patch_average_filter(a, threshold);\n   \
    \ for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n       \
    \ int sum = 0, cnt = 0;\n        for (int y = std::max(0, r - 2); y <= r && y\
    \ + 2 < h; ++y) {\n          for (int x = std::max(0, c - 2); x <= c && x + 2\
    \ < w; ++x) {\n            int weight = 0;\n            bool smooth = true;\n\
    \            for (int u1 = 0; u1 < 9; ++u1) {\n              weight += a[y + u1\
    \ / 3][x + u1 % 3];\n              for (int v = 0; v < 9; ++v) {\n           \
    \     if (std::abs(u1 / 3 - v / 3) + std::abs(u1 % 3 - v % 3) == 1) {\n      \
    \            smooth &=\n                      std::abs(a[y + u1 / 3][x + u1 %\
    \ 3] - a[y + v / 3][x + v % 3]) <= threshold;\n                }\n           \
    \   }\n            }\n            if (smooth) {\n              sum += weight /\
    \ 9;\n              ++cnt;\n            }\n          }\n        }\n        ck(filtered[r][c]\
    \ == (cnt ? sum / cnt : a[r][c]));\n      }\n    }\n    std::vector<std::vector<std::uint32_t>>\
    \ v(h, std::vector<std::uint32_t>(w));\n    for (auto &row : v) {\n      for (auto\
    \ &x : row) {\n        x = rng();\n      }\n    }\n    std::vector<std::uint32_t>\
    \ values;\n    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c)\
    \ {\n        std::uint32_t x = 0;\n        for (int y = 0; y <= r; ++y) {\n  \
    \        for (int z = 0; z <= c; ++z) {\n            x ^= v[y][z];\n         \
    \ }\n        }\n        values.push_back(x);\n      }\n    }\n    auto ranks =\
    \ values;\n    std::sort(ranks.begin(), ranks.end(), std::greater<>());\n    int\
    \ k = 1 + rd(h * w);\n    auto out = anchored_xor_order_statistic(v, k);\n   \
    \ int id = std::find(values.begin(), values.end(), ranks[k - 1]) - values.begin();\n\
    \    ck(out.first == ranks[k - 1] && out.second == Cell{id / w, id % w});\n  }\n\
    }\nvoid edits() {\n  for (int it = 0; it < 2000; ++it) {\n    int h = 1 + rd(6),\
    \ w = 1 + rd(6);\n    Matrix a(h, std::vector<int>(w));\n    for (auto &row :\
    \ a) {\n      for (int &v : row) {\n        v = rd(3);\n      }\n    }\n    Cell\
    \ s{rd(h), rd(w)};\n    int color = rd(4);\n    std::set<std::pair<int, int>>\
    \ comp{{s.r, s.c}};\n    for (int t = 0; t < h * w; ++t) {\n      for (int r =\
    \ 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n          if (a[r][c]\
    \ == a[s.r][s.c]) {\n            for (int d = 0; d < 4; ++d) {\n             \
    \ if (comp.count({r + detail::dr[d], c + detail::dc[d]})) {\n                comp.emplace(r,\
    \ c);\n              }\n            }\n          }\n        }\n      }\n    }\n\
    \    auto b = a;\n    std::set<std::pair<int, int>> boundary;\n    for (auto [r,\
    \ c] : comp) {\n      bool inside = true;\n      for (int d = 0; d < 4; ++d) {\n\
    \        inside &= bool(comp.count({r + detail::dr[d], c + detail::dc[d]}));\n\
    \      }\n      if (!inside) {\n        b[r][c] = color;\n        boundary.emplace(r,\
    \ c);\n      }\n    }\n    auto ans = component_boundary_recolor(a, s, color);\n\
    \    std::set<std::pair<int, int>> got;\n    for (auto p : ans.cells) {\n    \
    \  got.emplace(p.r, p.c);\n    }\n    ck(b == ans.colors && got == boundary &&\
    \ got.size() == ans.cells.size());\n    Bits bits(h, std::string(w, '0'));\n \
    \   for (auto &row : bits) {\n      for (char &v : row) {\n        v += rd(2);\n\
    \      }\n    }\n    int best = 0;\n    for (int m = 0; m < 1 << w; ++m) {\n \
    \     int count = 0;\n      for (auto &row : bits) {\n        int ones = 0;\n\
    \        for (int c = 0; c < w; ++c) {\n          ones += (row[c] - '0') ^ (m\
    \ >> c & 1);\n        }\n        count += (ones == 0 || ones == w);\n      }\n\
    \      best = std::max(best, count);\n    }\n    auto f = uniform_rows_after_column_flips(bits);\n\
    \    ck(int(f.rows.size()) == best);\n    std::vector<int> actual;\n    for (int\
    \ r = 0; r < h; ++r) {\n      int equal = 0;\n      for (int c = 0; c < w; ++c)\
    \ {\n        equal += bits[r][c] == f.flip[c];\n      }\n      if (equal == 0\
    \ || equal == w) {\n        actual.push_back(r);\n      }\n    }\n    ck(actual\
    \ == f.rows);\n  }\n}\nvoid small() {\n  for (int it = 0; it < 600; ++it) {\n\
    \    int h = 1 + rd(5), w = 1 + rd(4);\n    Matrix a(h, std::vector<int>(w)),\
    \ move(8, std::vector<int>(w));\n    for (auto &row : a) {\n      for (int &v\
    \ : row) {\n        v = rd(8);\n      }\n    }\n    for (auto &row : move) {\n\
    \      for (int &v : row) {\n        v = rd(15);\n      }\n    }\n    int lim\
    \ = 1;\n    for (int r = 0; r < h; ++r) {\n      lim *= w;\n    }\n    int best\
    \ = 10000;\n    for (int code = 0; code < lim; ++code) {\n      int x = code,\
    \ score = 0, prev = -1;\n      for (int r = 0; r < h; ++r) {\n        int c =\
    \ x % w;\n        x /= w;\n        score += a[r][c] + (r ? move[prev][c] : 0);\n\
    \        prev = a[r][c];\n      }\n      best = std::min(best, score);\n    }\n\
    \    auto t = value_toll_falling_path(a, move);\n    int score = 0;\n    for (int\
    \ r = 0; r < h; ++r) {\n      int c = t->columns[r];\n      score += a[r][c] +\
    \ (r ? move[a[r - 1][t->columns[r - 1]]][c] : 0);\n    }\n    ck(t->cost == best\
    \ && score == best);\n  }\n  for (int it = 0; it < 800; ++it) {\n    int n = rd(9);\n\
    \    std::vector<Cell> stone(n);\n    for (auto &p : stone) {\n      p = {rd(4),\
    \ rd(4)};\n    }\n    std::vector<int> dp(1 << n, -1);\n    dp[(1 << n) - 1] =\
    \ 0;\n    int best = 0;\n    auto can = [&](int mask, int i) {\n      for (int\
    \ j = 0; j < n; ++j) {\n        if (j != i && (mask >> j & 1) && (stone[i].r ==\
    \ stone[j].r || stone[i].c == stone[j].c)) {\n          return true;\n       \
    \ }\n      }\n      return false;\n    };\n    for (int m = (1 << n) - 1; m >=\
    \ 0; --m) {\n      if (dp[m] >= 0) {\n        best = std::max(best, dp[m]);\n\
    \        for (int i = 0; i < n; ++i) {\n          if ((m >> i & 1) && can(m, i))\
    \ {\n            dp[m ^ (1 << i)] = dp[m] + 1;\n          }\n        }\n     \
    \ }\n    }\n    auto r = shared_line_stone_removal(stone);\n    int mask = (1\
    \ << n) - 1;\n    for (int i : r.erase) {\n      ck((mask >> i & 1) && can(mask,\
    \ i));\n      mask ^= 1 << i;\n    }\n    int keep = 0;\n    for (int j : r.keep)\
    \ {\n      keep |= 1 << j;\n    }\n    ck(int(r.erase.size()) == best && mask\
    \ == keep);\n  }\n}\nvoid packing() {\n  for (unsigned m = 0; m < 1024; ++m) {\n\
    \    std::vector<Cell> seats;\n    for (int c = 0; c < 10; ++c) {\n      if (m\
    \ >> c & 1U) {\n        seats.push_back({0, c});\n      }\n    }\n    int best\
    \ = 0, blocks[] = {1, 3, 5};\n    for (int sub = 0; sub < 8; ++sub) {\n      unsigned\
    \ used = m;\n      bool ok = true;\n      for (int k = 0; k < 3; ++k) {\n    \
    \    if (sub >> k & 1) {\n          for (int j = 0; j < 4; ++j) {\n          \
    \  unsigned flag = 1U << (blocks[k] + j);\n            if (used & flag) {\n  \
    \            ok = false;\n            }\n            used |= flag;\n         \
    \ }\n        }\n      }\n      if (ok) {\n        best = std::max(best, std::popcount(unsigned(sub)));\n\
    \      }\n    }\n    ck(aisle_family_seat_packing(1, seats) == best);\n  }\n \
    \ for (int it = 0; it < 300; ++it) {\n    DynamicCornerSquareMultiset s;\n   \
    \ std::vector<Cell> all;\n    for (int k = 0; k < 24; ++k) {\n      Cell p{rd(6)\
    \ - 2, rd(6) - 2};\n      if (rd(4) == 0) {\n        auto i = std::find(all.begin(),\
    \ all.end(), p);\n        ck(s.erase(p) == (i != all.end()));\n        if (i !=\
    \ all.end()) {\n          all.erase(i);\n        }\n      } else {\n        s.add(p);\n\
    \        all.push_back(p);\n      }\n      Cell q{rd(6) - 2, rd(6) - 2};\n   \
    \   int count = 0;\n      for (auto a : all) {\n        for (auto b : all) {\n\
    \          for (auto c : all) {\n            if (a.r != q.r || a.c == q.c || b.c\
    \ != q.c || b.r == q.r ||\n                std::abs(a.c - q.c) != std::abs(b.r\
    \ - q.r)) {\n              continue;\n            }\n            if (c.r == b.r\
    \ && c.c == a.c) {\n              ++count;\n            }\n          }\n     \
    \   }\n      }\n      ck(s.count(q) == count);\n    }\n  }\n}\n} // namespace\n\
    int main() {\n  raster();\n  edits();\n  small();\n  packing();\n  std::cout <<\
    \ checks << \" independent grid comparisons\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SquareSumBudgetWindow.hpp
  - daily/algorithm/ValueTollFallingPath.hpp
  - daily/algorithm/ComponentBoundaryRecolor.hpp
  - daily/algorithm/ParallelDiagonalOrdering.hpp
  - daily/algorithm/UniformRowsAfterColumnFlips.hpp
  - daily/algorithm/SmoothPatchAverageFilter.hpp
  - daily/algorithm/SharedLineStoneRemoval.hpp
  - daily/algorithm/AisleFamilySeatPacking.hpp
  - daily/algorithm/AnchoredXorOrderStatistic.hpp
  - daily/algorithm/DynamicCornerSquareMultiset.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_32.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_32.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_32.cpp
- /library/tests/sequence_grid2_32.cpp.html
title: tests/sequence_grid2_32.cpp
---
