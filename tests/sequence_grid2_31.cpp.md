---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BijectiveTorusBelts.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u683C\u5B50\u306E\u65B9\u5411\u4ED8\u304D\u4E00\
      \u6589\u79FB\u52D5\u3092\u5168\u5358\u5C04\u306B\u3059\u308B\u5411\u304D\u5272\
      \u5F53"
  - icon: ':warning:'
    path: daily/algorithm/ChessCapturePairs.hpp
    title: "\u6DF7\u5728\u3059\u308B\u99D2\u306E\u914D\u7F6E\u304B\u3089\u4E00\u624B\
      \u3067\u6355\u7372\u3067\u304D\u308B\u6709\u5411\u5BFE\u3092\u5217\u6319\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/DiamondSymmetryPadding.hpp
    title: "\u65E2\u5B58\u30E9\u30D9\u30EB\u914D\u7F6E\u3092\u4FDD\u5B58\u3059\u308B\
      \u4E0A\u4E0B\u30FB\u5DE6\u53F3\u5BFE\u79F0\u83F1\u5F62\u3078\u306E\u6700\u5C11\
      \u30BB\u30EB\u8FFD\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/LatticeCentroidTriples.hpp
    title: "\u91CD\u5FC3\u304C\u683C\u5B50\u70B9\u306B\u306A\u308B\u4E09\u70B9\u306E\
      \u9078\u3073\u65B9"
  - icon: ':warning:'
    path: daily/algorithm/MutableLandComponentCounts.hpp
    title: "\u30BB\u30EB\u8A2D\u5B9A\u306E\u6642\u7CFB\u5217\u306B\u5BFE\u3059\u308B\
      \u9678\u5730\u9023\u7D50\u6210\u5206\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NoCrowdedTriplesSeating.hpp
    title: "\u7E26\u6A2A\u306E\u9023\u7D9A3\u30BB\u30EB\u3092\u540C\u6642\u9078\u629E\
      \u3057\u306A\u3044\u6700\u5927\u70B9\u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/NonqueenHamiltonJumps.hpp
    title: "\u540C\u884C\u30FB\u540C\u5217\u30FB\u540C\u5BFE\u89D2\u7DDA\u3092\u907F\
      \u3051\u308B\u5B8C\u5168\u683C\u5B50\u306E\u30CF\u30DF\u30EB\u30C8\u30F3\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RevisitCaptureExpectation.hpp
    title: "\u518D\u8A2A\u554F\u53EF\u80FD\u306A\u9802\u70B9\u5225\u72EC\u7ACB\u6210\
      \u529F\u8A66\u884C\u306E\u671F\u5F85\u6210\u529F\u9802\u70B9\u6570\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/TrapPotionExitEnergy.hpp
    title: "\u521D\u56DE\u3060\u3051\u9802\u70B9\u91CD\u307F\u3092\u52A0\u7B97\u3059\
      \u308B\u975E\u8CA0\u6B8B\u91CF\u5236\u7D04\u4ED8\u304D\u7D4C\u8DEF\u306E\u6700\
      \u5927\u7D42\u7AEF\u5024"
  - icon: ':warning:'
    path: daily/algorithm/WindowMaximumRaster.hpp
    title: "\u56FA\u5B9A\u30B5\u30A4\u30BA\u77E9\u5F62\u306E\u4E8C\u6B21\u5143\u30B9\
      \u30E9\u30A4\u30C9\u6700\u5927\u5024"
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
    \ daily/algorithm/LatticeCentroidTriples.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/LatticeCentroidTriples.hpp\"\n#include \"../daily/algorithm/TrapPotionExitEnergy.hpp\"\
    \n#include \"../daily/algorithm/MutableLandComponentCounts.hpp\"\n#include \"\
    ../daily/algorithm/DiamondSymmetryPadding.hpp\"\n#include \"../daily/algorithm/WindowMaximumRaster.hpp\"\
    \n#include \"../daily/algorithm/BijectiveTorusBelts.hpp\"\n#include \"../daily/algorithm/RevisitCaptureExpectation.hpp\"\
    \n#include \"../daily/algorithm/NonqueenHamiltonJumps.hpp\"\n#include \"../daily/algorithm/ChessCapturePairs.hpp\"\
    \n#include \"../daily/algorithm/NoCrowdedTriplesSeating.hpp\"\n#include <cmath>\n\
    #include <tuple>\n#include <iostream>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid ck(bool b)\
    \ {\n  if (!b) {\n    throw std::logic_error(\"case \" + std::to_string(checks));\n\
    \  }\n  ++checks;\n}\nstd::mt19937 rng(31123);\nint rd(int n) { return rng() %\
    \ n; }\nvoid sums() {\n  for (int it = 0; it < 2000; ++it) {\n    int n = rd(16);\n\
    \    std::vector<Cell> p(n);\n    for (auto &q : p) {\n      q = {rd(19) - 9,\
    \ rd(19) - 9};\n    }\n    int count = 0;\n    for (int i = 0; i < n; ++i) {\n\
    \      for (int j = i + 1; j < n; ++j) {\n        for (int k = j + 1; k < n; ++k)\
    \ {\n          count += ((p[i].r + p[j].r + p[k].r) % 3 == 0 && (p[i].c + p[j].c\
    \ + p[k].c) % 3 == 0);\n        }\n      }\n    }\n    ck(lattice_centroid_triples(p)\
    \ == count);\n  }\n  for (int it = 0; it < 700; ++it) {\n    int h = 1 + rd(8),\
    \ w = 1 + rd(8), H = 1 + rd(h), W = 1 + rd(w);\n    Matrix a(h, std::vector<int>(w));\n\
    \    for (auto &r : a) {\n      for (int &v : r) {\n        v = rd(100) - 50;\n\
    \      }\n    }\n    auto z = window_maximum_raster(a, H, W);\n    std::int64_t\
    \ sum = 0;\n    for (int r = 0; r + H <= h; ++r) {\n      for (int c = 0; c +\
    \ W <= w; ++c) {\n        int top = INT32_MIN;\n        for (int y = r; y < r\
    \ + H; ++y) {\n          for (int x = c; x < c + W; ++x) {\n            top =\
    \ std::max(top, a[y][x]);\n          }\n        }\n        sum += top;\n     \
    \   ck(z.values[r][c] == top);\n      }\n    }\n    ck(z.sum == sum);\n  }\n}\n\
    void reach() {\n  for (int it = 0; it < 2000; ++it) {\n    int h = 2 + rd(2),\
    \ w = 2, n = h * w;\n    Matrix a(h, std::vector<int>(w));\n    for (int i = 1;\
    \ i < n - 1; ++i) {\n      int z = rd(5);\n      a[i / w][i % w] = z == 0 ? -100000\
    \ : z == 1 ? -1 - rd(5) : rd(5);\n    }\n    int E = rd(9);\n    std::queue<std::pair<int,\
    \ unsigned>> q;\n    q.emplace(0, 1);\n    std::set<std::pair<int, unsigned>>\
    \ vis{{0, 1}};\n    std::int64_t best = -1;\n    while (!q.empty()) {\n      auto\
    \ [i, seen] = q.front();\n      q.pop();\n      int e = E;\n      for (int j =\
    \ 0; j < n; ++j) {\n        if (seen >> j & 1U) {\n          e += a[j / w][j %\
    \ w];\n        }\n      }\n      if (i == n - 1) {\n        best = std::max<std::int64_t>(best,\
    \ e);\n      }\n      for (int j = 0; j < n; ++j) {\n        if (std::abs(i /\
    \ w - j / w) + std::abs(i % w - j % w) == 1 && a[j / w][j % w] != -100000 &&\n\
    \            ((seen >> j & 1U) || e + a[j / w][j % w] >= 0)) {\n          unsigned\
    \ mask = seen | (1U << j);\n          if (vis.emplace(j, mask).second) {\n   \
    \         q.emplace(j, mask);\n          }\n        }\n      }\n    }\n    ck(trap_potion_exit_energy(a,\
    \ E, {0, 0}, {h - 1, w - 1}).value_or(-1) == best);\n  }\n  for (int it = 0; it\
    \ < 600; ++it) {\n    int h = 1 + rd(7), w = 1 + rd(7), Q = rd(35);\n    Bits\
    \ a(h, std::string(w, '0'));\n    for (auto &r : a) {\n      for (char &x : r)\
    \ {\n        x += rd(2);\n      }\n    }\n    auto b = a;\n    std::vector<LandWrite>\
    \ updates;\n    std::vector<int> manual;\n    for (int t = 0; t <= Q; ++t) {\n\
    \      if (t) {\n        Cell p{rd(h), rd(w)};\n        bool set = rd(2);\n  \
    \      updates.push_back({p, set});\n        b[p.r][p.c] = set ? '1' : '0';\n\
    \      }\n      auto c = b;\n      int count = 0;\n      for (int i = 0; i < h\
    \ * w; ++i) {\n        if (c[i / w][i % w] == '1') {\n          ++count;\n   \
    \       std::vector<int> stack{i};\n          c[i / w][i % w] = '0';\n       \
    \   while (!stack.empty()) {\n            auto j = stack.back();\n           \
    \ stack.pop_back();\n            for (int d = 0; d < 4; ++d) {\n             \
    \ int r = j / w + detail::dr[d], x = j % w + detail::dc[d];\n              if\
    \ (r >= 0 && x >= 0 && r < h && x < w && c[r][x] == '1') {\n                c[r][x]\
    \ = '0';\n                stack.push_back(r * w + x);\n              }\n     \
    \       }\n          }\n        }\n      }\n      manual.push_back(count);\n \
    \   }\n    ck(mutable_land_component_counts(a, updates) == manual);\n  }\n}\n\
    void orientation() {\n  for (int it = 0; it < 1200; ++it) {\n    int h = 1 + rd(3),\
    \ w = 1 + rd(3), n = h * w;\n    Bits a(h, std::string(w, ' '));\n    std::vector<std::array<int,\
    \ 2>> land(n);\n    for (int i = 0; i < n; ++i) {\n      int dir = rd(4);\n  \
    \    a[i / w][i % w] = \"-|/\\\\\"[dir];\n      int y[] = {0, 1, -1, 1}, x[] =\
    \ {1, 0, 1, 1};\n      for (int k = 0; k < 2; ++k) {\n        int sign = k ? 1\
    \ : -1;\n        land[i][k] = ((i / w + sign * y[dir] + h) % h) * w + (i % w +\
    \ sign * x[dir] + w) % w;\n      }\n    }\n    unsigned count = 0;\n    for (int\
    \ mask = 0; mask < (1 << n); ++mask) {\n      int seen = 0;\n      for (int i\
    \ = 0; i < n; ++i) {\n        seen |= 1 << land[i][mask >> i & 1];\n      }\n\
    \      count += seen == (1 << n) - 1;\n    }\n    unsigned mod = 1 + rd(1000);\n\
    \    ck(bijective_torus_belts(a, mod) == count % mod);\n  }\n  for (int it = 0;\
    \ it < 400; ++it) {\n    int k = 1 + rd(5), n = 2 * k - 1, m = k - 1;\n    Matrix\
    \ rows(n);\n    std::vector<std::tuple<int, int, int>> p;\n    for (int r = 0;\
    \ r < n; ++r) {\n      for (int j = 0; j < k - std::abs(r - m); ++j) {\n     \
    \   rows[r].push_back(rd(5));\n        p.emplace_back(r, std::abs(r - m) + 2 *\
    \ j, rows[r].back());\n      }\n    }\n    int best = 100;\n    for (int y = -1;\
    \ y <= n; ++y) {\n      for (int x = -1; x <= n; ++x) {\n        std::map<std::pair<int,\
    \ int>, int> orb;\n        bool good = true;\n        int size = 1;\n        for\
    \ (auto [r, c, z] : p) {\n          size = std::max(size, std::abs(r - y) + std::abs(c\
    \ - x) + 1);\n          auto [i, new_] = orb.emplace(std::pair{std::abs(r - y),\
    \ std::abs(c - x)}, z);\n          if (!new_ && i->second != z) {\n          \
    \  good = false;\n          }\n        }\n        if (good) {\n          best\
    \ = std::min(best, size);\n        }\n      }\n    }\n    auto ans = diamond_symmetry_padding(rows);\n\
    \    ck(ans.added == best * best - k * k);\n  }\n}\nvoid games() {\n  for (int\
    \ it = 0; it < 400; ++it) {\n    int h = 2 + rd(2), w = 2 + rd(2), n = h * w,\
    \ S = rd(7);\n    Cell s{rd(h), rd(w)};\n    std::vector<std::vector<long double>>\
    \ p(h, std::vector<long double>(w));\n    for (auto &r : p) {\n      for (auto\
    \ &v : r) {\n        v = rd(6) / 5.L;\n      }\n    }\n    std::vector<int> freq(n);\n\
    \    long double best = -1;\n    auto f = [&](auto &&self, int i, int t) -> void\
    \ {\n      if (t == S) {\n        long double e = 0;\n        for (int j = 0;\
    \ j < n; ++j) {\n          e += 1 - std::pow(1 - p[j / w][j % w], freq[j]);\n\
    \        }\n        best = std::max(best, e);\n        return;\n      }\n    \
    \  for (int j = 0; j < n; ++j) {\n        if (std::abs(j / w - i / w) + std::abs(j\
    \ % w - i % w) == 1) {\n          ++freq[j];\n          self(self, j, t + 1);\n\
    \          --freq[j];\n        }\n      }\n    };\n    f(f, s.r * w + s.c, 0);\n\
    \    auto a = revisit_capture_expectation(p, s, S);\n    ck(a && std::abs(a->expected\
    \ - best) < 1e-12L && int(a->path.size()) == S);\n    for (char c : a->path) {\n\
    \      int d = std::string(\"NESW\").find(c);\n      s.r += detail::dr[d];\n \
    \     s.c += detail::dc[d];\n      ck(s.r >= 0 && s.c >= 0 && s.r < h && s.c <\
    \ w);\n      ++freq[s.r * w + s.c];\n    }\n    long double v = 0;\n    for (int\
    \ j = 0; j < n; ++j) {\n      v += 1 - std::pow(1 - p[j / w][j % w], freq[j]);\n\
    \    }\n    ck(std::abs(v - best) < 1e-12L);\n  }\n  for (int h = 1; h <= 20;\
    \ ++h) {\n    for (int w = 1; w <= 20; ++w) {\n      int lo = std::min(h, w),\
    \ hi = std::max(h, w);\n      auto p = nonqueen_hamilton_jumps(h, w);\n      bool\
    \ possible = hi == 1 || !(lo == 1 || (lo == 2 && hi <= 4) || (lo == 3 && hi ==\
    \ 3));\n      ck(bool(p) == possible);\n      if (!p) {\n        continue;\n \
    \     }\n      std::set<std::pair<int, int>> seen;\n      for (std::size_t j =\
    \ 0; j < p->size(); ++j) {\n        auto q = (*p)[j];\n        ck(q.r >= 0 &&\
    \ q.c >= 0 && q.r < h && q.c < w && seen.emplace(q.r, q.c).second);\n        if\
    \ (j) {\n          int dy = q.r - (*p)[j - 1].r, dx = q.c - (*p)[j - 1].c;\n \
    \         ck(dy && dx && std::abs(dx) != std::abs(dy));\n        }\n      }\n\
    \      ck(int(p->size()) == h * w);\n    }\n  }\n  for (int it = 0; it < 600;\
    \ ++it) {\n    Bits a(8, std::string(8, '.'));\n    for (auto &r : a) {\n    \
    \  for (char &x : r) {\n        if (rd(4) == 0) {\n          x = std::string(\"\
    KQRBNP\")[rd(6)];\n        }\n      }\n    }\n    std::set<std::pair<int, int>>\
    \ exp;\n    for (int i = 0; i < 64; ++i) {\n      char u = a[i / 8][i % 8];\n\
    \      for (int y = -2; y <= 2; ++y) {\n        for (int x = -2; x <= 2; ++x)\
    \ {\n          if (!y && !x) {\n            continue;\n          }\n         \
    \ bool long_ = (u == 'Q' || u == 'B' || u == 'R'),\n               unit = std::max(std::abs(y),\
    \ std::abs(x)) == 1;\n          bool ok = (u == 'N' && std::abs(y * x) == 2) ||\n\
    \                    (u == 'P' && y == 1 && std::abs(x) == 1) || (u == 'K' &&\
    \ unit) ||\n                    (long_ && unit && (u == 'Q' || (u == 'B' ? (x\
    \ && y) : (!x || !y))));\n          if (!ok) {\n            continue;\n      \
    \    }\n          for (int r = i / 8 + y, c = i % 8 + x; r >= 0 && r < 8 && c\
    \ >= 0 && c < 8;\n               r += y, c += x) {\n            if (a[r][c] !=\
    \ '.') {\n              exp.emplace(i, r * 8 + c);\n              break;\n   \
    \         }\n            if (!long_) {\n              break;\n            }\n\
    \          }\n        }\n      }\n    }\n    auto v = chess_capture_pairs(a);\n\
    \    std::set<std::pair<int, int>> got;\n    for (auto [p, q] : v) {\n      got.emplace(p.r\
    \ * 8 + p.c, q.r * 8 + q.c);\n    }\n    ck(exp == got && got.size() == v.size());\n\
    \  }\n}\nvoid seating() {\n  for (int h = 1; h <= 5; ++h) {\n    for (int w =\
    \ 1; w <= 12; ++w) {\n      int M = 1 << h, neg = -999;\n      std::vector<int>\
    \ dp(M * M, neg);\n      dp[0] = 0;\n      for (int c = 0; c < w; ++c) {\n   \
    \     auto next = std::vector<int>(M * M, neg);\n        for (int a = 0; a < M;\
    \ ++a) {\n          for (int b = 0; b < M; ++b) {\n            if (dp[a * M +\
    \ b] >= 0) {\n              for (int x = 0; x < M; ++x) {\n                if\
    \ (!(a & b & x) && !(x & (x << 1) & (x << 2))) {\n                  next[b * M\
    \ + x] =\n                      std::max(next[b * M + x], dp[a * M + b] + std::popcount(unsigned(x)));\n\
    \                }\n              }\n            }\n          }\n        }\n \
    \       dp = std::move(next);\n      }\n      auto p = no_crowded_seating_layout(h,\
    \ w);\n      int count = 0;\n      for (int r = 0; r < h; ++r) {\n        for\
    \ (int c = 0; c < w; ++c) {\n          if (p[r][c] == '1') {\n            ++count;\n\
    \            ck(!(r >= 2 && p[r - 1][c] == '1' && p[r - 2][c] == '1') &&\n   \
    \            !(c >= 2 && p[r][c - 1] == '1' && p[r][c - 2] == '1'));\n       \
    \   }\n        }\n      }\n      ck(count == *std::max_element(dp.begin(), dp.end())\
    \ &&\n         count == no_crowded_seating_capacity(h, w));\n    }\n  }\n}\n}\
    \ // namespace\nint main() {\n  sums();\n  reach();\n  orientation();\n  games();\n\
    \  seating();\n  std::cout << checks << \" independent grid comparisons\\n\";\n\
    }\n"
  dependsOn:
  - daily/algorithm/LatticeCentroidTriples.hpp
  - daily/algorithm/TrapPotionExitEnergy.hpp
  - daily/algorithm/MutableLandComponentCounts.hpp
  - daily/algorithm/DiamondSymmetryPadding.hpp
  - daily/algorithm/WindowMaximumRaster.hpp
  - daily/algorithm/BijectiveTorusBelts.hpp
  - daily/algorithm/RevisitCaptureExpectation.hpp
  - daily/algorithm/NonqueenHamiltonJumps.hpp
  - daily/algorithm/ChessCapturePairs.hpp
  - daily/algorithm/NoCrowdedTriplesSeating.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_31.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_31.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_31.cpp
- /library/tests/sequence_grid2_31.cpp.html
title: tests/sequence_grid2_31.cpp
---
