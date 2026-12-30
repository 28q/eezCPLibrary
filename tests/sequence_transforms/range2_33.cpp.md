---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentIncreasingRunPair.hpp
    title: "\u96A3\u63A5\u3059\u308B\u540C\u3058\u9577\u3055\u306E\u4E8C\u3064\u306E\
      \u72ED\u7FA9\u5897\u52A0\u533A\u9593\u3092\u6700\u9577\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CappedSlopeBuildingPeak.hpp
    title: "\u9AD8\u3055\u4E0A\u9650\u3068\u96A3\u63A5\u5DEE\u5236\u7D04\u306E\u3082\
      \u3068\u3067\u6700\u3082\u9AD8\u304F\u3067\u304D\u308B\u4F4D\u7F6E\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/GapLimitedSubsequenceSum.hpp
    title: "\u9078\u3076\u4F4D\u7F6E\u306E\u9593\u9694\u306B\u4E0A\u9650\u304C\u3042\
      \u308B\u6700\u5927\u90E8\u5206\u5217\u548C"
  - icon: ':warning:'
    path: daily/algorithm/NonemptySubsequenceDotProduct.hpp
    title: "\u4E8C\u5217\u306E\u540C\u3058\u9577\u3055\u306E\u975E\u7A7A\u90E8\u5206\
      \u5217\u3069\u3046\u3057\u306E\u5185\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SmallerSideSplitRewards.hpp
    title: "\u5206\u5272\u3057\u3066\u548C\u306E\u5C0F\u3055\u3044\u5074\u3092\u6B8B\
      \u3059\u53CD\u5FA9\u64CD\u4F5C\u306E\u7D2F\u7A4D\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayLengthSumBudget.hpp
    title: "\u9577\u3055\u3068\u7DCF\u548C\u306E\u7A4D\u304C\u3057\u304D\u3044\u5024\
      \u672A\u6E80\u306E\u533A\u9593\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayValueGapComponents.hpp
    title: "\u533A\u9593\u5185\u306E\u76F8\u7570\u306A\u308B\u5024\u306E\u9023\u7D9A\
      \u6574\u6570\u533A\u9593\u6570\u304B\u30891\u5F15\u3044\u305F\u5024\u306E\u7DCF\
      \u548C"
  - icon: ':warning:'
    path: daily/algorithm/TwoTargetSumShortestRanges.hpp
    title: "\u540C\u3058\u76EE\u6A19\u548C\u3092\u6301\u3064\u7D20\u306A\u4E8C\u533A\
      \u9593\u306E\u9577\u3055\u306E\u548C\u3092\u6700\u5C0F\u306B\u3059\u308B"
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
    \ daily/algorithm/GapLimitedSubsequenceSum.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include <bit>\n#include \"daily/algorithm/GapLimitedSubsequenceSum.hpp\"\
    \n#include \"daily/algorithm/NonemptySubsequenceDotProduct.hpp\"\n#include \"\
    daily/algorithm/TwoTargetSumShortestRanges.hpp\"\n#include \"daily/algorithm/SmallerSideSplitRewards.hpp\"\
    \n#include \"daily/algorithm/CappedSlopeBuildingPeak.hpp\"\n#include \"daily/algorithm/SubarrayLengthSumBudget.hpp\"\
    \n#include \"daily/algorithm/SubarrayValueGapComponents.hpp\"\n#include \"daily/algorithm/AdjacentIncreasingRunPair.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing I = std::int64_t;\nusing V\
    \ = std::vector<int>;\nusing P = std::pair<int, int>;\nstatic int game(const V\
    \ &a, int l, int r) {\n  if (r - l <= 1) {\n    return 0;\n  }\n  int best = 0;\n\
    \  for (int i = l + 1; i < r; ++i) {\n    int x = std::accumulate(a.begin() +\
    \ l, a.begin() + i, 0),\n        y = std::accumulate(a.begin() + i, a.begin()\
    \ + r, 0);\n    if (x <= y) {\n      best = std::max(best, x + game(a, l, i));\n\
    \    }\n    if (x >= y) {\n      best = std::max(best, y + game(a, i, r));\n \
    \   }\n  }\n  return best;\n}\nint main() {\n  std::mt19937 rng(337541);\n  int\
    \ checks = 0;\n  for (int t = 0; t < 850; ++t) {\n    int n = rng() % 12, k =\
    \ rng() % (n + 2);\n    V a(n);\n    for (int &i : a) {\n      i = int(rng() %\
    \ 19) - 10;\n    }\n    I best = INT64_MIN;\n    for (int s = 1; s < (1 << n);\
    \ ++s) {\n      I sum = 0;\n      int prev = -1;\n      bool ok = true;\n    \
    \  for (int i = 0; i < n; ++i) {\n        if (s >> i & 1) {\n          if (prev\
    \ >= 0 && i - prev > k) {\n            ok = false;\n          }\n          prev\
    \ = i;\n          sum += a[i];\n        }\n      }\n      if (ok) {\n        best\
    \ = std::max(best, sum);\n      }\n    }\n    auto q = gap_limited_subsequence_sum(a,\
    \ k);\n    assert(bool(q) == bool(n));\n    if (q) {\n      int prev = -1;\n \
    \     I v = 0;\n      assert(!q->indices.empty());\n      for (int i : q->indices)\
    \ {\n        assert(i >= 0 && i < n && i > prev && (prev < 0 || i - prev <= k));\n\
    \        prev = i;\n        v += a[i];\n      }\n      assert(q->sum == best &&\
    \ v == best);\n    }\n    ++checks;\n  }\n  for (int t = 0; t < 900; ++t) {\n\
    \    int n = rng() % 7, m = rng() % 7;\n    V a(n), b(m);\n    for (int &x : a)\
    \ {\n      x = int(rng() % 13) - 6;\n    }\n    for (int &x : b) {\n      x =\
    \ int(rng() % 13) - 6;\n    }\n    I best = INT64_MIN;\n    for (int s = 1; s\
    \ < (1 << n); ++s) {\n      for (int u = 1; u < (1 << m); ++u) {\n        if (std::popcount((unsigned)s)\
    \ == std::popcount((unsigned)u)) {\n          int i = 0, j = 0;\n          I v\
    \ = 0;\n          while (i < n && j < m) {\n            while (i < n && !(s >>\
    \ i & 1)) {\n              ++i;\n            }\n            while (j < m && !(u\
    \ >> j & 1)) {\n              ++j;\n            }\n            if (i < n && j\
    \ < m) {\n              v += a[i++] * b[j++];\n            }\n          }\n  \
    \        best = std::max(best, v);\n        }\n      }\n    }\n    auto q = nonempty_subsequence_dot_product(a,\
    \ b);\n    assert(bool(q) == bool(n && m));\n    if (q) {\n      assert(*q ==\
    \ best);\n    }\n    ++checks;\n  }\n  bool over = false;\n  try {\n    (void)nonempty_subsequence_dot_product(V(3,\
    \ INT32_MAX), V(3, INT32_MAX));\n  } catch (const std::overflow_error &) {\n \
    \   over = true;\n  }\n  assert(over);\n  for (int t = 0; t < 970; ++t) {\n  \
    \  int n = rng() % 12, goal = int(rng() % 11) - 5;\n    V a(n);\n    for (int\
    \ &x : a) {\n      x = int(rng() % 9) - 4;\n    }\n    std::vector<P> intervals;\n\
    \    for (int l = 0; l < n; ++l) {\n      for (int r = l + 1; r <= n; ++r) {\n\
    \        if (std::accumulate(a.begin() + l, a.begin() + r, 0) == goal) {\n   \
    \       intervals.emplace_back(l, r);\n        }\n      }\n    }\n    int best\
    \ = n + 1;\n    for (auto [l, r] : intervals) {\n      for (auto [i, j] : intervals)\
    \ {\n        if (r <= i) {\n          best = std::min(best, r - l + j - i);\n\
    \        }\n      }\n    }\n    auto q = two_target_sum_shortest_ranges(a, goal);\n\
    \    assert(bool(q) == (best != n + 1));\n    if (q) {\n      auto [l, r] = (*q)[0];\n\
    \      auto [i, j] = (*q)[1];\n      assert(r <= i && r - l + j - i == best &&\n\
    \             std::find(intervals.begin(), intervals.end(), P{l, r}) != intervals.end()\
    \ &&\n             std::find(intervals.begin(), intervals.end(), P{i, j}) != intervals.end());\n\
    \    }\n    ++checks;\n  }\n  assert(!two_target_sum_shortest_ranges({1}, INT64_MIN));\n\
    \  assert(!two_target_sum_shortest_ranges({-2}, INT64_MAX));\n  for (int t = 0;\
    \ t < 850; ++t) {\n    int n = rng() % 11;\n    V a(n);\n    for (int &i : a)\
    \ {\n      i = 1 + rng() % 10;\n    }\n    assert(smaller_side_split_rewards(a)\
    \ == game(a, 0, n));\n    ++checks;\n  }\n  for (int t = 0; t < 800; ++t) {\n\
    \    int n = 1 + rng() % 9;\n    std::vector<P> caps;\n    V best(n, -1), v(n);\n\
    \    for (int i = 0; i < n; ++i) {\n      if (rng() % 2) {\n        caps.emplace_back(i,\
    \ rng() % 8);\n      }\n    }\n    auto rec = [&](auto &&self, int i) -> void\
    \ {\n      if (i == n) {\n        for (auto [j, h] : caps) {\n          if (v[j]\
    \ > h) {\n            return;\n          }\n        }\n        for (int j = 0;\
    \ j < n; ++j) {\n          best[j] = std::max(best[j], v[j]);\n        }\n   \
    \     return;\n      }\n      for (int x = std::max(0, v[i - 1] - 1); x <= v[i\
    \ - 1] + 1; ++x) {\n        v[i] = x;\n        self(self, i + 1);\n      }\n \
    \   };\n    rec(rec, 1);\n    auto q = capped_slope_building_peak(n, caps);\n\
    \    assert(q.position >= 0 && q.position < n && best[q.position] == q.height\
    \ &&\n           q.height == *std::max_element(best.begin(), best.end()));\n \
    \   ++checks;\n  }\n  for (int t = 0; t < 1030; ++t) {\n    int n = rng() % 15,\
    \ K = int(rng() % 100) - 7;\n    V a(n);\n    for (int &i : a) {\n      i = rng()\
    \ % 7;\n    }\n    I cnt = 0;\n    for (int l = 0; l < n; ++l) {\n      for (int\
    \ r = l + 1; r <= n; ++r) {\n        if ((r - l) * std::accumulate(a.begin() +\
    \ l, a.begin() + r, 0) < K) {\n          ++cnt;\n        }\n      }\n    }\n \
    \   assert(subarray_length_sum_budget(a, K) == cnt);\n    ++checks;\n  }\n  for\
    \ (int t = 0; t < 870; ++t) {\n    int n = rng() % 12;\n    V a(n);\n    for (int\
    \ &i : a) {\n      i = int(rng() % 10) - 4;\n    }\n    if (n && t % 10 == 0)\
    \ {\n      a.front() = INT32_MAX;\n      a.back() = INT32_MIN;\n    }\n    I cnt\
    \ = 0;\n    for (int i = 0; i < n; ++i) {\n      for (int j = i + 1; j <= n; ++j)\
    \ {\n        std::set<int> s(a.begin() + i, a.begin() + j);\n        for (auto\
    \ it = std::next(s.begin()); it != s.end(); ++it) {\n          if (I(*it) - *std::prev(it)\
    \ > 1) {\n            ++cnt;\n          }\n        }\n      }\n    }\n    assert(subarray_value_gap_components(a)\
    \ == cnt);\n    ++checks;\n  }\n  for (int t = 0; t < 1200; ++t) {\n    int n\
    \ = rng() % 15;\n    V a(n);\n    for (int &i : a) {\n      i = rng() % 6;\n \
    \   }\n    auto run = [&](int l, int k) {\n      for (int i = l + 1; i < l + k;\
    \ ++i) {\n        if (a[i] <= a[i - 1]) {\n          return false;\n        }\n\
    \      }\n      return true;\n    };\n    int b = 0;\n    for (int l = 0; l <\
    \ n; ++l) {\n      for (int k = 1; l + 2 * k <= n; ++k) {\n        if (run(l,\
    \ k) && run(l + k, k)) {\n          b = std::max(b, k);\n        }\n      }\n\
    \    }\n    auto q = adjacent_increasing_run_pair(a);\n    assert(q.length ==\
    \ b && q.left >= 0 && q.left + 2 * b <= n && run(q.left, b) &&\n           run(q.left\
    \ + b, b));\n    ++checks;\n  }\n  std::cout << checks << \" independent checks\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/GapLimitedSubsequenceSum.hpp
  - daily/algorithm/NonemptySubsequenceDotProduct.hpp
  - daily/algorithm/TwoTargetSumShortestRanges.hpp
  - daily/algorithm/SmallerSideSplitRewards.hpp
  - daily/algorithm/CappedSlopeBuildingPeak.hpp
  - daily/algorithm/SubarrayLengthSumBudget.hpp
  - daily/algorithm/SubarrayValueGapComponents.hpp
  - daily/algorithm/AdjacentIncreasingRunPair.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_33.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_33.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_33.cpp
- /library/tests/sequence_transforms/range2_33.cpp.html
title: tests/sequence_transforms/range2_33.cpp
---
