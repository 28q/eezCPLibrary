---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CircularMaximinCutParticipation.hpp
    title: "\u5186\u74B0\u306E\u5206\u5272\u7247\u306E\u6700\u5C0F\u91CD\u307F\u3092\
      \u6700\u5927\u306B\u3057\u3001\u4F7F\u3048\u308B\u5207\u308C\u76EE\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CommonEastBuildingVisibility.hpp
    title: "\u4E8C\u3064\u306E\u89B3\u6E2C\u70B9\u306E\u4E21\u65B9\u304B\u3089\u898B\
      \u3048\u308B\u53F3\u5074\u306E\u5EFA\u7269\u6570"
  - icon: ':warning:'
    path: daily/algorithm/IndependentPackWaitingTimes.hpp
    title: "\u72EC\u7ACB\u306A\u30AB\u30FC\u30C9\u3092\u542B\u3080\u30D1\u30C3\u30AF\
      \u304B\u3089\u5FC5\u8981\u679A\u6570\u3092\u5F15\u304F\u307E\u3067\u306E\u671F\
      \u5F85\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PairSumOddPartTotals.hpp
    title: "\u5168\u6DFB\u5B57\u5BFE\u306E\u548C\u304B\u30892\u306E\u56E0\u5B50\u3092\
      \u9664\u3044\u305F\u5947\u6570\u90E8\u5206\u3092\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RankedThreeArrayPairProducts.hpp
    title: "\u4E09\u5217\u304B\u3089\u9078\u3076\u4E09\u5024\u306E\u5BFE\u7A4D\u548C\
      \u3092\u5927\u304D\u3044\u9806\u306B\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/RotatingMonochromeBoxIntake.hpp
    title: "\u5186\u74B0\u306E\u5404\u59CB\u70B9\u304B\u3089\u5358\u8272\u7BB1\u3092\
      \u57CB\u3081\u3066\u53D7\u3051\u5165\u308C\u308B\u500B\u6570\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubarraySumPowerTotals.hpp
    title: "\u3059\u3079\u3066\u306E\u533A\u9593\u548C\u306E\u6307\u5B9A\u51AA\u3092\
      \u53F3\u7AEF\u5225\u306B\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdDealerStoppingPolicy.hpp
    title: "\u30C7\u30A3\u30FC\u30E9\u30FC\u306E\u505C\u6B62\u6761\u4EF6\u3068\u30D0\
      \u30FC\u30B9\u30C8\u4E0A\u9650\u304B\u3089\u6700\u9069\u505C\u6B62\u65B9\u91DD\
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
    \ daily/algorithm/CommonEastBuildingVisibility.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/CommonEastBuildingVisibility.hpp\"\n#include \"\
    daily/algorithm/ThresholdDealerStoppingPolicy.hpp\"\n#include \"daily/algorithm/IndependentPackWaitingTimes.hpp\"\
    \n#include \"daily/algorithm/RotatingMonochromeBoxIntake.hpp\"\n#include \"daily/algorithm/SubarraySumPowerTotals.hpp\"\
    \n#include \"daily/algorithm/RankedThreeArrayPairProducts.hpp\"\n#include \"daily/algorithm/CircularMaximinCutParticipation.hpp\"\
    \n#include \"daily/algorithm/PairSumOddPartTotals.hpp\"\n#include <cassert>\n\
    #include <cmath>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ I = std::int64_t;\nusing U = std::uint64_t;\nint main() {\n  std::mt19937 g(48701);\n\
    \  int checks = 0, samples = 0;\n  auto close = [](long double x, long double\
    \ y) {\n    return std::abs(x - y) <= 1e-9L * std::max(1.0L, std::abs(y));\n \
    \ };\n  for (int t = 0; t < 600; t++) {\n    int n = 2 + g() % 9;\n    V a(n);\n\
    \    for (int &x : a) {\n      x = int(g() % 8) - 3;\n    }\n    CommonEastBuildingVisibility\
    \ vis(a);\n    for (int l = 0; l < n; l++) {\n      for (int r = l + 1; r < n;\
    \ r++) {\n        int z = 0;\n        for (int k = r + 1; k < n; k++) {\n    \
    \      bool q = true;\n          for (int i = l + 1; i < k; i++) {\n         \
    \   q = q && a[i] <= a[k];\n          }\n          z += q;\n        }\n      \
    \  assert(vis.count(l, r) == z);\n        ++checks;\n      }\n    }\n    int m\
    \ = g() % 7, cap = 1 + g() % 5;\n    auto packed = rotating_monochrome_box_intake(a,\
    \ m, cap);\n    for (int l = 0; l < n; l++) {\n      std::vector<std::pair<int,\
    \ int>> bins;\n      int take = 0;\n      for (int j = 0; j < n; j++) {\n    \
    \    int c = a[(l + j) % n];\n        auto p = std::find_if(bins.begin(), bins.end(),\n\
    \                              [&](auto b) { return b.first == c && b.second <\
    \ cap; });\n        if (p != bins.end()) {\n          ++p->second;\n         \
    \ ++take;\n        } else if (int(bins.size()) < m) {\n          bins.emplace_back(c,\
    \ 1);\n          ++take;\n        }\n      }\n      assert(take == packed[l]);\n\
    \      ++checks;\n    }\n    constexpr I mod = 998244353;\n    int deg = g() %\
    \ 8;\n    auto pow = subarray_sum_power_totals(a, deg);\n    for (int r = 0; r\
    \ < n; r++) {\n      I s = 0, expect = 0;\n      for (int j = r; j >= 0; j--)\
    \ {\n        s = (s + a[j] + mod) % mod;\n        I p = 1;\n        for (int k\
    \ = 0; k < deg; k++) {\n          p = p * s % mod;\n        }\n        expect\
    \ = (expect + p) % mod;\n      }\n      assert(pow[r] == expect);\n      ++checks;\n\
    \    }\n    V b = a;\n    for (int &x : b) {\n      x = std::abs(x);\n    }\n\
    \    int parts = 2 + g() % (n - 1);\n    I best = -1;\n    std::vector<bool> start(n);\n\
    \    for (int mask = 0; mask < (1 << n); mask++) {\n      if (std::popcount(unsigned(mask))\
    \ == parts) {\n        V cuts;\n        for (int i = 0; i < n; i++) {\n      \
    \    if (mask >> i & 1) {\n            cuts.push_back(i);\n          }\n     \
    \   }\n        cuts.push_back(cuts.front() + n);\n        int mn = 100;\n    \
    \    for (int i = 0; i < parts; i++) {\n          int s = 0;\n          for (int\
    \ j = cuts[i]; j < cuts[i + 1]; j++) {\n            s += b[j % n];\n         \
    \ }\n          mn = std::min(mn, s);\n        }\n        if (mn > best) {\n  \
    \        best = mn;\n          std::fill(start.begin(), start.end(), false);\n\
    \        }\n        if (mn == best) {\n          for (int j = 0; j < n; j++) {\n\
    \            if (mask >> j & 1) {\n              start[j] = true;\n          \
    \  }\n          }\n        }\n      }\n    }\n    auto circ = circular_maximin_cut_participation(b,\
    \ parts);\n    assert(circ.minimum == best && circ.can_start == start);\n    ++checks;\n\
    \    std::vector<std::uint32_t> ux(n);\n    for (auto &x : ux) {\n      x = 1\
    \ + g() % 100;\n    }\n    U ans = 0;\n    for (int i = 0; i < n; i++) {\n   \
    \   for (int j = 0; j <= i; j++) {\n        U x = U(ux[i]) + ux[j];\n        while\
    \ (x % 2 == 0) {\n          x /= 2;\n        }\n        ans += x;\n      }\n \
    \   }\n    assert(pair_sum_odd_part_totals(ux) == ans);\n    ++checks;\n  }\n\
    \  for (int n = 1; n <= 12; n++) {\n    for (int l = 1; l <= n; l++) {\n     \
    \ for (int d = 1; d <= 10; d++) {\n        std::vector<long double> p(l + d),\
    \ win(n + d + 1);\n        p[0] = 1;\n        for (int i = 0; i < l; i++) {\n\
    \          for (int j = 1; j <= d; j++) {\n            p[i + j] += p[i] / d;\n\
    \          }\n        }\n        auto policy = threshold_dealer_stopping_policy(n,\
    \ l, d);\n        for (int s = n; s >= 0; s--) {\n          long double stop =\
    \ 0, roll = 0;\n          for (int y = l; y < l + d; y++) {\n            if (y\
    \ > n || y < s) {\n              stop += p[y];\n            }\n          }\n \
    \         for (int i = 1; i <= d; i++) {\n            roll += win[s + i] / d;\n\
    \          }\n          win[s] = std::max(stop, roll);\n          assert(close(win[s],\
    \ policy.win[s]));\n          assert(close(policy.stop[s] ? stop : roll, win[s]));\n\
    \          ++checks;\n        }\n      }\n    }\n  }\n  for (int t = 0; t < 280;\
    \ t++) {\n    int n = 1 + g() % 7, k = g() % 8;\n    V a(n);\n    for (int &x\
    \ : a) {\n      x = int(g() % 6) * 20;\n    }\n    std::vector<long double> prob(n\
    \ + 1);\n    for (int m = 0; m < (1 << n); m++) {\n      long double mul = 1;\n\
    \      int c = 0;\n      for (int i = 0; i < n; i++) {\n        bool on = m >>\
    \ i & 1;\n        c += on;\n        mul *= (on ? a[i] : 100 - a[i]) / 100.0L;\n\
    \      }\n      prob[c] += mul;\n    }\n    auto expect = independent_pack_waiting_times(a,\
    \ k);\n    std::vector<long double> dp(k + 1);\n    for (int j = 1; j <= k; j++)\
    \ {\n      if (prob[0] == 1) {\n        assert(std::isinf(expect[j]));\n     \
    \ } else {\n        long double s = 1;\n        for (int x = 1; x <= n; x++) {\n\
    \          s += prob[x] * dp[std::max(0, j - x)];\n        }\n        dp[j] =\
    \ s / (1 - prob[0]);\n        assert(close(dp[j], expect[j]));\n      }\n    \
    \  ++checks;\n    }\n  }\n  for (int t = 0; t < 250; t++) {\n    V a(g() % 5),\
    \ b(g() % 5), c(g() % 5);\n    for (auto *p : {&a, &b, &c}) {\n      for (int\
    \ &x : *p) {\n        x = g() % 10;\n      }\n    }\n    std::vector<U> sorted;\n\
    \    for (U x : a) {\n      for (U y : b) {\n        for (U z : c) {\n       \
    \   sorted.push_back(x * y + y * z + z * x);\n        }\n      }\n    }\n    std::sort(sorted.rbegin(),\
    \ sorted.rend());\n    for (U k = 0; k <= sorted.size() + 1; k++) {\n      auto\
    \ q = ranked_three_array_pair_products(a, b, c, k);\n      if (k == 0 || k > sorted.size())\
    \ {\n        assert(!q);\n      } else {\n        assert(q && q->value == sorted[k\
    \ - 1]);\n        U x = a[q->index[0]], y = b[q->index[1]], z = c[q->index[2]];\n\
    \        assert(x * y + y * z + z * x == q->value);\n      }\n      ++checks;\n\
    \    }\n  }\n  assert(pair_sum_odd_part_totals({std::numeric_limits<std::uint32_t>::max()})\
    \ ==\n         std::numeric_limits<std::uint32_t>::max());\n  {\n    CommonEastBuildingVisibility\
    \ q({2, 1, 4, 3, 5});\n    assert(q.count(0, 1) == 2);\n    assert(q.count(2,\
    \ 4) == 0);\n    assert(q.count(0, 3) == 1);\n    ++samples;\n  }\n  {\n    CommonEastBuildingVisibility\
    \ q({2, 1, 5, 3, 4, 6, 9, 8, 7, 10});\n    assert(q.count(2, 8) == 1);\n    assert(q.count(1,\
    \ 4) == 3);\n    assert(q.count(3, 7) == 1);\n    assert(q.count(4, 5) == 2);\n\
    \    assert(q.count(2, 7) == 1);\n    assert(q.count(1, 9) == 0);\n    assert(q.count(6,\
    \ 7) == 1);\n    assert(q.count(5, 6) == 1);\n    assert(q.count(7, 9) == 0);\n\
    \    assert(q.count(3, 9) == 0);\n    ++samples;\n  }\n  {\n    assert(close(threshold_dealer_stopping_policy(3,\
    \ 2, 2).win[0], 0.468750000000000L));\n    ++samples;\n  }\n  {\n    assert(\n\
    \        close(threshold_dealer_stopping_policy(200000, 200000, 200000).win[0],\
    \ 0.999986408692793L));\n    ++samples;\n  }\n  {\n    assert(close(independent_pack_waiting_times({50,\
    \ 100}, 2).back(), 1.5000000000000000L));\n    ++samples;\n  }\n  {\n    assert(close(independent_pack_waiting_times({40,\
    \ 60}, 3).back(), 3.2475579530543811L));\n    ++samples;\n  }\n  {\n    assert(close(independent_pack_waiting_times({10,\
    \ 33, 33, 10, 100, 10}, 3).back(),\n                 1.8657859189536100L));\n\
    \    ++samples;\n  }\n  {\n    assert(rotating_monochrome_box_intake({1, 2, 3,\
    \ 5, 2, 5, 4}, 2, 2) == V({3, 3, 3, 4, 4, 3, 2}));\n    ++samples;\n  }\n  {\n\
    \    assert(rotating_monochrome_box_intake(\n               {20, 2, 20, 2, 7,\
    \ 3, 11, 20, 3, 8, 7, 9, 1, 11, 8, 20, 2, 18, 11, 18}, 5, 4) ==\n           V({14,\
    \ 14, 14, 14, 13, 13, 13, 11, 8, 9, 9, 11, 13, 14, 14, 14, 14, 14, 14, 13}));\n\
    \    ++samples;\n  }\n  {\n    auto q = subarray_sum_power_totals({3, 1, 2}, 2);\n\
    \    assert(std::accumulate(q.begin(), q.end(), I(0)) % 998244353 == 75);\n  \
    \  ++samples;\n  }\n  {\n    auto q = subarray_sum_power_totals({0}, 10);\n  \
    \  assert(std::accumulate(q.begin(), q.end(), I(0)) % 998244353 == 0);\n    ++samples;\n\
    \  }\n  {\n    auto q = subarray_sum_power_totals({91, 59, 85, 60, 57, 72, 12,\
    \ 3, 27, 16}, 5);\n    assert(std::accumulate(q.begin(), q.end(), I(0)) % 998244353\
    \ == 428633385);\n    ++samples;\n  }\n  {\n    assert(ranked_three_array_pair_products({1,\
    \ 2}, {3, 4}, {5, 6}, 5)->value == 31ULL);\n    ++samples;\n  }\n  {\n    assert(ranked_three_array_pair_products({100,\
    \ 100, 100}, {100, 100, 100}, {100, 100, 100}, 10)\n               ->value ==\
    \ 30000ULL);\n    ++samples;\n  }\n  {\n    assert(ranked_three_array_pair_products({800516877,\
    \ 573289179, 26509423, 168629803, 696409999},\n                              \
    \              {656737335, 915059758, 201458890, 931198638, 185928366},\n    \
    \                                        {140174496, 254538849, 830992027, 305186313,\
    \ 322164559},\n                                            54)\n             \
    \  ->value == 689589940713840351ULL);\n    ++samples;\n  }\n  {\n    auto q =\
    \ circular_maximin_cut_participation({3, 6, 8, 6, 4}, 2);\n    assert(q.minimum\
    \ == 13 && std::count(q.can_start.begin(), q.can_start.end(), false) == 1);\n\
    \    ++samples;\n  }\n  {\n    auto q = circular_maximin_cut_participation({4,\
    \ 7, 11, 3, 9, 2}, 3);\n    assert(q.minimum == 11 && std::count(q.can_start.begin(),\
    \ q.can_start.end(), false) == 1);\n    ++samples;\n  }\n  {\n    auto q = circular_maximin_cut_participation({2,\
    \ 9, 8, 1, 7, 9, 1, 3, 5, 8}, 3);\n    assert(q.minimum == 17 && std::count(q.can_start.begin(),\
    \ q.can_start.end(), false) == 4);\n    ++samples;\n  }\n  {\n    assert(pair_sum_odd_part_totals({4,\
    \ 8}) == 5ULL);\n    ++samples;\n  }\n  {\n    assert(pair_sum_odd_part_totals({51,\
    \ 44, 63}) == 384ULL);\n    ++samples;\n  }\n  {\n    assert(pair_sum_odd_part_totals(\n\
    \               {577752, 258461, 183221, 889769, 278633, 577212, 392309, 326001})\
    \ == 20241214ULL);\n    ++samples;\n  }\n  std::cout << checks << \" independent\
    \ comparisons and \" << samples << \" AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CommonEastBuildingVisibility.hpp
  - daily/algorithm/ThresholdDealerStoppingPolicy.hpp
  - daily/algorithm/IndependentPackWaitingTimes.hpp
  - daily/algorithm/RotatingMonochromeBoxIntake.hpp
  - daily/algorithm/SubarraySumPowerTotals.hpp
  - daily/algorithm/RankedThreeArrayPairProducts.hpp
  - daily/algorithm/CircularMaximinCutParticipation.hpp
  - daily/algorithm/PairSumOddPartTotals.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_48.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_48.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_48.cpp
- /library/tests/sequence_transforms/range2_48.cpp.html
title: tests/sequence_transforms/range2_48.cpp
---
