---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BrickFloorTileDistance.hpp
    title: "\u4E92\u3044\u9055\u3044\u306E\u6A2A\u9577\u30BF\u30A4\u30EB\u3067\u8FBA\
      \u3092\u6E21\u308B\u6700\u5C11\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ConnectedRedSelections.hpp
    title: "\u969C\u5BB3\u30BB\u30EB\u3092\u907F\u3051\u3066\u3061\u3087\u3046\u3069\
      K\u30BB\u30EB\u3092\u8FBA\u9023\u7D50\u306B\u9078\u3076\u65B9\u6CD5\u3092\u6570\
      \u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EarliestBingoDraw.hpp
    title: "\u30BB\u30EB\u306E\u9010\u6B21\u30DE\u30FC\u30AF\u3067\u884C\u30FB\u5217\
      \u30FB\u5BFE\u89D2\u7DDA\u304C\u521D\u3081\u3066\u5168\u9078\u629E\u3068\u306A\
      \u308B\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/ExpectedMarkedBounds.hpp
    title: "K\u30BB\u30EB\u3092\u5747\u7B49\u306B\u9078\u3076\u3068\u304D\u306E\u6700\
      \u5C0F\u5916\u63A5\u77E9\u5F62\u306E\u671F\u5F85\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/algorithm/FallingBlockLayerTimes.hpp
    title: "\u7E26\u306B\u843D\u3061\u308B\u30D6\u30ED\u30C3\u30AF\u304C\u5168\u5217\
      \u305D\u308D\u3063\u3066\u6D88\u3048\u308B\u6642\u523B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HalfTurnRowColumnOrder.hpp
    title: "\u884C\u30FB\u5217\u3092\u4E26\u3079\u66FF\u3048\u3066180\u5EA6\u56DE\u8EE2\
      \u3067\u4E00\u81F4\u3059\u308B\u6587\u5B57\u76E4\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MarkedLatticeSquares.hpp
    title: "\u50BE\u304D\u81EA\u7531\u30674\u9802\u70B9\u3059\u3079\u3066\u5370\u306E\
      \u683C\u5B50\u6B63\u65B9\u5F62\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NoRepeatMonotonePaths.hpp
    title: "\u540C\u3058\u5024\u306E\u30BB\u30EB\u3092\u4E8C\u5EA6\u8E0F\u307E\u306A\
      \u3044\u53F3\u4E0B\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeDisjointSquares.hpp
    title: "\u540C\u3058\u8FBA\u9577\u306E\u6B63\u65B9\u5F62\u30923\u500B\u91CD\u306D\
      \u305A\u9078\u3093\u3067\u5408\u8A08\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoRookReachCount.hpp
    title: "\u758E\u306A\u969C\u5BB3\u7269\u4ED8\u304D\u5DE8\u5927\u683C\u5B50\u3067\
      \u53F3\u30FB\u4E0B\u65B9\u5411\u76F4\u90322\u56DE\u4EE5\u5185\u306E\u5230\u9054\
      \u30BB\u30EB\u6570"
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
    \ daily/algorithm/FallingBlockLayerTimes.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/FallingBlockLayerTimes.hpp\"\n#include \"../daily/algorithm/BrickFloorTileDistance.hpp\"\
    \n#include \"../daily/algorithm/MarkedLatticeSquares.hpp\"\n#include \"../daily/algorithm/NoRepeatMonotonePaths.hpp\"\
    \n#include \"../daily/algorithm/EarliestBingoDraw.hpp\"\n#include \"../daily/algorithm/ConnectedRedSelections.hpp\"\
    \n#include \"../daily/algorithm/ExpectedMarkedBounds.hpp\"\n#include \"../daily/algorithm/HalfTurnRowColumnOrder.hpp\"\
    \n#include \"../daily/algorithm/TwoRookReachCount.hpp\"\n#include \"../daily/algorithm/ThreeDisjointSquares.hpp\"\
    \n#include <array>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily::board;\nnamespace {\nint ct = 0;\n\
    void ck(bool ok) {\n  ++ct;\n  if (!ok) {\n    throw std::runtime_error(\"check\
    \ \" + std::to_string(ct));\n  }\n}\nstd::mt19937 gen(412222);\nint rng(int n)\
    \ { return gen() % n; }\nconstexpr int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0,\
    \ -1};\nstd::vector<std::optional<std::int64_t>>\ngravity(int w, const std::vector<std::pair<int,\
    \ std::int64_t>> &blocks) {\n  std::vector<std::optional<std::int64_t>> ans(blocks.size());\n\
    \  std::vector<std::vector<int>> by(w, std::vector<int>(13, -1));\n  for (int\
    \ i = 0; i < (int)blocks.size(); ++i) {\n    by[blocks[i].first][blocks[i].second]\
    \ = i;\n  }\n  for (int now = 1; now <= 15; ++now) {\n    bool full = true;\n\
    \    for (auto const &col : by) {\n      full &= col[1] >= 0;\n    }\n    if (full)\
    \ {\n      for (auto &col : by) {\n        ans[col[1]] = now;\n        col[1]\
    \ = -1;\n      }\n    }\n    for (auto &col : by) {\n      for (int y = 2; y <\
    \ 13; ++y) {\n        if (col[y - 1] < 0) {\n          std::swap(col[y - 1], col[y]);\n\
    \        }\n      }\n    }\n  }\n  return ans;\n}\nint tiling(int x, int y, int\
    \ t, int u) {\n  auto tile = [](int i, int j) { return std::pair{i - ((i + j)\
    \ % 2 + 2) % 2, j}; };\n  auto s = tile(x, y), target = tile(t, u);\n  std::set<std::pair<int,\
    \ int>> vis{s};\n  std::vector<std::pair<int, int>> layer{s};\n  for (int d =\
    \ 0;; ++d) {\n    if (vis.contains(target)) {\n      return d;\n    }\n    std::vector<std::pair<int,\
    \ int>> next;\n    for (auto [i, j] : layer) {\n      for (int b : {0, 1}) {\n\
    \        for (int e = 0; e < 4; ++e) {\n          auto c = tile(i + b + dc[e],\
    \ j + dr[e]);\n          if (vis.insert(c).second) {\n            next.push_back(c);\n\
    \          }\n        }\n      }\n    }\n    layer.swap(next);\n  }\n}\nint squares(const\
    \ Bits &g) {\n  std::vector<Cell> p;\n  for (int i = 0; i < (int)g.size(); ++i)\
    \ {\n    for (int j = 0; j < (int)g[i].size(); ++j) {\n      if (g[i][j] == '1')\
    \ {\n        p.push_back({i, j});\n      }\n    }\n  }\n  int ans = 0;\n  for\
    \ (int a = 0; a < (int)p.size(); ++a) {\n    for (int b = 0; b < a; ++b) {\n \
    \     for (int c = 0; c < b; ++c) {\n        for (int d = 0; d < c; ++d) {\n \
    \         std::vector<int> ds;\n          std::array<int, 4> idx{a, b, c, d};\n\
    \          for (int j = 0; j < 4; ++j) {\n            for (int k = 0; k < j; ++k)\
    \ {\n              auto A = p[idx[j]], B = p[idx[k]];\n              auto r =\
    \ A.r - B.r, x = A.c - B.c;\n              ds.push_back(r * r + x * x);\n    \
    \        }\n          }\n          std::sort(ds.begin(), ds.end());\n        \
    \  ans += ds[0] == ds[3] && ds[4] == ds[5] && ds[4] == 2 * ds[0];\n        }\n\
    \      }\n    }\n  }\n  return ans;\n}\nint paths(const Matrix &a) {\n  int h\
    \ = a.size(), w = a[0].size();\n  std::string moves(h - 1, 'D');\n  moves += std::string(w\
    \ - 1, 'R');\n  int ans = 0;\n  do {\n    int r = 0, c = 0;\n    std::set<int>\
    \ seen{a[0][0]};\n    for (char d : moves) {\n      r += d == 'D';\n      c +=\
    \ d == 'R';\n      seen.insert(a[r][c]);\n    }\n    ans += static_cast<int>(seen.size())\
    \ == h + w - 1;\n  } while (std::next_permutation(moves.begin(), moves.end()));\n\
    \  return ans;\n}\nstd::optional<BingoDraw> bingo(int n, const std::vector<Cell>\
    \ &ds) {\n  Bits g(n, std::string(n, '0'));\n  for (std::size_t i = 0; i < ds.size();\
    \ ++i) {\n    g[ds[i].r][ds[i].c] = '1';\n    BingoDraw out{i + 1, {}};\n    for\
    \ (int k = 0; k < n; ++k) {\n      bool row = true;\n      for (int c = 0; c <\
    \ n; ++c) {\n        row &= g[k][c] == '1';\n      }\n      if (row) {\n     \
    \   out.lines.emplace_back('R', k);\n      }\n    }\n    for (int k = 0; k < n;\
    \ ++k) {\n      bool col = true;\n      for (int r = 0; r < n; ++r) {\n      \
    \  col &= g[r][k] == '1';\n      }\n      if (col) {\n        out.lines.emplace_back('C',\
    \ k);\n      }\n    }\n    bool d = true, b = true;\n    for (int j = 0; j < n;\
    \ ++j) {\n      d &= g[j][j] == '1';\n      b &= g[j][n - 1 - j] == '1';\n   \
    \ }\n    if (d) {\n      out.lines.emplace_back('D', 0);\n    }\n    if (b) {\n\
    \      out.lines.emplace_back('A', 0);\n    }\n    if (!out.lines.empty()) {\n\
    \      return out;\n    }\n  }\n  return std::nullopt;\n}\nbool connected(int\
    \ mask, int h, int w) {\n  int start = std::countr_zero(static_cast<unsigned>(mask)),\
    \ seen = 1 << start;\n  for (;;) {\n    int next = seen;\n    for (int i = 0;\
    \ i < h * w; ++i) {\n      if (seen >> i & 1) {\n        for (int j = 0; j < h\
    \ * w; ++j) {\n          if ((mask >> j & 1) && std::abs(i / w - j / w) + std::abs(i\
    \ % w - j % w) == 1) {\n            next |= 1 << j;\n          }\n        }\n\
    \      }\n    }\n    if (next == seen) {\n      return seen == mask;\n    }\n\
    \    seen = next;\n  }\n}\nbool sym(const Bits &a, const std::vector<int> &rr,\
    \ const std::vector<int> &cc) {\n  int h = rr.size(), w = cc.size();\n  for (int\
    \ r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[rr[r]][cc[c]]\
    \ != a[rr[h - 1 - r]][cc[w - 1 - c]]) {\n        return false;\n      }\n    }\n\
    \  }\n  return true;\n}\nbool sym_brute(const Bits &a) {\n  std::vector<int> rr(a.size()),\
    \ cc(a[0].size());\n  std::iota(rr.begin(), rr.end(), 0);\n  std::iota(cc.begin(),\
    \ cc.end(), 0);\n  do {\n    do {\n      if (sym(a, rr, cc)) {\n        return\
    \ true;\n      }\n    } while (std::next_permutation(cc.begin(), cc.end()));\n\
    \  } while (std::next_permutation(rr.begin(), rr.end()));\n  return false;\n}\n\
    int rooks(int h, int w, const std::vector<Cell> &blocked) {\n  std::set<std::pair<int,\
    \ int>> walls, vis{{0, 0}};\n  for (auto p : blocked) {\n    walls.emplace(p.r,\
    \ p.c);\n  }\n  for (int move = 0; move < 2; ++move) {\n    auto prev = vis;\n\
    \    for (auto [i, j] : prev) {\n      for (int r = i + 1; r < h && !walls.contains({r,\
    \ j}); ++r) {\n        vis.emplace(r, j);\n      }\n      for (int c = j + 1;\
    \ c < w && !walls.contains({i, c}); ++c) {\n        vis.emplace(i, c);\n     \
    \ }\n    }\n  }\n  return vis.size();\n}\nstd::optional<long long> best3(const\
    \ Matrix &a, int k) {\n  int h = a.size(), w = a[0].size();\n  std::vector<std::pair<std::uint64_t,\
    \ long long>> choices;\n  for (int r = 0; r <= h - k; ++r) {\n    for (int c =\
    \ 0; c <= w - k; ++c) {\n      std::uint64_t mask = 0;\n      long long v = 0;\n\
    \      for (int y = 0; y < k; ++y) {\n        for (int x = 0; x < k; ++x) {\n\
    \          mask |= std::uint64_t(1) << ((r + y) * w + c + x);\n          v +=\
    \ a[r + y][c + x];\n        }\n      }\n      choices.push_back({mask, v});\n\
    \    }\n  }\n  std::optional<long long> ans;\n  for (int i = 0; i < (int)choices.size();\
    \ ++i) {\n    for (int j = 0; j < i; ++j) {\n      for (int t = 0; t < j; ++t)\
    \ {\n        auto [a, x] = choices[i];\n        auto [b, y] = choices[j];\n  \
    \      auto [c, z] = choices[t];\n        if (!(a & b) && !(a & c) && !(b & c))\
    \ {\n          if (!ans || x + y + z > *ans) {\n            ans = x + y + z;\n\
    \          }\n        }\n      }\n    }\n  }\n  return ans;\n}\n} // namespace\n\
    int main() {\n  for (int t = 0; t < 800; ++t) {\n    int w = 1 + rng(5);\n   \
    \ std::vector<std::pair<int, std::int64_t>> b;\n    for (int c = 0; c < w; ++c)\
    \ {\n      for (int y = 1; y <= 10; ++y) {\n        if (rng(4) == 0) {\n     \
    \     b.emplace_back(c, y);\n        }\n      }\n    }\n    std::shuffle(b.begin(),\
    \ b.end(), gen);\n    ck(gravity(w, b) == falling_block_layer_times(w, b));\n\
    \  }\n  for (int y = -3; y <= 3; ++y) {\n    for (int x = -3; x <= 3; ++x) {\n\
    \      for (int v = -3; v <= 3; ++v) {\n        for (int u = -3; u <= 3; ++u)\
    \ {\n          ck(brick_floor_tile_distance(x, y, u, v) == tiling(x, y, u, v));\n\
    \        }\n      }\n    }\n  }\n  for (int h = 1; h <= 3; ++h) {\n    for (int\
    \ w = 1; w <= 3; ++w) {\n      for (int m = 0; m < (1 << (h * w)); ++m) {\n  \
    \      Bits b(h, std::string(w, '0'));\n        for (int i = 0; i < h * w; ++i)\
    \ {\n          b[i / w][i % w] += m >> i & 1;\n        }\n        ck(marked_lattice_squares(b)\
    \ == squares(b));\n        std::vector<int> count(9);\n        for (int sub =\
    \ m; sub; sub = (sub - 1) & m) {\n          int k = std::popcount(static_cast<unsigned>(sub));\n\
    \          if (k <= 8 && connected(sub, h, w)) {\n            ++count[k];\n  \
    \        }\n        }\n        for (int k = 1; k <= std::min(8, h * w); ++k) {\n\
    \          ck(connected_red_selections(b, k) == static_cast<std::size_t>(count[k]));\n\
    \        }\n      }\n    }\n  }\n  for (int i = 0; i < 450; ++i) {\n    int h\
    \ = 1 + rng(5), w = 1 + rng(5);\n    Matrix a(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        x = rng(10);\n\
    \      }\n    }\n    ck(no_repeat_monotone_paths(a) == paths(a));\n  }\n  for\
    \ (int it = 0; it < 700; ++it) {\n    int n = 1 + rng(6);\n    std::vector<Cell>\
    \ v;\n    for (int i = rng(3 * n * n); i; --i) {\n      v.push_back({rng(n), rng(n)});\n\
    \    }\n    auto x = bingo(n, v), y = earliest_bingo_draw(n, v);\n    ck(x.has_value()\
    \ == y.has_value());\n    if (x) {\n      ck(x->turn == y->turn && x->lines ==\
    \ y->lines);\n    }\n  }\n  for (int h = 1; h <= 3; ++h) {\n    for (int w = 1;\
    \ w <= 4; ++w) {\n      std::vector<std::int64_t> sum(h * w + 1), cnt(h * w +\
    \ 1);\n      for (int m = 1; m < (1 << (h * w)); ++m) {\n        int t = h, b\
    \ = -1, l = w, r = -1;\n        for (int i = 0; i < h * w; ++i) {\n          if\
    \ (m >> i & 1) {\n            t = std::min(t, i / w);\n            b = std::max(b,\
    \ i / w);\n            l = std::min(l, i % w);\n            r = std::max(r, i\
    \ % w);\n          }\n        }\n        int k = std::popcount(static_cast<unsigned>(m));\n\
    \        sum[k] += (b - t + 1) * (r - l + 1);\n        ++cnt[k];\n      }\n  \
    \    for (int k = 1; k <= h * w; ++k) {\n        ck(cnt[k] * expected_marked_bounds(h,\
    \ w, k) % 998244353 == sum[k] % 998244353);\n      }\n    }\n  }\n  for (int t\
    \ = 0; t < 700; ++t) {\n    int h = 1 + rng(4), w = 1 + rng(4);\n    Bits a(h,\
    \ std::string(w, 'a'));\n    for (auto &row : a) {\n      for (auto &x : row)\
    \ {\n        x += rng(3);\n      }\n    }\n    auto found = half_turn_row_column_order(a);\n\
    \    ck(found.has_value() == sym_brute(a));\n    if (found) {\n      auto [rr,\
    \ cc] = *found;\n      ck(sym(a, rr, cc));\n      std::sort(rr.begin(), rr.end());\n\
    \      std::sort(cc.begin(), cc.end());\n      ck(std::unique(rr.begin(), rr.end())\
    \ == rr.end() &&\n         std::unique(cc.begin(), cc.end()) == cc.end());\n \
    \   }\n  }\n  for (int m = 0; m < 1 << 11; ++m) {\n    std::vector<Cell> wall;\n\
    \    for (int v = 1; v < 12; ++v) {\n      if (m >> (v - 1) & 1) {\n        wall.push_back({v\
    \ / 4, v % 4});\n      }\n    }\n    ck(two_rook_reach_count(3, 4, wall) == rooks(3,\
    \ 4, wall));\n  }\n  for (int t = 0; t < 900; ++t) {\n    int h = 1 + rng(6),\
    \ w = 1 + rng(6), k = 1 + rng(4);\n    Matrix a(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &row : a) {\n      for (auto &v : row) {\n        v = rng(31) -\
    \ 15;\n      }\n    }\n    auto x = best3(a, k);\n    auto y = three_disjoint_squares(a,\
    \ k);\n    ck(x.has_value() == y.has_value());\n    if (y) {\n      ck(*x == y->sum);\n\
    \      std::set<std::pair<int, int>> occupied;\n      long long sum = 0;\n   \
    \   for (auto p : y->corners) {\n        ck(p.r >= 0 && p.c >= 0 && p.r + k <=\
    \ h && p.c + k <= w);\n        for (int i = 0; i < k; ++i) {\n          for (int\
    \ j = 0; j < k; ++j) {\n            ck(occupied.emplace(p.r + i, p.c + j).second);\n\
    \            sum += a[p.r + i][p.c + j];\n          }\n        }\n      }\n  \
    \    ck(y->sum == sum);\n    }\n  }\n  std::cout << ct << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/FallingBlockLayerTimes.hpp
  - daily/algorithm/BrickFloorTileDistance.hpp
  - daily/algorithm/MarkedLatticeSquares.hpp
  - daily/algorithm/NoRepeatMonotonePaths.hpp
  - daily/algorithm/EarliestBingoDraw.hpp
  - daily/algorithm/ConnectedRedSelections.hpp
  - daily/algorithm/ExpectedMarkedBounds.hpp
  - daily/algorithm/HalfTurnRowColumnOrder.hpp
  - daily/algorithm/TwoRookReachCount.hpp
  - daily/algorithm/ThreeDisjointSquares.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_12.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_12.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_12.cpp
- /library/tests/sequence_grid2_12.cpp.html
title: tests/sequence_grid2_12.cpp
---
