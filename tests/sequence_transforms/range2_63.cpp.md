---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ContainedNondecreasingRuns.hpp
    title: "\u6307\u5B9A\u7BC4\u56F2\u306E\u4E2D\u306E\u975E\u6E1B\u5C11\u533A\u9593\
      \u6570\u3092\u5B9A\u6570\u6642\u9593\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctParityBalanceWindow.hpp
    title: "\u5076\u6570\u3068\u5947\u6570\u306E\u7A2E\u985E\u6570\u304C\u7B49\u3057\
      \u3044\u6700\u9577\u306E\u9023\u7D9A\u533A\u9593\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HalfSubtractArrayBudget.hpp
    title: "\u5207\u308A\u4E0A\u3052\u534A\u6E1B\u30FB\u6761\u4EF6\u4ED8\u304D\u5B9A\
      \u6570\u6E1B\u7B97\u306E\u56DE\u6570\u5236\u7D04\u4ED8\u304D\u6700\u5C0F\u914D\
      \u5217\u548C"
  - icon: ':warning:'
    path: daily/algorithm/MaximumInteriorPeaksByRaises.hpp
    title: "\u5358\u4F4D\u52A0\u7B97\u3067\u5C40\u6240\u6700\u5927\u6570\u3092\u6700\
      \u5927\u5316\u3059\u308B\u6700\u5C0F\u7DCF\u52A0\u7B97\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/NeighborSponsoredHolidayBlock.hpp
    title: "\u9078\u629E\u70B9\u306E\u4E21\u96A3\u304C\u65E2\u9078\u629E\u306A\u3089\
      \u8CBB\u75280\u3068\u306A\u308B\u9023\u7D9A K \u70B9\u306E\u6700\u5C0F\u9078\
      \u629E\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/OrderedDualDiscounts.hpp
    title: "\u534A\u984D\u3068\u5B9A\u984D\u5F15\u304D\u3092\u54C1\u3054\u3068\u306B\
      \u9806\u5E8F\u3092\u9078\u3093\u3067\u9069\u7528\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicPairMinimumSum.hpp
    title: "\u7570\u306A\u308B\u5468\u671F\u306E\u4E8C\u5217\u3092\u540C\u671F\u3057\
      \u3066\u5C0F\u3055\u3044\u65B9\u3092\u5DE8\u5927\u306A\u533A\u9593\u3067\u8DB3\
      \u3059"
  - icon: ':warning:'
    path: daily/algorithm/SingleRepairArithmeticRun.hpp
    title: "\u4E00\u9805\u3092\u5909\u66F4\u3057\u3066\u4F5C\u308C\u308B\u6700\u9577\
      \u7B49\u5DEE\u533A\u9593\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeSlopeRunMaximumSum.hpp
    title: "\u72ED\u7FA9\u5897\u52A0\u30FB\u6E1B\u5C11\u30FB\u5897\u52A0\u306E3\u533A\
      \u9593\u3092\u6301\u3064\u533A\u9593\u548C\u306E\u6700\u5927\u5316"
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
    \ daily/algorithm/PeriodicPairMinimumSum.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/PeriodicPairMinimumSum.hpp\"\n#include \"daily/algorithm/NeighborSponsoredHolidayBlock.hpp\"\
    \n#include \"daily/algorithm/ThreeSlopeRunMaximumSum.hpp\"\n#include \"daily/algorithm/SingleRepairArithmeticRun.hpp\"\
    \n#include \"daily/algorithm/DistinctParityBalanceWindow.hpp\"\n#include \"daily/algorithm/ContainedNondecreasingRuns.hpp\"\
    \n#include \"daily/algorithm/MaximumInteriorPeaksByRaises.hpp\"\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n#include <set>\n#include <map>\n#include\
    \ <iostream>\n#include <functional>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using U = std::vector<std::uint32_t>;\nusing I = std::int64_t;\n#include \"daily/algorithm/HalfSubtractArrayBudget.hpp\"\
    \n#include \"daily/algorithm/OrderedDualDiscounts.hpp\"\nint main() {\n  int tests\
    \ = 0, samples = 0;\n  std::mt19937 g(633591);\n  constexpr I M = 998244353;\n\
    \  for (int it = 0; it < 1200; ++it) {\n    int n = 1 + g() % 10, m = 1 + g()\
    \ % 11;\n    V a(n), b(m), price(n);\n    for (int &x : a) {\n      x = int(g()\
    \ % 17) - 8;\n    }\n    for (int &x : b) {\n      x = int(g() % 17) - 8;\n  \
    \  }\n    for (int &x : price) {\n      x = g() % 20;\n    }\n    std::uint64_t\
    \ steps = g() % 300;\n    I na = 0;\n    for (std::uint64_t i = 0; i < steps;\
    \ ++i) {\n      na += std::min(a[i % n], b[i % m]);\n    }\n    assert(periodic_pair_minimum_sum(a,\
    \ b, steps) == (na % M + M) % M);\n    ++tests;\n    int k = g() % (n + 1), most\
    \ = -1;\n    I cheap = 999999, raises = 999999;\n    for (int mask = 0; mask <\
    \ (1 << n); ++mask) {\n      I cost = 0, inc = 0;\n      int count = 0, active\
    \ = mask;\n      for (int i = 0; i < n; ++i) {\n        if (mask >> i & 1) {\n\
    \          cost += price[i];\n          if (i && i + 1 < n) {\n            ++count;\n\
    \            inc += std::max(0, 1 + std::max(a[i - 1], a[i + 1]) - a[i]);\n  \
    \        }\n        }\n      }\n      for (int i = 1; i + 1 < n; ++i) {\n    \
    \    if ((active >> (i - 1) & 1) && (active >> (i + 1) & 1)) {\n          active\
    \ |= 1 << i;\n        }\n      }\n      int run = 0, peak = 0;\n      for (int\
    \ i = 0; i < n; ++i) {\n        run = (active >> i & 1) ? run + 1 : 0;\n     \
    \   peak = std::max(peak, run);\n      }\n      if (peak >= k) {\n        cheap\
    \ = std::min(cheap, cost);\n      }\n      if (!(mask & 1) && !(mask >> (n - 1))\
    \ && !(mask & (mask << 1)) &&\n          (count > most || (count == most && inc\
    \ < raises))) {\n        most = count;\n        raises = inc;\n      }\n    }\n\
    \    auto hp = neighbor_sponsored_holiday_block(price, k);\n    assert(hp.cost\
    \ == cheap && hp.end - hp.left >= k);\n    I replay = 0;\n    int active = 0;\n\
    \    for (int j : hp.paid) {\n      replay += price[j];\n      active |= 1 <<\
    \ j;\n    }\n    for (int i = 1; i + 1 < n; ++i) {\n      if ((active >> (i -\
    \ 1) & 1) && (active >> (i + 1) & 1)) {\n        active |= 1 << i;\n      }\n\
    \    }\n    for (int j = hp.left; j < hp.end; ++j) {\n      assert(active >> j\
    \ & 1);\n    }\n    assert(replay == cheap);\n    auto pk = maximum_interior_peaks_by_raises(a);\n\
    \    assert(int(pk.peaks.size()) == most && pk.cost == raises);\n    std::vector<I>\
    \ z(a.begin(), a.end());\n    for (std::size_t t = 0; t < pk.peaks.size(); ++t)\
    \ {\n      z[pk.peaks[t]] += pk.raises[t];\n    }\n    int actual = 0;\n    for\
    \ (int i = 1; i + 1 < n; ++i) {\n      actual += z[i] > z[i - 1] && z[i] > z[i\
    \ + 1];\n    }\n    assert(actual == most);\n    tests += 2;\n    std::optional<I>\
    \ trio;\n    for (int l = 0; l < n; ++l) {\n      for (int p = l + 1; p < n; ++p)\
    \ {\n        for (int q = p + 1; q < n; ++q) {\n          for (int r = q + 1;\
    \ r < n; ++r) {\n            bool ok = true;\n            for (int i = l; i <\
    \ r; ++i) {\n              ok = ok && ((i < p || i >= q) ? a[i] < a[i + 1] : a[i]\
    \ > a[i + 1]);\n            }\n            if (ok) {\n              trio = std::max(trio.value_or(-999999),\n\
    \                              std::accumulate(a.begin() + l, a.begin() + r +\
    \ 1, I(0)));\n            }\n          }\n        }\n      }\n    }\n    auto\
    \ tp = three_slope_run_maximum_sum(a);\n    assert(bool(tp) == bool(trio));\n\
    \    if (tp) {\n      auto f = *tp;\n      assert(f.sum == *trio && f.left < f.peak\
    \ && f.peak < f.trough && f.trough + 1 < f.end);\n      for (int i = f.left; i\
    \ + 1 < f.end; ++i) {\n        assert((i < f.peak || i >= f.trough) ? a[i] < a[i\
    \ + 1] : a[i] > a[i + 1]);\n      }\n    }\n    ++tests;\n    int longest = 1;\n\
    \    for (int j = 0; j < n; ++j) {\n      for (int v = -24; v <= 24; ++v) {\n\
    \        auto t = a;\n        t[j] = v;\n        int l = 0;\n        for (int\
    \ i = 1; i < n; ++i) {\n          if (i >= 2 && t[i] - t[i - 1] != t[i - 1] -\
    \ t[i - 2]) {\n            l = i - 1;\n          }\n          longest = std::max(longest,\
    \ i - l + 1);\n        }\n      }\n    }\n    auto ap = single_repair_arithmetic_run(a);\n\
    \    assert(ap.end - ap.left == longest);\n    std::vector<I> cp(a.begin(), a.end());\n\
    \    if (ap.index >= 0) {\n      cp[ap.index] = ap.value;\n    }\n    for (int\
    \ i = ap.left; i + 1 < ap.end; ++i) {\n      assert(cp[i + 1] - cp[i] == ap.delta);\n\
    \    }\n    ++tests;\n    ContainedNondecreasingRuns idx(a);\n    int longest_bal\
    \ = 0;\n    for (int l = 0; l < n; ++l) {\n      std::set<int> ev, od;\n     \
    \ for (int r = l; r < n; ++r) {\n        (a[r] % 2 ? od : ev).insert(a[r]);\n\
    \        if (ev.size() == od.size()) {\n          longest_bal = std::max(longest_bal,\
    \ r - l + 1);\n        }\n        I ways = 0;\n        for (int x = l; x <= r;\
    \ ++x) {\n          for (int y = x; y <= r; ++y) {\n            ways += std::is_sorted(a.begin()\
    \ + x, a.begin() + y + 1);\n          }\n        }\n        assert(idx.count(l,\
    \ r + 1) == ways);\n        ++tests;\n      }\n    }\n    auto bb = distinct_parity_balance_window(a);\n\
    \    assert((bb ? bb->second - bb->first : 0) == longest_bal);\n    ++tests;\n\
    \    U pu(price.begin(), price.end());\n    int disc = g() % 14, h = g() % 5,\
    \ s = g() % 5;\n    assert(std::uint64_t(half_subtract_array_budget(price, disc,\
    \ h, s)) ==\n           two_discount_minimum(pu, disc, h, s));\n    ++tests;\n\
    \  }\n  auto sample = [&](bool ok) {\n    assert(ok);\n    ++samples;\n  };\n\
    \  sample(periodic_pair_minimum_sum({3, 1, 4}, {1, 5}, 5) == 7);\n  sample(periodic_pair_minimum_sum({6,\
    \ 1, 10, 42}, {87, 6, 21, 33}, 27) == 317);\n  sample(periodic_pair_minimum_sum(\n\
    \             {763832259, 547096173, 408327452, 685495693, 212251318},\n     \
    \        {850800766, 845647066, 240229336, 648345577, 691868483, 740301913, 740485849},\n\
    \             583272014892537201ull) == 931208848);\n  sample(neighbor_sponsored_holiday_block({3,\
    \ 1, 4, 1, 5}, 2).cost == 2);\n  sample(neighbor_sponsored_holiday_block({24,\
    \ 3, 22, 39, 4, 29}, 4).cost == 29);\n  sample(neighbor_sponsored_holiday_block({220651272,\
    \ 302798780, 874479994, 657822311, 613294668,\n                              \
    \             479624013, 241168404, 610547619, 762548286, 256160531,\n       \
    \                                    823041612, 951553052, 226556081, 649525901,\
    \ 153805947},\n                                          7)\n             .cost\
    \ == 1902064780);\n  sample(three_slope_run_maximum_sum({0, -2, -1, -3, 0, 2,\
    \ -1})->sum == -4);\n  sample(three_slope_run_maximum_sum({1, 4, 2, 7})->sum ==\
    \ 14);\n  auto ar = [](V a) {\n    auto p = single_repair_arithmetic_run(a);\n\
    \    return p.end - p.left;\n  };\n  sample(ar({9, 7, 5, 10, 1}) == 5);\n  sample(ar({1,\
    \ 2, 6, 7}) == 3);\n  auto bl = [](V a) {\n    auto p = distinct_parity_balance_window(a);\n\
    \    return p ? p->second - p->first : 0;\n  };\n  sample(bl({2, 5, 4, 3}) ==\
    \ 4);\n  sample(bl({3, 2, 2, 5, 4}) == 5);\n  sample(bl({1, 2, 3, 2}) == 3);\n\
    \  ContainedNondecreasingRuns d1({3, 1, 2}), d2({2, 2});\n  sample(d1.count(0,\
    \ 2) == 2 && d1.count(1, 3) == 3 && d1.count(0, 3) == 4);\n  sample(d2.count(0,\
    \ 2) == 3 && d2.count(0, 1) == 1);\n  sample(maximum_interior_peaks_by_raises({1,\
    \ 2, 2}).cost == 1);\n  sample(maximum_interior_peaks_by_raises({2, 1, 1, 3}).cost\
    \ == 2);\n  sample(maximum_interior_peaks_by_raises({5, 2, 1, 4, 3}).cost == 4);\n\
    \  std::cout << tests << \" comparisons (including 1200 compatibility checks),\
    \ \" << samples\n            << \" official cases\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PeriodicPairMinimumSum.hpp
  - daily/algorithm/NeighborSponsoredHolidayBlock.hpp
  - daily/algorithm/ThreeSlopeRunMaximumSum.hpp
  - daily/algorithm/SingleRepairArithmeticRun.hpp
  - daily/algorithm/DistinctParityBalanceWindow.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/ContainedNondecreasingRuns.hpp
  - daily/algorithm/MaximumInteriorPeaksByRaises.hpp
  - daily/algorithm/HalfSubtractArrayBudget.hpp
  - daily/algorithm/OrderedDualDiscounts.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_63.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_63.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_63.cpp
- /library/tests/sequence_transforms/range2_63.cpp.html
title: tests/sequence_transforms/range2_63.cpp
---
