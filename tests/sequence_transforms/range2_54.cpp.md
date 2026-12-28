---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BestMeanWindowByStart.hpp
    title: "\u5404\u59CB\u70B9\u304B\u3089\u306E\u6700\u5927\u5E73\u5747\u533A\u9593\
      \u3068\u7D42\u7AEF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DynamicAddMultiplyFold.hpp
    title: "\u533A\u9593\u3067\u52A0\u7B97\u304B\u4E57\u7B97\u3092\u9078\u3093\u3060\
      \u6700\u5927\u5024\u3092\u70B9\u66F4\u65B0\u4ED8\u304D\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneReplacementLisPrefixes.hpp
    title: "\u4E00\u70B9\u3092\u4EFB\u610F\u306E\u6574\u6570\u306B\u7F6E\u304D\u63DB\
      \u3048\u305F\u5F8C\u306E\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedNumeralConcatenationTotals.hpp
    title: "\u524D\u65B9\u306E\u5404\u6570\u3092\u9023\u7D50\u3057\u305F\u5024\u306E\
      \u7DCF\u548C\u3092\u7D42\u70B9\u5225\u306B\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicPickWeightOptimum.hpp
    title: "\u5468\u671F\u7684\u306A\u53D6\u5F97\u500D\u7387\u3067\u90E8\u5206\u5217\
      \u30B9\u30B3\u30A2\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingletonBearingWindowCounts.hpp
    title: "\u4E00\u5EA6\u3060\u3051\u73FE\u308C\u308B\u5024\u3092\u6301\u3064\u533A\
      \u9593\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/VisibleSkylineThreshold.hpp
    title: "\u5168\u3066\u306E\u5EFA\u7269\u3092\u898B\u901A\u305B\u306A\u3044\u89B3\
      \u6E2C\u9AD8\u3055\u306E\u4E0A\u9650\u3092\u6C42\u3081\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/IntervalCoverage.hpp
    title: "\u52D5\u7684\u533A\u9593\u88AB\u8986\uFF08\u9577\u3055\u30FB\u6700\u5927\
      \u91CD\u306A\u308A\u30FB\u70B9\u88AB\u8986\uFF09"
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
    \ daily/algorithm/SingletonBearingWindowCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/SingletonBearingWindowCounts.hpp\"\n#include \"\
    daily/algorithm/OneReplacementLisPrefixes.hpp\"\n#include \"daily/algorithm/BestMeanWindowByStart.hpp\"\
    \n#include \"daily/algorithm/VisibleSkylineThreshold.hpp\"\n#include \"daily/algorithm/DynamicAddMultiplyFold.hpp\"\
    \n#include \"daily/algorithm/PeriodicPickWeightOptimum.hpp\"\n#include \"daily/algorithm/OrderedNumeralConcatenationTotals.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <cmath>\n#include <functional>\n\
    #include <iostream>\n#include <map>\n#include <numeric>\n#include <random>\nusing\
    \ namespace eez::daily;\nusing V = std::vector<int>;\nusing I = std::int64_t;\n\
    using U = std::uint64_t;\nint main() {\n  std::mt19937 g(549172);\n  int checks\
    \ = 0, samples = 0;\n  for (int it = 0; it < 900; ++it) {\n    int n = 1 + g()\
    \ % 9;\n    V a(n);\n    for (int &v : a) {\n      v = int(g() % 9) - 4;\n   \
    \ }\n    auto cnt = singleton_bearing_window_counts(a);\n    auto lis = one_replacement_lis_prefixes(a);\n\
    \    auto means = best_mean_window_by_start(a);\n    for (int r = 0; r < n; ++r)\
    \ {\n      int desired = 0;\n      for (int l = 0; l <= r; ++l) {\n        std::map<int,\
    \ int> f;\n        for (int j = l; j <= r; ++j) {\n          ++f[a[j]];\n    \
    \    }\n        desired += std::any_of(f.begin(), f.end(), [](auto e) { return\
    \ e.second == 1; });\n      }\n      assert(cnt[r] == desired);\n      auto copy\
    \ = a;\n      int best = 0;\n      for (int pos = 0; pos <= r; ++pos) {\n    \
    \    for (int repl = -5; repl <= 5; ++repl) {\n          copy[pos] = repl;\n \
    \         V d(r + 1, 1);\n          for (int j = 0; j <= r; ++j) {\n         \
    \   for (int i = 0; i < j; ++i) {\n              if (copy[i] < copy[j]) {\n  \
    \              d[j] = std::max(d[j], 1 + d[i]);\n              }\n           \
    \ }\n          }\n          copy[pos] = a[pos];\n          best = std::max(best,\
    \ *std::max_element(d.begin(), d.end()));\n        }\n      }\n      assert(lis[r]\
    \ == best);\n      int end = r + 1;\n      I sum = a[r], cur = 0;\n      for (int\
    \ j = r; j < n; ++j) {\n        cur += a[j];\n        if (cur * (end - r) >= sum\
    \ * (j + 1 - r)) {\n          sum = cur;\n          end = j + 1;\n        }\n\
    \      }\n      assert(means[r].sum == sum && means[r].end == end);\n      checks\
    \ += 3;\n    }\n    V w(1 + g() % 4);\n    for (int &x : w) {\n      x = int(g()\
    \ % 7) - 3;\n    }\n    auto sel = periodic_pick_weight_optimum(a, w);\n    I\
    \ best = 0;\n    for (int mask = 0; mask < (1 << n); ++mask) {\n      I score\
    \ = 0;\n      int j = 0;\n      for (int i = 0; i < n; ++i) {\n        if (mask\
    \ >> i & 1) {\n          score += a[i] * w[j++ % w.size()];\n        }\n     \
    \ }\n      best = std::max(best, score);\n    }\n    assert(sel.score == best);\n\
    \    I replay = 0;\n    for (std::size_t j = 0; j < sel.indices.size(); ++j) {\n\
    \      assert(sel.indices[j] >= 0 && sel.indices[j] < n &&\n             (!j ||\
    \ sel.indices[j - 1] < sel.indices[j]));\n      replay += a[sel.indices[j]] *\
    \ w[j % w.size()];\n    }\n    assert(replay == best);\n    ++checks;\n    for\
    \ (int &x : a) {\n      x = int(g() % 128);\n    }\n    int base = 2 + g() % 7,\
    \ mod = 1 + g() % 101;\n    auto sums = ordered_numeral_concatenation_totals(a,\
    \ base, mod);\n    for (int j = 0; j < n; ++j) {\n      int desire = 0;\n    \
    \  for (int i = 0; i < j; ++i) {\n        int pow = base;\n        while (pow\
    \ <= a[j]) {\n          pow *= base;\n        }\n        desire = (desire + a[i]\
    \ * pow + a[j]) % mod;\n      }\n      assert(sums[j] == desire);\n      ++checks;\n\
    \    }\n    std::vector<std::pair<int, int>> buildings;\n    int x = 0;\n    for\
    \ (int i = 0; i < n; ++i) {\n      x += int(g() % 5) + 1;\n      buildings.emplace_back(x,\
    \ int(g() % 15));\n    }\n    auto sk = visible_skyline_threshold(buildings);\n\
    \    I num = -1, den = 1;\n    for (int j = 0; j < n; ++j) {\n      for (int i\
    \ = 0; i < j; ++i) {\n        auto [p, h] = buildings[i];\n        auto [q, v]\
    \ = buildings[j];\n        I c = q * h - p * v, d = q - p;\n        if (c * den\
    \ > num * d) {\n          num = c;\n          den = d;\n        }\n      }\n \
    \   }\n    assert(bool(sk) == (num >= 0));\n    if (sk) {\n      assert(num *\
    \ sk->denominator == den * sk->numerator && sk->front + 1 == sk->back);\n    }\n\
    \    ++checks;\n    V b(n);\n    for (int &v : a) {\n      v = 1 + g() % 4;\n\
    \    }\n    for (int &v : b) {\n      v = 1 + g() % 5;\n    }\n    DynamicAddMultiplyFold\
    \ index(a, b);\n    for (int turn = 0; turn < 20; ++turn) {\n      int i = g()\
    \ % n;\n      if (g() % 2) {\n        a[i] = 1 + g() % 5;\n        index.set_add(i,\
    \ a[i]);\n      } else {\n        b[i] = 1 + g() % 5;\n        index.set_factor(i,\
    \ b[i]);\n      }\n      int l = g() % (n + 1), r = l + g() % (n - l + 1);\n \
    \     U start = g() % 6, bestv = 0;\n      for (int mask = 0; mask < (1 << (r\
    \ - l)); ++mask) {\n        U v = start;\n        for (int j = l; j < r; ++j)\
    \ {\n          if (mask >> (j - l) & 1) {\n            v *= U(b[j]);\n       \
    \   } else {\n            v += U(a[j]);\n          }\n        }\n        bestv\
    \ = std::max(v, bestv);\n      }\n      assert(index.maximum(l, r, start) == bestv);\n\
    \      ++checks;\n    }\n  }\n  bool overflow = false;\n  try {\n    DynamicAddMultiplyFold({1},\
    \ {2}).maximum(0, 1, std::numeric_limits<U>::max());\n  } catch (const std::overflow_error\
    \ &) {\n    overflow = true;\n  }\n  assert(overflow);\n  assert((one_replacement_lis_prefixes(\n\
    \              {std::numeric_limits<int>::max(), std::numeric_limits<int>::min()})\
    \ == V{1, 2}));\n  assert(!visible_skyline_threshold({{1, 1}, {2, 100}}));\n \
    \ {\n    auto z = singleton_bearing_window_counts({2, 2, 1, 2, 1});\n    assert(std::accumulate(z.begin(),\
    \ z.end(), I(0)) == 12);\n  }\n  ++samples;\n  {\n    auto z = singleton_bearing_window_counts({4,\
    \ 4, 4, 4});\n    assert(std::accumulate(z.begin(), z.end(), I(0)) == 4);\n  }\n\
    \  ++samples;\n  {\n    auto z = singleton_bearing_window_counts({1, 2, 1, 4,\
    \ 3, 3, 3, 2, 2, 4});\n    assert(std::accumulate(z.begin(), z.end(), I(0)) ==\
    \ 47);\n  }\n  ++samples;\n  {\n    assert(one_replacement_lis_prefixes({3, 2,\
    \ 2, 4}).back() == 3);\n  }\n  ++samples;\n  {\n    assert(one_replacement_lis_prefixes({4,\
    \ 5, 3, 6, 7}).back() == 4);\n  }\n  ++samples;\n  {\n    auto z = best_mean_window_by_start({1,\
    \ 1, 4, 5, 3});\n    std::vector<double> answers{2.8, 3.33333333, 4.5, 5, 3};\n\
    \    for (int j = 0; j < int(z.size()); ++j) {\n      assert(std::abs(double(z[j].sum)\
    \ / (z[j].end - j) - answers[j]) < 1e-7);\n    }\n  }\n  ++samples;\n  {\n   \
    \ auto z = best_mean_window_by_start({999999, 1, 1000000});\n    std::vector<double>\
    \ answers{999999, 500000.5, 1000000};\n    for (int j = 0; j < int(z.size());\
    \ ++j) {\n      assert(std::abs(double(z[j].sum) / (z[j].end - j) - answers[j])\
    \ < 1e-7);\n    }\n  }\n  ++samples;\n  {\n    auto z = visible_skyline_threshold({{3,\
    \ 2}, {5, 4}, {7, 5}});\n    assert(z && std::abs(double(z->numerator) / z->denominator\
    \ - 1.5) < 1e-7);\n  }\n  ++samples;\n  {\n    auto z = visible_skyline_threshold({{1,\
    \ 1}, {2, 100}});\n    assert(!z);\n  }\n  ++samples;\n  {\n    auto z = visible_skyline_threshold({{1,\
    \ 1}, {2, 2}, {3, 3}});\n    assert(z && std::abs(double(z->numerator) / z->denominator\
    \ - 0) < 1e-7);\n  }\n  ++samples;\n  {\n    auto z = visible_skyline_threshold({{10,\
    \ 10}, {17, 5}, {20, 100}, {27, 270}});\n    assert(z && std::abs(double(z->numerator)\
    \ / z->denominator - 17.142857142857142) < 1e-7);\n  }\n  ++samples;\n  {\n  \
    \  DynamicAddMultiplyFold z({3, 2, 4}, {1, 2, 2});\n    assert(z.maximum(0, 3)\
    \ == 12);\n    z.set_add(0, 1);\n    assert(z.maximum(0, 3) == 7);\n  }\n  ++samples;\n\
    \  {\n    DynamicAddMultiplyFold z({65, 32, 12, 5, 8, 312}, {4, 1, 3, 15, 16,\
    \ 2});\n    assert(z.maximum(1, 6) == 46080);\n    assert(z.maximum(0, 5) == 69840);\n\
    \    z.set_add(4, 6);\n    z.set_factor(3, 9);\n    assert(z.maximum(1, 6) ==\
    \ 27648);\n    assert(z.maximum(2, 5) == 1728);\n  }\n  ++samples;\n  {\n    assert(periodic_pick_weight_optimum({1,\
    \ 5, 3, 2, 7}, {1, 2}).score == 28LL);\n  }\n  ++samples;\n  {\n    assert(periodic_pick_weight_optimum({1000000000,\
    \ 1000000000}, {1, 2}).score == 3000000000LL);\n  }\n  ++samples;\n  {\n    auto\
    \ z = ordered_numeral_concatenation_totals({3, 14, 15});\n    assert(std::accumulate(z.begin(),\
    \ z.end(), I(0)) % 998244353 == 2044);\n  }\n  ++samples;\n  {\n    auto z = ordered_numeral_concatenation_totals({1001,\
    \ 5, 1000000, 1000000000, 100000});\n    assert(std::accumulate(z.begin(), z.end(),\
    \ I(0)) % 998244353 == 625549048);\n  }\n  ++samples;\n  std::cout << checks <<\
    \ \" independent checks and \" << samples << \" official samples passed\\n\";\n\
    }\n"
  dependsOn:
  - daily/algorithm/SingletonBearingWindowCounts.hpp
  - daily/data-structure/IntervalCoverage.hpp
  - daily/algorithm/OneReplacementLisPrefixes.hpp
  - daily/algorithm/BestMeanWindowByStart.hpp
  - daily/math/RationalCompare.hpp
  - daily/algorithm/VisibleSkylineThreshold.hpp
  - daily/algorithm/DynamicAddMultiplyFold.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PeriodicPickWeightOptimum.hpp
  - daily/algorithm/OrderedNumeralConcatenationTotals.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_54.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_54.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_54.cpp
- /library/tests/sequence_transforms/range2_54.cpp.html
title: tests/sequence_transforms/range2_54.cpp
---
