---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingDiceFinishRace.hpp
    title: "\u7570\u306A\u308B\u96E2\u6563\u4E00\u69D8\u5897\u5206\u306E\u4EA4\u4E92\
      \u524D\u9032\u306B\u3088\u308B\u521D\u5230\u9054\u52DD\u7387"
  - icon: ':warning:'
    path: daily/algorithm/CardFlipVisibleSumCosts.hpp
    title: "\u5404\u6DFB\u5B57\u306E\u4E8C\u5019\u88DC\u304B\u3089\u9078\u3076\u5404\
      \u7DCF\u548C\u306E\u6700\u5C0F\u7B2C2\u5019\u88DC\u9078\u629E\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/MoOrder.hpp
    title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
      \u52A0\u30FB\u524A\u9664\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/PrefixValueSetEquality.hpp
    title: "\u4E8C\u5217\u306E\u6307\u5B9A\u63A5\u982D\u8F9E\u304C\u540C\u3058\u5024\
      \u96C6\u5408\u3092\u6301\u3064\u304B\u53B3\u5BC6\u306B\u5224\u5B9A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RangeDisjointPairTripleStats.hpp
    title: "\u533A\u9593\u5185\u3067\u4F5C\u308C\u308B\u540C\u5024\u30DA\u30A2\u306E\
      \u6700\u5927\u6570\u3068\u540C\u5024\u4E09\u70B9\u7D44\u306E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RankedMixtureConcentration.hpp
    title: "\u4E8C\u7FA4\u304B\u3089\u4E00\u7D44\u305A\u3064\u9078\u3076\u6BD4 (a+c)/(a+b+c+d)\
      \ \u306E K \u756A\u76EE"
  - icon: ':warning:'
    path: daily/algorithm/TwoColorsPerWindowWordCount.hpp
    title: "\u9577\u3055K\u306E\u5168\u7A93\u3067\u9AD8\u3005\u4E8C\u8272\u3068\u306A\
      \u308B\u5F69\u8272\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UniformFillOrderExpectation.hpp
    title: "\u672A\u5B9A\u4F4D\u7F6E\u3092\u72EC\u7ACB\u4E00\u69D8\u306B\u57CB\u3081\
      \u305F\u5217\u306E\u9806\u4F4D\u5024\u306E\u671F\u5F85\u5024"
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
    \ daily/algorithm/PrefixValueSetEquality.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/PrefixValueSetEquality.hpp\"\n#include \"daily/algorithm/CardFlipVisibleSumCosts.hpp\"\
    \n#include \"daily/algorithm/UniformFillOrderExpectation.hpp\"\n#include \"daily/algorithm/RankedMixtureConcentration.hpp\"\
    \n#include \"daily/algorithm/RangeDisjointPairTripleStats.hpp\"\n#include \"daily/algorithm/AlternatingDiceFinishRace.hpp\"\
    \n#include \"daily/algorithm/TwoColorsPerWindowWordCount.hpp\"\n#include <cassert>\n\
    #include <cmath>\n#include <functional>\n#include <iostream>\n#include <map>\n\
    #include <numeric>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing I = std::int64_t;\nusing U = std::uint64_t;\n\
    using P = std::pair<int, int>;\nint main() {\n  constexpr I mod = 998244353;\n\
    \  auto power = [&](I x, I e) {\n    I z = 1;\n    while (e) {\n      if (e &\
    \ 1) {\n        z = z * x % mod;\n      }\n      x = x * x % mod;\n      e /=\
    \ 2;\n    }\n    return z;\n  };\n  std::mt19937 g(501229);\n  int checks = 0,\
    \ samples = 0;\n  for (int it = 0; it < 720; it++) {\n    int n = g() % 10, m\
    \ = g() % 10;\n    V a(n), b(m);\n    for (int &x : a) {\n      x = int(g() %\
    \ 11) - 5;\n    }\n    for (int &x : b) {\n      x = int(g() % 11) - 5;\n    }\n\
    \    PrefixValueSetEquality q(a, b);\n    for (int i = 0; i <= n; i++) {\n   \
    \   for (int j = 0; j <= m; j++) {\n        assert(q.equal(i, j) == (std::set<int>(a.begin(),\
    \ a.begin() + i) ==\n                                 std::set<int>(b.begin(),\
    \ b.begin() + j)));\n        ++checks;\n      }\n    }\n    std::vector<P> cards(n);\n\
    \    int w = 0;\n    for (auto &[x, y] : cards) {\n      x = g() % 6;\n      y\
    \ = g() % 7;\n      w += std::max(x, y);\n    }\n    V want(w + 1, -1);\n    for\
    \ (int mask = 0; mask < (1 << n); mask++) {\n      int sum = 0, c = 0;\n     \
    \ for (int j = 0; j < n; j++) {\n        if (mask >> j & 1) {\n          sum +=\
    \ cards[j].second;\n          ++c;\n        } else {\n          sum += cards[j].first;\n\
    \        }\n      }\n      if (want[sum] < 0 || c < want[sum]) {\n        want[sum]\
    \ = c;\n      }\n    }\n    assert(want == card_flip_visible_sum_costs(cards));\n\
    \    checks += w + 1;\n    std::vector<P> ranges;\n    std::vector<P> wantf;\n\
    \    for (int l = 0; l <= n; l++) {\n      for (int r = l; r <= n; r++) {\n  \
    \      ranges.emplace_back(l, r);\n        std::multiset<int> cells(a.begin()\
    \ + l, a.begin() + r);\n        int pairs = 0, trip = 0;\n        while (!cells.empty())\
    \ {\n          auto x = *cells.begin();\n          cells.erase(cells.begin());\n\
    \          auto p = cells.find(x);\n          if (p != cells.end()) {\n      \
    \      ++pairs;\n            cells.erase(p);\n          }\n        }\n       \
    \ for (int i = l; i < r; i++) {\n          for (int j = i + 1; j < r; j++) {\n\
    \            for (int k = j + 1; k < r; k++) {\n              trip += a[i] ==\
    \ a[j] && a[i] == a[k];\n            }\n          }\n        }\n        wantf.emplace_back(pairs,\
    \ trip);\n      }\n    }\n    auto stat = range_disjoint_pair_triple_stats(a,\
    \ ranges);\n    for (std::size_t j = 0; j < stat.size(); j++) {\n      assert(stat[j].disjoint_pairs\
    \ == wantf[j].first &&\n             stat[j].equal_triples == U(wantf[j].second));\n\
    \      ++checks;\n    }\n  }\n  for (int it = 0; it < 180; it++) {\n    int n\
    \ = 1 + g() % 6, m = 1 + g() % 4;\n    V a(n), v(n);\n    for (int &x : a) {\n\
    \      x = g() % (m + 1);\n    }\n    std::vector<I> sums(n);\n    I ways = 0;\n\
    \    auto rec = [&](auto &&self, int i) -> void {\n      if (i == n) {\n     \
    \   V s = v;\n        std::sort(s.begin(), s.end());\n        for (int j = 0;\
    \ j < n; j++) {\n          sums[j] += s[j];\n        }\n        ++ways;\n    \
    \    return;\n      }\n      for (int y = 1; y <= m; y++) {\n        if (a[i]\
    \ == 0 || a[i] == y) {\n          v[i] = y;\n          self(self, i + 1);\n  \
    \      }\n      }\n    };\n    rec(rec, 0);\n    for (int i = 0; i < n; i++) {\n\
    \      assert(uniform_fill_order_expectation(a, m, i + 1) == sums[i] * power(ways,\
    \ mod - 2) % mod);\n      ++checks;\n    }\n  }\n  for (int it = 0; it < 260;\
    \ it++) {\n    std::vector<P> a(g() % 6), b(g() % 6);\n    for (auto *p : {&a,\
    \ &b}) {\n      for (auto &[s, w] : *p) {\n        s = g() % 10;\n        w =\
    \ g() % 10;\n        if (!s && !w) {\n          s = 1;\n        }\n      }\n \
    \   }\n    std::vector<P> frac;\n    for (auto [s, w] : a) {\n      for (auto\
    \ [x, y] : b) {\n        frac.emplace_back(s + x, s + w + x + y);\n      }\n \
    \   }\n    std::sort(frac.begin(), frac.end(),\n              [](P x, P y) { return\
    \ x.first * y.second > y.first * x.second; });\n    for (int k = 0; k <= int(frac.size())\
    \ + 1; k++) {\n      auto p = ranked_mixture_concentration(a, b, k);\n      if\
    \ (k > 0 && k <= int(frac.size())) {\n        assert(p && std::abs(*p - static_cast<long\
    \ double>(frac[k - 1].first) /\n                                      frac[k -\
    \ 1].second) < 1e-12L);\n      } else {\n        assert(!p);\n      }\n      ++checks;\n\
    \    }\n  }\n  for (int goal = 1; goal <= 7; goal++) {\n    for (int p = 1; p\
    \ <= 4; p++) {\n      for (int q = 1; q <= 4; q++) {\n        std::vector<std::vector<I>>\
    \ a(goal + 1, std::vector<I>(goal + 1)), b = a;\n        for (int i = 0; i < goal;\
    \ i++) {\n          b[goal][i] = 1;\n        }\n        for (int x = goal - 1;\
    \ x >= 0; x--) {\n          for (int y = goal - 1; y >= 0; y--) {\n          \
    \  I l = 0, r = 0;\n            for (int d = 1; d <= p; d++) {\n             \
    \ l += b[std::min(goal, x + d)][y];\n            }\n            for (int d = 1;\
    \ d <= q; d++) {\n              r += a[x][std::min(goal, y + d)];\n          \
    \  }\n            a[x][y] = l % mod * power(p, mod - 2) % mod;\n            b[x][y]\
    \ = r % mod * power(q, mod - 2) % mod;\n            assert(alternating_dice_finish_race(goal,\
    \ x, y, p, q) == a[x][y]);\n            ++checks;\n          }\n        }\n  \
    \    }\n    }\n  }\n  for (int n = 0; n <= 8; n++) {\n    for (int c = 0; c <=\
    \ 4; c++) {\n      for (int k = 1; k <= n + 1; k++) {\n        int words = 1;\n\
    \        for (int j = 0; j < n; j++) {\n          words *= c;\n        }\n   \
    \     int count = 0;\n        for (int w = 0; w < words; w++) {\n          int\
    \ t = w;\n          V v(n);\n          for (int &i : v) {\n            i = t %\
    \ c;\n            t /= c;\n          }\n          bool ok = true;\n          for\
    \ (int j = k; j <= n; j++) {\n            if (std::set<int>(v.begin() + j - k,\
    \ v.begin() + j).size() > 2) {\n              ok = false;\n            }\n   \
    \       }\n          count += ok;\n        }\n        assert(two_colors_per_window_word_count(n,\
    \ k, c) == count);\n        ++checks;\n      }\n    }\n  }\n  {\n    PrefixValueSetEquality\
    \ z({1, 2, 3, 4, 5}, {1, 2, 2, 4, 3});\n    assert(z.equal(1, 1) == true);\n \
    \   assert(z.equal(2, 2) == true);\n    assert(z.equal(2, 3) == true);\n    assert(z.equal(3,\
    \ 3) == false);\n    assert(z.equal(4, 4) == false);\n    assert(z.equal(4, 5)\
    \ == true);\n    assert(z.equal(5, 5) == false);\n    ++samples;\n  }\n  {\n \
    \   auto z = card_flip_visible_sum_costs({{0, 2}, {1, 0}, {0, 3}});\n    z.resize(7,\
    \ -1);\n    assert(z == V({1, 0, 2, 1, 1, 3, 2}));\n    ++samples;\n  }\n  {\n\
    \    auto z = card_flip_visible_sum_costs({{1, 1}, {0, 1}});\n    z.resize(4,\
    \ -1);\n    assert(z == V({-1, 0, 1, -1}));\n    ++samples;\n  }\n  {\n    auto\
    \ z = card_flip_visible_sum_costs({{0, 1}, {0, 3}, {1, 0}, {0, 5}, {0, 2}});\n\
    \    z.resize(13, -1);\n    assert(z == V({1, 0, 1, 1, 1, 2, 1, 2, 2, 2, 3, 3,\
    \ 4}));\n    ++samples;\n  }\n  {\n    assert(uniform_fill_order_expectation({2,\
    \ 0, 4}, 5, 2) == 3);\n    ++samples;\n  }\n  {\n    assert(uniform_fill_order_expectation({0,\
    \ 0}, 3, 1) == 221832080);\n    ++samples;\n  }\n  {\n    assert(uniform_fill_order_expectation({6,\
    \ 5, 0, 2, 0, 0, 0, 15, 0, 0}, 20, 7) == 617586310);\n    ++samples;\n  }\n  {\n\
    \    auto z = ranked_mixture_concentration({{1, 2}, {4, 1}, {1, 4}}, {{1, 4}},\
    \ 1);\n    assert(z && std::abs(100 * *z - 50.000000000000000L) < 1e-8L);\n  \
    \  ++samples;\n  }\n  {\n    auto z = ranked_mixture_concentration({{6, 4}, {10,\
    \ 1}}, {{5, 8}, {9, 6}}, 2);\n    assert(z && std::abs(100 * *z - 62.500000000000000L)\
    \ < 1e-8L);\n    ++samples;\n  }\n  {\n    auto z = ranked_mixture_concentration({{5,\
    \ 4}, {1, 6}, {7, 4}, {9, 8}},\n                                          {{2,\
    \ 2}, {5, 6}, {6, 7}, {5, 3}, {8, 1}}, 10);\n    assert(z && std::abs(100 * *z\
    \ - 54.166666666666664L) < 1e-8L);\n    ++samples;\n  }\n  {\n    auto z = range_disjoint_pair_triple_stats({1,\
    \ 2, 3, 2, 3, 1, 3, 1, 2, 3},\n                                              {{5,\
    \ 10}, {4, 8}, {2, 6}, {3, 4}, {0, 6}, {0, 10}});\n    V got;\n    for (auto a\
    \ : z) {\n      got.push_back(a.disjoint_pairs);\n    }\n    assert(got == V({2,\
    \ 2, 1, 0, 3, 4}));\n    ++samples;\n  }\n  {\n    assert(alternating_dice_finish_race(4,\
    \ 2, 3, 3, 2) == 665496236);\n    ++samples;\n  }\n  {\n    assert(alternating_dice_finish_race(6,\
    \ 4, 2, 1, 1) == 1);\n    ++samples;\n  }\n  {\n    assert(alternating_dice_finish_race(100,\
    \ 1, 1, 10, 10) == 264077814);\n    ++samples;\n  }\n  {\n    assert(two_colors_per_window_word_count(3,\
    \ 3, 3) == 21);\n    ++samples;\n  }\n  {\n    assert(two_colors_per_window_word_count(10,\
    \ 5, 2) == 1024);\n    ++samples;\n  }\n  {\n    assert(two_colors_per_window_word_count(998,\
    \ 244, 353) == 952364159);\n    ++samples;\n  }\n  std::cout << checks << \" independent\
    \ comparisons and \" << samples << \" AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PrefixValueSetEquality.hpp
  - daily/algorithm/CardFlipVisibleSumCosts.hpp
  - daily/algorithm/UniformFillOrderExpectation.hpp
  - daily/algorithm/RankedMixtureConcentration.hpp
  - daily/algorithm/RangeDisjointPairTripleStats.hpp
  - daily/algorithm/MoOrder.hpp
  - daily/algorithm/AlternatingDiceFinishRace.hpp
  - daily/algorithm/TwoColorsPerWindowWordCount.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_50.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_50.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_50.cpp
- /library/tests/sequence_transforms/range2_50.cpp.html
title: tests/sequence_transforms/range2_50.cpp
---
