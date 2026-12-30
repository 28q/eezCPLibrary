---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ChangingCrossPairMaximumSums.hpp
    title: "\u4E8C\u5217\u3092\u70B9\u66F4\u65B0\u3057\u3066\u5168\u4EA4\u5DEE\u30DA\
      \u30A2\u306E\u5927\u304D\u3044\u65B9\u306E\u7DCF\u548C\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ConservedLowerBoundRepairs.hpp
    title: "\u7DCF\u548C\u3092\u4FDD\u3061\u306A\u304C\u3089\u5404\u4E0B\u9650\u3092\
      \u6E80\u305F\u3059\u305F\u3081\u306E\u5909\u66F4\u70B9\u3092\u6700\u5C11\u306B\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedBracketRatingProbabilities.hpp
    title: "\u56FA\u5B9A\u4E8C\u5206\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306B\u304A\
      \u3051\u308B\u5404\u8981\u7D20\u306E\u52DD\u5229\u6570\u5225\u5230\u9054\u78BA\
      \u7387"
  - icon: ':warning:'
    path: daily/algorithm/IncrementMultipleCoverage.hpp
    title: "\u6307\u5B9A\u3057\u305F\u5404\u6570\u306E\u500D\u6570\u304C\u4E00\u3064\
      \u4EE5\u4E0A\u73FE\u308C\u308B\u3088\u3046\u5358\u4F4D\u52A0\u7B97\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NonincreasingGapSubsequenceLengths.hpp
    title: "\u96A3\u63A5\u3059\u308B\u5DEE\u306E\u7D76\u5BFE\u5024\u304C\u975E\u5897\
      \u52A0\u3068\u306A\u308B\u6700\u9577\u90E8\u5206\u5217\u3092\u5404\u7D42\u70B9\
      \u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicDuplicateStackErasure.hpp
    title: "\u65E2\u51FA\u5024\u304B\u3089\u306E\u63A5\u5C3E\u8F9E\u524A\u9664\u3092\
      \u5468\u671F\u5217\u306B\u9069\u7528\u3057\u305F\u6700\u7D42\u5217"
  - icon: ':warning:'
    path: daily/algorithm/RightFusionDistanceTotal.hpp
    title: "\u53F3\u96A3\u3078\u306E\u5408\u4F53\u3092\u7E70\u308A\u8FD4\u3059\u5168\
      \u9806\u5E8F\u306E\u79FB\u52D5\u8DDD\u96E2\u3092\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SelectedSubarraySumBitAnd.hpp
    title: "\u5168\u533A\u9593\u548C\u304B\u3089\u7570\u306A\u308BK\u533A\u9593\u3092\
      \u9078\u3093\u3060AND\u3092\u6700\u5927\u306B\u3059\u308B"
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
    \ daily/algorithm/PeriodicDuplicateStackErasure.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/PeriodicDuplicateStackErasure.hpp\"\n#include\
    \ \"daily/algorithm/ChangingCrossPairMaximumSums.hpp\"\n#include \"daily/algorithm/SelectedSubarraySumBitAnd.hpp\"\
    \n#include \"daily/algorithm/ConservedLowerBoundRepairs.hpp\"\n#include \"daily/algorithm/IncrementMultipleCoverage.hpp\"\
    \n#include \"daily/algorithm/RightFusionDistanceTotal.hpp\"\n#include \"daily/algorithm/FixedBracketRatingProbabilities.hpp\"\
    \n#include \"daily/algorithm/NonincreasingGapSubsequenceLengths.hpp\"\n#include\
    \ <cassert>\n#include <cmath>\n#include <iostream>\n#include <numeric>\n#include\
    \ <random>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using I = std::int64_t;\nusing U = std::uint64_t;\nint main() {\n  std::mt19937\
    \ g(49112);\n  int checks = 0, samples = 0;\n  for (int it = 0; it < 800; it++)\
    \ {\n    int n = 1 + g() % 9, k = g() % 15;\n    V a(n), b(n);\n    for (int &x\
    \ : a) {\n      x = int(g() % 8) - 3;\n    }\n    for (int &x : b) {\n      x\
    \ = int(g() % 9) - 4;\n    }\n    V st;\n    for (int j = 0; j < k; j++) {\n \
    \     for (int x : a) {\n        auto p = std::find(st.begin(), st.end(), x);\n\
    \        if (p == st.end()) {\n          st.push_back(x);\n        } else {\n\
    \          st.erase(p, st.end());\n        }\n      }\n    }\n    assert(st ==\
    \ periodic_duplicate_stack_erasure(a, k));\n    ++checks;\n    int best = n +\
    \ 1;\n    for (int mask = 0; mask < (1 << n); mask++) {\n      int extra = 0;\n\
    \      bool ok = true;\n      for (int j = 0; j < n; j++) {\n        if (mask\
    \ >> j & 1) {\n          extra += a[j] - b[j];\n        } else if (a[j] < b[j])\
    \ {\n          ok = false;\n        }\n      }\n      if (ok && extra >= 0) {\n\
    \        best = std::min(best, int(std::popcount(unsigned(mask))));\n      }\n\
    \    }\n    auto p = conserved_lower_bound_repairs(a, b);\n    assert(bool(p)\
    \ == (best <= n));\n    if (p) {\n      int hits = 0;\n      assert(std::accumulate(a.begin(),\
    \ a.end(), 0) ==\n             std::accumulate(p->values.begin(), p->values.end(),\
    \ 0));\n      for (int j = 0; j < n; j++) {\n        assert(p->values[j] >= b[j]);\n\
    \        if (p->values[j] != a[j]) {\n          hits++;\n        }\n      }\n\
    \      assert(hits == best && int(p->changed.size()) == best);\n    }\n    ++checks;\n\
    \    V want(n);\n    for (int mask = 1; mask < (1 << n); mask++) {\n      int\
    \ last = -1, delta = 100, size = 0;\n      bool ok = true;\n      for (int j =\
    \ 0; j < n; j++) {\n        if (mask >> j & 1) {\n          ++size;\n        \
    \  if (last >= 0) {\n            int d = std::abs(a[j] - a[last]);\n         \
    \   if (d > delta) {\n              ok = false;\n            }\n            delta\
    \ = d;\n          }\n          last = j;\n        }\n      }\n      if (ok) {\n\
    \        want[last] = std::max(want[last], size);\n      }\n    }\n    assert(want\
    \ == nonincreasing_gap_subsequence_lengths(a));\n    checks += n;\n  }\n  for\
    \ (int t = 0; t < 160; t++) {\n    int n = 1 + g() % 5, m = 1 + g() % 6;\n   \
    \ V a(n), b(m);\n    std::vector<CrossMaxUpdate> updates;\n    std::vector<I>\
    \ want;\n    for (int i = 0; i < 30; i++) {\n      int side = g() % 2;\n     \
    \ V &v = side ? b : a;\n      int j = g() % v.size(), y = g() % 20;\n      updates.push_back({side,\
    \ j, y});\n      v[j] = y;\n      I cost = 0;\n      for (int x : a) {\n     \
    \   for (int z : b) {\n          cost += std::max(x, z);\n        }\n      }\n\
    \      want.push_back(cost);\n    }\n    assert(want == changing_cross_pair_maximum_sums(n,\
    \ m, updates));\n    checks += 30;\n  }\n  for (int t = 0; t < 220; t++) {\n \
    \   int n = 1 + g() % 4;\n    V a(n);\n    for (int &x : a) {\n      x = g() %\
    \ 9;\n    }\n    std::vector<U> vals;\n    for (int l = 0; l < n; l++) {\n   \
    \   for (int r = l + 1; r <= n; r++) {\n        vals.push_back(std::accumulate(a.begin()\
    \ + l, a.begin() + r, U(0)));\n      }\n    }\n    int k = 1 + g() % vals.size();\n\
    \    U best = 0;\n    for (int m = 0; m < (1 << vals.size()); m++) {\n      if\
    \ (std::popcount(unsigned(m)) == k) {\n        U v = ~U(0);\n        for (int\
    \ j = 0; j < int(vals.size()); j++) {\n          if (m >> j & 1) {\n         \
    \   v &= vals[j];\n          }\n        }\n        best = std::max(best, v);\n\
    \      }\n    }\n    auto q = selected_subarray_sum_bit_and(a, k);\n    assert(q.mask\
    \ == best && int(q.intervals.size()) == k);\n    std::set<std::pair<int, int>>\
    \ seen;\n    U v = ~U(0);\n    for (auto [l, r] : q.intervals) {\n      assert(l\
    \ >= 0 && r <= n && l < r && seen.emplace(l, r).second);\n      v &= std::accumulate(a.begin()\
    \ + l, a.begin() + r, U(0));\n    }\n    assert(v == best);\n    ++checks;\n \
    \ }\n  for (int t = 0; t < 220; t++) {\n    std::vector<U> a(1 + g() % 3), targets(g()\
    \ % 4);\n    for (auto &x : a) {\n      x = g() % 11;\n    }\n    for (auto &x\
    \ : targets) {\n      x = 1 + g() % 5;\n    }\n    U cap = 1;\n    for (U x :\
    \ targets) {\n      cap = std::lcm(cap, x);\n    }\n    U best = cap;\n    auto\
    \ rec = [&](auto &&self, int j, U cost) -> void {\n      if (j == int(a.size()))\
    \ {\n        for (U x : targets) {\n          if (std::none_of(a.begin(), a.end(),\
    \ [&](U y) { return y % x == 0; })) {\n            return;\n          }\n    \
    \    }\n        best = std::min(best, cost);\n        return;\n      }\n     \
    \ U save = a[j];\n      for (U v = 0; v + cost <= best; v++) {\n        a[j] =\
    \ save + v;\n        self(self, j + 1, cost + v);\n      }\n      a[j] = save;\n\
    \    };\n    rec(rec, 0, 0);\n    assert(increment_multiple_coverage(a, targets)\
    \ == best);\n    ++checks;\n  }\n  for (int t = 0; t < 110; t++) {\n    int n\
    \ = 1 + g() % 8;\n    V x(n), perm(n - 1);\n    for (int i = 1; i < n; i++) {\n\
    \      x[i] = x[i - 1] + 1 + g() % 7;\n    }\n    std::iota(perm.begin(), perm.end(),\
    \ 0);\n    I actual = 0;\n    do {\n      std::set<int> ids;\n      for (int i\
    \ = 0; i < n; i++) {\n        ids.insert(i);\n      }\n      for (int j : perm)\
    \ {\n        actual += x[*ids.upper_bound(j)] - x[j];\n        ids.erase(j);\n\
    \      }\n    } while (std::next_permutation(perm.begin(), perm.end()));\n   \
    \ assert(right_fusion_distance_total(x) == actual % 1000000007);\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 130; t++) {\n    int n = 1 << (g() % 4);\n    V a(n),\
    \ ids(n);\n    for (int &x : a) {\n      x = 1000 + g() % 650;\n    }\n    std::iota(ids.begin(),\
    \ ids.end(), 0);\n    auto q = fixed_bracket_rating_probabilities(a);\n    std::vector<std::vector<long\
    \ double>> want(q.size(), std::vector<long double>(n));\n    auto round = [&](auto\
    \ &&self, const V &players, int r, long double mass) -> void {\n      for (int\
    \ i : players) {\n        want[r][i] += mass;\n      }\n      if (players.size()\
    \ == 1) {\n        return;\n      }\n      for (int m = 0; m < (1 << (players.size()\
    \ / 2)); m++) {\n        V w;\n        long double p = mass;\n        for (int\
    \ j = 0; 2 * j < int(players.size()); j++) {\n          int u = players[2 * j],\
    \ v = players[2 * j + 1];\n          if (m >> j & 1) {\n            std::swap(u,\
    \ v);\n          }\n          w.push_back(u);\n          p /= 1 + std::pow(10.0L,\
    \ static_cast<long double>(a[v] - a[u]) / 400);\n        }\n        self(self,\
    \ w, r + 1, p);\n      }\n    };\n    round(round, ids, 0, 1);\n    for (std::size_t\
    \ j = 0; j < q.size(); j++) {\n      for (int i = 0; i < n; i++) {\n        assert(std::abs(q[j][i]\
    \ - want[j][i]) < 1e-11L);\n        ++checks;\n      }\n    }\n  }\n  assert(periodic_duplicate_stack_erasure({42},\
    \ std::numeric_limits<U>::max()) == V{42});\n  assert(!increment_multiple_coverage({},\
    \ {3}));\n  assert(increment_multiple_coverage({}, {}) == 0);\n  auto maxgap =\
    \ [](V a) {\n    auto v = nonincreasing_gap_subsequence_lengths(a);\n    return\
    \ *std::max_element(v.begin(), v.end());\n  };\n  assert(maxgap({16, 6, 3}) ==\
    \ 3 && maxgap({6, 5, 3, 4, 2, 1}) == 4 &&\n         maxgap({10, 20, 10, 19, 10,\
    \ 20}) == 5);\n  samples += 3;\n  assert(selected_subarray_sum_bit_and({2, 5,\
    \ 2, 5}, 2).mask == 12 &&\n         selected_subarray_sum_bit_and({9, 1, 8, 2,\
    \ 7, 5, 6, 4}, 4).mask == 32);\n  samples += 2;\n  {\n    assert(periodic_duplicate_stack_erasure({1,\
    \ 2, 3}, 2ULL) == V({2, 3}));\n    ++samples;\n  }\n  {\n    assert(periodic_duplicate_stack_erasure({1,\
    \ 2, 3, 2, 3}, 10ULL) == V({3}));\n    ++samples;\n  }\n  {\n    assert(periodic_duplicate_stack_erasure({1,\
    \ 1, 2, 2, 3, 3}, 1000000000000ULL) == V({}));\n    ++samples;\n  }\n  {\n   \
    \ assert(periodic_duplicate_stack_erasure({3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5}, 97ULL)\
    \ ==\n           V({9, 2, 6}));\n    ++samples;\n  }\n  {\n    assert(\n     \
    \   changing_cross_pair_maximum_sums(2, 2, {{0, 0, 10}, {1, 0, 20}, {1, 1, 5},\
    \ {0, 0, 30}}) ==\n        std::vector<I>({20LL, 50LL, 55LL, 85LL}));\n    ++samples;\n\
    \  }\n  {\n    assert(changing_cross_pair_maximum_sums(\n               3, 3,\
    \ {{0, 2, 10}, {1, 0, 7}, {0, 2, 5}, {1, 1, 10}, {1, 0, 1}}) ==\n           std::vector<I>({30LL,\
    \ 44LL, 31LL, 56LL, 42LL}));\n    ++samples;\n  }\n  {\n    assert(\n        changing_cross_pair_maximum_sums(200000,\
    \ 200000,\n                                         {{1, 112218, 100000000},\n\
    \                                          {0, 73820, 100000000},\n          \
    \                                {1, 26401, 100000000},\n                    \
    \                      {0, 73820, 100000000}}) ==\n        std::vector<I>({20000000000000LL,\
    \ 39999900000000LL, 59999800000000LL, 59999800000000LL}));\n    ++samples;\n \
    \ }\n  {\n    auto p = conserved_lower_bound_repairs({2, 3, 5}, {3, 4, 1});\n\
    \    assert((p ? int(p->changed.size()) : -1) == 3);\n    ++samples;\n  }\n  {\n\
    \    auto p = conserved_lower_bound_repairs({2, 3, 3}, {2, 2, 1});\n    assert((p\
    \ ? int(p->changed.size()) : -1) == 0);\n    ++samples;\n  }\n  {\n    auto p\
    \ = conserved_lower_bound_repairs({17, 7, 1}, {25, 6, 14});\n    assert((p ? int(p->changed.size())\
    \ : -1) == -1);\n    ++samples;\n  }\n  {\n    auto p = conserved_lower_bound_repairs(\n\
    \        {757232153, 372327760, 440075441, 195848680, 354974235, 458054863, 463477172,\
    \ 740174259,\n         615762794, 632963102, 529866931, 64991604},\n        {74164189,\
    \ 98239366, 465611891, 362739947, 147060907, 118867039, 63189252, 78303147,\n\
    \         501410831, 110823640, 122948912, 572905212});\n    assert((p ? int(p->changed.size())\
    \ : -1) == 5);\n    ++samples;\n  }\n  {\n    assert(increment_multiple_coverage({8ULL,\
    \ 9ULL, 11ULL}, {3, 4, 5}) == 2ULL);\n    ++samples;\n  }\n  {\n    assert(increment_multiple_coverage({14ULL,\
    \ 11ULL, 59ULL}, {3, 4, 5}) == 1ULL);\n    ++samples;\n  }\n  {\n    assert(increment_multiple_coverage({8ULL,\
    \ 17ULL, 5ULL, 28ULL, 39ULL, 13ULL}, {10, 20, 30}) ==\n           3ULL);\n   \
    \ ++samples;\n  }\n  {\n    assert(increment_multiple_coverage({123456789123456789ULL},\
    \ {999997, 999998, 999999}) ==\n           876537210887543205ULL);\n    ++samples;\n\
    \  }\n  {\n    assert(right_fusion_distance_total({1, 2, 3}) == 5);\n    ++samples;\n\
    \  }\n  {\n    assert(right_fusion_distance_total({161735902, 211047202, 430302156,\
    \ 450968417, 628894325,\n                                        707723857, 731963982,\
    \ 822804784, 880895728, 923078537,\n                                        971407775,\
    \ 982631932}) == 750927044);\n    ++samples;\n  }\n  std::cout << checks << \"\
    \ independent comparisons and \" << samples << \" official fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PeriodicDuplicateStackErasure.hpp
  - daily/algorithm/ChangingCrossPairMaximumSums.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/SelectedSubarraySumBitAnd.hpp
  - daily/algorithm/ConservedLowerBoundRepairs.hpp
  - daily/algorithm/IncrementMultipleCoverage.hpp
  - daily/algorithm/RightFusionDistanceTotal.hpp
  - daily/algorithm/FixedBracketRatingProbabilities.hpp
  - daily/algorithm/NonincreasingGapSubsequenceLengths.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_49.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_49.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_49.cpp
- /library/tests/sequence_transforms/range2_49.cpp.html
title: tests/sequence_transforms/range2_49.cpp
---
