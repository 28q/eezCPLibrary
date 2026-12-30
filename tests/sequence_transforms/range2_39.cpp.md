---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DiscountedSubsequenceRating.hpp
    title: "\u6642\u9593\u6E1B\u8870\u3068\u53C2\u52A0\u6570\u88DC\u6B63\u3092\u6301\
      \u3064\u90E8\u5206\u5217\u30B9\u30B3\u30A2\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DivisibleWindowIncrementPlan.hpp
    title: "\u5168\u56FA\u5B9A\u9577\u7A93\u306E\u548C\u3092\u6CD5\u306E\u500D\u6570\
      \u306B\u3059\u308B\u6700\u5C11\u52A0\u7B97\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingDrawRewards.hpp
    title: "\u76F4\u524D\u5024\u3092\u8D85\u3048\u308B\u9650\u308A\u306E\u96E2\u6563\
      \u4E00\u69D8\u62BD\u51FA\u306E\u7D2F\u7A4D\u91CD\u307F\u671F\u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicExactSumWindow.hpp
    title: "\u5468\u671F\u6B63\u6574\u6570\u5217\u304B\u3089\u6307\u5B9A\u548C\u306E\
      \u6700\u77ED\u9023\u7D9A\u533A\u9593\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PlaylistTimeOccupancy.hpp
    title: "\u9577\u3055\u304C\u7570\u306A\u308B\u9805\u3092\u4E00\u69D8\u306B\u9078\
      \u629E\u3057\u9023\u7D50\u3057\u305F\u5217\u306E\u6307\u5B9A\u6642\u523B\u3067\
      \u306E\u5B58\u5728\u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/SparseBlockedStrideWalk.hpp
    title: "\u9577\u5927\u306A\u5217\u306B\u6563\u5728\u3059\u308B\u7981\u6B62\u533A\
      \u9593\u3092\u907F\u3051\u3066\u6B69\u5E45\u7BC4\u56F2\u5185\u3067\u9032\u3080"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdGiftMoodBatch.hpp
    title: "\u95BE\u5024\u4ED8\u304D\u52A0\u7B97\u30FB\u6E1B\u7B97\uFF08\u4E0B\u9650\
      0\uFF09\u306E\u5408\u6210\u95A2\u6570\u306E\u591A\u70B9\u8A55\u4FA1"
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
    \ daily/algorithm/DivisibleWindowIncrementPlan.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/DivisibleWindowIncrementPlan.hpp\"\n#include \"\
    daily/algorithm/ThresholdGiftMoodBatch.hpp\"\n#include \"daily/algorithm/PeriodicExactSumWindow.hpp\"\
    \n#include \"daily/algorithm/PlaylistTimeOccupancy.hpp\"\n#include \"daily/algorithm/IncreasingDrawRewards.hpp\"\
    \n#include \"daily/algorithm/DiscountedSubsequenceRating.hpp\"\n#include \"daily/algorithm/SparseBlockedStrideWalk.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <numeric>\n\
    #include <set>\n#include <cmath>\nusing namespace eez::daily;\nusing I = std::int64_t;\n\
    using V = std::vector<int>;\nusing A = std::array<int, 3>;\nconstexpr I M = 998244353;\n\
    static I pw(I a, I e) {\n  I z = 1;\n  for (; e; e /= 2, a = a * a % M) {\n  \
    \  if (e % 2) {\n      z = z * a % M;\n    }\n  }\n  return z;\n}\nint main()\
    \ {\n  std::mt19937 g(391458);\n  int checks = 0, samples = 0;\n  for (int t =\
    \ 0; t < 720; ++t) {\n    int n = 1 + g() % 6, L = 1 + g() % n, m = 1 + g() %\
    \ 4;\n    V a(n), v(n);\n    for (int &x : a) {\n      x = int(g() % 12) - 4;\n\
    \    }\n    I best = 100000;\n    auto go = [&](auto &&self, int i, I cost) ->\
    \ void {\n      if (i == n) {\n        for (int l = 0; l + L <= n; ++l) {\n  \
    \        if (std::accumulate(v.begin() + l, v.begin() + l + L, 0) % m) {\n   \
    \         return;\n          }\n        }\n        best = std::min(best, cost);\n\
    \        return;\n      }\n      for (int z = 0; z < m; ++z) {\n        v[i] =\
    \ a[i] + z;\n        self(self, i + 1, cost + z);\n      }\n    };\n    go(go,\
    \ 0, 0);\n    auto q = divisible_window_increment_plan(a, L, m);\n    I cost =\
    \ 0;\n    for (int i = 0; i < n; ++i) {\n      int z = q.residues[i % L];\n  \
    \    assert(z >= 0 && z < m);\n      int c = ((z - a[i]) % m + m) % m;\n     \
    \ cost += c;\n      v[i] = a[i] + c;\n    }\n    for (int i = 0; i + L <= n; ++i)\
    \ {\n      assert(std::accumulate(v.begin() + i, v.begin() + i + L, 0) % m ==\
    \ 0);\n    }\n    assert(cost == best && q.moves == best);\n    ++checks;\n  }\n\
    \  for (int t = 0; t < 800; ++t) {\n    int n = g() % 24;\n    std::vector<A>\
    \ a(n);\n    for (auto &[p, u, d] : a) {\n      p = g() % 10;\n      u = g() %\
    \ 10;\n      d = g() % 18;\n    }\n    std::vector<I> v{0, 1, 1000000000000LL};\n\
    \    for (int j = 0; j < 20; ++j) {\n      v.push_back(g() % 80);\n    }\n   \
    \ auto b = v;\n    for (I &x : b) {\n      for (auto [p, u, d] : a) {\n      \
    \  x = x <= p ? x + u : std::max<I>(0, x - d);\n      }\n    }\n    assert(threshold_gift_mood_batch(a,\
    \ v) == b);\n    checks += int(b.size());\n  }\n  for (int t = 0; t < 900; ++t)\
    \ {\n    int n = 1 + g() % 8;\n    V a(n);\n    for (int &x : a) {\n      x =\
    \ 1 + g() % 7;\n    }\n    for (int target = -1; target < 60; ++target) {\n  \
    \    int best = 100000, idx = -1;\n      for (int i = 0; i < n; ++i) {\n     \
    \   int sum = 0;\n        for (int len = 1; sum < target; ++len) {\n         \
    \ sum += a[(i + len - 1) % n];\n          if (sum == target && len < best) {\n\
    \            best = len;\n            idx = i;\n          }\n        }\n     \
    \ }\n      auto q = periodic_exact_sum_window(a, target);\n      assert(bool(q)\
    \ == (idx >= 0));\n      if (q) {\n        assert(q->length == best && q->start\
    \ == idx);\n      }\n      ++checks;\n    }\n  }\n  for (int t = 0; t < 530; ++t)\
    \ {\n    int n = 1 + g() % 4, x = g() % 7;\n    V a(n);\n    for (int &v : a)\
    \ {\n      v = 1 + g() % 4;\n    }\n    I inv = pw(n, M - 2);\n    V hit(n);\n\
    \    auto go = [&](auto &&self, int start, I p) -> void {\n      for (int i =\
    \ 0; i < n; ++i) {\n        I prob = p * inv % M;\n        if (start + a[i] >\
    \ x) {\n          hit[i] = int((hit[i] + prob) % M);\n        } else {\n     \
    \     self(self, start + a[i], prob);\n        }\n      }\n    };\n    go(go,\
    \ 0, 1);\n    assert(playlist_time_occupancy(a, x) == hit);\n    ++checks;\n \
    \ }\n  for (int t = 0; t < 400; ++t) {\n    int n = 1 + g() % 9;\n    V a(n);\n\
    \    for (int &v : a) {\n      v = int(g() % 31) - 15;\n    }\n    auto q = increasing_draw_rewards(a);\n\
    \    I inv = pw(n, M - 2);\n    for (int start = 0; start <= n; ++start) {\n \
    \     I ans = 0;\n      auto go = [&](auto &&self, int last, I prob, I gain) ->\
    \ void {\n        for (int j = 1; j <= n; ++j) {\n          if (j <= last) {\n\
    \            ans = (ans + prob * inv % M * ((gain % M + M) % M)) % M;\n      \
    \    } else {\n            self(self, j, prob * inv % M, gain + a[j - 1]);\n \
    \         }\n        }\n      };\n      go(go, start, 1, 0);\n      assert(q[start]\
    \ == ans);\n      ++checks;\n    }\n  }\n  for (int t = 0; t < 570; ++t) {\n \
    \   int n = 1 + g() % 12;\n    long double d = (g() % 5) / 4.L, p = g() % 20;\n\
    \    V a(n);\n    for (int &v : a) {\n      v = int(g() % 41) - 20;\n    }\n \
    \   long double best = -1e30L;\n    for (int mask = 1; mask < (1 << n); ++mask)\
    \ {\n      int k = 0;\n      long double weight = 1, den = 0, sum = 0;\n     \
    \ for (int j = n - 1; j >= 0; --j) {\n        if (mask >> j & 1) {\n         \
    \ sum += a[j] * weight;\n          den += weight;\n          weight *= d;\n  \
    \        ++k;\n        }\n      }\n      best = std::max(best, sum / den - p /\
    \ std::sqrt((long double)k));\n    }\n    auto q = discounted_subsequence_rating(a,\
    \ d, p);\n    assert(std::fabs(q.rating - best) < 1e-11L);\n    ++checks;\n  }\n\
    \  for (int t = 0; t < 3500; ++t) {\n    int n = 1 + g() % 65, Aa = 1 + g() %\
    \ 7, B = Aa + g() % 6;\n    std::vector<std::pair<I, I>> block;\n    std::vector<bool>\
    \ bad(n), dp(n);\n    for (int i = g() % 9; i > 0; --i) {\n      int l = g() %\
    \ (n + 1), r = l + g() % (n - l + 1);\n      block.emplace_back(l, r);\n     \
    \ for (int j = l; j < r; ++j) {\n        bad[j] = true;\n      }\n    }\n    dp[0]\
    \ = !bad[0];\n    for (int i = 1; i < n; ++i) {\n      if (!bad[i]) {\n      \
    \  for (int k = Aa; k <= B && k <= i; ++k) {\n          dp[i] = dp[i] || dp[i\
    \ - k];\n        }\n      }\n    }\n    assert(dp.back() == sparse_blocked_stride_walk(n,\
    \ Aa, B, block));\n    ++checks;\n  }\n\n  assert((threshold_gift_mood_batch({{3,\
    \ 1, 4}, {1, 5, 9}, {2, 6, 5}, {3, 5, 8}},\n                                 \
    \   {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}) ==\n          std::vector<I>{6, 0, 0,\
    \ 0, 5, 6, 0, 0, 0, 0, 0}));\n  ++samples;\n  assert((threshold_gift_mood_batch({{500,\
    \ 500, 500}, {500, 500, 500}, {500, 500, 500}},\n                            \
    \        {1000000000}) == std::vector<I>{999998500}));\n  ++samples;\n  assert((threshold_gift_mood_batch(\n\
    \              {{124, 370, 105}, {280, 200, 420}, {425, 204, 302}, {435, 141,\
    \ 334}, {212, 287, 231},\n               {262, 410, 481}, {227, 388, 466}, {222,\
    \ 314, 366}, {307, 205, 401}, {226, 460, 452},\n               {336, 291, 119},\
    \ {302, 104, 432}, {478, 348, 292}, {246, 337, 403}, {102, 404, 371},\n      \
    \         {368, 399, 417}, {291, 416, 351}, {236, 263, 231}, {170, 415, 482},\
    \ {101, 339, 184}},\n              {1162, 1394, 1695, 2501, 3008, 3298, 4053,\
    \ 4093, 4330, 5199,\n               5302, 5869, 5875, 6332, 6567, 7483, 7562,\
    \ 7725, 9723, 9845}) ==\n          std::vector<I>{339, 339, 339, 339, 339, 339,\
    \ 339, 339, 339,  339,\n                         339, 339, 339, 389, 339, 643,\
    \ 722, 885, 2883, 3005}));\n  ++samples;\n  assert(bool(periodic_exact_sum_window({3,\
    \ 8, 4}, 42LL)) == true);\n  ++samples;\n  assert(bool(periodic_exact_sum_window({3,\
    \ 8, 4}, 1LL)) == false);\n  ++samples;\n  assert(bool(periodic_exact_sum_window({748,\
    \ 169, 586, 329, 972, 529, 432, 519, 408, 587,\n                             \
    \            138, 249, 656, 114, 632, 299, 984, 755, 404, 772},\n            \
    \                            83298426LL)) == true);\n  ++samples;\n  assert(bool(periodic_exact_sum_window({748,\
    \ 169, 586, 329, 972, 529, 432, 519, 408, 587,\n                             \
    \            138, 249, 656, 114, 632, 299, 984, 755, 404, 772},\n            \
    \                            85415869LL)) == false);\n  ++samples;\n  assert(playlist_time_occupancy({3,\
    \ 5, 6}, 6)[0] == 369720131);\n  ++samples;\n  assert(playlist_time_occupancy({1,\
    \ 2, 1, 2, 1}, 0)[0] == 598946612);\n  ++samples;\n  assert(playlist_time_occupancy({1,\
    \ 2, 3, 4, 5}, 10000)[0] == 586965467);\n  ++samples;\n  assert(std::abs(discounted_subsequence_rating({1000,\
    \ 600, 1200}).rating -\n                  (256.735020470879931L)) < 1e-6L);\n\
    \  ++samples;\n  assert(std::abs(discounted_subsequence_rating({600, 1000, 1200}).rating\
    \ -\n                  (261.423219407873376L)) < 1e-6L);\n  ++samples;\n  assert(std::abs(discounted_subsequence_rating({100}).rating\
    \ - (-1100.000000000000000L)) < 1e-6L);\n  ++samples;\n  assert(sparse_blocked_stride_walk(24,\
    \ 3, 5, {{6, 8}, {16, 20}}) == true);\n  ++samples;\n  assert(sparse_blocked_stride_walk(30,\
    \ 5, 8, {{3, 24}}) == false);\n  ++samples;\n  assert(sparse_blocked_stride_walk(100,\
    \ 10, 11, {{15, 18}, {38, 42}, {49, 55}, {92, 99}}) == true);\n  ++samples;\n\
    \  std::cout << checks << \" independent checks and \" << samples << \" AtCoder\
    \ fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DivisibleWindowIncrementPlan.hpp
  - daily/algorithm/ThresholdGiftMoodBatch.hpp
  - daily/algorithm/PeriodicExactSumWindow.hpp
  - daily/algorithm/PlaylistTimeOccupancy.hpp
  - daily/algorithm/IncreasingDrawRewards.hpp
  - daily/algorithm/DiscountedSubsequenceRating.hpp
  - daily/algorithm/SparseBlockedStrideWalk.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_39.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_39.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_39.cpp
- /library/tests/sequence_transforms/range2_39.cpp.html
title: tests/sequence_transforms/range2_39.cpp
---
