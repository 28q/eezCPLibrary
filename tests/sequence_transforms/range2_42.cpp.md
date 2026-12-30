---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AddMultiplyFoldCounts.hpp
    title: "\u5DE6\u304B\u3089\u8DB3\u3059\u30FB\u639B\u3051\u308B\u4E8C\u629E\u3067\
      \u5F97\u3089\u308C\u308B\u5270\u4F59\u306E\u5206\u5E03\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistanceBandedPointPairScore.hpp
    title: "\u8DDD\u96E2\u304C\u6307\u5B9A\u5E2F\u57DF\u306E\u4E8C\u70B9\u304B\u3089\
      \u9AD8\u3055\u548C\u3068\u8DDD\u96E2\u306E\u5408\u8A08\u3092\u6700\u5927\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MovingIntervalWeightSweep.hpp
    title: "\u7B49\u901F\u904B\u52D5\u3059\u308B\u91CD\u307F\u4ED8\u304D\u70B9\u306E\
      \u56FA\u5B9A\u5E45\u533A\u9593\u5185\u306E\u6700\u5927\u91CD\u307F\u548C"
  - icon: ':warning:'
    path: daily/algorithm/ThirdPrefixPointIndex.hpp
    title: "\u70B9\u4EE3\u5165\u5F8C\u306E\u4E00\u6B21\u30FB\u4E8C\u6B21\u30FB\u4E09\
      \u6B21\u7D2F\u7A4D\u548C\u3092\u307E\u3068\u3081\u3066\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TouchingSiteReaches.hpp
    title: "\u7570\u306A\u308B\u4E8C\u70B9\u304B\u3089\u306E\u5230\u9054\u7AEF\u304C\
      \u4E00\u81F4\u3059\u308B\u4F4D\u7F6E\u5BFE\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnequalInjectionPairs.hpp
    title: "\u5404\u5217\u5185\u306B\u91CD\u8907\u304C\u306A\u304F\u5BFE\u5FDC\u4F4D\
      \u7F6E\u3082\u7570\u306A\u308B\u4E8C\u5217\u306E\u7D44\u6570\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedDrawDistinctTypes.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u5FA9\u5143\u62BD\u51FA\u3067\u51FA\u73FE\u3059\
      \u308B\u7A2E\u985E\u6570\u306E\u5206\u5E03\u3092\u6C42\u3081\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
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
    \ daily/algorithm/ThirdPrefixPointIndex.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"daily/algorithm/ThirdPrefixPointIndex.hpp\"\n#include \"daily/algorithm/AddMultiplyFoldCounts.hpp\"\
    \n#include \"daily/algorithm/MovingIntervalWeightSweep.hpp\"\n#include \"daily/algorithm/TouchingSiteReaches.hpp\"\
    \n#include \"daily/algorithm/UnequalInjectionPairs.hpp\"\n#include \"daily/algorithm/WeightedDrawDistinctTypes.hpp\"\
    \n#include \"daily/algorithm/DistanceBandedPointPairScore.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <iostream>\n#include <numeric>\n#include <tuple>\n\
    using namespace eez::daily;\nusing V = std::vector<int>;\nusing I = std::int64_t;\n\
    using A = std::array<int, 3>;\nusing P = std::pair<int, int>;\nconstexpr I M =\
    \ 998244353;\nstatic I pw(I a, I e) {\n  I z = 1;\n  for (; e; e /= 2, a = a *\
    \ a % M) {\n    if (e % 2) {\n      z = z * a % M;\n    }\n  }\n  return z;\n\
    }\nint main() {\n  std::mt19937 g(421455);\n  int checks = 0, samples = 0;\n \
    \ for (int t = 0; t < 620; ++t) {\n    int n = 1 + g() % 17;\n    V a(n);\n  \
    \  for (int &v : a) {\n      v = int(g() % 100) - 50;\n    }\n    ThirdPrefixPointIndex\
    \ f(a);\n    for (int j = 0; j < 21; ++j) {\n      int i = g() % n;\n      a[i]\
    \ = int(g() % (2 * M)) - int(M);\n      f.set(i, a[i]);\n      std::array<int,\
    \ 3> x{};\n      assert(f.prefix(0) == x);\n      for (int r = 0; r < n; ++r)\
    \ {\n        x[0] = int((I(x[0]) + a[r] + M) % M);\n        x[1] = (x[1] + x[0])\
    \ % M;\n        x[2] = (x[2] + x[1]) % M;\n        assert(x == f.prefix(r + 1));\n\
    \        ++checks;\n      }\n    }\n  }\n  for (int t = 0; t < 1000; ++t) {\n\
    \    int n = 1 + g() % 11, m = 1 + g() % 14, mod = 1 + g() % 99;\n    V a(n),\
    \ v(m);\n    for (int &x : a) {\n      x = int(g() % 41) - 20;\n    }\n    for\
    \ (int s = 0; s < (1 << (n - 1)); ++s) {\n      I x = a[0];\n      for (int j\
    \ = 1; j < n; ++j) {\n        x = (s >> (j - 1) & 1) ? (x * a[j]) % m : (x + a[j])\
    \ % m;\n      }\n      int r = int((x % m + m) % m);\n      v[r] = (v[r] + 1)\
    \ % mod;\n    }\n    assert(add_multiply_fold_counts(a, m, mod) == v);\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 700; ++t) {\n    int n = 1 + g() % 8, w = g() % 9;\n\
    \    std::vector<A> a(n);\n    for (auto &[z, x, v] : a) {\n      z = g() % 10;\n\
    \      x = int(g() % 17) - 8;\n      v = int(g() % 9) - 4;\n    }\n    std::vector<P>\
    \ times{{0, 1}};\n    for (auto [z, x, v] : a) {\n      for (auto [u, y, b] :\
    \ a) {\n        (void)z;\n        (void)u;\n        if (b == v) {\n          continue;\n\
    \        }\n        for (int delta : {-w, 0, w}) {\n          int numer = delta\
    \ + x - y, den = b - v;\n          if (den < 0) {\n            den = -den;\n \
    \           numer = -numer;\n          }\n          if (numer >= 0) {\n      \
    \      times.emplace_back(numer, den);\n          }\n        }\n      }\n    }\n\
    \    int best = 0;\n    auto score = [&](I p, I d, int i) {\n      I left = a[i][1]\
    \ * d + a[i][2] * p;\n      int z = 0;\n      for (auto [wgt, x, v] : a) {\n \
    \       if (left <= x * d + v * p && x * d + v * p <= left + w * d) {\n      \
    \    z += wgt;\n        }\n      }\n      return z;\n    };\n    for (auto [p,\
    \ d] : times) {\n      for (int i = 0; i < n; ++i) {\n        best = std::max(best,\
    \ score(p, d, i));\n      }\n    }\n    auto q = moving_interval_weight_sweep(a,\
    \ w);\n    assert(q.weight == best && q.den > 0 && q.num >= 0 && score(q.num,\
    \ q.den, q.anchor) == best);\n    ++checks;\n  }\n  for (int t = 0; t < 770; ++t)\
    \ {\n    int n = g() % 28, x = -10;\n    std::vector<A> a(n);\n    for (auto &v\
    \ : a) {\n      x += g() % 4;\n      v = {x, int(g() % 7), int(g() % 7)};\n  \
    \  }\n    V cnt(n);\n    for (int i = 0; i < n; ++i) {\n      for (int j = 0;\
    \ j < i; ++j) {\n        cnt[i] += a[i][0] - a[j][0] == a[j][2] + a[i][1];\n \
    \     }\n    }\n    auto q = touching_site_reaches(a);\n    assert(q.ending ==\
    \ cnt && q.total == std::accumulate(cnt.begin(), cnt.end(), 0));\n    ++checks;\n\
    \  }\n  for (int m = 0; m <= 6; ++m) {\n    for (int n = 0; n <= m; ++n) {\n \
    \     std::vector<V> set;\n      V v;\n      auto gen = [&](auto &&self, int mask)\
    \ -> void {\n        if (int(v.size()) == n) {\n          set.push_back(v);\n\
    \          return;\n        }\n        for (int j = 0; j < m; ++j) {\n       \
    \   if (!(mask >> j & 1)) {\n            v.push_back(j);\n            self(self,\
    \ mask | 1 << j);\n            v.pop_back();\n          }\n        }\n      };\n\
    \      gen(gen, 0);\n      int pairs = 0;\n      for (auto &a : set) {\n     \
    \   for (auto &b : set) {\n          bool ok = true;\n          for (int j = 0;\
    \ j < n; ++j) {\n            if (a[j] == b[j]) {\n              ok = false;\n\
    \            }\n          }\n          pairs += ok;\n        }\n      }\n    \
    \  assert(unequal_injection_pairs(n, m) == pairs);\n      ++checks;\n    }\n \
    \ }\n  for (int t = 0; t < 420; ++t) {\n    int n = 1 + g() % 4, k = g() % 7,\
    \ cap = g() % (1 + std::min(n, k));\n    V a(n);\n    for (int &x : a) {\n   \
    \   x = g() % 5;\n    }\n    a[0]++;\n    int sum = std::accumulate(a.begin(),\
    \ a.end(), 0);\n    V cnt(cap + 1);\n    auto go = [&](auto &&self, int d, int\
    \ mask, I w) -> void {\n      if (d == k) {\n        int p = std::popcount(unsigned(mask));\n\
    \        if (p <= cap) {\n          cnt[p] = int((cnt[p] + w) % M);\n        }\n\
    \        return;\n      }\n      for (int i = 0; i < n; ++i) {\n        self(self,\
    \ d + 1, mask | 1 << i, w * a[i] % M);\n      }\n    };\n    go(go, 0, 0, 1);\n\
    \    I inv = pw(pw(sum, k), M - 2);\n    for (int &z : cnt) {\n      z = int(z\
    \ * inv % M);\n    }\n    assert(weighted_draw_distinct_types(a, k, cap) == cnt);\n\
    \    ++checks;\n  }\n  for (int t = 0; t < 1300; ++t) {\n    int n = g() % 28,\
    \ x = -8, L = g() % 12, R = L + g() % 10;\n    std::vector<P> a(n);\n    for (auto\
    \ &q : a) {\n      x += g() % 5;\n      q = {x, int(g() % 25) - 12};\n    }\n\
    \    std::optional<std::tuple<I, int, int>> best;\n    for (int i = 0; i < n;\
    \ ++i) {\n      for (int j = i + 1; j < n; ++j) {\n        I d = I(a[j].first)\
    \ - a[i].first;\n        if (L <= d && d <= R) {\n          auto z = std::tuple{-(I(a[i].second)\
    \ + a[j].second + d), i, j};\n          if (!best || z < *best) {\n          \
    \  best = z;\n          }\n        }\n      }\n    }\n    auto q = distance_banded_point_pair_score(a,\
    \ L, R);\n    assert(bool(q) == bool(best));\n    if (q) {\n      assert((std::tuple{-q->score,\
    \ q->i, q->j} == *best));\n    }\n    ++checks;\n  }\n  {\n    ThirdPrefixPointIndex\
    \ f({1, 2, 3});\n    assert(f.prefix(3)[2] == 15);\n    f.set(1, 0);\n    assert(f.prefix(3)[2]\
    \ == 9);\n  }\n  ++samples;\n  {\n    ThirdPrefixPointIndex f({998244353, 998244353});\n\
    \    assert(f.prefix(1)[2] == 0);\n  }\n  ++samples;\n  assert((add_multiply_fold_counts({2,\
    \ 7, 6}, 10) == V{1, 0, 0, 0, 2, 1, 0, 0, 0, 0}));\n  ++samples;\n  assert((add_multiply_fold_counts({0,\
    \ 1, 2, 3, 4}, 10) == V{6, 0, 1, 1, 4, 0, 1, 1, 0, 2}));\n  ++samples;\n  assert(moving_interval_weight_sweep({{100,\
    \ 0, 100}, {1, 10, 30}, {10, 20, 10}}, 10).weight ==\n         111);\n  ++samples;\n\
    \  assert(moving_interval_weight_sweep({{100, 100, 100}, {1, 10, 30}, {10, 20,\
    \ 10}}, 10).weight ==\n         100);\n  ++samples;\n  assert(moving_interval_weight_sweep({{1000,\
    \ 100, 10}, {100, 99, 1}, {10, 0, 100}, {1, 1, 1}}, 10)\n             .weight\
    \ == 1110);\n  ++samples;\n  {\n    V a{2, 3, 3, 1, 3, 1};\n    std::vector<A>\
    \ z;\n    for (int i = 0; i < int(a.size()); ++i) {\n      z.push_back({i, a[i],\
    \ a[i]});\n    }\n    assert(touching_site_reaches(z).total == 3);\n  }\n  ++samples;\n\
    \  {\n    V a{5, 2, 4, 2, 8, 8};\n    std::vector<A> z;\n    for (int i = 0; i\
    \ < int(a.size()); ++i) {\n      z.push_back({i, a[i], a[i]});\n    }\n    assert(touching_site_reaches(z).total\
    \ == 0);\n  }\n  ++samples;\n  {\n    V a{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8,\
    \ 9, 7, 9, 3,\n        2, 3, 8, 4, 6, 2, 6, 4, 3, 3, 8, 3, 2, 7, 9, 5};\n    std::vector<A>\
    \ z;\n    for (int i = 0; i < int(a.size()); ++i) {\n      z.push_back({i, a[i],\
    \ a[i]});\n    }\n    assert(touching_site_reaches(z).total == 22);\n  }\n  ++samples;\n\
    \  assert(unequal_injection_pairs(2, 2) == 2);\n  ++samples;\n  assert(unequal_injection_pairs(2,\
    \ 3) == 18);\n  ++samples;\n  assert(unequal_injection_pairs(141421, 356237) ==\
    \ 881613484);\n  ++samples;\n  std::cout << checks << \" independent checks and\
    \ \" << samples << \" AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ThirdPrefixPointIndex.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/AddMultiplyFoldCounts.hpp
  - daily/algorithm/MovingIntervalWeightSweep.hpp
  - daily/algorithm/TouchingSiteReaches.hpp
  - daily/algorithm/UnequalInjectionPairs.hpp
  - daily/algorithm/WeightedDrawDistinctTypes.hpp
  - daily/algorithm/DistanceBandedPointPairScore.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_42.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_42.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_42.cpp
- /library/tests/sequence_transforms/range2_42.cpp.html
title: tests/sequence_transforms/range2_42.cpp
---
