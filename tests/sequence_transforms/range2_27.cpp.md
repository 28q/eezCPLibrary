---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdversarialIntervalExpansionStart.hpp
    title: "\u3069\u306E\u96A3\u304B\u3089\u9806\u306B\u5E83\u304C\u3063\u3066\u3082\
      \u5FC5\u8981\u5024\u306B\u5C4A\u304F\u6700\u5C0F\u521D\u671F\u91CF\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AlmostIncreasingRangeIndex.hpp
    title: "\u4E00\u70B9\u66F4\u65B0\u3057\u306A\u304C\u3089\u975E\u5897\u52A0\u4E09\
      \u9023\u3092\u542B\u307E\u306A\u3044\u6700\u9577\u90E8\u5206\u5217\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BudgetHorizontalTowerSlices.hpp
    title: "\u9AD8\u3055\u4E00\u62EC\u5207\u4E0B\u3052\u306E\u4E00\u56DE\u306E\u91CF\
      \u3092\u5236\u9650\u3057\u3066\u6700\u5C11\u56DE\u3067\u63C3\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EndpointGapOverwriteMaximum.hpp
    title: "\u533A\u9593\u3092\u4E21\u7AEF\u306E\u7D76\u5BFE\u5DEE\u3067\u4E0A\u66F8\
      \u304D\u3057\u3066\u6700\u5927\u7DCF\u548C\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncomeConstrainedOffers.hpp
    title: "\u53CE\u5165\u306F\u7FCC\u671F\u304B\u3089\u4F7F\u3048\u308B\u5834\u5408\
      \u306E\u6642\u7CFB\u5217\u8CFC\u5165\u5831\u916C\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumOwnerPartitionReward.hpp
    title: "\u5404\u533A\u9593\u306E\u6700\u5C0F\u30AD\u30FC\u306E\u5F97\u70B9\u304C\
      \u6700\u5927\u306B\u306A\u308B\u5207\u308A\u65B9\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepairOutageOrderIndex.hpp
    title: "\u4F11\u696D\u671F\u9593\u306E\u524D\u5F8C\u3067\u751F\u7523\u4E0A\u9650\
      \u304C\u5207\u308A\u66FF\u308F\u308B\u53D7\u6CE8\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleAppointmentRestRelocation.hpp
    title: "\u4E88\u5B9A\u65E5\u3092\u4E00\u3064\u52D5\u304B\u3057\u3066\u5404\u4E88\
      \u5B9A\u76F4\u524D\u306E\u6700\u77ED\u4F11\u307F\u3092\u5EF6\u3070\u3059"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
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
    \ daily/algorithm/MinimumOwnerPartitionReward.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/MinimumOwnerPartitionReward.hpp\"\n#include \"\
    daily/algorithm/IncomeConstrainedOffers.hpp\"\n#include \"daily/algorithm/AlmostIncreasingRangeIndex.hpp\"\
    \n#include \"daily/algorithm/SingleAppointmentRestRelocation.hpp\"\n#include \"\
    daily/algorithm/RepairOutageOrderIndex.hpp\"\n#include \"daily/algorithm/EndpointGapOverwriteMaximum.hpp\"\
    \n#include \"daily/algorithm/AdversarialIntervalExpansionStart.hpp\"\n#include\
    \ \"daily/algorithm/BudgetHorizontalTowerSlices.hpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <numeric>\n#include <queue>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing I = std::int64_t;\n\
    static int owner(const V &a, const V &w, int l, int r) {\n  assert(l < r);\n \
    \ int p = l;\n  for (int i = l + 1; i < r; ++i) {\n    if (a[i] <= a[p]) {\n \
    \     p = i;\n    }\n  }\n  return w[p];\n}\nstatic int rest(V a) {\n  std::sort(a.begin(),\
    \ a.end());\n  int previous = 0, m = 100000;\n  for (int x : a) {\n    m = std::min(m,\
    \ x - previous - 1);\n    previous = x;\n  }\n  return m;\n}\nstatic int longest(const\
    \ V &a, int l, int r) {\n  int best = 0;\n  for (int s = 0; s < (1 << (r - l));\
    \ ++s) {\n    V b;\n    for (int i = l; i < r; ++i) {\n      if (s >> (i - l)\
    \ & 1) {\n        b.push_back(a[i]);\n      }\n    }\n    bool ok = true;\n  \
    \  for (int j = 2; j < (int)b.size(); ++j) {\n      if (b[j - 2] >= b[j - 1] &&\
    \ b[j - 1] >= b[j]) {\n        ok = false;\n      }\n    }\n    if (ok) {\n  \
    \    best = std::max(best, (int)b.size());\n    }\n  }\n  return best;\n}\nstatic\
    \ int maxoverwrite(const V &a) {\n  std::set<V> seen{a};\n  std::queue<V> q;\n\
    \  q.push(a);\n  int best = 0;\n  while (!q.empty()) {\n    V v = q.front();\n\
    \    q.pop();\n    best = std::max(best, std::accumulate(v.begin(), v.end(), 0));\n\
    \    for (int l = 0; l < (int)v.size(); ++l) {\n      for (int r = l + 1; r <\
    \ (int)v.size(); ++r) {\n        V w = v;\n        std::fill(w.begin() + l, w.begin()\
    \ + r + 1, std::abs(v[l] - v[r]));\n        if (seen.insert(w).second) {\n   \
    \       q.push(w);\n        }\n      }\n    }\n  }\n  return best;\n}\nstatic\
    \ int adverse(const V &a, int p) {\n  int worst = 0;\n  auto dfs = [&](auto &&self,\
    \ int l, int r, int need) -> void {\n    if (!l && r == (int)a.size()) {\n   \
    \   worst = std::max(worst, need);\n      return;\n    }\n    if (l) {\n     \
    \ self(self, l - 1, r, std::max(need, a[l - 1] + r - l));\n    }\n    if (r <\
    \ (int)a.size()) {\n      self(self, l, r + 1, std::max(need, a[r] + r - l));\n\
    \    }\n  };\n  dfs(dfs, p, p + 1, a[p]);\n  return worst;\n}\nint main() {\n\
    \  std::mt19937 rng(37189);\n  int checks = 0;\n  for (int t = 0; t < 650; ++t)\
    \ {\n    int n = rng() % 10;\n    V a(n), w(n);\n    for (int &i : a) {\n    \
    \  i = rng() % 4;\n    }\n    for (int &i : w) {\n      i = (int)(rng() % 12)\
    \ - 7;\n    }\n    int best = n ? -9999 : 0;\n    for (int m = 0; m < (1 << std::max(0,\
    \ n - 1)); ++m) {\n      int l = 0, score = 0;\n      for (int j = 1; j <= n;\
    \ ++j) {\n        if (j == n || (m >> (j - 1) & 1)) {\n          score += owner(a,\
    \ w, l, j);\n          l = j;\n        }\n      }\n      best = std::max(best,\
    \ score);\n    }\n    auto q = minimum_owner_partition_reward(a, w);\n    int\
    \ from = 0, score = 0;\n    for (int e : q.ends) {\n      assert(from < e && e\
    \ <= n);\n      score += owner(a, w, from, e);\n      from = e;\n    }\n    assert(from\
    \ == n && score == best && q.score == best);\n    ++checks;\n  }\n  for (int t\
    \ = 0; t < 900; ++t) {\n    int n = rng() % 10, in = rng() % 5;\n    std::vector<std::pair<int,\
    \ int>> a;\n    for (int i = 0; i < n; ++i) {\n      a.emplace_back(rng() % 11,\
    \ t % 2 ? rng() % 7 : 2);\n    }\n    int reward = 0, cost = 0;\n    for (int\
    \ m = 0; m < (1 << n); ++m) {\n      int s = 0, h = 0;\n      bool ok = true;\n\
    \      for (int i = 0; i < n; ++i) {\n        if (m >> i & 1) {\n          s +=\
    \ a[i].first;\n          h += a[i].second;\n          if (s > i * in) {\n    \
    \        ok = false;\n          }\n        }\n      }\n      if (ok && (h > reward\
    \ || (h == reward && s < cost))) {\n        reward = h;\n        cost = s;\n \
    \     }\n    }\n    auto q = income_constrained_offers(a, in);\n    assert(q.reward\
    \ == reward && q.spent == cost);\n    ++checks;\n  }\n  assert(income_constrained_offers({{0,\
    \ INT32_MAX}, {1, INT32_MAX}}, 1).reward == 2LL * INT32_MAX);\n  for (int t =\
    \ 0; t < 260; ++t) {\n    int n = 1 + rng() % 9;\n    V a(n);\n    for (int &i\
    \ : a) {\n      i = rng() % 4;\n    }\n    AlmostIncreasingRangeIndex f(a);\n\
    \    for (int step = 0; step < 6; ++step) {\n      for (int l = 0; l <= n; ++l)\
    \ {\n        for (int r = l; r <= n; ++r) {\n          assert(f.length(l, r) ==\
    \ longest(a, l, r));\n          ++checks;\n        }\n      }\n      int i = rng()\
    \ % n;\n      a[i] = rng() % 4;\n      f.set(i, a[i]);\n    }\n  }\n  for (int\
    \ D = 1; D <= 10; ++D) {\n    for (int mask = 1; mask < (1 << D); ++mask) {\n\
    \      V v;\n      for (int j = 0; j < D; ++j) {\n        if (mask >> j & 1) {\n\
    \          v.push_back(j + 1);\n        }\n      }\n      int optimum = rest(v);\n\
    \      for (int i = 0; i < (int)v.size(); ++i) {\n        for (int day = 1; day\
    \ <= D; ++day) {\n          if (std::find(v.begin(), v.end(), day) != v.end())\
    \ {\n            continue;\n          }\n          V b = v;\n          b[i] =\
    \ day;\n          optimum = std::max(optimum, rest(b));\n        }\n      }\n\
    \      auto q = single_appointment_rest_relocation(v, D);\n      if (q.index >=\
    \ 0) {\n        assert(q.index < (int)v.size() && q.new_day >= 1 && q.new_day\
    \ <= D &&\n               std::find(v.begin(), v.end(), q.new_day) == v.end());\n\
    \        v[q.index] = q.new_day;\n      }\n      assert(q.rest == optimum && q.rest\
    \ == rest(v));\n      ++checks;\n    }\n  }\n  for (int t = 0; t < 240; ++t) {\n\
    \    int n = 1 + rng() % 8, lo = rng() % 8, hi = rng() % 9;\n    V a(n);\n   \
    \ RepairOutageOrderIndex q(n, lo, hi);\n    for (int step = 0; step < 20; ++step)\
    \ {\n      int i = rng() % n, add = rng() % 13;\n      if (step % 3) {\n     \
    \   a[i] += add;\n        q.add(i, add);\n      } else {\n        q.set(i, add);\n\
    \        a[i] = add;\n      }\n      for (int l = 0; l <= n; ++l) {\n        for\
    \ (int r = l; r <= n; ++r) {\n          int x = 0;\n          for (int j = 0;\
    \ j < n; ++j) {\n            if (j < l) {\n              x += std::min(a[j], lo);\n\
    \            }\n            if (j >= r) {\n              x += std::min(a[j], hi);\n\
    \            }\n          }\n          assert(q.fulfilled(l, r) == x);\n     \
    \     ++checks;\n        }\n      }\n    }\n  }\n  RepairOutageOrderIndex q(1,\
    \ INT32_MAX, INT32_MAX);\n  q.add(0, INT64_MAX);\n  q.add(0, INT64_MAX);\n  assert(q.fulfilled(1,\
    \ 1) == INT32_MAX);\n  for (int n = 0; n <= 5; ++n) {\n    int count = 1;\n  \
    \  for (int i = 0; i < n; ++i) {\n      count *= n < 5 ? 5 : 3;\n    }\n    for\
    \ (int s = 0; s < count; ++s) {\n      V a(n);\n      int z = s;\n      for (int\
    \ &i : a) {\n        i = z % (n < 5 ? 5 : 3);\n        z /= n < 5 ? 5 : 3;\n \
    \     }\n      int ans = maxoverwrite(a);\n      auto q = endpoint_gap_overwrite_maximum(a);\n\
    \      for (auto [l, r] : q.operations) {\n        assert(0 <= l && l + 1 < r\
    \ && r <= n);\n        std::fill(a.begin() + l, a.begin() + r, std::abs(a[l] -\
    \ a[r - 1]));\n      }\n      assert(ans == q.score && ans == std::accumulate(a.begin(),\
    \ a.end(), 0));\n      ++checks;\n    }\n  }\n  for (int t = 0; t < 610; ++t)\
    \ {\n    int n = 1 + rng() % 11;\n    V a(n), cost(n);\n    for (int &i : a) {\n\
    \      i = rng() % 15;\n    }\n    for (int i = 0; i < n; ++i) {\n      cost[i]\
    \ = adverse(a, i);\n    }\n    auto p = adversarial_interval_expansion_start(a);\n\
    \    assert(p.start >= 0 && p.start < n && cost[p.start] == p.initial &&\n   \
    \        p.initial == *std::min_element(cost.begin(), cost.end()));\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 690; ++t) {\n    int n = 1 + rng() % 8, c = rng()\
    \ % 16;\n    V a(n);\n    for (int &i : a) {\n      i = (int)(rng() % 13) - 4;\n\
    \    }\n    auto [l, h] = std::minmax_element(a.begin(), a.end());\n    int d\
    \ = *h - *l;\n    V f(d + 1, 1000);\n    f[d] = 0;\n    for (int k = d; k > 0;\
    \ --k) {\n      for (int j = 0; j < k; ++j) {\n        int lost = 0;\n       \
    \ for (int x : a) {\n          lost += std::min(x, *l + k) - std::min(x, *l +\
    \ j);\n        }\n        if (lost <= c) {\n          f[j] = std::min(f[j], 1\
    \ + f[k]);\n        }\n      }\n    }\n    auto p = budget_horizontal_tower_slices(a,\
    \ c);\n    assert((f[0] < 1000) == p.has_value());\n    if (p) {\n      assert(*p\
    \ == f[0]);\n    }\n    ++checks;\n  }\n  assert(budget_horizontal_tower_slices({INT32_MIN,\
    \ INT32_MAX}, 1) == 4294967295LL);\n  assert(budget_horizontal_tower_slices({INT32_MIN,\
    \ INT32_MAX, INT32_MAX}, INT64_MAX) == 1);\n  std::cout << checks << \" independent\
    \ checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/MinimumOwnerPartitionReward.hpp
  - daily/algorithm/IncomeConstrainedOffers.hpp
  - daily/algorithm/AlmostIncreasingRangeIndex.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/SingleAppointmentRestRelocation.hpp
  - daily/algorithm/RepairOutageOrderIndex.hpp
  - daily/algorithm/EndpointGapOverwriteMaximum.hpp
  - daily/algorithm/AdversarialIntervalExpansionStart.hpp
  - daily/algorithm/BudgetHorizontalTowerSlices.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_27.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_27.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_27.cpp
- /library/tests/sequence_transforms/range2_27.cpp.html
title: tests/sequence_transforms/range2_27.cpp
---
