---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CircularNeighborConsensus.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u5DE6\u53F3\u96A3\u63A5\u5024\u306E\u540C\u6642\
      \u30B3\u30D4\u30FC\u306B\u3088\u308B\u7B49\u5024\u5316\u306E\u6700\u5C0F\u56DE\
      \u6570\uFF08\u5024\u5225\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/DoublingStairWalkCounts.hpp
    title: "\u4E0A\u5411\u304D\u79FB\u52D5 2^j \u3068\u9023\u7D9A\u4E0D\u53EF\u306E\
      \ \u22121 \u79FB\u52D5\u306B\u3088\u308B\u76EE\u6A19\u5EA7\u6A19\u3078\u306E\
      \u624B\u9806\u6570"
  - icon: ':warning:'
    path: daily/algorithm/EqualMaximumEndpointIntervals.hpp
    title: "\u4E21\u7AEF\u306E\u5024\u304C\u3068\u3082\u306B\u533A\u9593\u6700\u5927\
      \u3068\u306A\u308B\u533A\u9593\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneSquaredTermMaxSubarray.hpp
    title: "\u4E00\u70B9\u3060\u3051\u4E8C\u4E57\u3057\u3066\u9023\u7D9A\u533A\u9593\
      \u306E\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedDifferenceProductTriplet.hpp
    title: "\u9806\u5E8F\u4ED8\u304D\u4E09\u70B9\u3067\u524D\u4E8C\u70B9\u306E\u5DEE\
      \u3068\u672B\u5C3E\u5024\u306E\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayDistinctCountOrder.hpp
    title: "\u5168\u9023\u7D9A\u533A\u9593\u306E\u76F8\u7570\u6570\u3092\u5C0F\u3055\
      \u3044\u9806\u306B\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/SubsetMinimumSpacingSum.hpp
    title: "\u6307\u5B9A\u500B\u6570\u306E\u5168\u9078\u3073\u65B9\u306B\u3064\u3044\
      \u3066\u6700\u5C0F\u306E\u5024\u9593\u9694\u3092\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnitDifferenceSubsequenceTotals.hpp
    title: "\u96A3\u63A5\u5024\u306E\u5DEE\u304C\u5E38\u306B1\u306E\u90E8\u5206\u5217\
      \u306E\u500B\u6570\u3068\u8981\u7D20\u7DCF\u548C"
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
    \ daily/algorithm/CircularNeighborConsensus.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/CircularNeighborConsensus.hpp\"\n#include \"daily/algorithm/OrderedDifferenceProductTriplet.hpp\"\
    \n#include \"daily/algorithm/EqualMaximumEndpointIntervals.hpp\"\n#include \"\
    daily/algorithm/SubarrayDistinctCountOrder.hpp\"\n#include \"daily/algorithm/DoublingStairWalkCounts.hpp\"\
    \n#include \"daily/algorithm/UnitDifferenceSubsequenceTotals.hpp\"\n#include \"\
    daily/algorithm/SubsetMinimumSpacingSum.hpp\"\n#include \"daily/algorithm/OneSquaredTermMaxSubarray.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ I = std::int64_t;\nusing T = std::array<int, 3>;\nusing U = std::uint64_t;\n\
    int main() {\n  std::mt19937 gen(450233);\n  int checks = 0, samples = 0;\n  for\
    \ (int it = 0; it < 850; ++it) {\n    int n = gen() % 11;\n    V a(n);\n    for\
    \ (int &x : a) {\n      x = int(gen() % 11) - 5;\n    }\n    auto ring = circular_neighbor_consensus(a);\n\
    \    std::set<int> values(a.begin(), a.end());\n    assert(ring.size() == values.size());\n\
    \    int o = 0;\n    for (int v : values) {\n      V cur(n);\n      for (int i\
    \ = 0; i < n; i++) {\n        cur[i] = a[i] == v;\n      }\n      int steps =\
    \ 0;\n      while (std::count(cur.begin(), cur.end(), 0)) {\n        V nxt(n);\n\
    \        for (int i = 0; i < n; i++) {\n          nxt[i] = cur[i] || cur[(i +\
    \ n - 1) % n] || cur[(i + 1) % n];\n        }\n        cur = nxt;\n        ++steps;\n\
    \      }\n      assert(ring[o].value == v && ring[o].rounds == steps);\n     \
    \ ++o;\n      ++checks;\n    }\n    std::optional<I> trip, squared;\n    T ti{},\
    \ si{};\n    for (int i = 0; i < n; i++) {\n      for (int j = i + 1; j < n; j++)\
    \ {\n        for (int k = j + 1; k < n; k++) {\n          I s = I(a[i] - a[j])\
    \ * a[k];\n          T x{i, j, k};\n          if (!trip || s > *trip) {\n    \
    \        trip = s;\n            ti = x;\n          }\n        }\n      }\n   \
    \ }\n    auto q = ordered_difference_product_triplet(a);\n    assert(bool(q) ==\
    \ bool(trip) && (!q || (q->score == *trip && q->indices == ti)));\n    ++checks;\n\
    \    V ds, eq(n);\n    for (int l = 0; l < n; l++) {\n      for (int r = l + 1;\
    \ r <= n; r++) {\n        auto e = a.begin() + l, f = a.begin() + r;\n       \
    \ std::set<int> distinct(e, f);\n        ds.push_back(int(distinct.size()));\n\
    \        if (a[l] == a[r - 1] && a[l] == *std::max_element(e, f)) {\n        \
    \  ++eq[r - 1];\n        }\n        for (int j = l; j < r; j++) {\n          I\
    \ s = 0;\n          for (int t = l; t < r; t++) {\n            s += t == j ? I(a[t])\
    \ * a[t] : a[t];\n          }\n          if (!squared || s > *squared) {\n   \
    \         squared = s;\n            si = {l, r, j};\n          }\n        }\n\
    \      }\n    }\n    auto sq = one_squared_term_max_subarray(a);\n    assert(bool(sq)\
    \ == bool(squared) &&\n           (!sq || (sq->sum == *squared && T({sq->l, sq->r,\
    \ sq->squared}) == si)));\n    ++checks;\n    assert(equal_maximum_endpoint_intervals(a)\
    \ == eq);\n    checks += n;\n    SubarrayDistinctCountOrder index(a);\n    std::sort(ds.begin(),\
    \ ds.end());\n    for (int k = -1; k <= n + 1; k++) {\n      assert(index.count_at_most(k)\
    \ ==\n             std::count_if(ds.begin(), ds.end(), [&](int x) { return x <=\
    \ k; }));\n      ++checks;\n    }\n    for (int j = 0; j < int(ds.size()); j++)\
    \ {\n      assert(index.kth(j + 1) == ds[j]);\n      ++checks;\n    }\n    assert(!index.kth(0)\
    \ && !index.kth(I(ds.size()) + 1));\n    constexpr I mod = 1000000007;\n    I\
    \ cnt = 0, sum = 0;\n    V power(n + 1);\n    for (int mask = 1; mask < (1 <<\
    \ n); mask++) {\n      V b;\n      for (int i = 0; i < n; i++) {\n        if (mask\
    \ >> i & 1) {\n          b.push_back(a[i]);\n        }\n      }\n      bool ok\
    \ = true;\n      for (int j = 1; j < int(b.size()); j++) {\n        ok = ok &&\
    \ std::abs(b[j] - b[j - 1]) == 1;\n      }\n      if (ok) {\n        cnt++;\n\
    \        sum += std::accumulate(b.begin(), b.end(), I(0));\n      }\n      if\
    \ (b.size() >= 2) {\n        int m = 100;\n        for (int x = 0; x < int(b.size());\
    \ x++) {\n          for (int y = 0; y < x; y++) {\n            m = std::min(m,\
    \ std::abs(b[x] - b[y]));\n          }\n        }\n        power[b.size()] +=\
    \ m;\n      }\n    }\n    auto good = unit_difference_subsequence_totals(a);\n\
    \    assert(good.count == cnt % mod && good.sum == (sum % mod + mod) % mod);\n\
    \    ++checks;\n    for (int k = 2; k <= n; k++) {\n      assert(subset_minimum_spacing_sum(a,\
    \ k) == power[k]);\n      ++checks;\n    }\n  }\n  std::array<U, 70> stair{};\n\
    \  auto dfs = [&](auto &&self, int pos, int up, bool down) -> void {\n    if (pos\
    \ < 0 || pos > 69) {\n      return;\n    }\n    ++stair[pos];\n    if (!down &&\
    \ pos > 0) {\n      self(self, pos - 1, up, true);\n    }\n    self(self, pos\
    \ + (1 << up), up + 1, false);\n  };\n  dfs(dfs, 1, 0, false);\n  for (int i =\
    \ 0; i < 67; i++) {\n    assert(doubling_stair_walk_counts(i) == stair[i]);\n\
    \    ++checks;\n  }\n  int mn = std::numeric_limits<int>::min(), mx = std::numeric_limits<int>::max();\n\
    \  assert(ordered_difference_product_triplet({mn, mx, mn})->score == (I(mn) -\
    \ mx) * mn);\n  assert(one_squared_term_max_subarray({mn, mx})->sum == I(mn) *\
    \ mn + mx);\n  assert(subset_minimum_spacing_sum({mn, mx}, 2) == (I(mx) - mn)\
    \ % 1000000007);\n  assert(doubling_stair_walk_counts(std::numeric_limits<std::uint32_t>::max())\
    \ == 33);\n  auto circ = [](V a) {\n    auto z = circular_neighbor_consensus(a);\n\
    \    int v = 999;\n    for (auto t : z) {\n      v = std::min(v, t.rounds);\n\
    \    }\n    return v;\n  };\n  assert(circ({1, 2, 1, 2}) == 1);\n  assert(circ({2,\
    \ 1, 3, 3, 2}) == 2);\n  assert(circ({5, 5, 5, 5}) == 0);\n  samples += 3;\n \
    \ auto trip = [](V a) { return std::max<I>(0, ordered_difference_product_triplet(a)->score);\
    \ };\n  assert(trip({12, 6, 1, 2, 7}) == 77);\n  assert(trip({1, 10, 3, 4, 19})\
    \ == 133);\n  assert(trip({1, 2, 3}) == 0);\n  samples += 3;\n  auto edge = [](V\
    \ a) {\n    auto q = equal_maximum_endpoint_intervals(a);\n    return std::accumulate(q.begin(),\
    \ q.end(), I(0));\n  };\n  assert(edge({1, 4, 3, 3, 2}) == 6);\n  assert(edge({3,\
    \ 3, 3}) == 6);\n  assert(edge({1}) == 1);\n  samples += 3;\n  auto med = [](V\
    \ a) {\n    I n = a.size();\n    return SubarrayDistinctCountOrder(a).kth((n *\
    \ (n + 1) / 2 + 1) / 2);\n  };\n  assert(med({1, 2, 3}) == 1);\n  assert(med({3,\
    \ 4, 3, 4, 5}) == 2);\n  assert(med({4, 3, 5, 4}) == 2);\n  samples += 3;\n  assert(doubling_stair_walk_counts(0)\
    \ == 2 && doubling_stair_walk_counts(1) == 4);\n  samples += 2;\n  assert(unit_difference_subsequence_totals({1,\
    \ 2, 1}).sum == 14 &&\n         unit_difference_subsequence_totals({3, 4, 5}).sum\
    \ == 40);\n  samples += 2;\n  assert(subset_minimum_spacing_sum({1, 2, 3, 4},\
    \ 3) == 4 &&\n         subset_minimum_spacing_sum({2, 2}, 2) == 0 &&\n       \
    \  subset_minimum_spacing_sum({4, 3, -1}, 2) == 10);\n  samples += 3;\n  std::cout\
    \ << checks << \" independent comparisons and \" << samples << \" LeetCode fixtures\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/CircularNeighborConsensus.hpp
  - daily/algorithm/OrderedDifferenceProductTriplet.hpp
  - daily/algorithm/EqualMaximumEndpointIntervals.hpp
  - daily/algorithm/SubarrayDistinctCountOrder.hpp
  - daily/algorithm/DoublingStairWalkCounts.hpp
  - daily/algorithm/UnitDifferenceSubsequenceTotals.hpp
  - daily/algorithm/SubsetMinimumSpacingSum.hpp
  - daily/algorithm/OneSquaredTermMaxSubarray.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_45.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_45.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_45.cpp
- /library/tests/sequence_transforms/range2_45.cpp.html
title: tests/sequence_transforms/range2_45.cpp
---
