---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BalancedThreeTeamTransfers.hpp
    title: "3\u7FA4\u306E\u91CD\u307F\u548C\u3092\u7B49\u3057\u304F\u3059\u308B\u6700\
      \u5C0F\u6240\u5C5E\u5909\u66F4\u6570"
  - icon: ':warning:'
    path: daily/algorithm/CooldownBatchShippingWait.hpp
    title: "\u767A\u751F\u6642\u523B\u4ED8\u304D\u8981\u7D20\u3092\u51E6\u7406\u9593\
      \u9694\u30FB\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u3067\u51E6\u7406\u3059\u308B\
      \u7DCF\u5F85\u3061\u6642\u9593\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/DiceSubsetTargetProbability.hpp
    title: "\u72EC\u7ACB\u306A\u96E2\u6563\u4E00\u69D8\u5206\u5E03\u306E\u90E8\u5206\
      \u96C6\u5408\u548C\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/ForbiddenIntervalContainmentCounts.hpp
    title: "\u7981\u6B62\u533A\u9593\u3092\u4E38\u3054\u3068\u542B\u307E\u306A\u3044\
      \u533A\u9593\u6570\u3068\u4E00\u4EF6\u89E3\u9664\u306E\u52B9\u679C"
  - icon: ':warning:'
    path: daily/algorithm/MarkedRandomSwapLaw.hpp
    title: "\u4E00\u69D8\u306A\u4EFB\u610F2\u4F4D\u7F6E\u306E\u4EA4\u63DB\u3092 K\
      \ \u56DE\u884C\u3063\u305F\u6307\u5B9A\u8981\u7D20\u306E\u4F4D\u7F6E\u5206\u5E03\
      \u30FB\u671F\u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/MarkedTripleMexDistribution.hpp
    title: "M\u30FBE\u30FBX \u306E\u9806\u306B\u9078\u3093\u3060\u4E09\u3064\u7D44\
      \u306E MEX \u5206\u5E03\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaximumStrictIntervalCrossings.hpp
    title: "\u771F\u306B\u4EA4\u5DEE\u3059\u308B\u65E2\u77E5\u533A\u9593\u304C\u6700\
      \u591A\u3068\u306A\u308B\u4E00\u533A\u9593\u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/RecoveryGateMealSelection.hpp
    title: "\u9806\u5E8F\u4ED8\u304D\u4E8C\u7A2E\u985E\u306E\u9805\u3067\u4E00\u65B9\
      \u306E\u9023\u7D9A\u9078\u629E\u3092\u7981\u6B62\u3059\u308B\u6700\u5927\u90E8\
      \u5206\u5217\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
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
    \ daily/algorithm/DiceSubsetTargetProbability.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include <set>\n#include \"daily/algorithm/DiceSubsetTargetProbability.hpp\"\
    \n#include \"daily/algorithm/MaximumStrictIntervalCrossings.hpp\"\n#include \"\
    daily/algorithm/CooldownBatchShippingWait.hpp\"\n#include \"daily/algorithm/ForbiddenIntervalContainmentCounts.hpp\"\
    \n#include \"daily/algorithm/RecoveryGateMealSelection.hpp\"\n#include \"daily/algorithm/BalancedThreeTeamTransfers.hpp\"\
    \n#include \"daily/algorithm/MarkedTripleMexDistribution.hpp\"\n#include \"daily/algorithm/MarkedRandomSwapLaw.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <string>\nusing namespace eez::daily;\nusing I = std::int64_t;\nusing\
    \ V = std::vector<int>;\nusing P = std::pair<int, int>;\nconstexpr I M = 998244353;\n\
    static I pw(I a, I e) {\n  I z = 1;\n  for (; e; e /= 2, a = a * a % M) {\n  \
    \  if (e % 2) {\n      z = z * a % M;\n    }\n  }\n  return z;\n}\nint main()\
    \ {\n  std::mt19937 rng(367241);\n  int checks = 0, samples = 0;\n  for (int t\
    \ = 0; t < 420; ++t) {\n    int n = rng() % 6, goal = rng() % 10;\n    V a(n),\
    \ v(n);\n    for (int &i : a) {\n      i = 1 + rng() % 4;\n    }\n    int wins\
    \ = 0, total = 0;\n    auto rec = [&](auto &&self, int i) -> void {\n      if\
    \ (i == n) {\n        ++total;\n        bool yes = false;\n        for (int mask\
    \ = 0; mask < (1 << n); ++mask) {\n          int z = 0;\n          for (int j\
    \ = 0; j < n; ++j) {\n            if (mask >> j & 1) {\n              z += v[j];\n\
    \            }\n          }\n          if (z == goal) {\n            yes = true;\n\
    \            break;\n          }\n        }\n        wins += yes;\n        return;\n\
    \      }\n      for (int x = 1; x <= a[i]; ++x) {\n        v[i] = x;\n       \
    \ self(self, i + 1);\n      }\n    };\n    rec(rec, 0);\n    assert(dice_subset_target_probability(a,\
    \ goal) == wins * pw(total, M - 2) % M);\n    ++checks;\n  }\n  for (int t = 0;\
    \ t < 1000; ++t) {\n    int B = 1 + rng() % 14, n = rng() % 18;\n    std::vector<P>\
    \ a;\n    for (int i = 0; i < n; ++i) {\n      int l = rng() % B, r = l + 1 +\
    \ rng() % (B - l);\n      a.emplace_back(l, r);\n    }\n    int top = -1, bl =\
    \ -1, br = -1;\n    for (int l = 0; l < B; ++l) {\n      for (int r = l + 1; r\
    \ <= B; ++r) {\n        int cnt = 0;\n        for (auto [L, R] : a) {\n      \
    \    if ((l < L && L < r && r < R) || (L < l && l < R && R < r)) {\n         \
    \   ++cnt;\n          }\n        }\n        if (cnt > top) {\n          top =\
    \ cnt;\n          bl = l;\n          br = r;\n        }\n      }\n    }\n    auto\
    \ z = maximum_strict_interval_crossings(B, a);\n    assert(z.count == top && z.l\
    \ == bl && z.r == br);\n    ++checks;\n  }\n  for (int t = 0; t < 220; ++t) {\n\
    \    int n = rng() % 7, cap = 1 + rng() % 5, gap = rng() % 6;\n    V a(n), order(n);\n\
    \    for (int &i : a) {\n      i = int(rng() % 8) - 4;\n    }\n    std::sort(a.begin(),\
    \ a.end());\n    std::iota(order.begin(), order.end(), 0);\n    I best = INT64_MAX;\n\
    \    do {\n      for (int mask = 0; mask < (1 << std::max(0, n - 1)); ++mask)\
    \ {\n        I prev = -1000, cost = 0;\n        int first = 0;\n        bool ok\
    \ = true;\n        for (int i = 0; i < n; ++i) {\n          if (i == n - 1 ||\
    \ (mask >> i & 1)) {\n            if (i - first + 1 > cap) {\n              ok\
    \ = false;\n              break;\n            }\n            I day = prev + gap;\n\
    \            for (int j = first; j <= i; ++j) {\n              day = std::max(day,\
    \ I(a[order[j]]));\n            }\n            for (int j = first; j <= i; ++j)\
    \ {\n              cost += day - a[order[j]];\n            }\n            first\
    \ = i + 1;\n            prev = day;\n          }\n        }\n        if (ok) {\n\
    \          best = std::min(best, cost);\n        }\n      }\n    } while (std::next_permutation(order.begin(),\
    \ order.end()));\n    assert(cooldown_batch_shipping_wait(std::vector<I>(a.begin(),\
    \ a.end()), cap, gap) == best);\n    ++checks;\n  }\n  for (int t = 0; t < 720;\
    \ ++t) {\n    int n = rng() % 11, m = n ? rng() % 13 : 0;\n    std::vector<P>\
    \ a;\n    for (int j = 0; j < m; ++j) {\n      int l = rng() % n, r = l + 1 +\
    \ rng() % (n - l);\n      a.emplace_back(l, r);\n    }\n    auto count = [&](int\
    \ skip) {\n      I z = 0;\n      for (int l = 0; l < n; ++l) {\n        for (int\
    \ r = l + 1; r <= n; ++r) {\n          bool ok = true;\n          for (int j =\
    \ 0; j < m; ++j) {\n            if (j != skip && l <= a[j].first && a[j].second\
    \ <= r) {\n              ok = false;\n            }\n          }\n          z\
    \ += ok;\n        }\n      }\n      return z;\n    };\n    auto q = forbidden_interval_containment_counts(n,\
    \ a);\n    I baseline = count(-1), opt = baseline;\n    assert(q.base == baseline);\n\
    \    for (int j = 0; j < m; ++j) {\n      I x = count(j);\n      assert(q.gain[j]\
    \ == x - baseline);\n      opt = std::max(opt, x);\n    }\n    assert(q.best ==\
    \ opt);\n    ++checks;\n  }\n  for (int t = 0; t < 660; ++t) {\n    int n = rng()\
    \ % 12;\n    std::vector<P> a(n);\n    for (auto &[x, y] : a) {\n      x = rng()\
    \ % 2;\n      y = int(rng() % 16) - 8;\n    }\n    auto score = [&](int s) {\n\
    \      int state = 0;\n      I z = 0;\n      for (int j = 0; j < n; ++j) {\n \
    \       if (s >> j & 1) {\n          auto [type, v] = a[j];\n          if (type\
    \ == 1 && state == 1) {\n            return I(-100000);\n          }\n       \
    \   state = type;\n          z += v;\n        }\n      }\n      return z;\n  \
    \  };\n    I best = 0;\n    for (int s = 0; s < (1 << n); ++s) {\n      best =\
    \ std::max(best, score(s));\n    }\n    auto q = recovery_gate_meal_selection(a);\n\
    \    int mask = 0, last = -1;\n    for (int j : q.indices) {\n      assert(j >\
    \ last && j < n);\n      mask |= 1 << j;\n      last = j;\n    }\n    assert(q.score\
    \ == best && score(mask) == best);\n    ++checks;\n  }\n  for (int t = 0; t <\
    \ 660; ++t) {\n    int n = rng() % 9;\n    std::vector<P> a(n);\n    for (auto\
    \ &[s, v] : a) {\n      s = rng() % 3;\n      v = rng() % 6;\n    }\n    int b\
    \ = n + 1;\n    std::array<int, 3> sum{};\n    auto rec = [&](auto &&self, int\
    \ i, int cost) -> void {\n      if (i == n) {\n        if (sum[0] == sum[1] &&\
    \ sum[1] == sum[2]) {\n          b = std::min(b, cost);\n        }\n        return;\n\
    \      }\n      for (int j = 0; j < 3; ++j) {\n        sum[j] += a[i].second;\n\
    \        self(self, i + 1, cost + (j != a[i].first));\n        sum[j] -= a[i].second;\n\
    \      }\n    };\n    rec(rec, 0, 0);\n    assert(balanced_three_team_transfers(a).value_or(n\
    \ + 1) == b);\n    ++checks;\n  }\n  for (int t = 0; t < 700; ++t) {\n    int\
    \ n = rng() % 18;\n    V a(n);\n    std::string s;\n    for (int &i : a) {\n \
    \     i = rng() % 3;\n      s += std::string(\"MEX\")[rng() % 3];\n    }\n   \
    \ std::array<I, 4> cnt{};\n    I tot = 0;\n    for (int i = 0; i < n; ++i) {\n\
    \      for (int j = i + 1; j < n; ++j) {\n        for (int k = j + 1; k < n; ++k)\
    \ {\n          if (s[i] == 'M' && s[j] == 'E' && s[k] == 'X') {\n            std::set<int>\
    \ h{a[i], a[j], a[k]};\n            int m = 0;\n            while (h.count(m))\
    \ {\n              ++m;\n            }\n            ++cnt[m];\n            tot\
    \ += m;\n          }\n        }\n      }\n    }\n    auto z = marked_triple_mex_distribution(a,\
    \ s);\n    assert(z.by_mex == cnt && z.weighted == tot);\n    ++checks;\n  }\n\
    \  for (int n = 1; n <= 7; ++n) {\n    for (int start = 0; start < n; ++start)\
    \ {\n      std::vector<I> cnt(n);\n      cnt[start] = 1;\n      I total = 1;\n\
    \      for (int k = 0; k < 8; ++k) {\n        auto q = marked_random_swap_law(n,\
    \ start, k);\n        I inv = pw(total, M - 2), mean = 0;\n        for (int j\
    \ = 0; j < n; ++j) {\n          I v = cnt[j] * inv % M;\n          assert(v ==\
    \ (j == start ? q.same : q.other));\n          mean = (mean + v * j) % M;\n  \
    \      }\n        assert(mean == q.mean);\n        ++checks;\n        std::vector<I>\
    \ next(n);\n        for (int i = 0; i < n; ++i) {\n          for (int j = 0; j\
    \ < n; ++j) {\n            for (int z = 0; z < n; ++z) {\n              int dest\
    \ = z == i ? j : z == j ? i : z;\n              next[dest] = (next[dest] + cnt[z])\
    \ % M;\n            }\n          }\n        }\n        total = total * n * n %\
    \ M;\n        cnt.swap(next);\n      }\n    }\n  }\n  assert(dice_subset_target_probability({1,\
    \ 7, 2, 9}, 10) == 942786334LL);\n  ++samples;\n  assert(dice_subset_target_probability({1,\
    \ 10, 100, 1000, 10000, 100000, 1000000}, 10) ==\n         996117877LL);\n  ++samples;\n\
    \  {\n    auto q = maximum_strict_interval_crossings(1000000000,\n           \
    \                                    {{1, 7}, {3, 9}, {7, 18}, {10, 14}, {15,\
    \ 20}});\n    assert(q.l == 4 && q.r == 11);\n    ++samples;\n  }\n  {\n    auto\
    \ q = maximum_strict_interval_crossings(1000000000, {{856977192, 996441446},\n\
    \                                                            {298251737, 935869360},\n\
    \                                                            {396653206, 658841528},\n\
    \                                                            {710569907, 929136831},\n\
    \                                                            {325371222, 425309117},\n\
    \                                                            {379628374, 697340458},\n\
    \                                                            {835681913, 939343451},\n\
    \                                                            {140179224, 887672320},\n\
    \                                                            {375607390, 611397526},\n\
    \                                                            {93530028, 581033295},\n\
    \                                                            {249611310, 775998537}});\n\
    \    assert(q.l == 396653207 && q.r == 887672321);\n    ++samples;\n  }\n  assert(cooldown_batch_shipping_wait({1,\
    \ 5, 6, 10, 12}, 2, 3) == 2LL);\n  ++samples;\n  assert(cooldown_batch_shipping_wait({1000000000000},\
    \ 1, 1000000000) == 0LL);\n  ++samples;\n  assert(cooldown_batch_shipping_wait({1,\
    \ 3, 3, 6, 6, 6, 10, 10, 10, 10, 15, 15, 15, 15, 15}, 4,\n                   \
    \                   5) == 35LL);\n  ++samples;\n  assert(forbidden_interval_containment_counts(4,\
    \ {{0, 2}, {2, 4}}).base == 5LL);\n  ++samples;\n  assert(forbidden_interval_containment_counts(5,\
    \ {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {0, 5}})\n             .base == 0LL);\n\
    \  ++samples;\n  assert(forbidden_interval_containment_counts(\n             20,\
    \ {{7, 12}, {13, 20}, {10, 13}, {4, 19}, {3, 11}, {0, 6}})\n             .base\
    \ == 102LL);\n  ++samples;\n  assert(recovery_gate_meal_selection({{1, 100}, {1,\
    \ 300}, {0, -200}, {1, 500}, {1, 300}}).score ==\n         600LL);\n  ++samples;\n\
    \  assert(recovery_gate_meal_selection({{0, -1}, {1, -2}, {0, -3}, {1, -4}}).score\
    \ == 0LL);\n  ++samples;\n  assert(recovery_gate_meal_selection({{1, 900000000},\n\
    \                                       {0, 600000000},\n                    \
    \                   {1, -300000000},\n                                       {0,\
    \ -700000000},\n                                       {1, 200000000},\n     \
    \                                  {1, 300000000},\n                         \
    \              {0, -600000000},\n                                       {1, -900000000},\n\
    \                                       {1, 600000000},\n                    \
    \                   {1, -100000000},\n                                       {1,\
    \ -400000000},\n                                       {0, 900000000},\n     \
    \                                  {0, 200000000},\n                         \
    \              {1, -500000000},\n                                       {1, 900000000}})\n\
    \             .score == 4100000000LL);\n  ++samples;\n  assert(marked_triple_mex_distribution({1,\
    \ 1, 0, 2}, \"MEEX\").weighted == 3LL);\n  ++samples;\n  assert(marked_triple_mex_distribution({0,\
    \ 0, 0}, \"XXX\").weighted == 0LL);\n  ++samples;\n  assert(marked_triple_mex_distribution({1,\
    \ 1, 2, 0, 0, 2, 0, 2, 0, 0, 0, 0, 0, 2, 2},\n                               \
    \         \"EXMMXXXEMEXEXMM\")\n             .weighted == 13LL);\n  ++samples;\n\
    \  assert(((marked_random_swap_law(2, 0, 1).mean + 1LL) % 998244353) == 499122178LL);\n\
    \  ++samples;\n  assert(((marked_random_swap_law(3, 0, 2).mean + 1LL) % 998244353)\
    \ == 554580198LL);\n  ++samples;\n  assert(((marked_random_swap_law(4, 0, 4).mean\
    \ + 1LL) % 998244353) == 592707587LL);\n  ++samples;\n  std::cout << checks <<\
    \ \" independent checks and \" << samples << \" AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DiceSubsetTargetProbability.hpp
  - daily/algorithm/MaximumStrictIntervalCrossings.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/CooldownBatchShippingWait.hpp
  - daily/algorithm/ForbiddenIntervalContainmentCounts.hpp
  - daily/algorithm/RecoveryGateMealSelection.hpp
  - daily/algorithm/BalancedThreeTeamTransfers.hpp
  - daily/algorithm/MarkedTripleMexDistribution.hpp
  - daily/algorithm/MarkedRandomSwapLaw.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_36.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_36.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_36.cpp
- /library/tests/sequence_transforms/range2_36.cpp.html
title: tests/sequence_transforms/range2_36.cpp
---
