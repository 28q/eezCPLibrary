---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ConcatenatedProgressionResidue.hpp
    title: "\u7B49\u5DEE\u6570\u5217\u306E\u8868\u8A18\u3092\u9806\u306B\u9023\u7D50\
      \u3057\u305F\u5024\u306E\u5270\u4F59\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactCostLargestNumeral.hpp
    title: "\u6570\u5B57\u3054\u3068\u306E\u8CBB\u7528\u3092\u3061\u3087\u3046\u3069\
      \u4F7F\u3044\u5207\u308B\u6700\u5927\u306E\u6574\u6570\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FiveCardTripleHarvest.hpp
    title: "\u5148\u982D\u4E94\u679A\u304B\u3089\u4E09\u679A\u3092\u6368\u3066\u3066\
      \u540C\u5024\u306E\u4E09\u679A\u7D44\u3092\u6700\u591A\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LongestHalvingOrderStatistic.hpp
    title: "\u6700\u9577\u306E\u68D2\u3092\u4E8C\u5206\u3059\u308B\u64CD\u4F5C\u306E\
      \u5F8C\u306E\u9806\u4F4D\u9577\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MismatchWeightedFlipAggregate.hpp
    title: "\u6B8B\u308A\u4E0D\u4E00\u81F4\u6570\u3092\u8CBB\u7528\u306B\u639B\u3051\
      \u308B\u30D3\u30C3\u30C8\u4FEE\u6B63\u306E\u6700\u77ED\u8CBB\u7528\u3092\u5168\
      \u5165\u529B\u5BFE\u3067\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ProgressionSubsetSumIntervals.hpp
    title: "\u7B49\u5DEE\u6570\u5217\u306E\u90E8\u5206\u96C6\u5408\u548C\u3092\u5270\
      \u4F59\u3054\u3068\u306E\u533A\u9593\u306B\u5206\u89E3\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedBottleExchangePlan.hpp
    title: "\u6D88\u8CBB\u3068\u8FD4\u5374\u306E\u7570\u306A\u308B\u4EA4\u63DB\u3092\
      \u884C\u3048\u308B\u6700\u5927\u56DE\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubsetGrowthTargetTime.hpp
    title: "\u9078\u3093\u3060\u500B\u6570\u305A\u3064\u5897\u3048\u308B\u521D\u671F\
      \u548C\u304C\u76EE\u6A19\u3068\u4E00\u81F4\u3059\u308B\u6700\u901F\u6642\u523B\
      \u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/RepeatedBottleExchangePlan.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/RepeatedBottleExchangePlan.hpp\"\n#include \"\
    daily/algorithm/LongestHalvingOrderStatistic.hpp\"\n#include \"daily/algorithm/ProgressionSubsetSumIntervals.hpp\"\
    \n#include \"daily/algorithm/ConcatenatedProgressionResidue.hpp\"\n#include \"\
    daily/algorithm/ExactCostLargestNumeral.hpp\"\n#include \"daily/algorithm/SubsetGrowthTargetTime.hpp\"\
    \n#include \"daily/algorithm/FiveCardTripleHarvest.hpp\"\n#include \"daily/algorithm/MismatchWeightedFlipAggregate.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <cmath>\n#include <iostream>\n\
    #include <functional>\n#include <queue>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;\nusing V = std::vector<int>;\nusing U = std::uint64_t;\n\
    using I = std::int64_t;\nint main() {\n  int checks = 0, samples = 0;\n  std::mt19937\
    \ g(566381);\n  for (int it = 0; it < 1100; ++it) {\n    int n = 1 + g() % 8;\n\
    \    std::vector<std::pair<int, int>> offers;\n    for (int j = 0; j < n; ++j)\
    \ {\n      int a = 1 + g() % 9, b = g() % a;\n      offers.emplace_back(a, b);\n\
    \    }\n    int start = g() % 55;\n    V dp(start + 1);\n    for (int c = 0; c\
    \ <= start; ++c) {\n      for (auto [u, v] : offers) {\n        if (c >= u) {\n\
    \          dp[c] = std::max(dp[c], 1 + dp[c - u + v]);\n        }\n      }\n \
    \   }\n    auto z = repeated_bottle_exchange_plan(U(start), offers);\n    assert(z.exchanges\
    \ == U(dp[start]));\n    U spent = 0, cnt = 0;\n    for (int i = 0; i < n; ++i)\
    \ {\n      spent += (offers[i].first - offers[i].second) * z.times[i];\n     \
    \ cnt += z.times[i];\n    }\n    assert(U(start) - spent == z.remaining && cnt\
    \ == z.exchanges);\n    ++checks;\n    V a(n);\n    std::multiset<double> bag;\n\
    \    for (auto &x : a) {\n      x = 1 + g() % 20;\n      bag.insert(x);\n    }\n\
    \    int ops = g() % 35;\n    for (int j = 0; j < ops; ++j) {\n      auto p =\
    \ std::prev(bag.end());\n      double x = *p;\n      bag.erase(p);\n      bag.insert(x\
    \ / 2);\n      bag.insert(x / 2);\n    }\n    U rank = 1 + g() % bag.size();\n\
    \    auto s = longest_halving_order_statistic(a, ops, rank);\n    assert(std::ldexp(double(s.odd),\
    \ s.exponent) == *std::next(bag.rbegin(), int(rank) - 1));\n    ++checks;\n  \
    \  int x = int(g() % 15) - 7, d = int(g() % 13) - 6;\n    auto r = progression_subset_sum_intervals(n,\
    \ x, d);\n    std::set<I> sums, replay;\n    for (int m = 0; m < (1 << n); ++m)\
    \ {\n      I q = 0;\n      for (int i = 0; i < n; ++i) {\n        if (m >> i &\
    \ 1) {\n          q += x + i * d;\n        }\n      }\n      sums.insert(q);\n\
    \    }\n    for (auto &[rem, intervals] : r.quotients) {\n      for (auto [l,\
    \ h] : intervals) {\n        for (I q = l; q <= h; ++q) {\n          replay.insert(rem\
    \ + q * r.step);\n        }\n      }\n    }\n    assert(replay == sums && r.distinct\
    \ == sums.size());\n    ++checks;\n    int N = g() % 20, radix = 2 + g() % 10,\
    \ first = g() % 100, step = g() % 20, mod = 1 + g() % 500;\n    I state = 0;\n\
    \    for (int j = 0; j < N; ++j) {\n      int v = first + j * step, p = radix;\n\
    \      while (p <= v) {\n        p *= radix;\n      }\n      state = (state *\
    \ p + v) % mod;\n    }\n    assert(concatenated_progression_residue(N, first,\
    \ step, mod, radix) == U(state));\n    ++checks;\n    I target = std::accumulate(a.begin(),\
    \ a.end(), I(0)) + g() % 22;\n    I best = target;\n    for (int mask = 1; mask\
    \ < 1 << n; ++mask) {\n      int k = std::popcount(unsigned(mask)), sum = 0;\n\
    \      for (int j = 0; j < n; ++j) {\n        if (mask >> j & 1) {\n         \
    \ sum += a[j];\n        }\n      }\n      if ((target - sum) % k == 0) {\n   \
    \     best = std::min(best, (target - sum) / k);\n      }\n    }\n    auto choice\
    \ = subset_growth_target_time(a, target);\n    assert(choice && choice->time ==\
    \ best && choice->start + choice->time * choice->rate == target);\n    ++checks;\n\
    \  }\n  for (int it = 0; it < 300; ++it) {\n    std::array<int, 9> cost{};\n \
    \   for (int i = 0; i < 3; ++i) {\n      cost[g() % 9] = 1 + g() % 4;\n    }\n\
    \    int budget = g() % 9;\n    std::optional<std::string> best;\n    std::string\
    \ s;\n    auto rec = [&](auto &&self, int left) -> void {\n      if (!left &&\
    \ !s.empty()) {\n        if (!best || s.size() > best->size() || (s.size() ==\
    \ best->size() && s > *best)) {\n          best = s;\n        }\n        return;\n\
    \      }\n      for (int i = 0; i < 9; ++i) {\n        if (cost[i] && cost[i]\
    \ <= left) {\n          s.push_back(char('1' + i));\n          self(self, left\
    \ - cost[i]);\n          s.pop_back();\n        }\n      }\n    };\n    rec(rec,\
    \ budget);\n    assert(exact_cost_largest_numeral(cost, budget) == best);\n  \
    \  ++checks;\n  }\n  for (int it = 0; it < 430; ++it) {\n    int n = 1 + g() %\
    \ 4;\n    V a(3 * n);\n    for (int &x : a) {\n      x = int(g() % 4);\n    }\n\
    \    auto calc = [&](auto &&self, V x) -> int {\n      if (x.size() == 3) {\n\
    \        return x[0] == x[1] && x[1] == x[2];\n      }\n      int best = 0;\n\
    \      for (int i = 0; i < 5; ++i) {\n        for (int j = i + 1; j < 5; ++j)\
    \ {\n          V left{x[i], x[j]}, gone;\n          for (int k = 0; k < 5; ++k)\
    \ {\n            if (k != i && k != j) {\n              gone.push_back(x[k]);\n\
    \            }\n          }\n          left.insert(left.end(), x.begin() + 5,\
    \ x.end());\n          best = std::max(best, (gone[0] == gone[1] && gone[1] ==\
    \ gone[2]) + self(self, left));\n        }\n      }\n      return best;\n    };\n\
    \    assert(five_card_triple_harvest(a) == calc(calc, a));\n    ++checks;\n  }\n\
    \  for (int t = 0; t < 160; ++t) {\n    int n = 1 + g() % 7;\n    V a(n);\n  \
    \  for (int &x : a) {\n      x = g() % 8;\n    }\n    I sum = 0;\n    int sz =\
    \ 1 << n;\n    for (int start = 0; start < sz; ++start) {\n      using E = std::pair<int,\
    \ int>;\n      std::priority_queue<E, std::vector<E>, std::greater<E>> q;\n  \
    \    V dist(sz, 100000);\n      dist[start] = 0;\n      q.emplace(0, start);\n\
    \      while (!q.empty()) {\n        auto [d, m] = q.top();\n        q.pop();\n\
    \        if (d != dist[m]) {\n          continue;\n        }\n        int count\
    \ = std::popcount(unsigned(m));\n        for (int i = 0; i < n; ++i) {\n     \
    \     int nx = m ^ (1 << i), w = d + count * a[i];\n          if (w < dist[nx])\
    \ {\n            dist[nx] = w;\n            q.emplace(w, nx);\n          }\n \
    \       }\n      }\n      sum += dist[0];\n    }\n    assert(mismatch_weighted_flip_aggregate(a)\
    \ == sum * sz % 1000000007);\n    ++checks;\n  }\n  U max = std::numeric_limits<U>::max();\n\
    \  assert(repeated_bottle_exchange_plan(max, {{1, 0}}).exchanges == max);\n  assert(concatenated_progression_residue(1,\
    \ max, 5, 4294967295U) == max % 4294967295U);\n  assert(concatenated_progression_residue(max,\
    \ 0, 0, 7) == 0);\n  {\n    assert(repeated_bottle_exchange_plan(5, {{5, 1}, {4,\
    \ 3}, {3, 1}}).exchanges == 3);\n  }\n  ++samples;\n  {\n    assert(repeated_bottle_exchange_plan(3,\
    \ {{5, 1}, {5, 1}, {4, 2}}).exchanges == 0);\n  }\n  ++samples;\n  {\n    assert(repeated_bottle_exchange_plan(415,\
    \ {{327, 299},\n                                               {413, 396},\n \
    \                                              {99, 67},\n                   \
    \                            {108, 51},\n                                    \
    \           {195, 98},\n                                               {262, 180},\n\
    \                                               {250, 175},\n                \
    \                               {234, 187}})\n               .exchanges == 11);\n\
    \  }\n  ++samples;\n  {\n    assert(progression_subset_sum_intervals(3, 4, 2).distinct\
    \ == 8);\n  }\n  ++samples;\n  {\n    assert(progression_subset_sum_intervals(2,\
    \ 3, -3).distinct == 2);\n  }\n  ++samples;\n  {\n    assert(progression_subset_sum_intervals(100,\
    \ 14, 20).distinct == 49805);\n  }\n  ++samples;\n  {\n    assert(concatenated_progression_residue(5,\
    \ 3, 4, 10007) == 5563);\n  }\n  ++samples;\n  {\n    assert(concatenated_progression_residue(4,\
    \ 8, 1, 1000000) == 891011);\n  }\n  ++samples;\n  {\n    assert(concatenated_progression_residue(107,\
    \ 10000000000007, 1000000000000007, 998244353) ==\n           39122908);\n  }\n\
    \  ++samples;\n  {\n    std::array<int, 9> c{};\n    V costs{2, 5, 5, 4, 5, 6,\
    \ 3, 7, 6};\n    for (int d : V{3, 7, 8, 4}) {\n      c[d - 1] = costs[d - 1];\n\
    \    }\n    assert(exact_cost_largest_numeral(c, 20).value() == \"777773\");\n\
    \  }\n  ++samples;\n  {\n    std::array<int, 9> c{};\n    V costs{2, 5, 5, 4,\
    \ 5, 6, 3, 7, 6};\n    for (int d : V{9, 8, 7, 6, 5, 4, 3, 2, 1}) {\n      c[d\
    \ - 1] = costs[d - 1];\n    }\n    assert(exact_cost_largest_numeral(c, 101).value()\
    \ ==\n           \"71111111111111111111111111111111111111111111111111\");\n  }\n\
    \  ++samples;\n  {\n    std::array<int, 9> c{};\n    V costs{2, 5, 5, 4, 5, 6,\
    \ 3, 7, 6};\n    for (int d : V{5, 4, 6}) {\n      c[d - 1] = costs[d - 1];\n\
    \    }\n    assert(exact_cost_largest_numeral(c, 15).value() == \"654\");\n  }\n\
    \  ++samples;\n  {\n    assert(subset_growth_target_time({3, 6, 8}, 9999999999LL)->time\
    \ == 4999999994LL);\n  }\n  ++samples;\n  {\n    assert(subset_growth_target_time({1},\
    \ 1000000000000000000LL)->time == 999999999999999999LL);\n  }\n  ++samples;\n\
    \  {\n    assert(five_card_triple_harvest({1, 2, 1, 2, 2, 1}) == 2);\n  }\n  ++samples;\n\
    \  {\n    assert(five_card_triple_harvest({1, 1, 2, 2, 3, 3, 3, 2, 1}) == 1);\n\
    \  }\n  ++samples;\n  {\n    assert(five_card_triple_harvest({1, 1, 2, 2, 2, 3,\
    \ 3, 3, 1}) == 3);\n  }\n  ++samples;\n  {\n    assert(mismatch_weighted_flip_aggregate({1000000000})\
    \ == 999999993);\n  }\n  ++samples;\n  {\n    assert(mismatch_weighted_flip_aggregate({5,\
    \ 8}) == 124);\n  }\n  ++samples;\n  {\n    assert(mismatch_weighted_flip_aggregate({52,\
    \ 67, 72, 25, 79}) == 269312);\n  }\n  ++samples;\n  auto half1 = longest_halving_order_statistic({40,\
    \ 20, 30}, 4, 5),\n       half2 = longest_halving_order_statistic({1, 2, 3, 4,\
    \ 5, 6, 7, 8, 9, 10}, 100, 50);\n  assert(std::ldexp(double(half1.odd), half1.exponent)\
    \ == 10 &&\n         std::ldexp(double(half2.odd), half2.exponent) == 0.5);\n\
    \  ++samples;\n  assert(exact_cost_largest_numeral({4, 3, 2, 5, 6, 7, 2, 5, 5},\
    \ 9) == \"7772\" &&\n         exact_cost_largest_numeral({7, 6, 5, 5, 5, 6, 8,\
    \ 7, 8}, 12) == \"85\" &&\n         !exact_cost_largest_numeral({2, 4, 6, 2, 4,\
    \ 6, 4, 4, 4}, 5));\n  samples += 3;\n  std::cout << checks << \" independent\
    \ checks and \" << samples << \" official samples passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/RepeatedBottleExchangePlan.hpp
  - daily/algorithm/LongestHalvingOrderStatistic.hpp
  - daily/algorithm/ProgressionSubsetSumIntervals.hpp
  - daily/algorithm/ConcatenatedProgressionResidue.hpp
  - daily/algorithm/ExactCostLargestNumeral.hpp
  - daily/algorithm/SubsetGrowthTargetTime.hpp
  - daily/algorithm/FiveCardTripleHarvest.hpp
  - daily/algorithm/MismatchWeightedFlipAggregate.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_56.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_56.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_56.cpp
- /library/tests/sequence_transforms/range2_56.cpp.html
title: tests/sequence_transforms/range2_56.cpp
---
