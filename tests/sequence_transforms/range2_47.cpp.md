---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ClosestCappedSumIndex.hpp
    title: "\u5168\u8981\u7D20\u3092\u540C\u3058\u4E0A\u9650\u3067\u5207\u308A\u8A70\
      \u3081\u3066\u76EE\u6A19\u548C\u306B\u8FD1\u3065\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DelayedSharingCohorts.hpp
    title: "\u4E00\u5B9A\u671F\u9593\u3060\u3051\u6BCE\u65E5\u4E00\u4EBA\u306B\u77E5\
      \u3089\u305B\u308B\u96C6\u56E3\u306E\u4EBA\u6570\u63A8\u79FB\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualValueIndexDistances.hpp
    title: "\u540C\u3058\u5024\u3092\u6301\u3064\u5168\u4F4D\u7F6E\u307E\u3067\u306E\
      \u8DDD\u96E2\u3092\u5404\u4F4D\u7F6E\u3067\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedExtremaWindowStarts.hpp
    title: "\u6700\u5C0F\u5024\u3068\u6700\u5927\u5024\u304C\u6307\u5B9A\u5024\u306B\
      \u4E00\u81F4\u3059\u308B\u533A\u9593\u306E\u5DE6\u7AEF\u3092\u307E\u3068\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/InversionBudgetPartitionCounts.hpp
    title: "\u5404\u533A\u9593\u306E\u8EE2\u5012\u6570\u306B\u4E0A\u9650\u3092\u8A2D\
      \u3051\u305F\u5206\u5272\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleMachineDeadlineReward.hpp
    title: "\u6240\u8981\u6642\u9593\u3068\u7DE0\u5207\u304C\u7570\u306A\u308B\u4ED5\
      \u4E8B\u304B\u3089\u671F\u9650\u5185\u5831\u916C\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TouchingSegmentSetCounts.hpp
    title: "\u7AEF\u70B9\u306E\u5171\u6709\u3060\u3051\u3092\u8A31\u3059\u7DDA\u5206\
      \u96C6\u5408\u3092\u672C\u6570\u5225\u306B\u6570\u3048\u308B"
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
    \ daily/algorithm/InversionBudgetPartitionCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/InversionBudgetPartitionCounts.hpp\"\n#include\
    \ \"daily/algorithm/SingleMachineDeadlineReward.hpp\"\n#include \"daily/algorithm/TouchingSegmentSetCounts.hpp\"\
    \n#include \"daily/algorithm/EqualValueIndexDistances.hpp\"\n#include \"daily/algorithm/DelayedSharingCohorts.hpp\"\
    \n#include \"daily/algorithm/ClosestCappedSumIndex.hpp\"\n#include \"daily/algorithm/FixedExtremaWindowStarts.hpp\"\
    \n#include <cassert>\n#include <cmath>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using I = std::int64_t;\nint main() {\n  std::mt19937 gen(47223);\n  int checks\
    \ = 0, samples = 0;\n  for (int it = 0; it < 700; it++) {\n    int n = gen() %\
    \ 11;\n    V a(n);\n    for (int &x : a) {\n      x = int(gen() % 7) - 3;\n  \
    \  }\n    int lim = gen() % 16;\n    auto parts = inversion_budget_partition_counts(a,\
    \ lim);\n    assert(parts[0] == 1);\n    for (int len = 1; len <= n; len++) {\n\
    \      int ct = 0;\n      for (int mask = 0; mask < (1 << (len - 1)); mask++)\
    \ {\n        int l = 0;\n        bool ok = true;\n        for (int r = 0; r <\
    \ len; r++) {\n          if (r + 1 == len || (mask >> r & 1)) {\n            int\
    \ inv = 0;\n            for (int i = l; i <= r; i++) {\n              for (int\
    \ j = i + 1; j <= r; j++) {\n                inv += a[i] > a[j];\n           \
    \   }\n            }\n            ok = ok && inv <= lim;\n            l = r +\
    \ 1;\n          }\n        }\n        ct += ok;\n      }\n      assert(parts[len]\
    \ == ct);\n      ++checks;\n    }\n    auto ed = equal_value_index_distances(a);\n\
    \    for (int i = 0; i < n; i++) {\n      I s = 0;\n      for (int j = 0; j <\
    \ n; j++) {\n        if (a[j] == a[i]) {\n          s += std::abs(j - i);\n  \
    \      }\n      }\n      assert(ed[i] == s);\n      ++checks;\n    }\n    int\
    \ lo = int(gen() % 7) - 4, hi = lo + gen() % 5;\n    auto win = fixed_extrema_window_starts(a,\
    \ lo, hi);\n    for (int r = 0; r < n; r++) {\n      for (int l = 0; l <= r; l++)\
    \ {\n        auto [p, q] = std::minmax_element(a.begin() + l, a.begin() + r +\
    \ 1);\n        auto [x, y] = win[r];\n        assert((*p == lo && *q == hi) ==\
    \ (x <= l && l < y));\n        ++checks;\n      }\n    }\n    V b = a;\n    for\
    \ (int &x : b) {\n      x = std::abs(x) * 3;\n    }\n    ClosestCappedSumIndex\
    \ idx(b);\n    for (int x = -2; x <= int(b.size()) * 9 + 3; ++x) {\n      I diff\
    \ = 100000, best = 0, value = 0;\n      for (int cap = 0; cap <= 10; cap++) {\n\
    \        I s = 0;\n        for (int y : b) {\n          s += std::min(y, cap);\n\
    \        }\n        I err = std::abs(I(x) - s);\n        if (err < diff) {\n \
    \         diff = err;\n          best = cap;\n          value = s;\n        }\n\
    \      }\n      auto q = idx.closest(x);\n      assert(q.cap == best && q.sum\
    \ == value && idx.sum(q.cap) == value);\n      ++checks;\n    }\n  }\n  for (int\
    \ it = 0; it < 350; it++) {\n    int n = gen() % 8;\n    std::vector<RewardDeadlineJob>\
    \ jobs(n);\n    for (auto &x : jobs) {\n      x = {1 + int(gen() % 5), int(gen()\
    \ % 12), int(gen() % 12) - 2};\n    }\n    int mx = 0, finish = 0;\n    auto rec\
    \ = [&](auto &&self, int mask, int tick, int val) -> void {\n      if (val > mx\
    \ || (val == mx && tick < finish)) {\n        mx = val;\n        finish = tick;\n\
    \      }\n      for (int j = 0; j < n; j++) {\n        if (!(mask >> j & 1) &&\
    \ tick + jobs[j].duration <= jobs[j].deadline) {\n          self(self, mask |\
    \ (1 << j), tick + jobs[j].duration, val + jobs[j].reward);\n        }\n     \
    \ }\n    };\n    rec(rec, 0, 0, 0);\n    auto p = single_machine_deadline_reward(jobs);\n\
    \    assert(p.reward == mx && p.finish == finish);\n    std::set<int> used;\n\
    \    int time = 0, profit = 0;\n    for (int j : p.jobs) {\n      assert(used.insert(j).second);\n\
    \      time += jobs[j].duration;\n      profit += jobs[j].reward;\n      assert(time\
    \ <= jobs[j].deadline);\n    }\n    assert(profit == mx && time == finish);\n\
    \    ++checks;\n  }\n  for (int n = 0; n <= 9; n++) {\n    V cnt(n + 3);\n   \
    \ auto choose = [&](auto &&self, int x, int k) -> void {\n      ++cnt[k];\n  \
    \    for (int l = x; l < n; l++) {\n        for (int r = l + 1; r < n; r++) {\n\
    \          self(self, r, k + 1);\n        }\n      }\n    };\n    choose(choose,\
    \ 0, 0);\n    assert(cnt == touching_segment_set_counts(n, n + 2));\n    checks\
    \ += n + 3;\n  }\n  for (int n = 0; n <= 12; n++) {\n    for (int d = 1; d < 7;\
    \ d++) {\n      for (int f = d + 1; f <= 10; f++) {\n        auto z = delayed_sharing_cohorts(n,\
    \ d, f);\n        V born;\n        for (int day = 0; day < n; day++) {\n     \
    \     int active = 0, aware = 0;\n          for (int b : born) {\n           \
    \ if (day - b < f) {\n              ++aware;\n              if (day - b >= d)\
    \ {\n                ++active;\n              }\n            }\n          }\n\
    \          int add = day ? active : 1;\n          born.insert(born.end(), add,\
    \ day);\n          assert(z[day].newly_informed == add && z[day].active == active\
    \ &&\n                 z[day].informed == aware + add);\n          ++checks;\n\
    \        }\n      }\n    }\n  }\n  assert(touching_segment_set_counts(4, 2)[2]\
    \ == 5);\n  assert(touching_segment_set_counts(3, 1)[1] == 3);\n  assert(touching_segment_set_counts(30,\
    \ 7)[7] == 796297179);\n  samples += 3;\n  assert(equal_value_index_distances({2,\
    \ 1, 3, 1, 2, 3, 3}) ==\n         std::vector<I>({4, 2, 7, 2, 4, 4, 5}));\n  assert(equal_value_index_distances({10,\
    \ 5, 10, 10}) == std::vector<I>({5, 0, 3, 4}));\n  samples += 2;\n  assert(delayed_sharing_cohorts(6,\
    \ 2, 4).back().informed == 5 &&\n         delayed_sharing_cohorts(4, 1, 3).back().informed\
    \ == 6);\n  samples += 2;\n  assert(ClosestCappedSumIndex({4, 9, 3}).closest(10).cap\
    \ == 3);\n  assert(ClosestCappedSumIndex({2, 3, 5}).closest(10).cap == 5);\n \
    \ assert(ClosestCappedSumIndex({60864, 25176, 27249, 21296, 20204}).closest(56803).cap\
    \ == 11361);\n  samples += 3;\n  auto fb = [](V a, int l, int h) {\n    I count\
    \ = 0;\n    for (auto [x, y] : fixed_extrema_window_starts(a, l, h)) {\n     \
    \ count += y - x;\n    }\n    return count;\n  };\n  assert(fb({1, 3, 5, 2, 7,\
    \ 5}, 1, 5) == 2);\n  assert(fb({1, 1, 1, 1}, 1, 1) == 10);\n  samples += 2;\n\
    \  assert(inversion_budget_partition_counts({3, 1, 4, 2}, 0).back() == 2);\n \
    \ ++samples;\n  assert(inversion_budget_partition_counts({5, 3, 7, 2, 1, 2, 3},\
    \ 2).back() == 44);\n  ++samples;\n  assert(inversion_budget_partition_counts({7,\
    \ 6, 5, 4, 3, 2, 1}, 0).back() == 1);\n  ++samples;\n  assert(single_machine_deadline_reward({{3,\
    \ 12, 69853}}).reward == 69853LL);\n  ++samples;\n  assert(single_machine_deadline_reward({{3,\
    \ 7, 200000}, {2, 3, 100000}, {3, 5, 150000}}).reward ==\n         350000LL);\n\
    \  ++samples;\n  assert(single_machine_deadline_reward({{640, 376, 602876667},\n\
    \                                         {1868, 4015, 533609371},\n         \
    \                                {152, 3330, 408704870},\n                   \
    \                      {798, 1874, 30417810},\n                              \
    \           {1450, 2, 40706045},\n                                         {1840,\
    \ 3344, 801881841},\n                                         {1229, 2853, 5235900},\n\
    \                                         {1277, 458, 997429858}})\n         \
    \    .reward == 1744196082LL);\n  ++samples;\n  assert(single_machine_deadline_reward(\n\
    \             {{640, 376, 602876667},  {868, 4015, 533609371}, {152, 3330, 408704870},\n\
    \              {798, 1874, 30417810},  {450, 2, 40706045},     {840, 3344, 801881841},\n\
    \              {229, 2853, 5235900},   {277, 458, 997429858},  {948, 1689, 981897272},\n\
    \              {393, 4774, 997361572}, {750, 4237, 294800444}, {293, 4663, 277667068},\n\
    \              {808, 2249, 444906878}, {137, 3341, 845317003}, {765, 3625, 739689211},\n\
    \              {510, 911, 326127348},  {193, 1343, 235655766}, {323, 842, 406413067},\n\
    \              {303, 1425, 68833418},  {808, 212, 745744264}})\n             .reward\
    \ == 6583558066LL);\n  ++samples;\n  assert(single_machine_deadline_reward(\n\
    \             {{140, 376, 602876667},  {368, 4015, 533609371}, {152, 3330, 408704870},\n\
    \              {298, 1874, 30417810},  {450, 2, 40706045},     {340, 3344, 801881841},\n\
    \              {229, 2853, 5235900},   {277, 458, 997429858},  {448, 1689, 981897272},\n\
    \              {393, 4774, 997361572}, {250, 4237, 294800444}, {293, 4663, 277667068},\n\
    \              {308, 2249, 444906878}, {137, 3341, 845317003}, {265, 3625, 739689211},\n\
    \              {10, 911, 326127348},   {193, 1343, 235655766}, {323, 842, 406413067},\n\
    \              {303, 1425, 68833418},  {308, 212, 745744264},  {376, 3563, 196296968},\n\
    \              {323, 4186, 275217640}, {361, 332, 337078801},  {245, 4466, 694789156},\n\
    \              {250, 3763, 432518459}, {124, 2937, 581390864}, {227, 2255, 642944345},\n\
    \              {480, 2851, 688009163}, {295, 1957, 5532462},   {445, 3277, 15791361}})\n\
    \             .reward == 11420667389LL);\n  ++samples;\n  std::cout << checks\
    \ << \" independent comparisons, \" << samples << \" official fixtures\\n\";\n\
    }\n"
  dependsOn:
  - daily/algorithm/InversionBudgetPartitionCounts.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/SingleMachineDeadlineReward.hpp
  - daily/algorithm/TouchingSegmentSetCounts.hpp
  - daily/algorithm/EqualValueIndexDistances.hpp
  - daily/algorithm/DelayedSharingCohorts.hpp
  - daily/algorithm/ClosestCappedSumIndex.hpp
  - daily/algorithm/FixedExtremaWindowStarts.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_47.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_47.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_47.cpp
- /library/tests/sequence_transforms/range2_47.cpp.html
title: tests/sequence_transforms/range2_47.cpp
---
