---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingWeightedSubarrayChain.hpp
    title: "\u4EA4\u4E92\u306E\u7B26\u53F7\u3068\u9013\u6E1B\u91CD\u307F\u3067\u4E92\
      \u3044\u306B\u91CD\u306A\u3089\u306A\u3044\u9023\u7D9A\u533A\u9593\u3092\u9078\
      \u3076"
  - icon: ':warning:'
    path: daily/algorithm/CrossArraySingleSegmentSwap.hpp
    title: "\u4E8C\u5217\u306E\u540C\u4F4D\u7F6E\u533A\u9593\u3092\u4E00\u5EA6\u4EA4\
      \u63DB\u3057\u3066\u7247\u65B9\u306E\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/DynamicNondecreasingSubarrayCount.hpp
    title: "\u4E00\u70B9\u66F4\u65B0\u3057\u306A\u304C\u3089\u6307\u5B9A\u533A\u9593\
      \u5185\u306E\u975E\u6E1B\u5C11\u90E8\u5206\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FruitPurchaseCoveragePlan.hpp
    title: "\u54C1\u756A\u3068\u540C\u6570\u306E\u5F8C\u7D9A\u5546\u54C1\u304C\u7121\
      \u6599\u306B\u306A\u308B\u8CFC\u5165\u8A08\u753B\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MirroredCommonSumRepairs.hpp
    title: "\u93E1\u4F4D\u7F6E\u306E\u5168\u30DA\u30A2\u3092\u5171\u901A\u548C\u306B\
      \u63C3\u3048\u308B\u6700\u5C11\u66F8\u63DB\u3048\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParallelPowerRoundIncrements.hpp
    title: "\u4E8C\u51AA\u305A\u3064\u5897\u52A0\u5E45\u304C\u5909\u308F\u308B\u4E00\
      \u6589\u52A0\u7B97\u3067\u5217\u3092\u975E\u6E1B\u5C11\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParityChangeVisitPlan.hpp
    title: "\u524D\u65B9\u3060\u3051\u3092\u8A2A\u308C\u5076\u5947\u3092\u5207\u308A\
      \u66FF\u3048\u308B\u305F\u3073\u8AB2\u91D1\u3055\u308C\u308B\u6700\u9AD8\u5F97\
      \u70B9"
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
    \ daily/algorithm/DynamicNondecreasingSubarrayCount.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "#include \"daily/algorithm/DynamicNondecreasingSubarrayCount.hpp\"\n#include\
    \ \"daily/algorithm/ParallelPowerRoundIncrements.hpp\"\n#include \"daily/algorithm/MirroredCommonSumRepairs.hpp\"\
    \n#include \"daily/algorithm/FruitPurchaseCoveragePlan.hpp\"\n#include \"daily/algorithm/AlternatingWeightedSubarrayChain.hpp\"\
    \n#include \"daily/algorithm/ParityChangeVisitPlan.hpp\"\n#include \"daily/algorithm/CrossArraySingleSegmentSwap.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ I = std::int64_t;\nstatic bool round_possible(const V &a, int t, int i, I prev)\
    \ {\n  if (i == (int)a.size()) {\n    return true;\n  }\n  for (int d = 0; d <\
    \ (1 << t); ++d) {\n    if ((I)a[i] + d >= prev && round_possible(a, t, i + 1,\
    \ (I)a[i] + d)) {\n      return true;\n    }\n  }\n  return false;\n}\nstatic\
    \ I strength(const V &a, int j, int k, int from) {\n  if (j == k) {\n    return\
    \ 0;\n  }\n  I best = std::numeric_limits<I>::min() / 2;\n  for (int l = from;\
    \ l < (int)a.size(); ++l) {\n    I sum = 0;\n    for (int r = l + 1; r <= (int)a.size();\
    \ ++r) {\n      sum += a[r - 1];\n      best = std::max(best, (j % 2 ? -1 : 1)\
    \ * (k - j) * sum + strength(a, j + 1, k, r));\n    }\n  }\n  return best;\n}\n\
    int main() {\n  std::mt19937 rng(562);\n  int checks = 0;\n  for (int t = 0; t\
    \ < 800; ++t) {\n    int n = rng() % 9;\n    V a(n), b(n);\n    for (int &x :\
    \ a) {\n      x = (int)(rng() % 11) - 5;\n    }\n    for (int &x : b) {\n    \
    \  x = (int)(rng() % 11) - 5;\n    }\n    auto sp = cross_array_single_segment_swap(a,\
    \ b);\n    I best = std::numeric_limits<I>::min();\n    for (int l = 0; l <= n;\
    \ ++l) {\n      for (int r = l; r <= n; ++r) {\n        I u = 0, v = 0;\n    \
    \    for (int i = 0; i < n; ++i) {\n          u += (l <= i && i < r) ? b[i] :\
    \ a[i];\n          v += (l <= i && i < r) ? a[i] : b[i];\n        }\n        best\
    \ = std::max({best, u, v});\n        if (l == sp.l && r == sp.r) {\n         \
    \ assert(sp.score == (sp.row ? v : u));\n        }\n      }\n    }\n    assert(best\
    \ == sp.score);\n    ++checks;\n    DynamicNondecreasingSubarrayCount q(a);\n\
    \    for (int it = 0; it < 12; ++it) {\n      if (n && it % 3 == 0) {\n      \
    \  int i = rng() % n;\n        a[i] = (int)(rng() % 11) - 5;\n        q.set(i,\
    \ a[i]);\n      }\n      int l = rng() % (n + 1), r = l + rng() % (n - l + 1);\n\
    \      int total = 0;\n      for (int i = l; i < r; ++i) {\n        for (int j\
    \ = i + 1; j <= r; ++j) {\n          total += std::is_sorted(a.begin() + i, a.begin()\
    \ + j);\n        }\n      }\n      assert(q.count(l, r) == total);\n      ++checks;\n\
    \    }\n    auto pr = parallel_power_round_increments(a);\n    std::vector<I>\
    \ v(a.begin(), a.end());\n    for (int j = 0; j < pr.rounds; ++j) {\n      for\
    \ (int i = 0; i < n; ++i) {\n        if (pr.mask[i] >> j & 1U) {\n          v[i]\
    \ += I(1) << j;\n        }\n      }\n    }\n    assert(std::is_sorted(v.begin(),\
    \ v.end()));\n    if (pr.rounds && n <= 6) {\n      assert(!round_possible(a,\
    \ pr.rounds - 1, 0, std::numeric_limits<I>::min()));\n    }\n    ++checks;\n \
    \   int k = rng() % (n + 1);\n    assert(alternating_weighted_subarray_chain(a,\
    \ k) == strength(a, 0, k, 0));\n    ++checks;\n    int toll = rng() % 8;\n   \
    \ auto vplan = parity_change_visit_plan(a, toll);\n    best = n ? std::numeric_limits<I>::min()\
    \ : 0;\n    for (int m = 1; m < (1 << n); m += 2) {\n      int last = -1;\n  \
    \    I s = 0;\n      for (int i = 0; i < n; ++i) {\n        if (m >> i & 1) {\n\
    \          s += a[i];\n          if (last >= 0 && (a[i] % 2 != 0) != (a[last]\
    \ % 2 != 0)) {\n            s -= toll;\n          }\n          last = i;\n   \
    \     }\n      }\n      best = std::max(best, s);\n    }\n    assert(vplan.score\
    \ == best);\n    int last = -1;\n    I s = 0;\n    for (int i : vplan.visits)\
    \ {\n      assert(i > last && i < n);\n      if (last < 0) {\n        assert(i\
    \ == 0);\n      } else if ((a[i] % 2 != 0) != (a[last] % 2 != 0)) {\n        s\
    \ -= toll;\n      }\n      s += a[i];\n      last = i;\n    }\n    assert(s ==\
    \ best);\n    ++checks;\n    for (int &x : b) {\n      x = rng() % 12;\n    }\n\
    \    auto fruit = fruit_purchase_coverage_plan(b);\n    best = std::numeric_limits<I>::max();\n\
    \    for (int m = 0; m < (1 << n); ++m) {\n      int covered = 0;\n      I val\
    \ = 0;\n      for (int i = 0; i < n; ++i) {\n        if (m >> i & 1) {\n     \
    \     if (covered < i) {\n            break;\n          }\n          covered =\
    \ std::min(n, 2 * i + 2);\n          val += b[i];\n        }\n      }\n      if\
    \ (covered == n) {\n        best = std::min(best, val);\n      }\n    }\n    assert(fruit.cost\
    \ == best);\n    s = 0;\n    int past = 0;\n    for (int i : fruit.paid) {\n \
    \     assert(i <= past);\n      past = std::min(n, 2 * i + 2);\n      s += b[i];\n\
    \    }\n    assert(past == n && s == best);\n    ++checks;\n    if (n % 2 == 0)\
    \ {\n      k = 1 + rng() % 7;\n      for (int &x : a) {\n        x = 1 + rng()\
    \ % k;\n      }\n      auto p = mirrored_common_sum_repairs(a, k);\n      int\
    \ low = n;\n      for (int goal = 2; goal <= 2 * k; ++goal) {\n        int ct\
    \ = 0;\n        for (int i = 0; i < n / 2; ++i) {\n          int z = 2;\n    \
    \      for (int x = 1; x <= k; ++x) {\n            for (int y = 1; y <= k; ++y)\
    \ {\n              if (x + y == goal) {\n                z = std::min(z, (x !=\
    \ a[i]) + (y != a[n - 1 - i]));\n              }\n            }\n          }\n\
    \          ct += z;\n        }\n        low = std::min(low, ct);\n      }\n  \
    \    assert(p.edits == low);\n      int cnt = 0;\n      for (int i = 0; i < n;\
    \ ++i) {\n        assert(p.result[i] >= 1 && p.result[i] <= k &&\n           \
    \    p.result[i] + p.result[n - 1 - i] == p.target);\n        cnt += p.result[i]\
    \ != a[i];\n      }\n      assert(cnt == low);\n      ++checks;\n    }\n  }\n\
    \  assert(fruit_purchase_coverage_plan({3, 1, 2}).cost == 4);\n  assert(fruit_purchase_coverage_plan({1,\
    \ 10, 1, 1}).cost == 2);\n  assert(fruit_purchase_coverage_plan({26, 18, 6, 12,\
    \ 49, 7, 45, 45}).cost == 39);\n  assert(alternating_weighted_subarray_chain({1,\
    \ 2, 3, -1, 2}, 3) == 22);\n  assert(parity_change_visit_plan({2, 3, 6, 1, 9,\
    \ 2}, 5).score == 13);\n  assert(cross_array_single_segment_swap({60, 60, 60},\
    \ {10, 90, 10}).score == 210);\n  std::cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DynamicNondecreasingSubarrayCount.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/ParallelPowerRoundIncrements.hpp
  - daily/algorithm/MirroredCommonSumRepairs.hpp
  - daily/algorithm/FruitPurchaseCoveragePlan.hpp
  - daily/algorithm/AlternatingWeightedSubarrayChain.hpp
  - daily/algorithm/ParityChangeVisitPlan.hpp
  - daily/algorithm/CrossArraySingleSegmentSwap.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_23.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_23.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_23.cpp
- /library/tests/sequence_transforms/range2_23.cpp.html
title: tests/sequence_transforms/range2_23.cpp
---
