---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DoubleAndUnitDistance.hpp
    title: "\u6574\u6570\u306E\u500D\u5316\u30FB\u5358\u4F4D\u5897\u6E1B\u3067\u76EE\
      \u6A19\u306B\u9054\u3059\u308B\u6700\u77ED\u624B\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntervalMedianLattice.hpp
    title: "\u533A\u9593\u3054\u3068\u306B\u6574\u6570\u3092\u9078\u3093\u3060\u3068\
      \u304D\u306E\u4E2D\u592E\u5024\u306E\u5168\u7BC4\u56F2\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LeftFoldBooleanAssignments.hpp
    title: "\u5DE6\u304B\u3089 AND\u30FBOR \u3092\u7573\u307F\u8FBC\u3093\u3060\u771F\
      \u507D\u5024\u306E\u4EE3\u5165\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PrefixTwoDrawMaximum.hpp
    title: "\u5404\u63A5\u982D\u8F9E\u304B\u3089\u5FA9\u5143\u62BD\u51FA\u3057\u305F\
      \u4E8C\u5024\u306E\u6700\u5927\u5024\u306E\u671F\u5F85\u5024\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ReflectingDieFirstArrival.hpp
    title: "\u53F3\u7AEF\u53CD\u5C04\u306E\u96E2\u6563\u4E00\u69D8\u30E9\u30F3\u30C0\
      \u30E0\u30A6\u30A9\u30FC\u30AF\u306E\u521D\u5230\u9054\u78BA\u7387\uFF08\u56DE\
      \u6570\u5225\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/RemainingRankPurchaseCost.hpp
    title: "\u6B8B\u5B58\u5217\u5185\u9806\u4F4D\u306B\u3088\u308B\u8FFD\u52A0\u8CBB\
      \u7528\u3067\u6307\u5B9A\u6DFB\u5B57\u96C6\u5408\u3092\u524A\u9664\u3059\u308B\
      \u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/SumLayeredTripleRank.hpp
    title: "\u4E09\u3064\u306E\u6709\u754C\u6574\u6570\u3092\u548C\u306E\u9806\u30FB\
      \u8F9E\u66F8\u9806\u306B\u9806\u4F4D\u4ED8\u3051\u3059\u308B"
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
    \ daily/algorithm/IntervalMedianLattice.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"daily/algorithm/IntervalMedianLattice.hpp\"\n#include \"daily/algorithm/PrefixTwoDrawMaximum.hpp\"\
    \n#include \"daily/algorithm/RemainingRankPurchaseCost.hpp\"\n#include \"daily/algorithm/SumLayeredTripleRank.hpp\"\
    \n#include \"daily/algorithm/DoubleAndUnitDistance.hpp\"\n#include \"daily/algorithm/ReflectingDieFirstArrival.hpp\"\
    \n#include \"daily/algorithm/LeftFoldBooleanAssignments.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <queue>\n#include <set>\n#include\
    \ <tuple>\nusing namespace eez::daily;\nusing I = std::int64_t;\nusing V = std::vector<int>;\n\
    using P = std::pair<int, int>;\nusing A = std::array<int, 3>;\nusing B = BooleanFoldOp;\n\
    constexpr I M = 998244353;\nstatic I pw(I a, I e) {\n  I z = 1;\n  for (; e; e\
    \ /= 2, a = a * a % M) {\n    if (e % 2) {\n      z = z * a % M;\n    }\n  }\n\
    \  return z;\n}\nint main() {\n  std::mt19937 g(381239);\n  int checks = 0, samples\
    \ = 0;\n  for (int t = 0; t < 1000; ++t) {\n    int n = 1 + g() % 7;\n    V v(n);\n\
    \    std::vector<P> a(n);\n    for (auto &[u, w] : a) {\n      u = int(g() % 7)\
    \ - 3;\n      w = u + g() % 4;\n    }\n    std::set<int> S;\n    auto go = [&](auto\
    \ &&self, int i) -> void {\n      if (i == n) {\n        V p = v;\n        std::sort(p.begin(),\
    \ p.end());\n        S.insert(p[(n - 1) / 2] + p[n / 2]);\n        return;\n \
    \     }\n      for (int x = a[i].first; x <= a[i].second; ++x) {\n        v[i]\
    \ = x;\n        self(self, i + 1);\n      }\n    };\n    go(go, 0);\n    auto\
    \ q = interval_median_lattice(a);\n    assert(q.first2 == *S.begin() && q.last2\
    \ == *S.rbegin() && q.count == I(S.size()));\n    for (I j = q.first2; j <= q.last2;\
    \ j += q.step2) {\n      assert(S.count(int(j)));\n    }\n    ++checks;\n  }\n\
    \  for (int t = 0; t < 700; ++t) {\n    int n = g() % 20;\n    V a(n);\n    for\
    \ (int &v : a) {\n      v = int(g() % 23) - 11;\n    }\n    auto q = prefix_two_draw_maximum(a);\n\
    \    for (int k = 1; k <= n; ++k) {\n      I total = 0;\n      for (int x = 0;\
    \ x < k; ++x) {\n        for (int y = 0; y < k; ++y) {\n          total += std::max(a[x],\
    \ a[y]);\n        }\n      }\n      I z = (total % M + M) % M * pw(I(k) * k, M\
    \ - 2) % M;\n      assert(q[k - 1] == z);\n      ++checks;\n    }\n  }\n  for\
    \ (int t = 0; t < 630; ++t) {\n    int n = g() % 8;\n    V a(n), c(n), md;\n \
    \   int goal = 0;\n    for (int i = 0; i < n; ++i) {\n      a[i] = g() % 11;\n\
    \      c[i] = g() % 12;\n      if (g() % 2) {\n        goal |= 1 << i;\n     \
    \   md.push_back(i);\n      }\n    }\n    I best = std::numeric_limits<I>::max();\n\
    \    auto go = [&](auto &&self, int mask, I cost) -> void {\n      if ((mask &\
    \ goal) == goal) {\n        best = std::min(best, cost);\n        return;\n  \
    \    }\n      int r = 0;\n      for (int i = 0; i < n; ++i) {\n        if (!(mask\
    \ >> i & 1)) {\n          self(self, mask | (1 << i), cost + a[i] + c[r]);\n \
    \         ++r;\n        }\n      }\n    };\n    go(go, 0, 0);\n    assert(best\
    \ == remaining_rank_purchase_cost(a, c, md));\n    ++checks;\n  }\n  for (int\
    \ a = 1; a <= 8; ++a) {\n    for (int b = 1; b <= 7; ++b) {\n      for (int c\
    \ = 1; c <= 9; ++c) {\n        SumLayeredTripleRank idx(a, b, c);\n        std::vector<A>\
    \ v;\n        for (int x = 1; x <= a; ++x) {\n          for (int y = 1; y <= b;\
    \ ++y) {\n            for (int z = 1; z <= c; ++z) {\n              v.push_back({x,\
    \ y, z});\n            }\n          }\n        }\n        std::sort(v.begin(),\
    \ v.end(), [](A x, A y) {\n          int u = x[0] + x[1] + x[2], w = y[0] + y[1]\
    \ + y[2];\n          return u == w ? x < y : u < w;\n        });\n        for\
    \ (int k = 1; k <= int(v.size()); ++k) {\n          assert(idx.unrank(k) == v[k\
    \ - 1] && idx.rank(v[k - 1]) == k);\n          ++checks;\n        }\n      }\n\
    \    }\n  }\n  {\n    SumLayeredTripleRank big(1000000, 1000000, 1000000);\n \
    \   assert((big.unrank(1000000000000000000LL) == A{1000000, 1000000, 1000000}));\n\
    \  }\n  for (int x = 0; x <= 60; ++x) {\n    V dist(251, -1);\n    std::queue<int>\
    \ q;\n    q.push(x);\n    dist[x] = 0;\n    while (!q.empty()) {\n      int y\
    \ = q.front();\n      q.pop();\n      for (int z : {y - 1, y + 1, 2 * y}) {\n\
    \        if (z >= 0 && z <= 250 && dist[z] < 0) {\n          dist[z] = dist[y]\
    \ + 1;\n          q.push(z);\n        }\n      }\n    }\n    for (int y = 0; y\
    \ <= 110; ++y) {\n      assert(double_and_unit_distance(x, y) == dist[y]);\n \
    \     ++checks;\n    }\n  }\n  for (int n = 1; n <= 9; ++n) {\n    for (int m\
    \ = 1; m <= n; ++m) {\n      int k = 7;\n      std::vector<I> v(n);\n      v[0]\
    \ = 1;\n      auto q = reflecting_die_first_arrival(n, m, k);\n      I den = 1;\n\
    \      for (int t = 1; t <= k; ++t) {\n        std::vector<I> w(n + 1);\n    \
    \    for (int i = 0; i < n; ++i) {\n          for (int s = 1; s <= m; ++s) {\n\
    \            int j = i + s;\n            if (j > n) {\n              j = 2 * n\
    \ - j;\n            }\n            w[j] += v[i];\n          }\n        }\n   \
    \     den = den * m % M;\n        assert(q[t] == w.back() % M * pw(den, M - 2)\
    \ % M);\n        w.pop_back();\n        v.swap(w);\n        ++checks;\n      }\n\
    \    }\n  }\n  for (int n = 0; n <= 9; ++n) {\n    for (int s = 0; s < (1 << n);\
    \ ++s) {\n      std::vector<B> ops;\n      for (int i = 0; i < n; ++i) {\n   \
    \     ops.push_back(s >> i & 1 ? B::And : B::Or);\n      }\n      std::array<std::uint64_t,\
    \ 2> cnt{};\n      for (int i = 0; i < (2 << n); ++i) {\n        bool w = i &\
    \ 1;\n        for (int j = 0; j < n; ++j) {\n          bool b = (i >> (j + 1))\
    \ & 1;\n          w = ops[j] == B::And ? (w && b) : (w || b);\n        }\n   \
    \     ++cnt[w];\n      }\n      assert(cnt == left_fold_boolean_assignments(ops));\n\
    \      ++checks;\n    }\n  }\n  assert(interval_median_lattice({{1, 2}, {2, 3}}).count\
    \ == 3);\n  ++samples;\n  assert(interval_median_lattice({{100, 100}, {10, 10000},\
    \ {1, 1000000000}}).count == 9991);\n  ++samples;\n  assert((prefix_two_draw_maximum({5,\
    \ 7, 5}) == V{5, 499122183, 443664163}));\n  ++samples;\n  assert((prefix_two_draw_maximum({22,\
    \ 75, 26, 45, 72, 81, 47}) ==\n          V{22, 249561150, 110916092, 873463862,\
    \ 279508479, 360477194, 529680742}));\n  ++samples;\n  assert(remaining_rank_purchase_cost({3,\
    \ 1, 4, 1, 5}, {9, 2, 6, 5, 3}, {2, 4}) == 17LL);\n  ++samples;\n  assert(remaining_rank_purchase_cost(\n\
    \             {29, 27, 79, 27, 30, 4, 93, 89, 44, 88, 70, 75, 96, 3, 78, 39, 97,\
    \ 12, 53, 62},\n             {32, 38, 84, 49, 93, 53, 26, 13, 25, 2, 76, 32, 42,\
    \ 34, 18, 77, 14, 67, 88, 12},\n             {0, 2, 3, 4, 7, 13, 15, 19}) == 533LL);\n\
    \  ++samples;\n  assert((SumLayeredTripleRank(2, 2, 2).unrank(5LL) == A{1, 2,\
    \ 2}));\n  ++samples;\n  assert((SumLayeredTripleRank(1000000, 1000000, 1000000).unrank(1000000000000000000LL)\
    \ ==\n          A{1000000, 1000000, 1000000}));\n  ++samples;\n  assert((SumLayeredTripleRank(9,\
    \ 9, 9).unrank(47LL) == A{3, 1, 4}));\n  ++samples;\n  assert(double_and_unit_distance(3LL,\
    \ 9LL) == 3LL);\n  ++samples;\n  assert(double_and_unit_distance(7LL, 11LL) ==\
    \ 3LL);\n  ++samples;\n  assert(double_and_unit_distance(1000000000000000000LL,\
    \ 1000000000000000000LL) == 0LL);\n  ++samples;\n  {\n    auto q = reflecting_die_first_arrival(2,\
    \ 2, 1);\n    I z = 0;\n    for (int v : q) {\n      z = (z + v) % M;\n    }\n\
    \    assert(z == 499122177);\n  }\n  ++samples;\n  {\n    auto q = reflecting_die_first_arrival(10,\
    \ 5, 6);\n    I z = 0;\n    for (int v : q) {\n      z = (z + v) % M;\n    }\n\
    \    assert(z == 184124175);\n  }\n  ++samples;\n  {\n    auto q = reflecting_die_first_arrival(100,\
    \ 1, 99);\n    I z = 0;\n    for (int v : q) {\n      z = (z + v) % M;\n    }\n\
    \    assert(z == 0);\n  }\n  ++samples;\n  assert(left_fold_boolean_assignments({B::And,\
    \ B::Or})[1] == 5ULL);\n  ++samples;\n  assert(left_fold_boolean_assignments({B::Or,\
    \ B::Or, B::Or, B::Or, B::Or})[1] == 63ULL);\n  ++samples;\n  std::cout << checks\
    \ << \" independent checks and \" << samples << \" AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/IntervalMedianLattice.hpp
  - daily/algorithm/PrefixTwoDrawMaximum.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/RemainingRankPurchaseCost.hpp
  - daily/algorithm/SumLayeredTripleRank.hpp
  - daily/algorithm/DoubleAndUnitDistance.hpp
  - daily/algorithm/ReflectingDieFirstArrival.hpp
  - daily/algorithm/LeftFoldBooleanAssignments.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_38.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_38.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_38.cpp
- /library/tests/sequence_transforms/range2_38.cpp.html
title: tests/sequence_transforms/range2_38.cpp
---
