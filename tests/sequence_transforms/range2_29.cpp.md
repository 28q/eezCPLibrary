---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ClosingTimeLastJobChoice.hpp
    title: "\u7DE0\u5207\u524D\u306B\u6700\u7D42\u30B8\u30E7\u30D6\u3092\u958B\u59CB\
      \u3059\u308B\u9078\u629E\u306E\u6700\u5927\u4FA1\u5024"
  - icon: ':warning:'
    path: daily/algorithm/ContainedSubsetSumSpectrum.hpp
    title: "\u5404\u90E8\u5206\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u90E8\u5206\
      \u96C6\u5408\u3092\u7DCF\u548C\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctBlockPartitionPrefixes.hpp
    title: "\u5404\u533A\u9593\u306E\u5024\u304C\u4E92\u3044\u306B\u7570\u306A\u308B\
      \u9023\u7D9A\u5206\u5272\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/EqualExtremeThreeBlockCuts.hpp
    title: "\u5DE6\u53F3\u306E\u6700\u5927\u5024\u3068\u4E2D\u592E\u306E\u6700\u5C0F\
      \u5024\u304C\u63C3\u3046\u4E09\u5206\u5272\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FourBlockSumSpread.hpp
    title: "\u56DB\u3064\u306E\u533A\u9593\u548C\u306E\u6700\u5927\u5024\u3068\u6700\
      \u5C0F\u5024\u306E\u5DEE\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PrefixCappedIncreasingQueries.hpp
    title: "\u63A5\u982D\u8F9E\u3068\u5024\u4E0A\u9650\u3054\u3068\u306E\u6700\u9577\
      \u5897\u52A0\u90E8\u5206\u5217"
  - icon: ':warning:'
    path: daily/algorithm/RisingLoadDeadlineSchedule.hpp
    title: "\u6642\u9593\u3068\u3068\u3082\u306B\u5897\u3048\u308B\u4ED5\u4E8B\u306E\
      \u51E6\u7406\u6642\u6700\u5927\u5024\u3092\u6291\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedOutwardSeatAssignment.hpp
    title: "\u4E26\u3079\u66FF\u3048\u5F8C\u306E\u91CD\u307F\u4ED8\u304D\u79FB\u52D5\
      \u8DDD\u96E2\u3092\u6700\u5927\u5316\u3059\u308B"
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
    \ daily/algorithm/ClosingTimeLastJobChoice.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/ClosingTimeLastJobChoice.hpp\"\n#include \"daily/algorithm/RisingLoadDeadlineSchedule.hpp\"\
    \n#include \"daily/algorithm/DistinctBlockPartitionPrefixes.hpp\"\n#include \"\
    daily/algorithm/EqualExtremeThreeBlockCuts.hpp\"\n#include \"daily/algorithm/FourBlockSumSpread.hpp\"\
    \n#include \"daily/algorithm/ContainedSubsetSumSpectrum.hpp\"\n#include \"daily/algorithm/WeightedOutwardSeatAssignment.hpp\"\
    \n#include \"daily/algorithm/PrefixCappedIncreasingQueries.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;\nusing V = std::vector<int>;\nusing I = std::int64_t;\n\
    using P = std::pair<int, int>;\nint main() {\n  std::mt19937 rng(290741);\n  int\
    \ checks = 0, samples = 0;\n  for (int t = 0; t < 750; ++t) {\n    int n = rng()\
    \ % 9, T = rng() % 15;\n    std::vector<P> a(n);\n    for (auto &[x, y] : a) {\n\
    \      x = rng() % 9;\n      y = int(rng() % 15) - 4;\n    }\n    int best = 0;\n\
    \    for (int m = 1; m < (1 << n); ++m) {\n      for (int last = 0; last < n;\
    \ ++last) {\n        if (m >> last & 1) {\n          int v = 0, tm = 0;\n    \
    \      for (int i = 0; i < n; ++i) {\n            if (m >> i & 1) {\n        \
    \      v += a[i].second;\n              if (i != last) {\n                tm +=\
    \ a[i].first;\n              }\n            }\n          }\n          if (tm <\
    \ T) {\n            best = std::max(best, v);\n          }\n        }\n      }\n\
    \    }\n    assert(closing_time_last_job_value(a, T) == best);\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 250; ++t) {\n    int n = rng() % 8;\n    std::vector<P>\
    \ a(n);\n    for (auto &[x, y] : a) {\n      x = rng() % 15;\n      y = rng()\
    \ % 9;\n    }\n    V v(n);\n    std::iota(v.begin(), v.end(), 0);\n    auto peak\
    \ = [&](const V &p) {\n      int best = 0;\n      for (int i = 0; i < n; ++i)\
    \ {\n        best = std::max(best, a[p[i]].first + i * a[p[i]].second);\n    \
    \  }\n      return best;\n    };\n    int val = 11000;\n    do {\n      val =\
    \ std::min(val, peak(v));\n    } while (std::next_permutation(v.begin(), v.end()));\n\
    \    auto q = rising_load_deadline_schedule(a);\n    assert(q.peak == val && peak(q.order)\
    \ == val);\n    std::sort(q.order.begin(), q.order.end());\n    assert(v == q.order);\n\
    \    ++checks;\n  }\n  for (int t = 0; t < 710; ++t) {\n    int n = rng() % 10,\
    \ m = 1 + rng() % 26;\n    V a(n);\n    for (int &i : a) {\n      i = int(rng()\
    \ % 6) - 3;\n    }\n    V expected(n + 1);\n    expected[0] = 1 % m;\n    for\
    \ (int k = 1; k <= n; ++k) {\n      for (int mask = 0; mask < (1 << (k - 1));\
    \ ++mask) {\n        std::set<int> seen;\n        bool ok = true;\n        for\
    \ (int i = 0; i < k; ++i) {\n          if (!seen.insert(a[i]).second) {\n    \
    \        ok = false;\n          }\n          if (mask >> i & 1) {\n          \
    \  seen.clear();\n          }\n        }\n        if (ok) {\n          expected[k]\
    \ = (expected[k] + 1) % m;\n        }\n      }\n    }\n    assert(distinct_block_partition_prefixes(a,\
    \ m) == expected);\n    ++checks;\n  }\n  for (int t = 0; t < 1100; ++t) {\n \
    \   int n = rng() % 14;\n    V a(n);\n    for (int &i : a) {\n      i = int(rng()\
    \ % 6) - 2;\n    }\n    if (n && t % 13 == 0) {\n      a[rng() % n] = INT32_MAX;\n\
    \    }\n    std::set<P> expected, actual;\n    for (int l = 1; l < n; ++l) {\n\
    \      for (int r = l + 1; r < n; ++r) {\n        int x = *std::max_element(a.begin(),\
    \ a.begin() + l),\n            y = *std::min_element(a.begin() + l, a.begin()\
    \ + r),\n            z = *std::max_element(a.begin() + r, a.end());\n        if\
    \ (x == y && y == z) {\n          expected.emplace(l, r);\n        }\n      }\n\
    \    }\n    auto p = equal_extreme_three_block_cuts(a);\n    for (auto [l, f,\
    \ g] : p.ranges) {\n      assert(f < g);\n      for (int r = f; r < g; ++r) {\n\
    \        assert(actual.emplace(l, r).second);\n      }\n    }\n    assert(actual\
    \ == expected && p.count == (I)expected.size());\n    ++checks;\n  }\n  for (int\
    \ t = 0; t < 600; ++t) {\n    int n = rng() % 13;\n    V a(n);\n    for (int &i\
    \ : a) {\n      i = 1 + rng() % 9;\n    }\n    auto p = four_block_sum_spread(a);\n\
    \    assert(bool(p) == (n >= 4));\n    if (p) {\n      auto spread = [&](int i,\
    \ int j, int k) {\n        V v{0, i, j, k, n};\n        I mn = INT64_MAX, mx =\
    \ 0;\n        for (int h = 0; h < 4; ++h) {\n          I x = std::accumulate(a.begin()\
    \ + v[h], a.begin() + v[h + 1], I(0));\n          mn = std::min(mn, x);\n    \
    \      mx = std::max(mx, x);\n        }\n        return mx - mn;\n      };\n \
    \     I b = INT64_MAX;\n      for (int i = 1; i < n; ++i) {\n        for (int\
    \ j = i + 1; j < n; ++j) {\n          for (int k = j + 1; k < n; ++k) {\n    \
    \        b = std::min(b, spread(i, j, k));\n          }\n        }\n      }\n\
    \      auto [i, j, k] = p->cuts;\n      assert(i > 0 && i < j && j < k && k <\
    \ n && spread(i, j, k) == b && p->spread == b);\n    }\n    ++checks;\n  }\n \
    \ for (int t = 0; t < 500; ++t) {\n    int n = rng() % 10, S = rng() % 13, mod\
    \ = 1 + rng() % 37;\n    V a(n), cnt(S + 1);\n    for (int &i : a) {\n      i\
    \ = rng() % 5;\n    }\n    for (int l = 0; l < n; ++l) {\n      for (int r = l\
    \ + 1; r <= n; ++r) {\n        for (int m = 0; m < (1 << (r - l)); ++m) {\n  \
    \        int sum = 0;\n          for (int i = l; i < r; ++i) {\n            if\
    \ (m >> (i - l) & 1) {\n              sum += a[i];\n            }\n          }\n\
    \          if (sum <= S) {\n            cnt[sum] = (cnt[sum] + 1) % mod;\n   \
    \       }\n        }\n      }\n    }\n    assert(contained_subset_sum_spectrum(a,\
    \ S, mod) == cnt);\n    ++checks;\n  }\n  for (int t = 0; t < 260; ++t) {\n  \
    \  int n = rng() % 9;\n    V a(n), v(n);\n    for (int &i : a) {\n      i = rng()\
    \ % 12;\n    }\n    std::iota(v.begin(), v.end(), 0);\n    I b = 0;\n    do {\n\
    \      I s = 0;\n      for (int i = 0; i < n; ++i) {\n        s += a[i] * std::abs(i\
    \ - v[i]);\n      }\n      b = std::max(b, s);\n    } while (std::next_permutation(v.begin(),\
    \ v.end()));\n    assert(weighted_outward_seat_assignment(a) == b);\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 560; ++t) {\n    int n = rng() % 10;\n    V a(n),\
    \ cnt;\n    for (int &i : a) {\n      i = int(rng() % 9) - 4;\n    }\n    std::vector<P>\
    \ qs;\n    for (int j = 0; j < 9; ++j) {\n      int r = rng() % (n + 1), x = int(rng()\
    \ % 11) - 5;\n      qs.emplace_back(r, x);\n      int best = 0;\n      for (int\
    \ s = 0; s < (1 << r); ++s) {\n        bool ok = true;\n        int end = -1000,\
    \ k = 0;\n        for (int i = 0; i < r; ++i) {\n          if (s >> i & 1) {\n\
    \            if (a[i] <= end || a[i] > x) {\n              ok = false;\n     \
    \       }\n            end = a[i];\n            ++k;\n          }\n        }\n\
    \        if (ok) {\n          best = std::max(best, k);\n        }\n      }\n\
    \      cnt.push_back(best);\n    }\n    assert(prefix_capped_increasing_queries(a,\
    \ qs) == cnt);\n    ++checks;\n  }\n  assert((closing_time_last_job_value({{10,\
    \ 10}, {100, 100}}, 60) == 110));\n  ++samples;\n  assert((closing_time_last_job_value({{10,\
    \ 10}, {10, 20}, {10, 30}}, 60) == 60));\n  ++samples;\n  assert((closing_time_last_job_value({{30,\
    \ 10}, {30, 20}, {30, 30}}, 60) == 50));\n  ++samples;\n  assert((closing_time_last_job_value({{15,\
    \ 23},\n                                       {20, 18},\n                   \
    \                    {13, 17},\n                                       {24, 12},\n\
    \                                       {18, 29},\n                          \
    \             {19, 27},\n                                       {23, 21},\n  \
    \                                     {18, 20},\n                            \
    \           {27, 15},\n                                       {22, 25}},\n   \
    \                                   100) == 145));\n  ++samples;\n  assert((rising_load_deadline_schedule({{5,\
    \ 6}, {12, 4}, {14, 7}, {21, 2}}).peak == 23));\n  ++samples;\n  assert((rising_load_deadline_schedule({{100,\
    \ 1}, {100, 1}, {100, 1}, {100, 1}, {100, 1}, {1, 30}})\n              .peak ==\
    \ 105));\n  ++samples;\n  assert((distinct_block_partition_prefixes({1, 2, 1,\
    \ 2, 2}).back() == 5));\n  ++samples;\n  assert((distinct_block_partition_prefixes({1,\
    \ 2, 3, 4, 5, 6}).back() == 32));\n  ++samples;\n  assert((four_block_sum_spread({3,\
    \ 2, 4, 1, 2})->spread == 2));\n  ++samples;\n  assert((four_block_sum_spread({10,\
    \ 71, 84, 33, 6, 47, 23, 25, 52, 64})->spread == 36));\n  ++samples;\n  assert((four_block_sum_spread({1,\
    \ 2, 3, 1000000000, 4, 5, 6})->spread == 999999994));\n  ++samples;\n  assert((contained_subset_sum_spectrum({2,\
    \ 2, 4}, 4).back() == 5));\n  ++samples;\n  assert((contained_subset_sum_spectrum({9,\
    \ 9, 9, 9, 9}, 8).back() == 0));\n  ++samples;\n  assert((contained_subset_sum_spectrum({3,\
    \ 1, 4, 1, 5, 9, 2, 6, 5, 3}, 10).back() == 152));\n  ++samples;\n  assert((weighted_outward_seat_assignment({1,\
    \ 3, 4, 2}) == 20));\n  ++samples;\n  assert((weighted_outward_seat_assignment({5,\
    \ 5, 6, 1, 1, 1}) == 58));\n  ++samples;\n  assert((weighted_outward_seat_assignment({8,\
    \ 6, 9, 1, 2, 1}) == 85));\n  ++samples;\n  assert(\n      (prefix_capped_increasing_queries({2,\
    \ 4, 1, 3, 3}, {{2, 5}, {5, 2}, {5, 3}}) == V{2, 1, 2}));\n  ++samples;\n  assert((prefix_capped_increasing_queries(\n\
    \              {2, 5, 6, 5, 2, 1, 7, 9, 7, 2},\n              {{7, 8}, {5, 2},\
    \ {2, 3}, {2, 6}, {7, 3}, {8, 9}, {9, 6}, {8, 7}}) ==\n          V{4, 1, 1, 2,\
    \ 1, 5, 3, 4}));\n  ++samples;\n  std::cout << checks << \" independent checks\
    \ and \" << samples << \" AtCoder samples\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ClosingTimeLastJobChoice.hpp
  - daily/algorithm/RisingLoadDeadlineSchedule.hpp
  - daily/algorithm/DistinctBlockPartitionPrefixes.hpp
  - daily/algorithm/EqualExtremeThreeBlockCuts.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/FourBlockSumSpread.hpp
  - daily/algorithm/ContainedSubsetSumSpectrum.hpp
  - daily/algorithm/WeightedOutwardSeatAssignment.hpp
  - daily/algorithm/PrefixCappedIncreasingQueries.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_29.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_29.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_29.cpp
- /library/tests/sequence_transforms/range2_29.cpp.html
title: tests/sequence_transforms/range2_29.cpp
---
