---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BestAffinePickOrder.hpp
    title: "\u6307\u5B9A\u500B\u6570\u306E\u4E00\u6B21\u95A2\u6570\u3092\u4E26\u3079\
      \u3066\u5408\u6210\u5024\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctAdjacentSumOutcomes.hpp
    title: "\u96A3\u63A5\u548C\u3078\u306E\u4F75\u5408\u3067\u5F97\u3089\u308C\u308B\
      \u7570\u306A\u308B\u7D50\u679C\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntervalWeightExactKnapsack.hpp
    title: "\u9078\u3093\u3060\u5404\u9805\u306E\u91CD\u307F\u3092\u533A\u9593\u5185\
      \u3067\u8ABF\u6574\u3059\u308B\u53B3\u5BC6\u7DCF\u91CD\u91CF\u30CA\u30C3\u30D7\
      \u30B5\u30C3\u30AF"
  - icon: ':warning:'
    path: daily/algorithm/LongestIncreasingParticipation.hpp
    title: "\u5404\u6DFB\u5B57\u304C\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\u306B\
      \u542B\u307E\u308C\u308B\u304B\u3092\u5168\u4EF6\u5206\u985E\u3059\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/algorithm/RangeAddPairedDotIndex.hpp
    title: "\u4E8C\u5217\u3078\u306E\u533A\u9593\u52A0\u7B97\u5F8C\u306B\u533A\u9593\
      \u5185\u7A4D\u3092\u7167\u4F1A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SignedIntervalHitRewards.hpp
    title: "\u4E00\u70B9\u4EE5\u4E0A\u3092\u9078\u3093\u3060\u533A\u9593\u306E\u7B26\
      \u53F7\u4ED8\u304D\u5831\u916C\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayResidueEndingSums.hpp
    title: "\u5168\u533A\u9593\u306E\u8981\u7D20\u548C\u306E\u5270\u4F59\u3092\u53F3\
      \u7AEF\u5225\u306B\u5408\u8A08\u3059\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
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
    \ daily/algorithm/DistinctAdjacentSumOutcomes.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/DistinctAdjacentSumOutcomes.hpp\"\n#include \"\
    daily/algorithm/LongestIncreasingParticipation.hpp\"\n#include \"daily/algorithm/RangeAddPairedDotIndex.hpp\"\
    \n#include \"daily/algorithm/SubarrayResidueEndingSums.hpp\"\n#include \"daily/algorithm/BestAffinePickOrder.hpp\"\
    \n#include \"daily/algorithm/SignedIntervalHitRewards.hpp\"\n#include \"daily/algorithm/IntervalWeightExactKnapsack.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <queue>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using A = std::array<int, 3>;\nusing I = std::int64_t;\nusing P = std::pair<int,\
    \ int>;\nint main() {\n  std::mt19937 g(351420);\n  int checks = 0, samples =\
    \ 0;\n  for (int t = 0; t < 630; ++t) {\n    int n = g() % 10, m = 1 + g() % 35;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = int(g() % 5) - 2;\n    }\n   \
    \ std::set<V> all{a};\n    std::queue<V> q;\n    q.push(a);\n    while (!q.empty())\
    \ {\n      auto b = q.front();\n      q.pop();\n      for (int i = 1; i < (int)b.size();\
    \ ++i) {\n        auto c = b;\n        c[i - 1] += c[i];\n        c.erase(c.begin()\
    \ + i);\n        if (all.insert(c).second) {\n          q.push(c);\n        }\n\
    \      }\n    }\n    assert(distinct_adjacent_sum_outcomes(a, m) == (int)(all.size()\
    \ % m));\n    ++checks;\n  }\n  for (int t = 0; t < 740; ++t) {\n    int n = g()\
    \ % 12;\n    V a(n), cnt(n), rank(n);\n    for (int &x : a) {\n      x = int(g()\
    \ % 8) - 4;\n    }\n    int best = 0, count = 0;\n    for (int s = 0; s < (1 <<\
    \ n); ++s) {\n      int k = 0, last = -1;\n      bool ok = true;\n      for (int\
    \ i = 0; i < n; ++i) {\n        if (s >> i & 1) {\n          if (last >= 0 &&\
    \ a[last] >= a[i]) {\n            ok = false;\n          }\n          last = i;\n\
    \          ++k;\n        }\n      }\n      if (!ok) {\n        continue;\n   \
    \   }\n      if (last >= 0) {\n        rank[last] = std::max(rank[last], k);\n\
    \      }\n      if (k > best) {\n        best = k;\n        std::fill(cnt.begin(),\
    \ cnt.end(), 0);\n        count = 0;\n      }\n      if (k == best) {\n      \
    \  ++count;\n        for (int i = 0; i < n; ++i) {\n          cnt[i] += s >> i\
    \ & 1;\n        }\n      }\n    }\n    auto q = longest_increasing_participation(a);\n\
    \    assert(q.length == best && q.rank == rank);\n    for (int i = 0; i < n; ++i)\
    \ {\n      assert(q.kind[i] == (cnt[i] == 0 ? 0 : cnt[i] == count ? 2 : 1));\n\
    \    }\n    ++checks;\n  }\n  for (int t = 0; t < 240; ++t) {\n    int n = 1 +\
    \ g() % 10, mod = t % 8 ? 1 + g() % 113 : INT32_MAX;\n    V a(n), b(n);\n    for\
    \ (int &i : a) {\n      i = int(g() % 25) - 12;\n    }\n    for (int &i : b) {\n\
    \      i = int(g() % 25) - 12;\n    }\n    RangeAddPairedDotIndex p(a, b, mod);\n\
    \    auto norm = [&](I x) {\n      x %= mod;\n      return int(x < 0 ? x + mod\
    \ : x);\n    };\n    for (int k = 0; k < 12; ++k) {\n      for (int l = 0; l <=\
    \ n; ++l) {\n        for (int r = l; r <= n; ++r) {\n          I s = 0;\n    \
    \      for (int i = l; i < r; ++i) {\n            s = (s + I(a[i]) * b[i]) % mod;\n\
    \          }\n          assert(p.dot(l, r) == norm(s));\n          ++checks;\n\
    \        }\n      }\n      int l = g() % n, r = l + 1 + g() % (n - l), x = t %\
    \ 7 ? int(g() % 15) - 7 : INT32_MAX - 1,\n          y = t % 5 ? int(g() % 15)\
    \ - 7 : INT32_MIN;\n      p.add(l, r, x, y);\n      for (int i = l; i < r; ++i)\
    \ {\n        a[i] = norm(I(a[i]) + x);\n        b[i] = norm(I(b[i]) + y);\n  \
    \    }\n    }\n  }\n  for (int t = 0; t < 850; ++t) {\n    int n = g() % 15, m\
    \ = 1 + g() % 22;\n    V a(n);\n    for (int &x : a) {\n      x = int(g() % 75)\
    \ - 38;\n    }\n    std::vector<I> exp(n);\n    for (int r = 0; r < n; ++r) {\n\
    \      for (int l = 0; l <= r; ++l) {\n        I s = std::accumulate(a.begin()\
    \ + l, a.begin() + r + 1, I(0));\n        exp[r] += (s % m + m) % m;\n      }\n\
    \    }\n    assert(subarray_residue_ending_sums(a, m) == exp);\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 450; ++t) {\n    int n = g() % 8, k = g() % (n + 2);\n\
    \    std::vector<P> a(n);\n    for (auto &[x, y] : a) {\n      x = 1 + g() % 4;\n\
    \      y = g() % 6;\n    }\n    I best = -1;\n    auto rec = [&](auto &&self,\
    \ int mask, int left, I v) -> void {\n      if (!left) {\n        best = std::max(best,\
    \ v);\n        return;\n      }\n      for (int i = 0; i < n; ++i) {\n       \
    \ if (!(mask >> i & 1)) {\n          self(self, mask | (1 << i), left - 1, I(a[i].first)\
    \ * v + a[i].second);\n        }\n      }\n    };\n    rec(rec, 0, k, 1);\n  \
    \  assert(best_affine_pick_order(a, k).value_or(-1) == best);\n    ++checks;\n\
    \  }\n  bool over = false;\n  try {\n    (void)best_affine_pick_order({{INT32_MAX,\
    \ 0}, {INT32_MAX, 0}, {INT32_MAX, 0}}, 3);\n  } catch (const std::overflow_error\
    \ &) {\n    over = true;\n  }\n  assert(over);\n  for (int t = 0; t < 770; ++t)\
    \ {\n    int n = g() % 10, m = n ? g() % 15 : 0;\n    std::vector<A> intervals;\n\
    \    for (int j = 0; j < m; ++j) {\n      int l = g() % n, r = l + 1 + g() % (n\
    \ - l);\n      intervals.push_back({l, r, int(g() % 17) - 8});\n    }\n    auto\
    \ score = [&](int mask) {\n      I v = 0;\n      for (auto [l, r, s] : intervals)\
    \ {\n        bool ok = false;\n        for (int i = l; i < r; ++i) {\n       \
    \   if (mask >> i & 1) {\n            ok = true;\n          }\n        }\n   \
    \     if (ok) {\n          v += s;\n        }\n      }\n      return v;\n    };\n\
    \    I best = 0;\n    for (int s = 0; s < (1 << n); ++s) {\n      best = std::max(best,\
    \ score(s));\n    }\n    auto p = signed_interval_hit_rewards(n, intervals);\n\
    \    int s = 0;\n    for (int i : p.points) {\n      assert(i >= 0 && i < n &&\
    \ !(s >> i & 1));\n      s |= 1 << i;\n    }\n    assert(score(s) == best && p.score\
    \ == best);\n    ++checks;\n  }\n  for (int t = 0; t < 500; ++t) {\n    int n\
    \ = g() % 7, w = g() % 15;\n    std::vector<A> a;\n    for (int i = 0; i < n;\
    \ ++i) {\n      int l = g() % 6, r = l + g() % 4;\n      a.push_back({l, r, int(g()\
    \ % 16) - 6});\n    }\n    I best = INT64_MIN;\n    auto rec = [&](auto &&self,\
    \ int i, int wt, I val) -> void {\n      if (wt > w) {\n        return;\n    \
    \  }\n      if (i == n) {\n        if (wt == w) {\n          best = std::max(best,\
    \ val);\n        }\n        return;\n      }\n      self(self, i + 1, wt, val);\n\
    \      auto [l, r, v] = a[i];\n      for (int j = l; j <= r; ++j) {\n        self(self,\
    \ i + 1, wt + j, val + v);\n      }\n    };\n    rec(rec, 0, 0, 0);\n    assert(interval_weight_exact_knapsack(a,\
    \ w).value_or(INT64_MIN) == best);\n    ++checks;\n  }\n  assert(distinct_adjacent_sum_outcomes({1,\
    \ -1, 1}) == 4);\n  ++samples;\n  assert(\n      distinct_adjacent_sum_outcomes({377914575,\
    \ -275478149, 0, -444175904, 719654053, -254224494,\n                        \
    \              -123690081, 377914575, -254224494, -21253655}) == 321);\n  ++samples;\n\
    \  {\n    auto z = longest_increasing_participation({2, 1, 4, 5, 3});\n    V good;\n\
    \    for (int i = 0; i < 5; ++i) {\n      if (z.kind[i]) {\n        good.push_back(i\
    \ + 1);\n      }\n    }\n    assert((good == V{1, 2, 3, 4}));\n  }\n  ++samples;\n\
    \  {\n    auto z = longest_increasing_participation({2, 5, 3, 4, 3, 4});\n   \
    \ V good;\n    for (int i = 0; i < 6; ++i) {\n      if (z.kind[i]) {\n       \
    \ good.push_back(i + 1);\n      }\n    }\n    assert((good == V{1, 3, 4, 5, 6}));\n\
    \  }\n  {\n    auto z = longest_increasing_participation({10000, 1000, 100, 1,\
    \ 10});\n    V good;\n    for (int i = 0; i < 5; ++i) {\n      if (z.kind[i])\
    \ {\n        good.push_back(i + 1);\n      }\n    }\n    assert((good == V{4,\
    \ 5}));\n  }\n  ++samples;\n  {\n    RangeAddPairedDotIndex p({1, 3, 5, 6, 8},\
    \ {3, 1, 2, 1, 2});\n    assert(p.dot(0, 3) == 16);\n    p.add(1, 5, 3, 0);\n\
    \    assert(p.dot(0, 3) == 25);\n    p.add(0, 3, 1, 0);\n    p.add(4, 5, 0, 2);\n\
    \    assert(p.dot(0, 5) == 84);\n  }\n  ++samples;\n  {\n    RangeAddPairedDotIndex\
    \ p({1000000000, 1000000000}, {1000000000, 1000000000});\n    assert(p.dot(0,\
    \ 1) == 716070898);\n    p.add(1, 2, 1000000000, 0);\n    assert(p.dot(0, 2) ==\
    \ 151723988);\n  }\n  ++samples;\n  {\n    auto q = subarray_residue_ending_sums({2,\
    \ 5, 0}, 4);\n    assert(std::accumulate(q.begin(), q.end(), I(0)) == 10LL);\n\
    \  }\n  ++samples;\n  {\n    auto q = subarray_residue_ending_sums({320, 578,\
    \ 244, 604, 145, 839, 156, 857, 556, 400}, 100);\n    assert(std::accumulate(q.begin(),\
    \ q.end(), I(0)) == 2736LL);\n  }\n  ++samples;\n  assert(best_affine_pick_order({{2,\
    \ 3}, {1, 5}, {4, 2}}, 2) == 26LL);\n  ++samples;\n  assert(best_affine_pick_order({{48,\
    \ 40},\n                                 {34, 22},\n                         \
    \        {24, 37},\n                                 {45, 40},\n             \
    \                    {48, 31},\n                                 {49, 44},\n \
    \                                {45, 40},\n                                 {44,\
    \ 6},\n                                 {35, 22},\n                          \
    \       {39, 28}},\n                                3) == 216223LL);\n  ++samples;\n\
    \  assert(signed_interval_hit_rewards(5, {{0, 3, 10}, {1, 4, -10}, {2, 5, 10}}).score\
    \ == 20LL);\n  ++samples;\n  assert(\n      signed_interval_hit_rewards(3, {{0,\
    \ 3, 100}, {0, 1, -10}, {1, 2, -20}, {2, 3, -30}}).score ==\n      90LL);\n  ++samples;\n\
    \  assert(signed_interval_hit_rewards(1, {{0, 1, -10}}).score == 0LL);\n  ++samples;\n\
    \  assert(signed_interval_hit_rewards(1, {{0, 1, 1000000000},\n              \
    \                           {0, 1, 1000000000},\n                            \
    \             {0, 1, 1000000000},\n                                         {0,\
    \ 1, 1000000000},\n                                         {0, 1, 1000000000}})\n\
    \             .score == 5000000000LL);\n  ++samples;\n  assert(signed_interval_hit_rewards(6,\
    \ {{4, 5, 3},\n                                         {0, 1, 10},\n        \
    \                                 {0, 6, -8},\n                              \
    \           {2, 6, 5},\n                                         {2, 4, 9},\n\
    \                                         {4, 5, -2},\n                      \
    \                   {0, 3, -6},\n                                         {3,\
    \ 6, -7}})\n             .score == 10LL);\n  ++samples;\n  assert(interval_weight_exact_knapsack({{30,\
    \ 40, 120}, {30, 40, 30}, {30, 40, 1500}, {30, 40, 40}},\n                   \
    \                     100)\n             .value_or(-1) == 1660LL);\n  ++samples;\n\
    \  assert(interval_weight_exact_knapsack(\n             {{13, 15, 31415}, {12,\
    \ 13, 92653}, {29, 33, 58979}, {95, 98, 32384}}, 100)\n             .value_or(-1)\
    \ == -1LL);\n  ++samples;\n  assert(interval_weight_exact_knapsack({{1000, 1000,\
    \ 1000000000},\n                                         {1000, 1000, 1000000000},\n\
    \                                         {1000, 1000, 1000000000},\n        \
    \                                 {1000, 1000, 1000000000},\n                \
    \                         {1000, 1000, 1000000000}},\n                       \
    \                 5000)\n             .value_or(-1) == 5000000000LL);\n  ++samples;\n\
    \  assert(\n      interval_weight_exact_knapsack(\n          {{4539, 6002, 485976},\
    \ {1819, 5162, 457795}, {1854, 2246, 487643}, {1023, 4733, 393530},\n        \
    \   {1052, 6274, 289577}, {1874, 2436, 167747}, {1457, 4248, 452660}, {2103, 4189,\
    \ 174955},\n           {3057, 5061, 319316}, {4898, 4953, 394627}, {1313, 2880,\
    \ 154687}, {1274, 1364, 259598},\n           {3866, 5844, 233027}, {1163, 5036,\
    \ 386223}, {1234, 4630, 155972}, {2845, 4978, 442858},\n           {3168, 5368,\
    \ 171601}, {3708, 4407, 394899}, {3924, 4122, 428313}, {2112, 4169, 441976}},\n\
    \          10000)\n          .value_or(-1) == 2727026LL);\n  ++samples;\n  std::cout\
    \ << checks << \" independent checks and \" << samples << \" AtCoder fixtures\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/DistinctAdjacentSumOutcomes.hpp
  - daily/algorithm/LongestIncreasingParticipation.hpp
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  - daily/algorithm/RangeAddPairedDotIndex.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/SubarrayResidueEndingSums.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/BestAffinePickOrder.hpp
  - daily/algorithm/SignedIntervalHitRewards.hpp
  - daily/algorithm/IntervalWeightExactKnapsack.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_35.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_35.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_35.cpp
- /library/tests/sequence_transforms/range2_35.cpp.html
title: tests/sequence_transforms/range2_35.cpp
---
