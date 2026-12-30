---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/JointPrefixMaximumAverage.hpp
    title: "\u4E8C\u5217\u304B\u3089\u7A7A\u3067\u306A\u3044\u63A5\u982D\u8F9E\u3092\
      \u4E00\u3064\u305A\u3064\u9078\u3073\u5E73\u5747\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/NarrowRoadPushSequence.hpp
    title: "\u6607\u9806\u306E\u76F8\u7570\u306A\u308B\u6574\u6570\u5EA7\u6A19\u306E\
      \u4E00\u70B9\u79FB\u52D5\u3068\u885D\u7A81\u89E3\u6D88\u306E\u7DCF\u79FB\u52D5\
      \u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/SeparatedNeighborValueWalks.hpp
    title: "\u96A3\u308A\u5408\u3046\u5024\u304C\u4E00\u5B9A\u8DDD\u96E2\u4EE5\u4E0A\
      \u96E2\u308C\u308B\u5217\u3092\u672B\u5C3E\u5024\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareCostSequencePartition.hpp
    title: "\u5404\u533A\u9593\u548C\u306E\u4E8C\u4E57\u548C\u3092\u6700\u5C0F\u5316\
      \u3059\u308B\u56FA\u5B9A\u500B\u6570\u306E\u5206\u5272"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayMinimumSumProductTotal.hpp
    title: "\u5404\u533A\u9593\u306E\u6700\u5C0F\u5024\u3068\u7DCF\u548C\u306E\u7A4D\
      \u3092\u5168\u533A\u9593\u3067\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UniformSingleOverwriteExpectation.hpp
    title: "\u533A\u9593\u306E\u4E00\u8981\u7D20\u3092\u4E00\u69D8\u306B\u9078\u3076\
      \u4E0A\u66F8\u304D\u5F8C\u306E\u671F\u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/WindowHistogramAdvertisement.hpp
    title: "\u5404\u56FA\u5B9A\u9577\u7A93\u306B\u53CE\u307E\u308B\u30D2\u30B9\u30C8\
      \u30B0\u30E9\u30E0\u5185\u306E\u6700\u5927\u9577\u65B9\u5F62"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/DualSegmentTree.hpp
    title: "\u53CC\u5BFE\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u9806\u5E8F\u4ED8\
      \u304D\u533A\u9593\u4F5C\u7528\u3068\u4E00\u70B9\u53D6\u5F97\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/dp/DivideConquerDP.hpp
    title: "\u5206\u5272\u7D71\u6CBB DP \u6700\u9069\u5316\uFF08\u6700\u5DE6\u6700\
      \u5C0F\u4F4D\u7F6E\u304C\u5358\u8ABF\u306A\u884C\u5217\uFF09"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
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
    \ daily/algorithm/SubarrayMinimumSumProductTotal.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/SubarrayMinimumSumProductTotal.hpp\"\n#include\
    \ \"daily/algorithm/SquareCostSequencePartition.hpp\"\n#include \"daily/algorithm/JointPrefixMaximumAverage.hpp\"\
    \n#include \"daily/algorithm/WindowHistogramAdvertisement.hpp\"\n#include \"daily/algorithm/UniformSingleOverwriteExpectation.hpp\"\
    \n#include \"daily/algorithm/NarrowRoadPushSequence.hpp\"\n#include \"daily/algorithm/SeparatedNeighborValueWalks.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    using namespace eez::daily;\nusing V = std::vector<int>;\nusing I = std::int64_t;\n\
    using P = std::pair<int, int>;\nconstexpr I mod = 998244353;\nstatic I powmod(I\
    \ a, I n) {\n  I b = 1;\n  for (; n; n /= 2, a = a * a % mod) {\n    if (n % 2)\
    \ {\n      b = b * a % mod;\n    }\n  }\n  return b;\n}\nint main() {\n  std::mt19937\
    \ g(305713);\n  int checks = 0;\n  for (int t = 0; t < 1400; ++t) {\n    int n\
    \ = g() % 16, m = 1 + g() % 70;\n    V a(n);\n    for (int &x : a) {\n      x\
    \ = int(g() % 21) - 10;\n    }\n    I total = 0;\n    for (int l = 0; l < n; ++l)\
    \ {\n      for (int r = l + 1; r <= n; ++r) {\n        I s = std::accumulate(a.begin()\
    \ + l, a.begin() + r, I(0));\n        total += s * *std::min_element(a.begin()\
    \ + l, a.begin() + r);\n      }\n    }\n    assert(subarray_minimum_sum_product_total(a,\
    \ m) == (total % m + m) % m);\n    ++checks;\n  }\n  for (int t = 0; t < 650;\
    \ ++t) {\n    int n = g() % 11, k = g() % 12;\n    V a(n);\n    for (int &x :\
    \ a) {\n      x = g() % 9;\n    }\n    auto z = square_cost_sequence_partition(a,\
    \ k);\n    assert(bool(z) == (!n ? !k : k >= 1 && k <= n));\n    if (z) {\n  \
    \    I b = n ? INT64_MAX : 0;\n      for (int s = 0; s < (1 << std::max(0, n -\
    \ 1)); ++s) {\n        int c = 0, val = 0;\n        I sum = 0;\n        for (int\
    \ i = 0; i < n; ++i) {\n          val += a[i];\n          if (i == n - 1 || ((s\
    \ >> i) & 1)) {\n            sum += val * val;\n            val = 0;\n       \
    \     ++c;\n          }\n        }\n        if (c == k) {\n          b = std::min(b,\
    \ sum);\n        }\n      }\n      int prev = 0;\n      I sum = 0;\n      for\
    \ (int x : z->ends) {\n        assert(x > prev && x <= n);\n        I v = std::accumulate(a.begin()\
    \ + prev, a.begin() + x, I(0));\n        sum += v * v;\n        prev = x;\n  \
    \    }\n      assert(prev == n && (int)z->ends.size() == k && sum == b && z->cost\
    \ == b);\n    }\n    ++checks;\n  }\n  for (int t = 0; t < 1200; ++t) {\n    int\
    \ n = g() % 12, m = g() % 10;\n    V a(n), b(m);\n    for (int &x : a) {\n   \
    \   x = int(g() % 17) - 8;\n    }\n    for (int &x : b) {\n      x = int(g() %\
    \ 17) - 8;\n    }\n    auto q = joint_prefix_maximum_average(a, b);\n    assert(bool(q)\
    \ == bool(n && m));\n    if (q) {\n      int ii = 0, jj = 0;\n      I score =\
    \ 0;\n      for (int i = 1; i <= n; ++i) {\n        for (int j = 1; j <= m; ++j)\
    \ {\n          I sum = std::accumulate(a.begin(), a.begin() + i, I(0)) +\n   \
    \               std::accumulate(b.begin(), b.begin() + j, I(0));\n          if\
    \ (!ii || sum * (ii + jj) > score * (i + j)) {\n            ii = i;\n        \
    \    jj = j;\n            score = sum;\n          }\n        }\n      }\n    \
    \  assert(q->first == ii && q->second == jj && q->sum == score);\n    }\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 1250; ++t) {\n    int n = g() % 14;\n    V a(n);\n\
    \    for (int &x : a) {\n      x = g() % 20;\n    }\n    for (int w = 1; w <=\
    \ n + 1; ++w) {\n      std::vector<I> expect;\n      for (int s = 0; s + w <=\
    \ n; ++s) {\n        I best = 0;\n        for (int l = s; l < s + w; ++l) {\n\
    \          int low = INT32_MAX;\n          for (int r = l; r < s + w; ++r) {\n\
    \            low = std::min(low, a[r]);\n            best = std::max(best, I(low)\
    \ * (r - l + 1));\n          }\n        }\n        expect.push_back(best);\n \
    \     }\n      assert(window_histogram_advertisement(a, w) == expect);\n     \
    \ ++checks;\n    }\n  }\n  for (int t = 0; t < 600; ++t) {\n    int n = 1 + g()\
    \ % 5, k = g() % 6;\n    V a(n);\n    for (int &x : a) {\n      x = int(g() %\
    \ 8) - 3;\n    }\n    std::vector<std::array<int, 3>> ops;\n    for (int j = 0;\
    \ j < k; ++j) {\n      int l = g() % n, r = l + 1 + g() % (n - l);\n      ops.push_back({l,\
    \ r, int(g() % 12) - 7});\n    }\n    I count = 0;\n    std::vector<I> sum(n);\n\
    \    auto rec = [&](auto &&self, int i) -> void {\n      if (i == k) {\n     \
    \   ++count;\n        for (int x = 0; x < n; ++x) {\n          sum[x] += a[x];\n\
    \        }\n        return;\n      }\n      auto [l, r, val] = ops[i];\n     \
    \ for (int j = l; j < r; ++j) {\n        int before = a[j];\n        a[j] = val;\n\
    \        self(self, i + 1);\n        a[j] = before;\n      }\n    };\n    rec(rec,\
    \ 0);\n    auto z = uniform_single_overwrite_expectation(a, ops);\n    for (int\
    \ i = 0; i < n; ++i) {\n      assert(z[i] == (sum[i] % mod + mod) % mod * powmod(count,\
    \ mod - 2) % mod);\n    }\n    ++checks;\n  }\n  for (int t = 0; t < 810; ++t)\
    \ {\n    int n = 1 + g() % 12, k = g() % 30;\n    V a(n);\n    int x = -7;\n \
    \   for (int &i : a) {\n      x += 1 + g() % 4;\n      i = x;\n    }\n    std::vector<I>\
    \ w(a.begin(), a.end()), cost;\n    std::vector<P> ops;\n    for (int j = 0; j\
    \ < k; ++j) {\n      int i = g() % n, z = int(g() % 41) - 16;\n      I steps =\
    \ 0;\n      ops.emplace_back(i, z);\n      while (w[i] != z) {\n        if (w[i]\
    \ < z) {\n          int r = i;\n          while (r + 1 < n && w[r + 1] == w[r]\
    \ + 1) {\n            ++r;\n          }\n          for (int h = i; h <= r; ++h)\
    \ {\n            ++w[h];\n            ++steps;\n          }\n        } else {\n\
    \          int l = i;\n          while (l > 0 && w[l - 1] + 1 == w[l]) {\n   \
    \         --l;\n          }\n          for (int h = l; h <= i; ++h) {\n      \
    \      --w[h];\n            ++steps;\n          }\n        }\n      }\n      cost.push_back(steps);\n\
    \    }\n    auto z = narrow_road_push_sequence(a, ops);\n    assert(z.work ==\
    \ cost && z.positions == w);\n    ++checks;\n  }\n  for (int n = 1; n <= 6; ++n)\
    \ {\n    for (int m = 0; m <= 5; ++m) {\n      for (int g = 0; g <= m + 2; ++g)\
    \ {\n        for (int mod0 : {1, 6, 97}) {\n          V cnt(m);\n          auto\
    \ rec = [&](auto &&self, int i, int last) -> void {\n            if (i == n) {\n\
    \              cnt[last] = (cnt[last] + 1) % mod0;\n              return;\n  \
    \          }\n            for (int j = 0; j < m; ++j) {\n              if (!i\
    \ || std::abs(j - last) >= g) {\n                self(self, i + 1, j);\n     \
    \         }\n            }\n          };\n          rec(rec, 0, 0);\n        \
    \  assert(separated_neighbor_value_walks(n, m, g, mod0) == cnt);\n          ++checks;\n\
    \        }\n      }\n    }\n  }\n  assert((subarray_minimum_sum_product_total({1,\
    \ 3, 1, 2}) == 44));\n  assert((subarray_minimum_sum_product_total({5, 4, 6})\
    \ == 213));\n  assert((window_histogram_advertisement({INT32_MAX, INT32_MAX},\
    \ 2) ==\n          std::vector<I>{2LL * INT32_MAX}));\n  std::cout << checks <<\
    \ \" independent checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SubarrayMinimumSumProductTotal.hpp
  - daily/algorithm/SquareCostSequencePartition.hpp
  - daily/dp/DivideConquerDP.hpp
  - daily/algorithm/JointPrefixMaximumAverage.hpp
  - daily/math/RationalCompare.hpp
  - daily/algorithm/WindowHistogramAdvertisement.hpp
  - daily/algorithm/UniformSingleOverwriteExpectation.hpp
  - daily/data-structure/DualSegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/NarrowRoadPushSequence.hpp
  - daily/algorithm/SeparatedNeighborValueWalks.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_30.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_30.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_30.cpp
- /library/tests/sequence_transforms/range2_30.cpp.html
title: tests/sequence_transforms/range2_30.cpp
---
