---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdditiveJumpExitBatches.hpp
    title: "\u554F\u3044\u5408\u308F\u305B\u3054\u3068\u306B\u5168\u8DF3\u8E8D\u5E45\
      \u3078\u5B9A\u6570\u3092\u8DB3\u3057\u5217\u5916\u306B\u51FA\u308B\u307E\u3067\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DivisibleRankSubsequenceCounts.hpp
    title: "\u6B8B\u3057\u305F\u5404\u5024\u304C\u305D\u306E\u9078\u629E\u9806\u4F4D\
      \u3067\u5272\u308A\u5207\u308C\u308B\u90E8\u5206\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DoubleFloorHalveMeeting.hpp
    title: "\u500D\u5316\u3068\u5207\u6368\u3066\u534A\u6E1B\u3067\u6B63\u6574\u6570\
      \u3092\u540C\u3058\u5024\u306B\u3059\u308B\u6700\u5C11\u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RangeAddMonotoneSplitPeak.hpp
    title: "\u533A\u9593\u52A0\u7B97\u5F8C\u306B\u5897\u52A0\u5217\u3068\u6E1B\u5C11\
      \u5217\u3078\u5206\u3051\u308B\u3068\u304D\u306E\u6700\u5C0F\u30D4\u30FC\u30AF\
      \u3092\u5F97\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedPrefixThresholdIndex.hpp
    title: "\u540C\u3058\u5217\u3092\u53CD\u5FA9\u3057\u3066\u7D2F\u7A4D\u5897\u52A0\
      \u30FB\u6E1B\u5C11\u304C\u521D\u3081\u3066\u3057\u304D\u3044\u5024\u306B\u9054\
      \u3059\u308B\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/RightSupportPeakRaises.hpp
    title: "\u53F3\u96A3\u304C\u81EA\u5206\u4EE5\u4E0A\u306A\u3089\u4E00\u5897\u52A0\
      \u3067\u304D\u308B\u5217\u306E\u6700\u9AD8\u5230\u9054\u70B9\u3092\u5FA9\u5143\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SparseDyadicClearCost.hpp
    title: "\u758E\u306A\u4E8C\u51AA\u533A\u9593\u3092\u4E00\u62EC\u6D88\u53BB\u307E\
      \u305F\u306F\u4E8C\u5206\u3057\u3066\u6700\u5C0F\u8CBB\u7528\u3067\u7A7A\u306B\
      \u3059\u308B"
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
    \ daily/algorithm/DoubleFloorHalveMeeting.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/DoubleFloorHalveMeeting.hpp\"\n#include \"daily/algorithm/AdditiveJumpExitBatches.hpp\"\
    \n#include \"daily/algorithm/DivisibleRankSubsequenceCounts.hpp\"\n#include \"\
    daily/algorithm/SparseDyadicClearCost.hpp\"\n#include \"daily/algorithm/RepeatedPrefixThresholdIndex.hpp\"\
    \n#include \"daily/algorithm/RightSupportPeakRaises.hpp\"\n#include \"daily/algorithm/RangeAddMonotoneSplitPeak.hpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <numeric>\n\
    #include <queue>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nusing U = std::uint64_t;\n\
    using P = std::pair<int, int>;\nstatic int double_meet(const V &a) {\n  V sum(65);\n\
    \  for (int x : a) {\n    std::queue<int> q;\n    q.push(x);\n    V d(65, -1);\n\
    \    d[x] = 0;\n    while (!q.empty()) {\n      int i = q.front();\n      q.pop();\n\
    \      for (int j : {i / 2, 2 * i}) {\n        if (j >= 1 && j <= 64 && d[j] <\
    \ 0) {\n          d[j] = d[i] + 1;\n          q.push(j);\n        }\n      }\n\
    \    }\n    for (int v = 1; v <= 64; ++v) {\n      sum[v] += d[v] < 0 ? 1000 :\
    \ d[v];\n    }\n  }\n  return *std::min_element(sum.begin() + 1, sum.end());\n\
    }\nstatic L clear(const std::vector<U> &p, int l, int r, int a, int b) {\n  int\
    \ ct = 0;\n  for (U x : p) {\n    ct += l <= (int)x && (int)x < r;\n  }\n  int\
    \ v = ct ? b * (r - l) * ct : a;\n  if (r - l == 1) {\n    return v;\n  }\n  return\
    \ std::min<L>(v, clear(p, l, (l + r) / 2, a, b) + clear(p, (l + r) / 2, r, a,\
    \ b));\n}\nstatic int support(V a, int k) {\n  std::set<V> states{a};\n  int ans\
    \ = *std::max_element(a.begin(), a.end());\n  for (int t = 0; t < k; ++t) {\n\
    \    std::set<V> next;\n    for (auto v : states) {\n      for (int i = 0; i +\
    \ 1 < (int)v.size(); ++i) {\n        if (v[i] <= v[i + 1]) {\n          auto u\
    \ = v;\n          ++u[i];\n          ans = std::max(ans, u[i]);\n          next.insert(u);\n\
    \        }\n      }\n    }\n    states.swap(next);\n  }\n  return ans;\n}\nstatic\
    \ int split_peak(const V &a) {\n  int res = INT_MAX;\n  for (int t = -45; t <=\
    \ 45; ++t) {\n    std::set<int> states;\n    for (int b = -45; b <= t; ++b) {\n\
    \      if (a[0] - b <= t) {\n        states.insert(b);\n      }\n    }\n    for\
    \ (int i = 1; i < (int)a.size(); ++i) {\n      std::set<int> next;\n      for\
    \ (int b = std::max(-45, a[i] - t); b <= t; ++b) {\n        for (int prev : states)\
    \ {\n          if (prev <= b && a[i - 1] - prev >= a[i] - b) {\n            next.insert(b);\n\
    \            break;\n          }\n        }\n      }\n      states.swap(next);\n\
    \    }\n    if (!states.empty()) {\n      res = t;\n      break;\n    }\n  }\n\
    \  return res;\n}\nint main() {\n  std::mt19937 rng(330);\n  int checks = 0;\n\
    \  for (int t = 0; t < 650; ++t) {\n    int n = rng() % 8;\n    V a(n);\n    for\
    \ (int &v : a) {\n      v = 1 + rng() % 16;\n    }\n    auto m = double_floor_halve_meeting(a);\n\
    \    assert(m.operations == double_meet(a));\n    int steps = 0;\n    for (int\
    \ i = 0; i < n; ++i) {\n      auto [hh, dd] = m.halve_double.at(i);\n      int\
    \ x = a[i];\n      for (int j = 0; j < hh; ++j) {\n        x /= 2;\n      }\n\
    \      for (int j = 0; j < dd; ++j) {\n        x *= 2;\n      }\n      assert(x\
    \ == m.target);\n      steps += hh + dd;\n    }\n    assert(steps == m.operations);\n\
    \    ++checks;\n    std::vector<P> queries;\n    if (n) {\n      for (int j =\
    \ 0; j < 20; ++j) {\n        queries.emplace_back(rng() % n, rng() % 13);\n  \
    \    }\n    }\n    auto jumps = additive_jump_exit_batches(a, queries);\n    for\
    \ (int j = 0; j < (int)queries.size(); ++j) {\n      auto [p, k] = queries[j];\n\
    \      int count = 0, last = -1;\n      while (p < n) {\n        last = p;\n \
    \       p += a[p] + k;\n        ++count;\n      }\n      assert(jumps[j].count\
    \ == count && jumps[j].last == last);\n      ++checks;\n    }\n    int mod = 1\
    \ + rng() % 22;\n    auto dp = divisible_rank_subsequence_counts(a, mod);\n  \
    \  V ways(n + 1);\n    for (int mask = 0; mask < (1 << n); ++mask) {\n      int\
    \ count = 0;\n      bool ok = true;\n      for (int i = 0; i < n; ++i) {\n   \
    \     if (mask >> i & 1) {\n          ++count;\n          ok = ok && a[i] % count\
    \ == 0;\n        }\n      }\n      if (ok) {\n        ways[count] = (ways[count]\
    \ + 1) % mod;\n      }\n    }\n    assert(ways == dp);\n    ++checks;\n    int\
    \ height = rng() % 5, b = rng() % 7, em = rng() % 6;\n    std::vector<U> pos;\n\
    \    for (int i = 0; i < n; ++i) {\n      pos.push_back(rng() % (1 << height));\n\
    \    }\n    assert(sparse_dyadic_clear_cost(height, pos, em, b) == clear(pos,\
    \ 0, 1 << height, em, b));\n    ++checks;\n    for (int &v : a) {\n      v = (int)(rng()\
    \ % 7) - 3;\n    }\n    RepeatedPrefixThresholdIndex idx(a);\n    for (int k =\
    \ 1; k <= 17; ++k) {\n      for (int side : {0, 1}) {\n        auto hit = side\
    \ ? idx.loss(k) : idx.gain(k);\n        int sum = 0, time = -1;\n        if (n)\
    \ {\n          for (int j = 0; j < 100 * n; ++j) {\n            sum += a[j % n]\
    \ * (side ? -1 : 1);\n            if (sum >= k) {\n              time = j;\n \
    \             break;\n            }\n          }\n        }\n        assert(hit.has_value()\
    \ == (time >= 0));\n        if (hit) {\n          assert(hit->cycles * n + hit->offset\
    \ == time);\n        }\n        ++checks;\n      }\n    }\n    if (n) {\n    \
    \  int budget = rng() % 6;\n      auto plan = right_support_peak_raises(a, budget);\n\
    \      assert(plan.height == support(a, budget));\n      V cur = a;\n      int\
    \ used = 0;\n      for (auto [i, num] : plan.increases) {\n        assert(num\
    \ > 0 && i >= 0 && i + 1 < n);\n        for (L j = 0; j < num; ++j) {\n      \
    \    assert(cur[i] <= cur[i + 1]);\n          ++cur[i];\n          ++used;\n \
    \       }\n      }\n      assert(used <= budget && cur[plan.index] == plan.height);\n\
    \      ++checks;\n      if (n <= 5 && t < 130) {\n        RangeAddMonotoneSplitPeak\
    \ p(a);\n        for (int it = 0; it < 5; ++it) {\n          assert(p.minimum_peak()\
    \ == split_peak(a));\n          int l = rng() % (n + 1), r = l + rng() % (n -\
    \ l + 1), d = (int)(rng() % 5) - 2;\n          p.add(l, r, d);\n          for\
    \ (int i = l; i < r; ++i) {\n            a[i] += d;\n          }\n          ++checks;\n\
    \        }\n      }\n    }\n  }\n  RepeatedPrefixThresholdIndex idx({-1, 0});\n\
    \  auto w = idx.loss(LLONG_MAX);\n  assert(w && w->cycles == LLONG_MAX - 1 &&\
    \ w->offset == 0);\n  assert(sparse_dyadic_clear_cost(32, {1}, 0, LLONG_MAX) ==\
    \ LLONG_MAX);\n  bool overflow = false;\n  try {\n    (void)sparse_dyadic_clear_cost(0,\
    \ {0, 0}, 0, LLONG_MAX);\n  } catch (const std::overflow_error &) {\n    overflow\
    \ = true;\n  }\n  assert(overflow);\n  std::cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DoubleFloorHalveMeeting.hpp
  - daily/algorithm/AdditiveJumpExitBatches.hpp
  - daily/algorithm/DivisibleRankSubsequenceCounts.hpp
  - daily/algorithm/SparseDyadicClearCost.hpp
  - daily/algorithm/RepeatedPrefixThresholdIndex.hpp
  - daily/algorithm/RightSupportPeakRaises.hpp
  - daily/algorithm/RangeAddMonotoneSplitPeak.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_25.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_25.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_25.cpp
- /library/tests/sequence_transforms/range2_25.cpp.html
title: tests/sequence_transforms/range2_25.cpp
---
