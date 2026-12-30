---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingPositionThresholdPick.hpp
    title: "\u90E8\u5206\u5217\u306E\u4EA4\u4E92\u306E\u4F4D\u7F6E\u3060\u3051\u306B\
      \u304B\u304B\u308B\u4E0A\u9650\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ConsecutiveBundleCashback.hpp
    title: "\u5404\u533A\u9593\u3067\u5B89\u3044 floor(\u9577\u3055/C) \u9805\u3092\
      \u7121\u6599\u3068\u3059\u308B\u6700\u5C0F\u5206\u5272\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/FixedTotalDisjointIntervalPair.hpp
    title: "\u5408\u8A08\u9577\u304C\u6307\u5B9A\u5024\u306E\u975E\u4EA4\u5DEE\u533A\
      \u9593\u4E8C\u672C\u3092\u6700\u5B89\u3067\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/OnePointRisingRunRepair.hpp
    title: "\u4E00\u70B9\u3092\u4EFB\u610F\u6574\u6570\u306B\u76F4\u3057\u3066\u6700\
      \u9577\u306E\u72ED\u7FA9\u5897\u52A0\u533A\u9593\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PartitionSumAndMaximum.hpp
    title: "\u5404\u533A\u9593\u548C\u306E\u30D3\u30C3\u30C8AND\u304C\u6700\u5927\u306B\
      \u306A\u308B\u5207\u308C\u76EE\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp
    title: "\u540C\u3058\u533A\u9593\u5BFE\u3092 N \u7D44\u7528\u610F\u3057\u5171\u901A\
      \u533A\u9593\u9577\u306E\u548C\u3092\u5897\u3084\u3059\u6700\u5C0F\u7AEF\u70B9\
      \u79FB\u52D5\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/ZeroSumGapSeparators.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u5217\u306B\u6700\u5C11\u306E\u533A\u5207\u308A\
      \u5024\u3092\u633F\u5165\u3057\u96F6\u548C\u533A\u9593\u3092\u306A\u304F\u3059"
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
    \ daily/algorithm/OnePointRisingRunRepair.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/OnePointRisingRunRepair.hpp\"\n#include \"daily/algorithm/FixedTotalDisjointIntervalPair.hpp\"\
    \n#include \"daily/algorithm/ConsecutiveBundleCashback.hpp\"\n#include \"daily/algorithm/PartitionSumAndMaximum.hpp\"\
    \n#include \"daily/algorithm/AlternatingPositionThresholdPick.hpp\"\n#include\
    \ \"daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp\"\n#include \"daily/algorithm/ZeroSumGapSeparators.hpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using L = std::int64_t;\nusing U = std::uint64_t;\nstatic int monotone(const V\
    \ &a) {\n  int best = 0;\n  for (int l = 0; l < (int)a.size(); ++l) {\n    for\
    \ (int r = l + 1; r <= (int)a.size(); ++r) {\n      bool ok = true;\n      for\
    \ (int i = l + 1; i < r; ++i) {\n        ok = ok && a[i - 1] < a[i];\n      }\n\
    \      if (ok) {\n        best = std::max(best, r - l);\n      }\n    }\n  }\n\
    \  return best;\n}\nstatic bool safe(const std::vector<L> &a) {\n  for (int i\
    \ = 0; i < (int)a.size(); ++i) {\n    L s = 0;\n    for (int j = i; j < (int)a.size();\
    \ ++j) {\n      s += a[j];\n      if (!s) {\n        return false;\n      }\n\
    \    }\n  }\n  return true;\n}\nstatic int extension(int n, int l1, int r1, int\
    \ l2, int r2, int k) {\n  int bound = 3 * k + 10;\n  V price(k + 1, 1000);\n \
    \ for (int x = 0; x <= bound; ++x) {\n    for (int y = 0; y <= bound - x; ++y)\
    \ {\n      for (int z = 0; z <= bound - x - y; ++z) {\n        for (int w = 0;\
    \ w <= bound - x - y - z; ++w) {\n          int overlap = std::max(0, std::min(r1\
    \ + y, r2 + w) - std::max(l1 - x, l2 - z));\n          price[std::min(k, overlap)]\
    \ = std::min(price[std::min(k, overlap)], x + y + z + w);\n        }\n      }\n\
    \    }\n  }\n  V dp(k + 1, 1000);\n  dp[0] = 0;\n  for (int i = 0; i < n; ++i)\
    \ {\n    V next(k + 1, 1000);\n    for (int p = 0; p <= k; ++p) {\n      for (int\
    \ q = 0; q <= k; ++q) {\n        next[std::min(k, p + q)] = std::min(next[std::min(k,\
    \ p + q)], dp[p] + price[q]);\n      }\n    }\n    dp.swap(next);\n  }\n  return\
    \ dp[k];\n}\nint main() {\n  std::mt19937 rng(641923);\n  int checks = 0;\n  for\
    \ (int t = 0; t < 860; ++t) {\n    int n = rng() % 9;\n    V a(n);\n    for (int\
    \ &x : a) {\n      x = (int)(rng() % 11) - 5;\n    }\n    auto rr = one_point_rising_run_repair(a);\n\
    \    if (rr.index >= 0) {\n      assert(rr.value >= INT_MIN && rr.value <= INT_MAX);\n\
    \      V v = a;\n      v.at(rr.index) = (int)rr.value;\n      for (int i = rr.l\
    \ + 1; i < rr.r; ++i) {\n        assert(v[i - 1] < v[i]);\n      }\n    }\n  \
    \  int best = monotone(a);\n    for (int i = 0; i < n; ++i) {\n      auto b =\
    \ a;\n      for (int z = -6; z <= 6; ++z) {\n        b[i] = z;\n        best =\
    \ std::max(best, monotone(b));\n      }\n    }\n    assert(rr.r - rr.l == best);\n\
    \    ++checks;\n    if (n >= 2) {\n      int k = 2 + rng() % (n - 1);\n      best\
    \ = INT_MAX;\n      for (int mask = 0; mask < (1 << n); ++mask) {\n        V v;\n\
    \        for (int i = 0; i < n; ++i) {\n          if (mask >> i & 1) {\n     \
    \       v.push_back(a[i]);\n          }\n        }\n        if ((int)v.size()\
    \ != k) {\n          continue;\n        }\n        int peak[2]{INT_MIN, INT_MIN};\n\
    \        for (int i = 0; i < k; ++i) {\n          peak[i % 2] = std::max(peak[i\
    \ % 2], v[i]);\n        }\n        best = std::min(best, std::min(peak[0], peak[1]));\n\
    \      }\n      auto p = alternating_position_threshold_pick(a, k);\n      assert(p.threshold\
    \ == best && (int)p.indices.size() == k);\n      for (int i = 0; i < k; ++i) {\n\
    \        int j = p.indices[i];\n        assert(j >= 0 && j < n && (!i || p.indices[i\
    \ - 1] < j));\n        if (i % 2 == p.parity) {\n          assert(a[j] <= best);\n\
    \        }\n      }\n      ++checks;\n    }\n    auto sep = zero_sum_gap_separators(a);\n\
    \    assert(sep.has_value() == (std::find(a.begin(), a.end(), 0) == a.end()));\n\
    \    if (sep) {\n      best = n;\n      for (int mask = 0; mask < (1 << std::max(0,\
    \ n - 1)); ++mask) {\n        std::vector<L> v;\n        int c = 0;\n        for\
    \ (int i = 0; i < n; ++i) {\n          v.push_back(a[i]);\n          if (i + 1\
    \ < n && (mask >> i & 1)) {\n            v.push_back(100);\n            ++c;\n\
    \          }\n        }\n        if (safe(v)) {\n          best = std::min(best,\
    \ c);\n        }\n      }\n      assert((int)sep->before.size() == best);\n  \
    \    std::vector<L> v;\n      for (int i = 0; i < n; ++i) {\n        if (std::binary_search(sep->before.begin(),\
    \ sep->before.end(), i)) {\n          v.push_back(sep->value);\n        }\n  \
    \      v.push_back(a[i]);\n      }\n      assert(safe(v));\n    }\n    ++checks;\n\
    \    std::vector<LengthPricedInterval> iv(n);\n    for (auto &x : iv) {\n    \
    \  x.l = (int)(rng() % 10) - 4;\n      x.r = x.l + 1 + rng() % 5;\n      x.cost\
    \ = (int)(rng() % 15) - 5;\n    }\n    int len = 1 + rng() % 11;\n    best = 1000;\n\
    \    for (auto x : iv) {\n      for (auto y : iv) {\n        if (x.r <= y.l &&\
    \ x.r - x.l + y.r - y.l == len) {\n          best = std::min(best, x.cost + y.cost);\n\
    \        }\n      }\n    }\n    auto plan = fixed_total_disjoint_interval_pair(iv,\
    \ len);\n    assert(plan.has_value() == (best != 1000));\n    if (plan) {\n  \
    \    auto x = iv[plan->first], y = iv[plan->second];\n      assert(plan->cost\
    \ == best && x.r <= y.l && x.r - x.l + y.r - y.l == len &&\n             x.cost\
    \ + y.cost == best);\n    }\n    ++checks;\n    for (int &x : a) {\n      x =\
    \ rng() % 9;\n    }\n    int c = 1 + rng() % 7;\n    best = INT_MAX;\n    for\
    \ (int mask = 0; mask < (1 << std::max(0, n - 1)); ++mask) {\n      V group;\n\
    \      int cost = 0;\n      for (int i = 0; i < n; ++i) {\n        group.push_back(a[i]);\n\
    \        if (i + 1 == n || (mask >> i & 1)) {\n          std::sort(group.begin(),\
    \ group.end());\n          cost += std::accumulate(group.begin() + group.size()\
    \ / c, group.end(), 0);\n          group.clear();\n        }\n      }\n      best\
    \ = std::min(best, cost);\n    }\n    auto cb = consecutive_bundle_cashback(a,\
    \ c);\n    int cost = std::accumulate(a.begin(), a.end(), 0), end = 0;\n    for\
    \ (int i : cb.starts) {\n      assert(i >= end && i + c <= n);\n      cost -=\
    \ *std::min_element(a.begin() + i, a.begin() + i + c);\n      end = i + c;\n \
    \   }\n    assert(cb.cost == best && cost == best);\n    ++checks;\n    if (n)\
    \ {\n      int k = 1 + rng() % n;\n      U val = 0;\n      for (int mask = 0;\
    \ mask < (1 << (n - 1)); ++mask) {\n        int sum = 0, ct = 0;\n        U s\
    \ = ~U(0);\n        for (int i = 0; i < n; ++i) {\n          sum += a[i];\n  \
    \        if (i + 1 == n || (mask >> i & 1)) {\n            s &= sum;\n       \
    \     ++ct;\n            sum = 0;\n          }\n        }\n        if (ct == k)\
    \ {\n          val = std::max(val, s);\n        }\n      }\n      auto p = partition_sum_and_maximum(a,\
    \ k);\n      U result = ~U(0);\n      int l = 0;\n      for (int r : p.ends) {\n\
    \        assert(l < r && r <= n);\n        result &= std::accumulate(a.begin()\
    \ + l, a.begin() + r, U(0));\n        l = r;\n      }\n      assert(l == n &&\
    \ (int)p.ends.size() == k && result == val && p.value == val);\n      ++checks;\n\
    \    }\n    if (t < 300) {\n      int l1 = rng() % 4, l2 = rng() % 4, r1 = l1\
    \ + rng() % 4, r2 = l2 + rng() % 4, k = rng() % 7,\n          copies = 1 + rng()\
    \ % 3;\n      assert(replicated_interval_overlap_growth(copies, l1, r1, l2, r2,\
    \ k) ==\n             extension(copies, l1, r1, l2, r2, k));\n      ++checks;\n\
    \    }\n  }\n  bool overflow = false;\n  try {\n    (void)replicated_interval_overlap_growth(1,\
    \ 0, 0, 0, 0, LLONG_MAX);\n  } catch (const std::overflow_error &) {\n    overflow\
    \ = true;\n  }\n  assert(overflow);\n  auto rr = one_point_rising_run_repair({INT_MAX,\
    \ INT_MIN});\n  assert(rr.r - rr.l == 2);\n  std::cout << checks << \" independent\
    \ checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/OnePointRisingRunRepair.hpp
  - daily/algorithm/FixedTotalDisjointIntervalPair.hpp
  - daily/algorithm/ConsecutiveBundleCashback.hpp
  - daily/algorithm/PartitionSumAndMaximum.hpp
  - daily/algorithm/AlternatingPositionThresholdPick.hpp
  - daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp
  - daily/algorithm/ZeroSumGapSeparators.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_24.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_24.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_24.cpp
- /library/tests/sequence_transforms/range2_24.cpp.html
title: tests/sequence_transforms/range2_24.cpp
---
