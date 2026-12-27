---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/IndependentExamPrefixDrops.hpp
    title: "\u73FE\u5728\u306E\u4ED5\u4E8B\u3092\u5FC5\u305A\u6B8B\u3059\u5404\u63A5\
      \u982D\u8F9E\u3067\u4E88\u7B97\u5185\u306E\u6700\u5C11\u4E00\u6642\u524A\u9664\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumWidthLimitedStripCuts.hpp
    title: "\u9577\u3055\u4E0B\u9650\u3068\u5024\u5E45\u4E0A\u9650\u3092\u6E80\u305F\
      \u3059\u30D6\u30ED\u30C3\u30AF\u3078\u6700\u5C11\u672C\u6570\u3067\u5207\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedCapacityExpeditions.hpp
    title: "\u4E00\u65E5\u306E\u6700\u5927\u8CA0\u8377\u3068\u4EF6\u6570\u4E0A\u9650\
      \u304C\u62C5\u5F53\u8005\u3054\u3068\u306B\u9055\u3046\u4F5C\u696D\u3092\u8A70\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RoundedBlockPenaltySubarray.hpp
    title: "\u4E00\u5B9A\u9577\u3054\u3068\u306E\u5207\u4E0A\u3052\u8AB2\u91D1\u3092\
      \u5F15\u3044\u305F\u6700\u9069\u9023\u7D9A\u533A\u9593\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StrictPeakExcavationSpectrum.hpp
    title: "\u5DE6\u53F3\u3088\u308A\u9AD8\u3044\u70B9\u3092\u6307\u5B9A\u500B\u6570\
      \u4F5C\u308B\u6700\u5C11\u6398\u524A\u91CF\u3092\u500B\u6570\u5225\u306B\u51FA\
      \u3059"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdOverflowResetSubarrays.hpp
    title: "\u7D2F\u7A4D\u5024\u304C\u4E0A\u9650\u3092\u8D85\u3059\u3068\u96F6\u306B\
      \u623B\u308B\u533A\u9593\u51E6\u7406\u306E\u6700\u7D42\u72B6\u614B\u3092\u6570\
      \u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UniqueEndpointRaiseCovers.hpp
    title: "\u59CB\u70B9\u30FB\u7D42\u70B9\u3092\u5404\u4E00\u5EA6\u3057\u304B\u4F7F\
      \u3048\u306A\u3044\u533A\u9593\u52A0\u7B97\u3067\u9AD8\u3055\u3092\u63C3\u3048\
      \u308B"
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
    \ daily/algorithm/MinimumWidthLimitedStripCuts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/MinimumWidthLimitedStripCuts.hpp\"\n#include \"\
    daily/algorithm/UniqueEndpointRaiseCovers.hpp\"\n#include \"daily/algorithm/ThresholdOverflowResetSubarrays.hpp\"\
    \n#include \"daily/algorithm/OrderedCapacityExpeditions.hpp\"\n#include \"daily/algorithm/IndependentExamPrefixDrops.hpp\"\
    \n#include \"daily/algorithm/RoundedBlockPenaltySubarray.hpp\"\n#include \"daily/algorithm/StrictPeakExcavationSpectrum.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n\
    #include <numeric>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using P = std::pair<int, int>;\nusing I = std::int64_t;\nstatic int endpoints(const\
    \ V &a, int h) {\n  int n = a.size();\n  V cur = a;\n  int cnt = 0;\n  auto rec\
    \ = [&](auto &&self, int start, int ends) -> void {\n    if (start == n) {\n \
    \     cnt += std::all_of(cur.begin(), cur.end(), [&](int x) { return x == h; });\n\
    \      return;\n    }\n    self(self, start + 1, ends);\n    for (int r = start;\
    \ r < n; ++r) {\n      if (!(ends >> r & 1)) {\n        for (int k = start; k\
    \ <= r; ++k) {\n          ++cur[k];\n        }\n        self(self, start + 1,\
    \ ends | (1 << r));\n        for (int k = start; k <= r; ++k) {\n          --cur[k];\n\
    \        }\n      }\n    }\n  };\n  rec(rec, 0, 0);\n  return cnt;\n}\nstatic\
    \ std::vector<I> excavate(const V &a) {\n  int n = a.size();\n  std::vector<I>\
    \ out((n + 1) / 2 + 1, 1000);\n  V v = a;\n  auto rec = [&](auto &&self, int i,\
    \ int spent) -> void {\n    if (i == n) {\n      int peaks = 0;\n      for (int\
    \ j = 0; j < n; ++j) {\n        if ((!j || v[j] > v[j - 1]) && (j + 1 == n ||\
    \ v[j] > v[j + 1])) {\n          ++peaks;\n        }\n      }\n      for (int\
    \ k = 0; k <= peaks; ++k) {\n        out[k] = std::min<I>(out[k], spent);\n  \
    \    }\n      return;\n    }\n    for (int z = -2; z <= a[i]; ++z) {\n      v[i]\
    \ = z;\n      self(self, i + 1, spent + a[i] - z);\n    }\n    v[i] = a[i];\n\
    \  };\n  rec(rec, 0, 0);\n  return out;\n}\nint main() {\n  std::mt19937 rng(61022);\n\
    \  int checks = 0;\n  for (int t = 0; t < 860; ++t) {\n    int n = rng() % 9;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = (int)(rng() % 10) - 5;\n    }\n\
    \    int minlen = 1 + rng() % 6, S = rng() % 6, best = 100;\n    for (int mask\
    \ = 0; mask < (1 << std::max(0, n - 1)); ++mask) {\n      int l = 0, ct = 0;\n\
    \      bool ok = true;\n      for (int i = 0; i < n; ++i) {\n        if (i + 1\
    \ == n || (mask >> i & 1)) {\n          auto [u, v] = std::minmax_element(a.begin()\
    \ + l, a.begin() + i + 1);\n          ok = ok && (i + 1 - l >= minlen && *v -\
    \ *u <= S);\n          l = i + 1;\n          ++ct;\n        }\n      }\n     \
    \ if (ok) {\n        best = std::min(best, ct);\n      }\n    }\n    auto p =\
    \ minimum_width_limited_strip_cuts(a, minlen, S);\n    assert(p.has_value() ==\
    \ (best != 100));\n    if (p) {\n      assert((int)p->size() == best);\n     \
    \ int l = 0;\n      for (int r : *p) {\n        assert(r >= l + minlen && r <=\
    \ n);\n        auto [u, v] = std::minmax_element(a.begin() + l, a.begin() + r);\n\
    \        assert(*v - *u <= S);\n        l = r;\n      }\n      assert(l == n);\n\
    \    }\n    ++checks;\n    int sz = 1 + rng() % 8, charge = rng() % 8;\n    auto\
    \ q = rounded_block_penalty_subarray(a, sz, charge);\n    best = 0;\n    for (int\
    \ l = 0; l <= n; ++l) {\n      for (int r = l; r <= n; ++r) {\n        int s =\
    \ std::accumulate(a.begin() + l, a.begin() + r, 0) - ((r - l + sz - 1) / sz) *\
    \ charge;\n        best = std::max(best, s);\n        if (l == q.l && r == q.r)\
    \ {\n          assert(s == q.score);\n        }\n      }\n    }\n    assert(q.score\
    \ == best);\n    ++checks;\n    for (int &x : a) {\n      x = rng() % 8;\n   \
    \ }\n    const int limit = rng() % 12;\n    auto resets = threshold_overflow_reset_subarrays(a,\
    \ limit);\n    int positive = 0;\n    for (int l = 0; l < n; ++l) {\n      int\
    \ acc = 0, ct = 0;\n      for (int r = l; r < n; ++r) {\n        acc += a[r];\n\
    \        if (acc > limit) {\n          acc = 0;\n        }\n        ct += acc\
    \ > 0;\n      }\n      assert(resets.from.at(l) == ct);\n      positive += ct;\n\
    \    }\n    assert(positive == resets.total);\n    ++checks;\n    std::vector<P>\
    \ workers(rng() % 6);\n    for (auto &[z, k] : workers) {\n      z = rng() % 9;\n\
    \      k = 1 + rng() % 6;\n    }\n    V dp(n + 1, 100);\n    dp[0] = 0;\n    for\
    \ (int l = 0; l < n; ++l) {\n      for (auto [power, limit] : workers) {\n   \
    \     for (int r = l; r < n && r - l < limit && a[r] <= power; ++r) {\n      \
    \    dp[r + 1] = std::min(dp[r + 1], dp[l] + 1);\n        }\n      }\n    }\n\
    \    auto batch = ordered_capacity_expeditions(a, workers);\n    assert(batch.has_value()\
    \ == (dp[n] < 100));\n    if (batch) {\n      assert((int)batch->size() == dp[n]);\n\
    \      int prev = 0;\n      for (auto [w, l, r] : *batch) {\n        assert(prev\
    \ == l && r > l && r <= n);\n        auto [power, cap] = workers.at(w);\n    \
    \    assert(r - l <= cap && *std::max_element(a.begin() + l, a.begin() + r) <=\
    \ power);\n        prev = r;\n      }\n      assert(prev == n);\n    }\n    ++checks;\n\
    \    int budget = rng() % 16;\n    auto drops = independent_exam_prefix_drops(a,\
    \ budget);\n    for (int i = 0; i < n; ++i) {\n      int mn = 100;\n      for\
    \ (int mask = 0; mask < (1 << i); ++mask) {\n        int sum = a[i], omit = 0;\n\
    \        for (int j = 0; j < i; ++j) {\n          if (mask >> j & 1) {\n     \
    \       sum += a[j];\n          } else {\n            ++omit;\n          }\n \
    \       }\n        if (sum <= budget) {\n          mn = std::min(mn, omit);\n\
    \        }\n      }\n      assert(drops[i] == (mn == 100 ? -1 : mn));\n      ++checks;\n\
    \    }\n    if (n <= 5) {\n      for (int &x : a) {\n        x = (int)(rng() %\
    \ 4) - 1;\n      }\n      int target = (int)(rng() % 4) - 1, mod = 1 + rng() %\
    \ 7;\n      assert(unique_endpoint_raise_covers(a, target, mod) == endpoints(a,\
    \ target) % mod);\n      ++checks;\n      if (t < 420) {\n        assert(strict_peak_excavation_spectrum(a)\
    \ == excavate(a));\n        ++checks;\n      }\n    }\n  }\n  std::cout << checks\
    \ << \" independent checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/MinimumWidthLimitedStripCuts.hpp
  - daily/algorithm/UniqueEndpointRaiseCovers.hpp
  - daily/algorithm/ThresholdOverflowResetSubarrays.hpp
  - daily/algorithm/OrderedCapacityExpeditions.hpp
  - daily/algorithm/IndependentExamPrefixDrops.hpp
  - daily/algorithm/RoundedBlockPenaltySubarray.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/StrictPeakExcavationSpectrum.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_26.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_26.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_26.cpp
- /library/tests/sequence_transforms/range2_26.cpp.html
title: tests/sequence_transforms/range2_26.cpp
---
