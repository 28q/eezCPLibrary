---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AverageSumPartition.hpp
    title: "\u533A\u9593\u5E73\u5747\u306E\u5408\u8A08\u3092\u6700\u5927\u306B\u3059\
      \u308B\u5206\u5272\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DisjointTargetSumIntervals.hpp
    title: "\u548C\u304C\u3061\u3087\u3046\u3069\u76EE\u6A19\u306E\u4E92\u3044\u306B\
      \u7D20\u306A\u533A\u9593\u3092\u6700\u5927\u500B\u6570\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/EndpointChargePartitionExtrema.hpp
    title: "\u5404\u533A\u9593\u306E\u4E21\u7AEF\u3092\u8DB3\u3059\u5206\u5272\u8CBB\
      \u7528\u306E\u6700\u5C0F\u30FB\u6700\u5927\u3092\u5168\u500B\u6570\u3067\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EndpointDifferenceMaxSum.hpp
    title: "\u4E21\u7AEF\u306E\u5024\u306E\u5DEE\u304C\u6307\u5B9A\u5024\u3068\u306A\
      \u308B\u533A\u9593\u306E\u6700\u5927\u548C\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualRunWithDeletionBudget.hpp
    title: "\u533A\u9593\u5185\u306E\u7570\u5024\u3092\u4E88\u7B97\u5185\u3067\u6D88\
      \u3057\u3066\u6700\u9577\u306E\u540C\u5024\u5217\u3092\u6B8B\u3059"
  - icon: ':warning:'
    path: daily/algorithm/MaximinContiguousParts.hpp
    title: "\u3061\u3087\u3046\u3069 K \u5206\u5272\u3057\u305F\u6700\u5C0F\u533A\u9593\
      \u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
    title: "\u533A\u9593\u6700\u5C0F\u5024\u3068\u533A\u9593\u548C\u306E\u7A4D\u304C\
      \u6700\u5927\u306B\u306A\u308B\u533A\u9593\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedWidthWindowPicks.hpp
    title: "\u9806\u5E8F\u4ED8\u304D\u306E\u6307\u5B9A\u5E45\u3092\u6301\u3064\u4E92\
      \u3044\u306B\u7D20\u306A\u7A93\u3092\u6700\u5927\u548C\u3067\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayExtremaProfile.hpp
    title: "\u5168\u533A\u9593\u9577\u5225\u306E\u533A\u9593\u6700\u5C0F\u5024\u30FB\
      \u6700\u5927\u5024\u306E\u7DCF\u548C\u3068\u6975\u5024"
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
    \ daily/algorithm/EndpointChargePartitionExtrema.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/EndpointChargePartitionExtrema.hpp\"\n#include\
    \ \"daily/algorithm/AverageSumPartition.hpp\"\n#include \"daily/algorithm/OrderedWidthWindowPicks.hpp\"\
    \n#include \"daily/algorithm/MaximumSignedSubarrayMinProduct.hpp\"\n#include \"\
    daily/algorithm/DisjointTargetSumIntervals.hpp\"\n#include \"daily/algorithm/EqualRunWithDeletionBudget.hpp\"\
    \n#include \"daily/algorithm/EndpointDifferenceMaxSum.hpp\"\n#include \"daily/algorithm/MaximinContiguousParts.hpp\"\
    \n#include <cassert>\n#include <cmath>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using I = std::int64_t;\nusing P = std::pair<int, int>;\nint main() {\n  int checks\
    \ = 0, samples = 0;\n  std::mt19937 rng(124430);\n  for (int t = 0; t < 600; t++)\
    \ {\n    int n = 1 + rng() % 10;\n    V a(n), b(n);\n    for (int i = 0; i < n;\
    \ i++) {\n      a[i] = int(rng() % 15) - 7;\n      b[i] = int(rng() % 8);\n  \
    \  }\n    std::vector<std::pair<I, I>> v(n, {100000, -100000});\n    std::vector<long\
    \ double> av(n + 1, -1e9L);\n    std::vector<I> m(n + 1, -1);\n    for (int mask\
    \ = 0; mask < (1 << (n - 1)); mask++) {\n      int j = 0, k = 0;\n      I charge\
    \ = 0, minimum = 100000;\n      long double sum = 0;\n      for (int i = 0; i\
    \ < n; i++) {\n        if (i + 1 == n || (mask >> i & 1)) {\n          ++k;\n\
    \          charge += a[j] + a[i];\n          sum += static_cast<long double>(std::accumulate(a.begin()\
    \ + j, a.begin() + i + 1, I(0))) /\n                 (i - j + 1);\n          minimum\
    \ = std::min(minimum, std::accumulate(b.begin() + j, b.begin() + i + 1, I(0)));\n\
    \          j = i + 1;\n        }\n      }\n      v[k - 1].first = std::min(v[k\
    \ - 1].first, charge);\n      v[k - 1].second = std::max(v[k - 1].second, charge);\n\
    \      av[k] = std::max(av[k], sum);\n      m[k] = std::max(m[k], minimum);\n\
    \    }\n    assert(v == endpoint_charge_partition_extrema(a));\n    checks +=\
    \ n;\n    for (int k = 1; k <= n; k++) {\n      for (bool at_most : {false, true})\
    \ {\n        auto p = average_sum_partition(a, k, at_most);\n        auto target\
    \ = at_most ? *std::max_element(av.begin() + 1, av.begin() + k + 1) : av[k];\n\
    \        assert(std::fabs(p.score - target) < 1e-10L);\n        long double val\
    \ = 0;\n        assert(p.cuts.front() == 0 && p.cuts.back() == n &&\n        \
    \       (at_most ? int(p.cuts.size()) <= k + 1 : int(p.cuts.size()) == k + 1));\n\
    \        for (size_t i = 1; i < p.cuts.size(); i++) {\n          int x = p.cuts[i\
    \ - 1], y = p.cuts[i];\n          assert(x < y);\n          val += static_cast<long\
    \ double>(std::accumulate(a.begin() + x, a.begin() + y, I(0))) /\n           \
    \      (y - x);\n        }\n        assert(std::fabs(val - target) < 1e-10L);\n\
    \        ++checks;\n      }\n      auto p = maximin_contiguous_parts(b, k);\n\
    \      assert(p.minimum == m[k] && int(p.cuts.size()) == k + 1 && p.cuts.front()\
    \ == 0 &&\n             p.cuts.back() == n);\n      for (int j = 1; j <= k; j++)\
    \ {\n        int x = p.cuts[j - 1], y = p.cuts[j];\n        assert(x < y && std::accumulate(b.begin()\
    \ + x, b.begin() + y, I(0)) >= m[k]);\n      }\n      ++checks;\n    }\n    V\
    \ widths(rng() % 5);\n    for (int &x : widths) {\n      x = 1 + rng() % 4;\n\
    \    }\n    auto ans = ordered_width_window_picks(a, widths);\n    std::optional<std::pair<I,\
    \ V>> ow;\n    V starts;\n    auto dfs = [&](auto &&self, int i, I s) -> void\
    \ {\n      if (starts.size() == widths.size()) {\n        if (!ow || s > ow->first\
    \ || (s == ow->first && starts < ow->second)) {\n          ow = std::pair{s, starts};\n\
    \        }\n        return;\n      }\n      int w = widths[starts.size()];\n \
    \     for (int j = i; j + w <= n; j++) {\n        starts.push_back(j);\n     \
    \   self(self, j + w, s + std::accumulate(a.begin() + j, a.begin() + j + w, I(0)));\n\
    \        starts.pop_back();\n      }\n    };\n    dfs(dfs, 0, 0);\n    assert(bool(ans)\
    \ == bool(ow) && (!ans || (ans->sum == ow->first && ans->starts == ow->second)));\n\
    \    ++checks;\n    I mx = -1;\n    P xx{0, 0};\n    for (int l = 0; l < n; l++)\
    \ {\n      for (int r = l + 1; r <= n; r++) {\n        I v = std::accumulate(a.begin()\
    \ + l, a.begin() + r, I(0)) *\n              *std::min_element(a.begin() + l,\
    \ a.begin() + r);\n        if (v > mx) {\n          mx = v;\n          xx = {l,\
    \ r};\n        }\n      }\n    }\n    auto prod = maximum_signed_subarray_min_product(a);\n\
    \    assert(prod && prod->product == std::uint64_t(mx) && P(prod->l, prod->r)\
    \ == xx);\n    ++checks;\n    for (int k = -8; k <= 8; k++) {\n      V d(n + 1);\n\
    \      for (int r = 1; r <= n; r++) {\n        d[r] = d[r - 1];\n        for (int\
    \ l = 0; l < r; l++) {\n          if (std::accumulate(a.begin() + l, a.begin()\
    \ + r, I(0)) == k) {\n            d[r] = std::max(d[r], d[l] + 1);\n         \
    \ }\n        }\n      }\n      auto p = disjoint_target_sum_intervals(a, k);\n\
    \      assert(int(p.size()) == d[n]);\n      int prev = 0;\n      for (auto [l,\
    \ r] : p) {\n        assert(prev <= l && l < r && r <= n &&\n               std::accumulate(a.begin()\
    \ + l, a.begin() + r, I(0)) == k);\n        prev = r;\n      }\n      ++checks;\n\
    \    }\n    for (int k = 0; k <= n; k++) {\n      int best = 0;\n      P span{0,\
    \ 0};\n      std::optional<I> sum;\n      P ends;\n      for (int l = 0; l < n;\
    \ l++) {\n        for (int r = l + 1; r <= n; r++) {\n          auto cnt = std::count(a.begin()\
    \ + l, a.begin() + r, a[l]);\n          if (a[l] == a[r - 1] && r - l - cnt <=\
    \ k && cnt > best) {\n            best = cnt;\n            span = {l, r};\n  \
    \        }\n          if (r > l + 1 && std::abs(a[l] - a[r - 1]) == k) {\n   \
    \         auto s = std::accumulate(a.begin() + l, a.begin() + r, I(0));\n    \
    \        if (!sum || s > *sum) {\n              sum = s;\n              ends =\
    \ {l, r};\n            }\n          }\n        }\n      }\n      auto eq = equal_run_with_deletion_budget(a,\
    \ k);\n      assert(eq.kept == best && P(eq.l, eq.r) == span && eq.value == a[eq.l]);\n\
    \      V removed;\n      for (int i = eq.l; i < eq.r; i++) {\n        if (a[i]\
    \ != eq.value) {\n          removed.push_back(i);\n        }\n      }\n      assert(removed\
    \ == eq.removed);\n      auto p = endpoint_difference_max_sum(a, k);\n      assert(bool(p)\
    \ == bool(sum) && (!p || (p->sum == *sum && P(p->l, p->r) == ends)));\n      checks\
    \ += 2;\n    }\n  }\n  bool overflow = false;\n  try {\n    maximum_signed_subarray_min_product(V(6,\
    \ std::numeric_limits<int>::max()));\n  } catch (const std::overflow_error &)\
    \ {\n    overflow = true;\n  }\n  assert(overflow);\n  assert(!maximum_signed_subarray_min_product({}));\n\
    \  assert(average_sum_partition({}, 0).score == 0);\n  assert(endpoint_charge_partition_extrema({}).empty());\n\
    \  auto charge = [&](V a, int k, I d) {\n    auto p = endpoint_charge_partition_extrema(a).at(k\
    \ - 1);\n    assert(p.second - p.first == d);\n    ++samples;\n  };\n  charge({1,\
    \ 3, 5, 1}, 2, 4);\n  charge({1, 3}, 2, 0);\n  assert(average_sum_partition({9,\
    \ 1, 2, 3, 9}, 3).score == 20);\n  assert(average_sum_partition({1, 2, 3, 4, 5,\
    \ 6, 7}, 4).score == 20.5L);\n  samples += 2;\n  assert(ordered_width_window_picks({1,\
    \ 2, 1, 2, 6, 7, 5, 1}, {2, 2, 2})->starts == V({0, 3, 5}));\n  assert(ordered_width_window_picks({1,\
    \ 2, 1, 2, 1, 2, 1, 2, 1}, {2, 2, 2})->starts ==\n         V({0, 2, 4}));\n  samples\
    \ += 2;\n  assert(maximum_signed_subarray_min_product({1, 2, 3, 2})->product ==\
    \ 14);\n  assert(maximum_signed_subarray_min_product({2, 3, 3, 1, 2})->product\
    \ == 18);\n  assert(maximum_signed_subarray_min_product({3, 1, 5, 6, 4, 2})->product\
    \ == 60);\n  samples += 3;\n  assert(disjoint_target_sum_intervals({1, 1, 1, 1,\
    \ 1}, 2).size() == 2);\n  assert(disjoint_target_sum_intervals({-1, 3, 5, 1, 4,\
    \ 2, -9}, 6).size() == 2);\n  samples += 2;\n  assert(equal_run_with_deletion_budget({1,\
    \ 3, 2, 3, 1, 3}, 3).kept == 3);\n  assert(equal_run_with_deletion_budget({1,\
    \ 1, 2, 2, 1, 1}, 2).kept == 4);\n  samples += 2;\n  assert(endpoint_difference_max_sum({1,\
    \ 2, 3, 4, 5, 6}, 1)->sum == 11);\n  assert(endpoint_difference_max_sum({-1, 3,\
    \ 2, 4, 5}, 3)->sum == 11);\n  assert(endpoint_difference_max_sum({-1, -2, -3,\
    \ -4}, 2)->sum == -6);\n  samples += 3;\n  auto yokan = [&](V a, int length, int\
    \ cuts, int score) {\n    a.insert(a.begin(), 0);\n    a.push_back(length);\n\
    \    V gaps;\n    for (size_t i = 1; i < a.size(); i++) {\n      gaps.push_back(a[i]\
    \ - a[i - 1]);\n    }\n    assert(maximin_contiguous_parts(gaps, cuts + 1).minimum\
    \ == score);\n    ++samples;\n  };\n  yokan({8, 13, 26}, 34, 1, 13);\n  yokan({7,\
    \ 11, 16, 20, 28, 34, 38}, 45, 2, 12);\n  yokan({28, 54, 81}, 100, 1, 46);\n \
    \ yokan({28, 54, 81}, 100, 2, 26);\n  yokan({51,  69,  102, 127, 233, 295, 350,\
    \ 388, 417, 466,\n         469, 523, 553, 587, 720, 739, 801, 855, 926, 954},\n\
    \        1000, 4, 170);\n  std::cout << checks << \" independent comparisons,\
    \ \" << samples << \" official fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/EndpointChargePartitionExtrema.hpp
  - daily/algorithm/AverageSumPartition.hpp
  - daily/algorithm/OrderedWidthWindowPicks.hpp
  - daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/SubarrayExtremaProfile.hpp
  - daily/algorithm/DisjointTargetSumIntervals.hpp
  - daily/algorithm/EqualRunWithDeletionBudget.hpp
  - daily/algorithm/EndpointDifferenceMaxSum.hpp
  - daily/algorithm/MaximinContiguousParts.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_44.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_44.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_44.cpp
- /library/tests/sequence_transforms/range2_44.cpp.html
title: tests/sequence_transforms/range2_44.cpp
---
