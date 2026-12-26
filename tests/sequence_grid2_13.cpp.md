---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllIncreasingGridWalks.hpp
    title: "4\u8FD1\u508D\u3092\u72ED\u7FA9\u5897\u52A0\u3067\u9032\u3080\u4EFB\u610F\
      \u59CB\u7D42\u70B9\u306E\u5168\u7D4C\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/CandyCrossTotals.hpp
    title: "\u884C\u3068\u5217\u306E\u548C\u96C6\u5408\u306B\u3061\u3087\u3046\u3069\
      K\u500B\u306E\u98F4\u304C\u3042\u308B\u4EA4\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ClearDiamondCenters.hpp
    title: "\u969C\u5BB3\u3092\u542B\u307E\u305A\u76E4\u306B\u53CE\u307E\u308B\u83F1\
      \u5F62\u306E\u4E2D\u5FC3\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LadderRowConfigurations.hpp
    title: "\u96A3\u308A\u5408\u3046\u6A2A\u68D2\u3092\u7F6E\u304B\u306A\u3044\u3042\
      \u307F\u3060\u304F\u3058\u306E\u5230\u7740\u5217\u5225\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MainStreetGridFare.hpp
    title: "\u4E00\u5B9A\u9593\u9694\u306E\u5927\u901A\u308A\u3060\u3051\u5B89\u3044\
      \u7121\u9650\u683C\u5B50\u306E\u6700\u5C11\u904B\u8CC3"
  - icon: ':warning:'
    path: daily/algorithm/MitmGridXorPaths.hpp
    title: "\u7D4C\u8DEF\u5168\u4F53\u306EXOR\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\
      \u53F3\u4E0B\u6B69\u884C\u3092\u534A\u5206\u305A\u3064\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicInkRectangle.hpp
    title: "\u7121\u9650\u306B\u53CD\u5FA9\u3059\u308B\u4E8C\u5024\u30BF\u30A4\u30EB\
      \u306E\u6307\u5B9A\u77E9\u5F62\u306B\u3042\u308B\u30A4\u30F3\u30AF\u7DCF\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/RookStoneCut.hpp
    title: "\u540C\u884C\u30FB\u540C\u5217\u3078\u8DF3\u3079\u308B\u8DB3\u5834\u304B\
      \u3089\u6700\u5C11\u4F55\u500B\u3092\u5916\u305B\u3070\u4E8C\u5730\u70B9\u3092\
      \u5206\u96E2\u3067\u304D\u308B\u304B"
  - icon: ':warning:'
    path: daily/algorithm/SmallTatamiCount.hpp
    title: "1\u7573\u3068\u534A\u7573\u306E\u679A\u6570\u3092\u6307\u5B9A\u3057\u3066\
      \u6577\u304D\u8A70\u3081\u308B\u65B9\u6CD5\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SparseThreeWindowHistogram.hpp
    title: "\u758E\u306A\u9ED2\u30BB\u30EB\u76E4\u30673\xD73\u7A93\u4E2D\u306E\u9ED2\
      \u30BB\u30EB\u6570\u5206\u5E03\u3092\u6C42\u3081\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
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
    \ daily/algorithm/PeriodicInkRectangle.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/PeriodicInkRectangle.hpp\"\n#include \"../daily/algorithm/CandyCrossTotals.hpp\"\
    \n#include \"../daily/algorithm/SparseThreeWindowHistogram.hpp\"\n#include \"\
    ../daily/algorithm/MainStreetGridFare.hpp\"\n#include \"../daily/algorithm/MitmGridXorPaths.hpp\"\
    \n#include \"../daily/algorithm/SmallTatamiCount.hpp\"\n#include \"../daily/algorithm/ClearDiamondCenters.hpp\"\
    \n#include \"../daily/algorithm/AllIncreasingGridWalks.hpp\"\n#include \"../daily/algorithm/LadderRowConfigurations.hpp\"\
    \n#include \"../daily/algorithm/RookStoneCut.hpp\"\n#include <array>\n#include\
    \ <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily::board;\n\
    namespace {\nint checks = 0;\nvoid ck(bool b) {\n  ++checks;\n  if (!b) {\n  \
    \  throw std::runtime_error(\"check \" + std::to_string(checks));\n  }\n}\nstd::mt19937\
    \ gen(1527349);\nint rnd(int m) { return gen() % m; }\nconstexpr int dy[] = {-1,\
    \ 0, 1, 0}, dx[] = {0, 1, 0, -1};\nint fare(int period, int fee, int x, int y,\
    \ int tx, int ty) {\n  constexpr int len = 21;\n  int n = len * len;\n  std::vector<int>\
    \ dist(n, 999999);\n  using E = std::pair<int, int>;\n  std::priority_queue<E,\
    \ std::vector<E>, std::greater<E>> pq;\n  dist[y * len + x] = 0;\n  pq.emplace(0,\
    \ y * len + x);\n  while (!pq.empty()) {\n    auto [d, v] = pq.top();\n    pq.pop();\n\
    \    if (d != dist[v]) {\n      continue;\n    }\n    if (v == ty * len + tx)\
    \ {\n      return d;\n    }\n    for (int k = 0; k < 4; ++k) {\n      int r =\
    \ v / len + dy[k], c = v % len + dx[k];\n      if (r < 0 || r >= len || c < 0\
    \ || c >= len) {\n        continue;\n      }\n      int cost = (dy[k] ? c % period\
    \ : r % period) ? fee : 1, u = r * len + c;\n      if (dist[u] > d + cost) {\n\
    \        dist[u] = d + cost;\n        pq.emplace(d + cost, u);\n      }\n    }\n\
    \  }\n  throw std::logic_error(\"grid disconnected\");\n}\nstd::uint64_t tatami(int\
    \ h, int w, int cnt) {\n  std::vector<unsigned> e;\n  for (int r = 0; r < h; ++r)\
    \ {\n    for (int c = 0; c < w; ++c) {\n      int i = r * w + c;\n      if (c\
    \ + 1 < w) {\n        e.push_back(3u << i);\n      }\n      if (r + 1 < h) {\n\
    \        e.push_back((1u << i) | (1u << (i + w)));\n      }\n    }\n  }\n  auto\
    \ f = [&](auto &&self, int at, unsigned used, int left) -> std::uint64_t {\n \
    \   if (!left) {\n      return 1;\n    }\n    if ((int)e.size() - at < left) {\n\
    \      return 0;\n    }\n    std::uint64_t v = 0;\n    for (int j = at; j < (int)e.size();\
    \ ++j) {\n      if (!(used & e[j])) {\n        v += self(self, j + 1, used | e[j],\
    \ left - 1);\n      }\n    }\n    return v;\n  };\n  return f(f, 0, 0, cnt);\n\
    }\nbool reachable(const Bits &g) {\n  int h = g.size(), w = g[0].size();\n  std::vector<int>\
    \ q;\n  std::set<int> vis;\n  for (int i = 0; i < h * w; ++i) {\n    if (g[i /\
    \ w][i % w] == 'S') {\n      q.push_back(i);\n      vis.insert(i);\n    }\n  }\n\
    \  for (std::size_t t = 0; t < q.size(); ++t) {\n    int p = q[t];\n    if (g[p\
    \ / w][p % w] == 'T') {\n      return true;\n    }\n    for (int i = 0; i < h\
    \ * w; ++i) {\n      if ((p / w == i / w || p % w == i % w) && g[i / w][i % w]\
    \ != '.' && vis.insert(i).second) {\n        q.push_back(i);\n      }\n    }\n\
    \  }\n  return false;\n}\nstd::optional<int> mincut(const Bits &g) {\n  int h\
    \ = g.size(), w = g[0].size();\n  std::vector<int> ordinary;\n  for (int i = 0;\
    \ i < h * w; ++i) {\n    if (g[i / w][i % w] == 'o') {\n      ordinary.push_back(i);\n\
    \    }\n  }\n  std::optional<int> best;\n  for (unsigned m = 0; m < (1u << ordinary.size());\
    \ ++m) {\n    int z = std::popcount(m);\n    if (best && *best <= z) {\n     \
    \ continue;\n    }\n    Bits b = g;\n    for (int i = 0; i < (int)ordinary.size();\
    \ ++i) {\n      if (m >> i & 1) {\n        b[ordinary[i] / w][ordinary[i] % w]\
    \ = '.';\n      }\n    }\n    if (!reachable(b)) {\n      best = z;\n    }\n \
    \ }\n  return best;\n}\n} // namespace\nint main() {\n  for (int it = 0; it <\
    \ 600; ++it) {\n    int h = 1 + rnd(5), w = 1 + rnd(5);\n    Bits g(h, std::string(w,\
    \ '0'));\n    std::vector<Cell> marks;\n    for (int r = 0; r < h; ++r) {\n  \
    \    for (int c = 0; c < w; ++c) {\n        if (rnd(3) == 0) {\n          g[r][c]\
    \ = '1';\n          marks.push_back({r, c});\n        }\n      }\n    }\n    PeriodicInkRectangle\
    \ p(g);\n    for (int k = 0; k < 9; ++k) {\n      int a = rnd(15), b = rnd(15),\
    \ u = a + rnd(15), v = b + rnd(15), sum = 0;\n      for (int i = a; i < u; ++i)\
    \ {\n        for (int j = b; j < v; ++j) {\n          sum += g[i % h][j % w] ==\
    \ '1';\n        }\n      }\n      ck(p.count(a, b, u, v) == sum);\n    }\n   \
    \ std::vector<int> freq(h + w + 1);\n    for (int i = 0; i < h; ++i) {\n     \
    \ for (int j = 0; j < w; ++j) {\n        int hit = 0;\n        for (auto m : marks)\
    \ {\n          hit += i == m.r || j == m.c;\n        }\n        ++freq[hit];\n\
    \      }\n    }\n    for (int k = 0; k <= h + w; ++k) {\n      ck(candy_cross_totals(h,\
    \ w, marks, k) == freq[k]);\n    }\n    std::array<std::int64_t, 10> occ{};\n\
    \    for (int i = 0; i + 2 < h; ++i) {\n      for (int j = 0; j + 2 < w; ++j)\
    \ {\n        int hit = 0;\n        for (auto m : marks) {\n          hit += m.r\
    \ >= i && m.c >= j && m.r < i + 3 && m.c < j + 3;\n        }\n        ++occ[hit];\n\
    \      }\n    }\n    ck(occ == sparse_three_window_histogram(h, w, marks));\n\
    \    for (int d = 0; d < 4; ++d) {\n      std::vector<Cell> cells;\n      for\
    \ (int i = 0; i < h; ++i) {\n        for (int j = 0; j < w; ++j) {\n         \
    \ bool ok = true;\n          for (int r = i - d; r <= i + d; ++r) {\n        \
    \    for (int c = j - d; c <= j + d; ++c) {\n              if (std::abs(r - i)\
    \ + std::abs(c - j) <= d &&\n                  (r < 0 || r >= h || c < 0 || c\
    \ >= w || g[r][c] == '0')) {\n                ok = false;\n              }\n \
    \           }\n          }\n          if (ok) {\n            cells.push_back({i,\
    \ j});\n          }\n        }\n      }\n      ck(clear_diamond_centers(g, d)\
    \ == cells);\n    }\n  }\n  for (int t = 0; t < 1800; ++t) {\n    int b = 1 +\
    \ rnd(7), k = 1 + rnd(9), x = rnd(11), y = rnd(11), u = rnd(11), v = rnd(11);\n\
    \    ck(main_street_grid_fare(b, k, x, y, u, v) == fare(b, k, x, y, u, v));\n\
    \  }\n  for (int it = 0; it < 500; ++it) {\n    int h = 1 + rnd(5), w = 1 + rnd(5);\n\
    \    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a) {\n \
    \     for (auto &c : row) {\n        c = rnd(10) - 4;\n      }\n    }\n    std::map<std::uint32_t,\
    \ std::uint64_t> xs;\n    std::string moves(h - 1, 'D');\n    moves += std::string(w\
    \ - 1, 'R');\n    do {\n      int r = 0, c = 0;\n      auto x = static_cast<std::uint32_t>(a[r][c]);\n\
    \      for (char d : moves) {\n        r += d == 'D';\n        c += d == 'R';\n\
    \        x ^= static_cast<std::uint32_t>(a[r][c]);\n      }\n      ++xs[x];\n\
    \    } while (std::next_permutation(moves.begin(), moves.end()));\n    for (auto\
    \ [k, n] : xs) {\n      ck(mitm_grid_xor_paths(a, k) == n);\n    }\n    ck(mitm_grid_xor_paths(a,\
    \ 0x77659811u) == 0);\n    std::vector<std::uint64_t> end(h * w);\n    auto inc\
    \ = [&](auto &&self, int p) -> void {\n      ++end[p];\n      for (int d = 0;\
    \ d < 4; ++d) {\n        int y = p / w + dy[d], x = p % w + dx[d];\n        if\
    \ (y >= 0 && x >= 0 && y < h && x < w && a[y][x] > a[p / w][p % w]) {\n      \
    \    self(self, y * w + x);\n        }\n      }\n    };\n    for (int i = 0; i\
    \ < h * w; ++i) {\n      inc(inc, i);\n    }\n    for (unsigned mod : {1u, 13u,\
    \ 2000u, 4294967295u}) {\n      auto z = all_increasing_grid_walks(a, mod);\n\
    \      std::uint64_t sum = 0;\n      for (int i = 0; i < h * w; ++i) {\n     \
    \   ck(z.ending[i / w][i % w] == end[i] % mod);\n        sum += end[i];\n    \
    \  }\n      ck(z.total == sum % mod);\n    }\n  }\n  for (int h = 1; h <= 4; ++h)\
    \ {\n    for (int w = 1; w <= 4; ++w) {\n      for (int a = 0; a <= h * w / 2;\
    \ ++a) {\n        ck(small_tatami_count(h, w, a, h * w - 2 * a) == tatami(h, w,\
    \ a));\n      }\n      ck(small_tatami_count(h, w, 10, 0) == 0);\n    }\n  }\n\
    \  for (int h = 0; h <= 4; ++h) {\n    for (int w = 1; w <= 5; ++w) {\n      for\
    \ (int start = 0; start < w; ++start) {\n        std::vector<unsigned> freq(w);\n\
    \        auto rec = [&](auto &&self, int row, int pos) -> void {\n          if\
    \ (row == h) {\n            ++freq[pos];\n            return;\n          }\n \
    \         for (int m = 0; m < 1 << (w - 1); ++m) {\n            if (m & (m <<\
    \ 1)) {\n              continue;\n            }\n            int p = pos;\n  \
    \          for (int j = 0; j < w - 1; ++j) {\n              if (m >> j & 1) {\n\
    \                if (j == pos) {\n                  p = pos + 1;\n           \
    \     }\n                if (j + 1 == pos) {\n                  p = pos - 1;\n\
    \                }\n              }\n            }\n            self(self, row\
    \ + 1, p);\n          }\n        };\n        rec(rec, 0, start);\n        for\
    \ (auto mod : {1u, 13u, 1000000007u}) {\n          auto v = freq;\n          for\
    \ (auto &u : v) {\n            u %= mod;\n          }\n          ck(ladder_row_configurations(h,\
    \ w, start, mod) == v);\n        }\n      }\n    }\n  }\n  for (int t = 0; t <\
    \ 450; ++t) {\n    int h = 2 + rnd(2), w = 2 + rnd(2);\n    Bits g(h, std::string(w,\
    \ '.'));\n    for (auto &row : g) {\n      for (auto &c : row) {\n        c =\
    \ rnd(2) ? '.' : 'o';\n      }\n    }\n    int a = rnd(h * w), b = rnd(h * w -\
    \ 1);\n    b += b >= a;\n    g[a / w][a % w] = 'S';\n    g[b / w][b % w] = 'T';\n\
    \    auto x = mincut(g);\n    auto got = rook_stone_cut(g);\n    ck(x.has_value()\
    \ == got.has_value());\n    if (got) {\n      ck((int)got->size() == *x);\n  \
    \    for (auto p : *got) {\n        ck(g[p.r][p.c] == 'o');\n        g[p.r][p.c]\
    \ = '.';\n      }\n      ck(!reachable(g));\n    }\n  }\n  std::cout << checks\
    \ << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PeriodicInkRectangle.hpp
  - daily/algorithm/CandyCrossTotals.hpp
  - daily/algorithm/SparseThreeWindowHistogram.hpp
  - daily/algorithm/MainStreetGridFare.hpp
  - daily/algorithm/MitmGridXorPaths.hpp
  - daily/algorithm/SmallTatamiCount.hpp
  - daily/algorithm/ClearDiamondCenters.hpp
  - daily/algorithm/AllIncreasingGridWalks.hpp
  - daily/algorithm/LadderRowConfigurations.hpp
  - daily/algorithm/RookStoneCut.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_13.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_13.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_13.cpp
- /library/tests/sequence_grid2_13.cpp.html
title: tests/sequence_grid2_13.cpp
---
