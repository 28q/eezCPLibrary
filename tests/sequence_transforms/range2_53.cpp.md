---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DifferentMiddleSandwichTriples.hpp
    title: "\u4E21\u7AEF\u304C\u540C\u5024\u3067\u4E2D\u592E\u304C\u5225\u306E\u4E09\
      \u3064\u7D44\u3092\u4E2D\u5FC3\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DigitPartitionProductPrefixes.hpp
    title: "\u6570\u5B57\u5217\u3092\u533A\u5207\u3063\u305F\u5168\u6210\u5206\u7A4D\
      \u306E\u548C\u3092\u63A5\u982D\u8F9E\u5225\u306B\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedColorContactWords.hpp
    title: "\u6307\u5B9A\u8272\u6570\u3068\u6307\u5B9A\u96A3\u63A5\u56DE\u6570\u3092\
      \u6E80\u305F\u3059\u4E09\u8272\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NearlyEqualNeighborTransfers.hpp
    title: "\u96A3\u63A5\u79FB\u9001\u3067\u5168\u9805\u306E\u5DEE\u30921\u4EE5\u4E0B\
      \u306B\u3059\u308B\u6700\u5C11\u56DE\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedMaskedDigitRows.hpp
    title: "\u7A7A\u6B04\u6570\u5B57\u3092\u57CB\u3081\u3066\u56FA\u5B9A\u5E45\u306E\
      \u6574\u6570\u5217\u3092\u72ED\u7FA9\u5897\u52A0\u306B\u3059\u308B\u65B9\u6CD5\
      \u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedNonemptyRunSubsequences.hpp
    title: "\u6307\u5B9A\u3057\u305F\u5404\u5024\u306E\u975E\u7A7A\u9023\u3092\u9806\
      \u306B\u3064\u306A\u3044\u3060\u90E8\u5206\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SharedTrayDrainRefillCount.hpp
    title: "\u5168\u6B63\u8981\u7D20\u304B\u3089\u306E\u5358\u4F4D\u6E1B\u7B97\u3068\
      \u5168\u8981\u7D20\u3078\u306E\u5747\u7B49\u52A0\u7B97\u306B\u3088\u308B\u5230\
      \u9054\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TwoManhattanBudgetSequences.hpp
    title: "\u4E8C\u3064\u306E\u6574\u6570\u5217\u304B\u3089\u306E\u7D76\u5BFE\u5DEE\
      \u7DCF\u548C\u304C\u5404\u4E88\u7B97\u4EE5\u5185\u306E\u5217\u3092\u6570\u3048\
      \u308B"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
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
    \ daily/algorithm/NearlyEqualNeighborTransfers.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/NearlyEqualNeighborTransfers.hpp\"\n#include \"\
    daily/algorithm/FixedColorContactWords.hpp\"\n#include \"daily/algorithm/DigitPartitionProductPrefixes.hpp\"\
    \n#include \"daily/algorithm/DifferentMiddleSandwichTriples.hpp\"\n#include \"\
    daily/algorithm/OrderedNonemptyRunSubsequences.hpp\"\n#include \"daily/algorithm/OrderedMaskedDigitRows.hpp\"\
    \n#include \"daily/algorithm/TwoManhattanBudgetSequences.hpp\"\n#include \"daily/algorithm/SharedTrayDrainRefillCount.hpp\"\
    \n#include <cassert>\n#include <bit>\n#include <functional>\n#include <cstdlib>\n\
    #include <iostream>\n#include <random>\n#include <set>\n#include <queue>\n#include\
    \ <numeric>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing I\
    \ = std::int64_t;\nint main() {\n  std::mt19937 g(531932);\n  int checks = 0,\
    \ samples = 0;\n  for (int it = 0; it < 700; ++it) {\n    int n = 1 + g() % 9;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = int(g() % 7) - 3;\n    }\n   \
    \ auto plan = nearly_equal_neighbor_transfers(a);\n    I total = std::accumulate(a.begin(),\
    \ a.end(), I(0));\n    I base = total / n;\n    if (total < 0 && total % n) {\n\
    \      --base;\n    }\n    int r = int(total - base * n);\n    I best = std::numeric_limits<I>::max();\n\
    \    for (int mask = 0; mask < 1 << n; ++mask) {\n      if (std::popcount(unsigned(mask))\
    \ == r) {\n        I partial = 0, cost = 0;\n        for (int i = 0; i < n; ++i)\
    \ {\n          partial += I(a[i]) - base - (mask >> i & 1);\n          cost +=\
    \ std::abs(partial);\n        }\n        best = std::min(best, cost);\n      }\n\
    \    }\n    assert(plan.moves == best &&\n           std::accumulate(plan.target.begin(),\
    \ plan.target.end(), I(0)) == total);\n    assert(*std::max_element(plan.target.begin(),\
    \ plan.target.end()) -\n               *std::min_element(plan.target.begin(),\
    \ plan.target.end()) <=\n           1);\n    for (int i = 0; i < n; ++i) {\n \
    \     assert(I(a[i]) + (i ? plan.flow_right[i - 1] : 0) - (i + 1 < n ? plan.flow_right[i]\
    \ : 0) ==\n             plan.target[i]);\n    }\n    ++checks;\n    auto z = different_middle_sandwich_triples(a);\n\
    \    for (int i = 0; i < n; ++i) {\n      int ways = 0;\n      for (int j = 0;\
    \ j < i; ++j) {\n        for (int k = i + 1; k < n; ++k) {\n          ways +=\
    \ (a[j] == a[k] && a[i] != a[j]);\n        }\n      }\n      assert(z[i] == ways);\n\
    \      ++checks;\n    }\n    V order{-1, 0, 2};\n    int blocks = 0;\n    for\
    \ (int mask = 0; mask < 1 << n; ++mask) {\n      V runs;\n      for (int i = 0;\
    \ i < n; ++i) {\n        if (mask >> i & 1) {\n          if (runs.empty() || runs.back()\
    \ != a[i]) {\n            runs.push_back(a[i]);\n          }\n        }\n    \
    \  }\n      blocks += runs == order;\n    }\n    assert(ordered_nonempty_run_subsequences(a,\
    \ order, 17) == blocks % 17);\n    ++checks;\n    int radix = 2 + g() % 5, mod\
    \ = 1 + g() % 251;\n    for (int &x : a) {\n      x = g() % radix;\n    }\n  \
    \  auto dp = digit_partition_product_prefixes(a, radix, mod);\n    for (int i\
    \ = 0; i < n; ++i) {\n      I sum = 0;\n      for (int cuts = 0; cuts < 1 << i;\
    \ ++cuts) {\n        I prod = 1, num = 0;\n        for (int j = 0; j <= i; ++j)\
    \ {\n          num = (num * radix + a[j]) % mod;\n          if (j == i || (cuts\
    \ >> j & 1)) {\n            prod = prod * num % mod;\n            num = 0;\n \
    \         }\n        }\n        sum += prod;\n      }\n      assert(dp[i] == sum\
    \ % mod);\n      ++checks;\n    }\n  }\n  for (int r = 0; r <= 4; ++r) {\n   \
    \ for (int g0 = 0; g0 <= 4; ++g0) {\n      for (int b = 0; b <= 3; ++b) {\n  \
    \      V a(r + g0 + b, 2);\n        std::fill_n(a.begin(), r, 0);\n        std::fill_n(a.begin()\
    \ + r, g0, 1);\n        V hist(std::min(r, g0) + 1);\n        do {\n         \
    \ int k = 0;\n          for (std::size_t i = 1; i < a.size(); ++i) {\n       \
    \     k += !a[i - 1] && a[i] == 1;\n          }\n          ++hist[k];\n      \
    \  } while (std::next_permutation(a.begin(), a.end()));\n        for (int k =\
    \ 0; k < int(hist.size()); ++k) {\n          assert(fixed_color_contact_words(r,\
    \ g0, b, k) == hist[k]);\n          ++checks;\n        }\n      }\n    }\n  }\n\
    \  for (int it = 0; it < 300; ++it) {\n    int n = 1 + g() % 4, w = 1 + g() %\
    \ 3, base = 2 + g() % 2;\n    std::vector<std::string> a(n, std::string(w, '0'));\n\
    \    int blanks = 0;\n    for (auto &s : a) {\n      for (char &ch : s) {\n  \
    \      if (g() % 3 == 0 && blanks < 6) {\n          ch = '?';\n          ++blanks;\n\
    \        } else {\n          ch = char('0' + g() % base);\n        }\n      }\n\
    \    }\n    int expected = 0;\n    auto rec = [&](auto &&self, int i, int j) ->\
    \ void {\n      if (i == n) {\n        expected += std::adjacent_find(a.begin(),\
    \ a.end(), std::greater_equal<>()) == a.end();\n        return;\n      }\n   \
    \   if (j == w) {\n        self(self, i + 1, 0);\n        return;\n      }\n \
    \     if (a[i][j] != '?') {\n        self(self, i, j + 1);\n        return;\n\
    \      }\n      for (int d = 0; d < base; ++d) {\n        a[i][j] = char('0' +\
    \ d);\n        self(self, i, j + 1);\n      }\n      a[i][j] = '?';\n    };\n\
    \    rec(rec, 0, 0);\n    assert(ordered_masked_digit_rows(a, base) == expected);\n\
    \    ++checks;\n  }\n  for (int k = 0; k < 650; ++k) {\n    int n = g() % 5, A\
    \ = g() % 6, B = g() % 6;\n    V x(n), y(n);\n    for (int &i : x) {\n      i\
    \ = int(g() % 7) - 3;\n    }\n    for (int &i : y) {\n      i = int(g() % 7) -\
    \ 3;\n    }\n    int cnt = 0;\n    auto rec = [&](auto &&self, int i, int a, int\
    \ b) -> void {\n      if (i == n) {\n        ++cnt;\n        return;\n      }\n\
    \      for (int v = x[i] - a; v <= x[i] + a; ++v) {\n        if (std::abs(v -\
    \ y[i]) <= b) {\n          self(self, i + 1, a - std::abs(v - x[i]), b - std::abs(v\
    \ - y[i]));\n        }\n      }\n    };\n    rec(rec, 0, A, B);\n    assert(two_manhattan_budget_sequences(x,\
    \ y, A, B) == cnt);\n    ++checks;\n  }\n  for (int n = 1; n <= 5; ++n) {\n  \
    \  int count = 1;\n    for (int i = 0; i < n; ++i) {\n      count *= 4;\n    }\n\
    \    for (int code = 0; code < count; ++code) {\n      V a(n);\n      int c =\
    \ code;\n      for (int &x : a) {\n        x = c % 4;\n        c /= 4;\n     \
    \ }\n      int s = std::accumulate(a.begin(), a.end(), 0);\n      std::set<V>\
    \ reach{a};\n      std::queue<V> q;\n      q.push(a);\n      while (!q.empty())\
    \ {\n        auto u = q.front();\n        q.pop();\n        V b = u;\n       \
    \ for (int &x : b) {\n          if (x) {\n            --x;\n          }\n    \
    \    }\n        if (reach.insert(b).second) {\n          q.push(b);\n        }\n\
    \        if (std::accumulate(u.begin(), u.end(), 0) + n <= s) {\n          for\
    \ (int &x : u) {\n            ++x;\n          }\n          if (reach.insert(u).second)\
    \ {\n            q.push(u);\n          }\n        }\n      }\n      assert(shared_tray_drain_refill_count(a)\
    \ == reach.size());\n      ++checks;\n    }\n  }\n  assert(nearly_equal_neighbor_transfers({}).moves\
    \ == 0 && ordered_masked_digit_rows({}) == 1 &&\n         ordered_nonempty_run_subsequences({},\
    \ {}) == 1 && shared_tray_drain_refill_count({}) == 1);\n  auto special = [&](V\
    \ a) { return ordered_nonempty_run_subsequences(a, {0, 1, 2}); };\n  assert(special({0,\
    \ 1, 2, 2}) == 3 && special({2, 2, 0, 0}) == 0 &&\n         special({0, 1, 2,\
    \ 0, 1, 2}) == 7);\n  samples += 3;\n  assert(nearly_equal_neighbor_transfers({2,\
    \ 7, 6}).moves == 4);\n  ++samples;\n  assert(nearly_equal_neighbor_transfers({-2,\
    \ -5, -2}).moves == 2);\n  ++samples;\n  assert(nearly_equal_neighbor_transfers({1,\
    \ 1, 1, 1, -7}).moves == 13);\n  ++samples;\n  assert(fixed_color_contact_words(2,\
    \ 1, 1, 1) == 6);\n  ++samples;\n  assert(fixed_color_contact_words(1000000, 1000000,\
    \ 1000000, 1000000) == 80957240);\n  ++samples;\n  assert(digit_partition_product_prefixes({2,\
    \ 3, 4}).back() == 418);\n  ++samples;\n  assert(digit_partition_product_prefixes({5,\
    \ 9, 1, 5}).back() == 17800);\n  ++samples;\n  assert(digit_partition_product_prefixes({9,\
    \ 9, 8, 2, 4, 4, 3, 5, 3}).back() == 258280134);\n  ++samples;\n  assert(ordered_masked_digit_rows({\"\
    ?0\", \"??\", \"05\"}) == 4);\n  ++samples;\n  assert(ordered_masked_digit_rows({\"\
    0\", \"0\"}) == 0);\n  ++samples;\n  assert(ordered_masked_digit_rows({\"1?22??37?4\"\
    , \"1??8?0??49\", \"3?02??8044\", \"51?4?8?7??\",\n                          \
    \          \"5?9?20???2\", \"68?7?6?800\", \"?3??2???23\", \"?442312158\",\n \
    \                                   \"??2??921?8\", \"????5?96??\"}) == 137811792);\n\
    \  ++samples;\n  assert(two_manhattan_budget_sequences({0}, {3}, 5, 5) == 8);\n\
    \  ++samples;\n  assert(two_manhattan_budget_sequences({2, 6, 5}, {2, 1, 2}, 10,\
    \ 10) == 632);\n  ++samples;\n  assert(two_manhattan_budget_sequences({3, 1, 4,\
    \ 1, 5, 9, 2, 6, 5, 3},\n                                        {2, 7, 1, 8,\
    \ 2, 8, 1, 8, 2, 8}, 100, 100) == 145428186);\n  ++samples;\n  assert(shared_tray_drain_refill_count({3,\
    \ 1, 3}) % 998244353 == 7);\n  ++samples;\n  assert(shared_tray_drain_refill_count({0})\
    \ % 998244353 == 1);\n  ++samples;\n  assert(shared_tray_drain_refill_count({1,\
    \ 3, 5, 7, 9}) % 998244353 == 36);\n  ++samples;\n  assert(shared_tray_drain_refill_count({766294629,\
    \ 440423913, 59187619, 725560240, 585990756,\n                               \
    \          965580535, 623321125, 550925213, 122410708, 549392044}) %\n       \
    \      998244353 ==\n         666174028);\n  ++samples;\n  {\n    auto ans = different_middle_sandwich_triples({1,\
    \ 2, 1, 3, 2});\n    assert(std::accumulate(ans.begin(), ans.end(), I(0)) == 3);\n\
    \  }\n  ++samples;\n  {\n    auto ans = different_middle_sandwich_triples({1,\
    \ 2, 3, 4, 5, 6, 7});\n    assert(std::accumulate(ans.begin(), ans.end(), I(0))\
    \ == 0);\n  }\n  ++samples;\n  {\n    auto ans = different_middle_sandwich_triples({9,\
    \ 7, 11, 7, 3, 8, 1, 13, 11, 11, 11, 6, 13});\n    assert(std::accumulate(ans.begin(),\
    \ ans.end(), I(0)) == 20);\n  }\n  ++samples;\n  std::cout << checks << \" independent\
    \ checks and \" << samples << \" official samples passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/NearlyEqualNeighborTransfers.hpp
  - daily/algorithm/FixedColorContactWords.hpp
  - daily/math/PrimeCombinatorics.hpp
  - daily/algorithm/DigitPartitionProductPrefixes.hpp
  - daily/algorithm/DifferentMiddleSandwichTriples.hpp
  - daily/algorithm/OrderedNonemptyRunSubsequences.hpp
  - daily/algorithm/OrderedMaskedDigitRows.hpp
  - daily/algorithm/TwoManhattanBudgetSequences.hpp
  - daily/algorithm/SharedTrayDrainRefillCount.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_53.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_53.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_53.cpp
- /library/tests/sequence_transforms/range2_53.cpp.html
title: tests/sequence_transforms/range2_53.cpp
---
