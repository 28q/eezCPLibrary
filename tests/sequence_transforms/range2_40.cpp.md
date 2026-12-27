---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BoundedAlphabetLisWords.hpp
    title: "\u6709\u9650\u30A2\u30EB\u30D5\u30A1\u30D9\u30C3\u30C8\u306E\u5217\u3092\
      \u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\u306E\u9577\u3055\u5225\u306B\u6570\
      \u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EditableHistogramStrokeCost.hpp
    title: "\u9AD8\u3055\u5909\u66F4\u3092 K \u5217\u307E\u3067\u8A31\u3057\u3066\u30D2\
      \u30B9\u30C8\u30B0\u30E9\u30E0\u306E\u6A2A\u5857\u308A\u56DE\u6570\u3092\u6700\
      \u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HalfThresholdRemovalRounds.hpp
    title: "\u500B\u5225\u306B\u5148\u53D6\u308A\u3057\u3066\u6700\u5927\u5024\u306E\
      \u534A\u5206\u8D85\u3092\u6D88\u3059\u30E9\u30A6\u30F3\u30C9\u6570\u3092\u6E1B\
      \u3089\u3059"
  - icon: ':warning:'
    path: daily/algorithm/LengthEqualsSumRemainder.hpp
    title: "\u533A\u9593\u306E\u8981\u7D20\u6570\u304C\u533A\u9593\u548C\u306E\u5270\
      \u4F59\u306B\u7B49\u3057\u3044\u533A\u9593\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NestedSubsetSumTotals.hpp
    title: "\u5185\u5074\u90E8\u5206\u96C6\u5408\u306E\u548C\u5225\u306B\u5305\u542B\
      \u3059\u308B\u90E8\u5206\u96C6\u5408\u5BFE\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp
    title: "\u7E70\u308A\u8FD4\u3059\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u5217\
      \u3092\u5358\u8272\u5316\u3059\u308B\u6700\u5C11\u53CD\u8EE2\u56DE\u6570\u306E\
      \u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayRankOwnership.hpp
    title: "\u5404\u8981\u7D20\u304C\u533A\u9593\u5185\u3067\u7B2C k \u6700\u5927\u306B\
      \u306A\u308B\u533A\u9593\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubsequenceEndpointOrderCounts.hpp
    title: "\u90E8\u5206\u5217\u306E\u4E21\u7AEF\u306E\u5927\u5C0F\u95A2\u4FC2\u5225\
      \u306B\u9078\u629E\u6570\u3092\u6570\u3048\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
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
    \ daily/algorithm/EditableHistogramStrokeCost.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/EditableHistogramStrokeCost.hpp\"\n#include \"\
    daily/algorithm/SubsequenceEndpointOrderCounts.hpp\"\n#include \"daily/algorithm/BoundedAlphabetLisWords.hpp\"\
    \n#include \"daily/algorithm/LengthEqualsSumRemainder.hpp\"\n#include \"daily/algorithm/HalfThresholdRemovalRounds.hpp\"\
    \n#include \"daily/algorithm/SubarrayRankOwnership.hpp\"\n#include \"daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp\"\
    \n#include \"daily/algorithm/NestedSubsetSumTotals.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\n#include <queue>\n\
    using namespace eez::daily;\nusing I = std::int64_t;\nusing V = std::vector<int>;\n\
    int main() {\n  std::mt19937 g(401222);\n  int checks = 0, samples = 0;\n  for\
    \ (int t = 0; t < 450; ++t) {\n    int n = 1 + g() % 7, k = g() % (n + 1), H =\
    \ 1 + g() % 4;\n    V a(n), v(n);\n    for (int &x : a) {\n      x = g() % (H\
    \ + 1);\n    }\n    int best = 1000;\n    auto go = [&](auto &&self, int i, int\
    \ use, int cost) -> void {\n      if (use > k) {\n        return;\n      }\n \
    \     if (i == n) {\n        best = std::min(best, cost);\n        return;\n \
    \     }\n      for (int x = 0; x <= H; ++x) {\n        v[i] = x;\n        self(self,\
    \ i + 1, use + (x != a[i]), cost + std::max(0, x - (i ? v[i - 1] : 0)));\n   \
    \   }\n    };\n    go(go, 0, 0, 0);\n    assert(editable_histogram_stroke_cost(a,\
    \ k) == best);\n    ++checks;\n  }\n  for (int t = 0; t < 800; ++t) {\n    int\
    \ n = g() % 13;\n    V a(n);\n    for (int &v : a) {\n      v = int(g() % 7) -\
    \ 3;\n    }\n    std::array<int, 3> count{};\n    for (unsigned s = 1; s < (1u\
    \ << n); ++s) {\n      if (std::popcount(s) < 2) {\n        continue;\n      }\n\
    \      int l = std::countr_zero(s), r = int(std::bit_width(s)) - 1;\n      ++count[a[l]\
    \ < a[r] ? 0 : a[l] == a[r] ? 1 : 2];\n    }\n    assert(subsequence_endpoint_order_counts(a)\
    \ == count);\n    ++checks;\n  }\n  for (int m = 0; m <= 5; ++m) {\n    for (int\
    \ n = 0; n <= 7; ++n) {\n      V a(n), hist(m + 1);\n      auto go = [&](auto\
    \ &&self, int i) -> void {\n        if (i == n) {\n          V v(n, 1);\n    \
    \      int longest = 0;\n          for (int p = 0; p < n; ++p) {\n           \
    \ for (int j = 0; j < p; ++j) {\n              if (a[j] < a[p]) {\n          \
    \      v[p] = std::max(v[p], v[j] + 1);\n              }\n            }\n    \
    \        longest = std::max(longest, v[p]);\n          }\n          ++hist[longest];\n\
    \          return;\n        }\n        for (int x = 0; x < m; ++x) {\n       \
    \   a[i] = x;\n          self(self, i + 1);\n        }\n      };\n      go(go,\
    \ 0);\n      for (int k = 0; k <= m; ++k) {\n        assert(bounded_alphabet_lis_words(n,\
    \ m, k) == V(hist.begin(), hist.begin() + k + 1));\n        ++checks;\n      }\n\
    \    }\n  }\n  for (int t = 0; t < 1200; ++t) {\n    int n = g() % 30, k = 1 +\
    \ g() % 10;\n    V a(n), cnt(n);\n    for (int &v : a) {\n      v = int(g() %\
    \ 17) - 8;\n    }\n    for (int l = 0; l < n; ++l) {\n      I z = 0;\n      for\
    \ (int r = l; r < n; ++r) {\n        z += a[r];\n        cnt[r] += int((z % k\
    \ + k) % k == r - l + 1);\n      }\n    }\n    auto q = length_equals_sum_remainder(a,\
    \ k);\n    assert(q.ending == cnt && q.total == std::accumulate(cnt.begin(), cnt.end(),\
    \ 0LL));\n    ++checks;\n  }\n  for (int t = 0; t < 650; ++t) {\n    int n = g()\
    \ % 12, k = g() % (n + 1);\n    V a(n);\n    for (int &x : a) {\n      x = 1 +\
    \ g() % 41;\n    }\n    std::pair<int, int> best{10000, 10000};\n    for (unsigned\
    \ s = 0; s < (1u << n); ++s) {\n      int del = std::popcount(s);\n      if (del\
    \ > k) {\n        continue;\n      }\n      V v;\n      for (int i = 0; i < n;\
    \ ++i) {\n        if (!(s >> i & 1)) {\n          v.push_back(a[i]);\n       \
    \ }\n      }\n      int steps = 0;\n      while (!v.empty()) {\n        int top\
    \ = *std::max_element(v.begin(), v.end());\n        std::erase_if(v, [&](int x)\
    \ { return 2 * x > top; });\n        ++steps;\n      }\n      best = std::min(best,\
    \ std::pair{steps, del});\n    }\n    auto q = half_threshold_removal_rounds(a,\
    \ k);\n    assert((std::pair{q.rounds, q.individual} == best));\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 600; ++t) {\n    int n = g() % 14;\n    V a(n);\n\
    \    for (int &v : a) {\n      v = int(g() % 7) - 3;\n    }\n    std::vector<std::vector<I>>\
    \ cnt(n + 2, std::vector<I>(n));\n    for (int l = 0; l < n; ++l) {\n      for\
    \ (int r = l; r < n; ++r) {\n        V v;\n        for (int i = l; i <= r; ++i)\
    \ {\n          v.push_back(i);\n        }\n        std::stable_sort(v.begin(),\
    \ v.end(), [&](int i, int j) { return a[i] > a[j]; });\n        for (int j = 0;\
    \ j < int(v.size()); ++j) {\n          ++cnt[j + 1][v[j]];\n        }\n      }\n\
    \    }\n    for (int k = 1; k <= n + 1; ++k) {\n      assert(subarray_rank_ownership(a,\
    \ k) == cnt[k]);\n      ++checks;\n    }\n  }\n  for (int n = 1; n <= 9; ++n)\
    \ {\n    V dist(1 << n, -1);\n    std::queue<int> q;\n    q.push(0);\n    q.push((1\
    \ << n) - 1);\n    dist[0] = dist.back() = 0;\n    while (!q.empty()) {\n    \
    \  int x = q.front();\n      q.pop();\n      for (int l = 0; l < n; ++l) {\n \
    \       int mask = 0;\n        for (int r = l; r < n; ++r) {\n          mask |=\
    \ 1 << r;\n          int y = x ^ mask;\n          if (dist[y] < 0) {\n       \
    \     dist[y] = dist[x] + 1;\n            q.push(y);\n          }\n        }\n\
    \      }\n    }\n    for (int d = 1; d <= n; ++d) {\n      if (n % d == 0) {\n\
    \        int count = 1;\n        for (int i = 0; i < d; ++i) {\n          count\
    \ *= 3;\n        }\n        for (int p = 0; p < count; ++p) {\n          int z\
    \ = p;\n          std::string s;\n          for (int i = 0; i < d; ++i) {\n  \
    \          s.push_back(\"01?\"[z % 3]);\n            z /= 3;\n          }\n  \
    \        int sum = 0;\n          for (int v = 0; v < (1 << n); ++v) {\n      \
    \      bool yes = true;\n            for (int i = 0; i < n; ++i) {\n         \
    \     char c = s[i % d];\n              if (c != '?' && c - '0' != (v >> i & 1))\
    \ {\n                yes = false;\n                break;\n              }\n \
    \           }\n            if (yes) {\n              sum += dist[v];\n       \
    \     }\n          }\n          assert(repeated_wildcard_uniform_flip_total(s,\
    \ n / d) == sum);\n          ++checks;\n        }\n      }\n    }\n  }\n  for\
    \ (int t = 0; t < 400; ++t) {\n    int n = g() % 9, s = g() % 18, m = 1 + g()\
    \ % 100;\n    V a(n), cnt(s + 1);\n    for (int &v : a) {\n      v = g() % 6;\n\
    \    }\n    for (int ext = 1; ext < (1 << n); ++ext) {\n      for (int in = ext;\
    \ in; in = (in - 1) & ext) {\n        int z = 0;\n        for (int j = 0; j <\
    \ n; ++j) {\n          if (in >> j & 1) {\n            z += a[j];\n          }\n\
    \        }\n        if (z <= s) {\n          cnt[z] = (cnt[z] + 1) % m;\n    \
    \    }\n      }\n    }\n    assert(nested_subset_sum_totals(a, s, m) == cnt);\n\
    \    ++checks;\n  }\n\n  assert(editable_histogram_stroke_cost({2, 3, 4, 1}, 1)\
    \ == 3LL);\n  ++samples;\n  assert(editable_histogram_stroke_cost({8, 6, 9, 1,\
    \ 2, 1}, 2) == 7LL);\n  ++samples;\n  assert(editable_histogram_stroke_cost(\n\
    \             {1, 1000000000, 1, 1000000000, 1, 1000000000, 1, 1000000000, 1,\
    \ 1000000000}, 0) ==\n         4999999996LL);\n  ++samples;\n  {\n    auto q =\
    \ subsequence_endpoint_order_counts({1, 2, 1});\n    assert((q[0] + q[1]) % 998244353\
    \ == 3);\n  }\n  ++samples;\n  {\n    auto q = subsequence_endpoint_order_counts({1,\
    \ 2, 2});\n    assert((q[0] + q[1]) % 998244353 == 4);\n  }\n  ++samples;\n  {\n\
    \    auto q = subsequence_endpoint_order_counts({3, 2, 1});\n    assert((q[0]\
    \ + q[1]) % 998244353 == 0);\n  }\n  ++samples;\n  {\n    auto q =\n        subsequence_endpoint_order_counts({198495780,\
    \ 28463047, 859606611, 212983738, 946249513,\n                               \
    \            789612890, 782044670, 700201033, 367981604, 302538501});\n    assert((q[0]\
    \ + q[1]) % 998244353 == 830);\n  }\n  ++samples;\n  assert(bounded_alphabet_lis_words(4,\
    \ 5, 3)[3] == 135);\n  ++samples;\n  assert(bounded_alphabet_lis_words(3, 4, 3)[3]\
    \ == 4);\n  ++samples;\n  assert(bounded_alphabet_lis_words(111, 3, 3)[3] == 144980434);\n\
    \  ++samples;\n  {\n    auto q = half_threshold_removal_rounds({2, 3, 4, 9}, 1);\n\
    \    assert(q.rounds == 2 && q.individual == 1);\n  }\n  ++samples;\n  {\n   \
    \ auto q = half_threshold_removal_rounds({2, 3, 5}, 3);\n    assert(q.rounds ==\
    \ 0 && q.individual == 3);\n  }\n  ++samples;\n  {\n    auto q = half_threshold_removal_rounds({137,\
    \ 55, 56, 60, 27, 28, 133, 56, 55}, 8);\n    assert(q.rounds == 1 && q.individual\
    \ == 4);\n  }\n  ++samples;\n  {\n    V a{2, 3, 1};\n    auto q = subarray_rank_ownership(a,\
    \ 2);\n    assert(std::inner_product(a.begin(), a.end(), q.begin(), 0LL) == 5);\n\
    \  }\n  ++samples;\n  {\n    V a{1, 2, 3, 4, 5};\n    auto q = subarray_rank_ownership(a,\
    \ 2);\n    assert(std::inner_product(a.begin(), a.end(), q.begin(), 0LL) == 30);\n\
    \  }\n  ++samples;\n  {\n    V a{8, 2, 7, 3, 4, 5, 6, 1};\n    auto q = subarray_rank_ownership(a,\
    \ 2);\n    assert(std::inner_product(a.begin(), a.end(), q.begin(), 0LL) == 136);\n\
    \  }\n  ++samples;\n  assert(repeated_wildcard_uniform_flip_total(\"101\", 2)\
    \ == 2);\n  ++samples;\n  assert(repeated_wildcard_uniform_flip_total(\"?0?\"\
    , 1) == 3);\n  ++samples;\n  assert(repeated_wildcard_uniform_flip_total(\"10111?10??1101??1?00?1?01??00010?0?1??\"\
    ,\n                                              998244353) == 235562598);\n \
    \ ++samples;\n  assert(nested_subset_sum_totals({2, 2, 4}, 4)[4] == 6);\n  ++samples;\n\
    \  assert(nested_subset_sum_totals({9, 9, 9, 9, 9}, 8)[8] == 0);\n  ++samples;\n\
    \  assert(nested_subset_sum_totals({3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, 10)[10] ==\
    \ 3296);\n  ++samples;\n  std::cout << checks << \" independent checks and \"\
    \ << samples << \" AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/EditableHistogramStrokeCost.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/SubsequenceEndpointOrderCounts.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/BoundedAlphabetLisWords.hpp
  - daily/algorithm/LengthEqualsSumRemainder.hpp
  - daily/algorithm/HalfThresholdRemovalRounds.hpp
  - daily/algorithm/SubarrayRankOwnership.hpp
  - daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp
  - daily/algorithm/NestedSubsetSumTotals.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_40.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_40.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_40.cpp
- /library/tests/sequence_transforms/range2_40.cpp.html
title: tests/sequence_transforms/range2_40.cpp
---
