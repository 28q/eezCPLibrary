---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DisjointLetterPermutationCompletions.hpp
    title: "\u5404\u884C\u5404\u5217\u306BA\u3068B\u30921\u500B\u305A\u3064\u7F6E\u304F\
      \u90E8\u5206\u76E4\u306E\u88DC\u5B8C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FourColorGridDerangement.hpp
    title: "\u5143\u306E\u5168\u30BB\u30EB\u3092\u5909\u3048\u306A\u304C\u3089\u96A3\
      \u63A5\u30BB\u30EB\u3092\u7570\u8272\u306B\u5857\u308A\u76F4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/GuillotineSquareCuts.hpp
    title: "\u9577\u65B9\u5F62\u3092\u4E00\u8FBA\u5E73\u884C\u306E\u76F4\u7DDA\u5207\
      \u308A\u3060\u3051\u3067\u6B63\u65B9\u5F62\u306B\u3059\u308B\u6700\u5C11\u5207\
      \u65AD\u5217"
  - icon: ':warning:'
    path: daily/algorithm/IndependentRobotVacancies.hpp
    title: "\u5168\u30BB\u30EB\u3092\u51FA\u767A\u70B9\u3068\u3059\u308B\u72EC\u7ACB\
      \u30E9\u30F3\u30C0\u30E0\u30A6\u30A9\u30FC\u30AF\u5F8C\u306E\u7A7A\u30BB\u30EB\
      \u6570\u306E\u671F\u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/KnightCircuitEight.hpp
    title: "8\xD78\u306E\u3069\u306E\u958B\u59CB\u30DE\u30B9\u304B\u3089\u3067\u3082\
      \u9589\u3058\u305F\u30CA\u30A4\u30C8\u5168\u5468\u8DEF\u3092\u8FD4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/NonattackingBishopCounts.hpp
    title: "\u969C\u5BB3\u306E\u306A\u3044\u6B63\u65B9\u5F62\u306B\u4E92\u3044\u306B\
      \u53D6\u308C\u306A\u3044\u30D3\u30B7\u30E7\u30C3\u30D7\u3092K\u500B\u7F6E\u304F\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/NorthWestMexGrid.hpp
    title: "\u884C\u306E\u5DE6\u3068\u5217\u306E\u4E0A\u306B\u898B\u3048\u306A\u3044\
      \u6700\u5C0F\u975E\u8CA0\u6574\u6570\u3092\u7F6E\u304F\u683C\u5B50\u3092\u69CB\
      \u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/QuadrantKnightDistance.hpp
    title: "\u7B2C1\u8C61\u9650\u304B\u3089\u51FA\u3089\u308C\u306A\u3044\u30CA\u30A4\
      \u30C8\u3092\u539F\u70B9\u3078\u904B\u3076\u6700\u5C11\u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SparseTrapMonotonePaths.hpp
    title: "\u758E\u306A\u7981\u6B62\u30BB\u30EB\u4ED8\u304D\u5DE8\u5927\u683C\u5B50\
      \u306E\u53F3\u4E0B\u5358\u8ABF\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SquareColorSymmetryClasses.hpp
    title: "\u56DE\u8EE2\u307E\u305F\u306F\u93E1\u6620\u3067\u4E00\u81F4\u3059\u308B\
      \u6B63\u65B9\u5F62\u306E\u5857\u308A\u5206\u3051\u3092\u540C\u4E00\u8996\u3057\
      \u3066\u6570\u3048\u308B"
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
    \ daily/algorithm/NorthWestMexGrid.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/NorthWestMexGrid.hpp\"\n#include \"../daily/algorithm/FourColorGridDerangement.hpp\"\
    \n#include \"../daily/algorithm/GuillotineSquareCuts.hpp\"\n#include \"../daily/algorithm/SparseTrapMonotonePaths.hpp\"\
    \n#include \"../daily/algorithm/DisjointLetterPermutationCompletions.hpp\"\n#include\
    \ \"../daily/algorithm/QuadrantKnightDistance.hpp\"\n#include \"../daily/algorithm/KnightCircuitEight.hpp\"\
    \n#include \"../daily/algorithm/IndependentRobotVacancies.hpp\"\n#include \"../daily/algorithm/NonattackingBishopCounts.hpp\"\
    \n#include \"../daily/algorithm/SquareColorSymmetryClasses.hpp\"\n#include <array>\n\
    #include <cmath>\n#include <iostream>\n#include <map>\n#include <numeric>\n#include\
    \ <random>\n#include <set>\n#include <tuple>\nusing namespace eez::daily::board;\n\
    namespace {\nint checks = 0;\nvoid ck(bool x) {\n  ++checks;\n  if (!x) {\n  \
    \  throw std::runtime_error(\"check \" + std::to_string(checks));\n  }\n}\nstd::mt19937\
    \ gen(88626);\nint rnd(int n) { return gen() % n; }\nint cuts(int h, int w) {\n\
    \  std::map<std::pair<int, int>, int> memo;\n  auto rec = [&](auto &&self, int\
    \ a, int b) -> int {\n    if (a == b) {\n      return 0;\n    }\n    if (a > b)\
    \ {\n      std::swap(a, b);\n    }\n    auto it = memo.find({a, b});\n    if (it\
    \ != memo.end()) {\n      return it->second;\n    }\n    int x = a * b;\n    for\
    \ (int t = 1; t < a; ++t) {\n      x = std::min(x, 1 + self(self, t, b) + self(self,\
    \ a - t, b));\n    }\n    for (int t = 1; t < b; ++t) {\n      x = std::min(x,\
    \ 1 + self(self, a, t) + self(self, a, b - t));\n    }\n    memo[{a, b}] = x;\n\
    \    return x;\n  };\n  return rec(rec, h, w);\n}\nint letters(const Bits &g)\
    \ {\n  int n = g.size();\n  std::vector<int> a(n), b(n);\n  std::iota(a.begin(),\
    \ a.end(), 0);\n  std::iota(b.begin(), b.end(), 0);\n  int ans = 0;\n  do {\n\
    \    do {\n      bool ok = true;\n      for (int r = 0; r < n; ++r) {\n      \
    \  if (a[r] == b[r]) {\n          ok = false;\n        }\n        for (int c =\
    \ 0; c < n; ++c) {\n          if ((g[r][c] == 'A' && a[r] != c) || (g[r][c] ==\
    \ 'B' && b[r] != c)) {\n            ok = false;\n          }\n        }\n    \
    \  }\n      ans += ok;\n    } while (std::next_permutation(b.begin(), b.end()));\n\
    \  } while (std::next_permutation(a.begin(), a.end()));\n  return ans;\n}\nstd::pair<int,\
    \ int> colors(int n, int q) {\n  int S = n * n, total = 1;\n  for (int i = 0;\
    \ i < S; ++i) {\n    total *= q;\n  }\n  std::set<std::vector<int>> rot, all;\n\
    \  for (int raw = 0; raw < total; ++raw) {\n    std::vector<int> a(S);\n    int\
    \ v = raw;\n    for (auto &x : a) {\n      x = v % q;\n      v /= q;\n    }\n\
    \    auto br = a, bd = a;\n    for (int refl = 0; refl <= 1; ++refl) {\n     \
    \ auto z = a;\n      if (refl) {\n        for (int r = 0; r < n; ++r) {\n    \
    \      std::reverse(z.begin() + r * n, z.begin() + (r + 1) * n);\n        }\n\
    \      }\n      for (int k = 0; k < 4; ++k) {\n        if (!refl) {\n        \
    \  br = std::min(br, z);\n        }\n        bd = std::min(bd, z);\n        auto\
    \ b = z;\n        for (int r = 0; r < n; ++r) {\n          for (int c = 0; c <\
    \ n; ++c) {\n            b[c * n + n - 1 - r] = z[r * n + c];\n          }\n \
    \       }\n        z = b;\n      }\n    }\n    rot.insert(br);\n    all.insert(bd);\n\
    \  }\n  return {static_cast<int>(rot.size()), static_cast<int>(all.size())};\n\
    }\n} // namespace\nint main() {\n  constexpr int size = 40;\n  Matrix m(size,\
    \ std::vector<std::int32_t>(size));\n  for (int r = 0; r < size; ++r) {\n    for\
    \ (int c = 0; c < size; ++c) {\n      std::set<int> seen;\n      for (int i =\
    \ 0; i < r; ++i) {\n        seen.insert(m[i][c]);\n      }\n      for (int j =\
    \ 0; j < c; ++j) {\n        seen.insert(m[r][j]);\n      }\n      int k = 0;\n\
    \      while (seen.contains(k)) {\n        ++k;\n      }\n      m[r][c] = k;\n\
    \      ck(north_west_mex_cell(r, c) == static_cast<unsigned>(k));\n    }\n  }\n\
    \  auto win = north_west_mex_window(17, 9, 5, 13);\n  for (int i = 0; i < 5; ++i)\
    \ {\n    for (int j = 0; j < 13; ++j) {\n      ck(win[i][j] == static_cast<unsigned>(m[17\
    \ + i][9 + j]));\n    }\n  }\n  for (int t = 0; t < 400; ++t) {\n    int h = 1\
    \ + rnd(6), w = 1 + rnd(6);\n    Bits g(h, std::string(w, 'A'));\n    for (auto\
    \ &row : g) {\n      for (auto &c : row) {\n        c += rnd(4);\n      }\n  \
    \  }\n    auto z = four_color_grid_derangement(g);\n    for (int r = 0; r < h;\
    \ ++r) {\n      for (int c = 0; c < w; ++c) {\n        char x = z[r][c];\n   \
    \     ck(x >= 'A' && x <= 'D' && x != g[r][c] && (!r || z[r - 1][c] != x) &&\n\
    \           (!c || z[r][c - 1] != x));\n      }\n    }\n  }\n  for (int h = 1;\
    \ h <= 18; ++h) {\n    for (int w = 1; w <= 18; ++w) {\n      auto p = guillotine_square_cuts(h,\
    \ w);\n      ck((int)p.size() == cuts(h, w));\n      using R = std::array<int,\
    \ 4>;\n      std::set<R> parts{{0, 0, h, w}};\n      for (auto [r, c, a, b, hor,\
    \ v] : p) {\n        ck(parts.erase({r, c, a, b}) != 0);\n        ck(v > 0 &&\
    \ v < (hor ? a : b));\n        if (hor) {\n          parts.insert({r, c, v, b});\n\
    \          parts.insert({r + v, c, a - v, b});\n        } else {\n          parts.insert({r,\
    \ c, a, v});\n          parts.insert({r, c + v, a, b - v});\n        }\n     \
    \ }\n      for (auto rect : parts) {\n        ck(rect[2] == rect[3]);\n      }\n\
    \    }\n  }\n  for (int t = 0; t < 700; ++t) {\n    int h = 1 + rnd(6), w = 1\
    \ + rnd(6);\n    std::vector<Cell> traps;\n    std::set<std::pair<int, int>> blocks;\n\
    \    for (int i = rnd(15); i; --i) {\n      Cell p{rnd(h), rnd(w)};\n      traps.push_back(p);\n\
    \      blocks.emplace(p.r, p.c);\n    }\n    Matrix x(h, std::vector<std::int32_t>(w));\n\
    \    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n    \
    \    if (blocks.contains({r, c})) {\n          continue;\n        }\n        x[r][c]\
    \ = (r == 0 && c == 0) + (r ? x[r - 1][c] : 0) + (c ? x[r][c - 1] : 0);\n    \
    \  }\n    }\n    ck(sparse_trap_monotone_paths(h, w, traps) == x.back().back());\n\
    \  }\n  for (int code = 0; code < 81; ++code) {\n    Bits a(2, std::string(2,\
    \ '.'));\n    int x = code;\n    for (auto &row : a) {\n      for (auto &y : row)\
    \ {\n        y = std::string(\".AB\")[x % 3];\n        x /= 3;\n      }\n    }\n\
    \    ck(disjoint_letter_permutation_completions(a) == letters(a));\n  }\n  for\
    \ (int t = 0; t < 350; ++t) {\n    int n = 1 + rnd(5);\n    Bits a(n, std::string(n,\
    \ '.'));\n    for (int k = rnd(n * n + 1); k; --k) {\n      a[rnd(n)][rnd(n)]\
    \ = rnd(2) ? 'A' : 'B';\n    }\n    ck(disjoint_letter_permutation_completions(a)\
    \ == letters(a));\n  }\n  constexpr int S = 71;\n  std::vector<int> dist(S * S,\
    \ -1), q{0};\n  dist[0] = 0;\n  for (std::size_t i = 0; i < q.size(); ++i) {\n\
    \    int v = q[i];\n    for (int a : {-2, -1, 1, 2}) {\n      for (int b : {-2,\
    \ -1, 1, 2}) {\n        int r = v / S + a, c = v % S + b;\n        if (a * a +\
    \ b * b == 5 && r >= 0 && r < S && c >= 0 && c < S && dist[r * S + c] < 0) {\n\
    \          dist[r * S + c] = dist[v] + 1;\n          q.push_back(r * S + c);\n\
    \        }\n      }\n    }\n  }\n  for (int r = 0; r < 35; ++r) {\n    for (int\
    \ c = 0; c < 35; ++c) {\n      ck(quadrant_knight_distance(r, c) == dist[r * S\
    \ + c]);\n    }\n  }\n  for (int i = 0; i < 64; ++i) {\n    Cell s{i / 8, i %\
    \ 8};\n    auto x = knight_circuit_eight(s);\n    std::set<std::pair<int, int>>\
    \ seen;\n    ck(x[0] == s);\n    for (int k = 0; k < 64; ++k) {\n      auto a\
    \ = x[k], b = x[(k + 1) % 64];\n      int y = std::abs(b.r - a.r), z = std::abs(b.c\
    \ - a.c);\n      ck(a.r >= 0 && a.r < 8 && a.c >= 0 && a.c < 8 && seen.emplace(a.r,\
    \ a.c).second &&\n         std::min(y, z) == 1 && std::max(y, z) == 2);\n    }\n\
    \  }\n  for (int h = 1; h <= 2; ++h) {\n    for (int w = 1; w <= 2; ++w) {\n \
    \     for (int turns = 0; turns <= 3; ++turns) {\n        int n = h * w;\n   \
    \     std::vector<std::vector<long double>> probs(n, std::vector<long double>(n));\n\
    \        for (int s = 0; s < n; ++s) {\n          auto rec = [&](auto &&self,\
    \ int v, int k, long double prob) -> void {\n            if (!k) {\n         \
    \     probs[s][v] += prob;\n              return;\n            }\n           \
    \ std::vector<int> adj;\n            for (int j = 0; j < n; ++j) {\n         \
    \     if (std::abs(v / w - j / w) + std::abs(v % w - j % w) == 1) {\n        \
    \        adj.push_back(j);\n              }\n            }\n            if (adj.empty())\
    \ {\n              adj.push_back(v);\n            }\n            for (int u :\
    \ adj) {\n              self(self, u, k - 1, prob / adj.size());\n           \
    \ }\n          };\n          rec(rec, s, turns, 1);\n        }\n        long double\
    \ exp = 0;\n        auto joint = [&](auto &&self, int i, unsigned occupied, long\
    \ double p) -> void {\n          if (i == n) {\n            exp += p * (n - std::popcount(occupied));\n\
    \            return;\n          }\n          for (int v = 0; v < n; ++v) {\n \
    \           self(self, i + 1, occupied | (1u << v), p * probs[i][v]);\n      \
    \    }\n        };\n        joint(joint, 0, 0, 1);\n        auto ans = independent_robot_vacancies(h,\
    \ w, turns);\n        ck(std::abs(ans.expected - exp) < 1e-12L);\n      }\n  \
    \  }\n  }\n  for (int n = 1; n <= 4; ++n) {\n    std::vector<int> count(n * n\
    \ + 1);\n    for (unsigned mask = 0; mask < (1u << (n * n)); ++mask) {\n     \
    \ bool ok = true;\n      std::set<int> pos, neg;\n      for (int i = 0; i < n\
    \ * n; ++i) {\n        if (mask >> i & 1) {\n          ok &= pos.insert(i / n\
    \ + i % n).second;\n          ok &= neg.insert(i / n - i % n).second;\n      \
    \  }\n      }\n      if (ok) {\n        ++count[std::popcount(mask)];\n      }\n\
    \    }\n    for (int k = 0; k <= n * n; ++k) {\n      for (auto mod : {1u, 63u,\
    \ 1000000007u, 4294967295u}) {\n        ck(nonattacking_bishop_counts(n, k, mod)\
    \ == count[k] % mod);\n      }\n    }\n  }\n  for (int n = 1; n <= 3; ++n) {\n\
    \    for (int k = 0; k <= 3; ++k) {\n      auto [r, d] = colors(n, k);\n     \
    \ auto z = square_color_symmetry_classes(n, k);\n      ck(z.rotations == static_cast<unsigned>(r)\
    \ && z.dihedral == static_cast<unsigned>(d));\n    }\n  }\n  std::cout << checks\
    \ << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/NorthWestMexGrid.hpp
  - daily/algorithm/FourColorGridDerangement.hpp
  - daily/algorithm/GuillotineSquareCuts.hpp
  - daily/algorithm/SparseTrapMonotonePaths.hpp
  - daily/algorithm/DisjointLetterPermutationCompletions.hpp
  - daily/algorithm/QuadrantKnightDistance.hpp
  - daily/algorithm/KnightCircuitEight.hpp
  - daily/algorithm/IndependentRobotVacancies.hpp
  - daily/algorithm/NonattackingBishopCounts.hpp
  - daily/algorithm/SquareColorSymmetryClasses.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_16.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_16.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_16.cpp
- /library/tests/sequence_grid2_16.cpp.html
title: tests/sequence_grid2_16.cpp
---
