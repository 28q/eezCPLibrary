---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentProductBoundWordCounts.hpp
    title: "\u96A3\u63A5\u7A4D\u306B\u4E0A\u9650\u306E\u3042\u308B\u6B63\u6574\u6570\
      \u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ConsecutiveTargetSumChain.hpp
    title: "\u6307\u5B9A\u3057\u305F\u548C\u3092\u9806\u306B\u6301\u3064\u96A3\u63A5\
      \u533A\u9593\u5217\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DequeTakeAndReturnBudget.hpp
    title: "\u4E21\u7AEF\u524A\u9664\u30FB\u518D\u633F\u5165\u3092\u9AD8\u3005 K \u56DE\
      \u884C\u3063\u3066\u53D6\u308A\u51FA\u3057\u305F\u8981\u7D20\u306E\u548C\u3092\
      \u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/KnockoutPrizeAllocation.hpp
    title: "\u5B8C\u5168\u4E8C\u5206\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u9078\
      \u624B\u30FB\u52DD\u5229\u6570\u5225\u91CD\u307F\u306E\u6700\u5927\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/RecursiveBurgerLayers.hpp
    title: "\u518D\u5E30\u6587\u5B57\u5217 B S P S B \u306E\u63A5\u982D\u8F9E\u5185\
      \ P \u306E\u500B\u6570\u3068\u9078\u629E\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/ScoredTakeAwayGame.hpp
    title: "\u8A31\u53EF\u6570\u305A\u3064\u4EA4\u4E92\u306B\u6E1B\u7B97\u3059\u308B\
      \u5F97\u70B9\u30B2\u30FC\u30E0\u306E\u5148\u624B\u6700\u5927\u53D6\u5F97\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SelfLoopDieBoardExpectations.hpp
    title: "\u4F4D\u7F6E i \u304B\u3089\u4E00\u69D8\u306B 0,\u2026,A[i] \u9032\u3080\
      \u78BA\u7387\u904E\u7A0B\u306E\u671F\u5F85\u5230\u9054\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UpperBoundedXorSumChoice.hpp
    title: "\u4E0A\u9650\u4EE5\u4E0B\u306E\u5171\u901A XOR \u5024\u3067\u7DCF\u548C\
      \u3092\u6700\u5927\u5316\u3059\u308B"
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
    \ daily/algorithm/DequeTakeAndReturnBudget.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/DequeTakeAndReturnBudget.hpp\"\n#include \"daily/algorithm/UpperBoundedXorSumChoice.hpp\"\
    \n#include \"daily/algorithm/RecursiveBurgerLayers.hpp\"\n#include \"daily/algorithm/AdjacentProductBoundWordCounts.hpp\"\
    \n#include \"daily/algorithm/ScoredTakeAwayGame.hpp\"\n#include \"daily/algorithm/SelfLoopDieBoardExpectations.hpp\"\
    \n#include \"daily/algorithm/KnockoutPrizeAllocation.hpp\"\n#include \"daily/algorithm/ConsecutiveTargetSumChain.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\n#include <string>\nusing namespace eez::daily;\nusing I = std::int64_t;\n\
    using U = std::uint64_t;\nusing V = std::vector<int>;\nconstexpr I M = 998244353;\n\
    static I pw(I a, I e) {\n  I z = 1;\n  for (; e; e /= 2, a = a * a % M) {\n  \
    \  if (e % 2) {\n      z = z * a % M;\n    }\n  }\n  return z;\n}\nint main()\
    \ {\n  std::mt19937 g(411122);\n  int checks = 0, samples = 0;\n  for (int t =\
    \ 0; t < 240; ++t) {\n    int n = g() % 6, k = g() % 6;\n    V a(n);\n    for\
    \ (int &x : a) {\n      x = int(g() % 14) - 7;\n    }\n    auto q = deque_take_and_return_budget(a,\
    \ k);\n    I best = 0;\n    auto go = [&](auto &&self, V v, V hand, int rem) ->\
    \ void {\n      best = std::max<I>(best, std::accumulate(hand.begin(), hand.end(),\
    \ I(0)));\n      if (!rem) {\n        return;\n      }\n      if (!v.empty())\
    \ {\n        for (int side = 0; side < 2; ++side) {\n          int pos = side\
    \ ? int(v.size()) - 1 : 0;\n          V w = v, h = hand;\n          h.push_back(w[pos]);\n\
    \          w.erase(w.begin() + pos);\n          self(self, w, h, rem - 1);\n \
    \       }\n      }\n      for (int j = 0; j < int(hand.size()); ++j) {\n     \
    \   for (int side = 0; side < 2; ++side) {\n          V w = v, h = hand;\n   \
    \       w.insert(side ? w.end() : w.begin(), h[j]);\n          h.erase(h.begin()\
    \ + j);\n          self(self, w, h, rem - 1);\n        }\n      }\n    };\n  \
    \  go(go, a, {}, k);\n    assert(q.value == best);\n    std::set<int> keep;\n\
    \    for (int i = 0; i < q.left; ++i) {\n      keep.insert(i);\n    }\n    for\
    \ (int i = n - q.right; i < n; ++i) {\n      keep.insert(i);\n    }\n    for (int\
    \ j : q.returned) {\n      assert(keep.erase(j));\n    }\n    I sum = 0;\n   \
    \ for (int j : keep) {\n      sum += a[j];\n    }\n    assert(sum == best && q.left\
    \ + q.right + int(q.returned.size()) <= k);\n    ++checks;\n  }\n  for (int t\
    \ = 0; t < 1300; ++t) {\n    int n = g() % 12, k = g() % 201;\n    std::vector<U>\
    \ a(n);\n    for (U &x : a) {\n      x = g() % 255;\n    }\n    auto q = upper_bounded_xor_sum_choice(a,\
    \ k);\n    U best = 0, xbest = 0;\n    for (int x = 0; x <= k; ++x) {\n      U\
    \ s = 0;\n      for (U y : a) {\n        s += y ^ U(x);\n      }\n      if (s\
    \ > best) {\n        best = s;\n        xbest = x;\n      }\n    }\n    assert(q.sum\
    \ == best && q.x == xbest);\n    ++checks;\n  }\n  {\n    bool fail = false;\n\
    \    try {\n      (void)upper_bounded_xor_sum_choice({UINT64_MAX, UINT64_MAX},\
    \ 0);\n    } catch (const std::overflow_error &) {\n      fail = true;\n    }\n\
    \    assert(fail);\n  }\n  for (int l = 0; l <= 12; ++l) {\n    std::string s\
    \ = \"P\";\n    for (int i = 0; i < l; ++i) {\n      s = \"B\" + s + \"P\" + s\
    \ + \"B\";\n    }\n    RecursiveBurgerLayers idx(l);\n    int cnt = 0;\n    assert(idx.prefix(0)\
    \ == 0);\n    for (int i = 0; i < int(s.size()); ++i) {\n      if (s[i] == 'P')\
    \ {\n        ++cnt;\n        assert(idx.select(cnt) == i);\n      }\n      assert(idx.prefix(i\
    \ + 1) == cnt);\n      ++checks;\n    }\n  }\n  for (int n = 1; n <= 19; ++n)\
    \ {\n    for (int k = 0; k <= 6; ++k) {\n      std::vector<I> cnt(n, 1);\n   \
    \   if (k > 0) {\n        for (int j = 1; j < k; ++j) {\n          std::vector<I>\
    \ v(n);\n          for (int p = 1; p <= n; ++p) {\n            for (int q = 1;\
    \ q <= n; ++q) {\n              if (p * q <= n) {\n                v[q - 1] +=\
    \ cnt[p - 1];\n              }\n            }\n          }\n          cnt.swap(v);\n\
    \        }\n      }\n      I total = k ? std::accumulate(cnt.begin(), cnt.end(),\
    \ I(0)) : 1;\n      for (int m : {1, 19, 1000000007}) {\n        assert(adjacent_product_bound_word_counts(n,\
    \ k, m) == total % m);\n        ++checks;\n      }\n    }\n  }\n  for (int t =\
    \ 0; t < 480; ++t) {\n    int n = 1 + g() % 12;\n    V moves{1};\n    for (int\
    \ d = 2; d <= 6; ++d) {\n      if (g() % 2) {\n        moves.push_back(d);\n \
    \     }\n    }\n    auto q = scored_take_away_game(n, moves);\n    auto game =\
    \ [&](auto &&self, int rem, bool our) -> int {\n      if (!rem) {\n        return\
    \ 0;\n      }\n      int val = our ? -1 : 1000;\n      for (int d : moves) {\n\
    \        if (d <= rem) {\n          int r = self(self, rem - d, !our) + (our ?\
    \ d : 0);\n          val = our ? std::max(val, r) : std::min(val, r);\n      \
    \  }\n      }\n      return val;\n    };\n    for (int j = 1; j <= n; ++j) {\n\
    \      int f = q.first[j];\n      assert(j >= f && std::find(moves.begin(), moves.end(),\
    \ f) != moves.end() &&\n             q.points[j] == game(game, j, true) && f +\
    \ game(game, j - f, false) == q.points[j]);\n      ++checks;\n    }\n  }\n  for\
    \ (int t = 0; t < 650; ++t) {\n    int n = 1 + g() % 11;\n    V a(n - 1);\n  \
    \  for (int i = 0; i < n - 1; ++i) {\n      a[i] = 1 + g() % (n - i - 1);\n  \
    \  }\n    auto q = self_loop_die_board_expectations(a);\n    assert(q.back() ==\
    \ 0);\n    for (int i = 0; i < n - 1; ++i) {\n      I sum = 0;\n      for (int\
    \ j = 0; j <= a[i]; ++j) {\n        sum += q[i + j];\n      }\n      assert((sum\
    \ % (M)*pw(a[i] + 1, M - 2) + 1) % M == q[i]);\n      ++checks;\n    }\n  }\n\
    \  for (int t = 0; t < 360; ++t) {\n    int r = g() % 4, n = 1 << r;\n    std::vector<V>\
    \ c(n, V(r + 1));\n    for (auto &v : c) {\n      for (int &x : v) {\n       \
    \ x = int(g() % 21) - 10;\n      }\n    }\n    auto q = knockout_prize_allocation(c);\n\
    \    std::vector<I> best(n, INT64_MIN);\n    for (int mask = 0; mask < (1 << (n\
    \ - 1)); ++mask) {\n      V cur(n), wins(n);\n      std::iota(cur.begin(), cur.end(),\
    \ 0);\n      int at = 0;\n      while (cur.size() > 1) {\n        V next;\n  \
    \      for (int i = 0; i < int(cur.size()); i += 2) {\n          int w = cur[i\
    \ + (mask >> at & 1)];\n          ++at;\n          ++wins[w];\n          next.push_back(w);\n\
    \        }\n        cur = next;\n      }\n      I score = 0;\n      for (int j\
    \ = 0; j < n; ++j) {\n        score += c[j][wins[j]];\n      }\n      best[cur[0]]\
    \ = std::max(best[cur[0]], score);\n    }\n    assert(q.champion == best && q.best\
    \ == *std::max_element(best.begin(), best.end()));\n    ++checks;\n  }\n  for\
    \ (int t = 0; t < 1100; ++t) {\n    int n = g() % 13, k = g() % 5;\n    V a(n);\n\
    \    std::vector<I> tar(k);\n    for (int &v : a) {\n      v = int(g() % 8) -\
    \ 3;\n    }\n    for (I &v : tar) {\n      v = int(g() % 11) - 5;\n    }\n   \
    \ std::optional<V> best;\n    for (unsigned s = 0; s < (1u << (n + 1)); ++s) {\n\
    \      if (std::popcount(s) == k + 1) {\n        V b;\n        for (int j = 0;\
    \ j <= n; ++j) {\n          if (s >> j & 1) {\n            b.push_back(j);\n \
    \         }\n        }\n        bool ok = true;\n        for (int j = 0; j < k;\
    \ ++j) {\n          if (std::accumulate(a.begin() + b[j], a.begin() + b[j + 1],\
    \ I(0)) != tar[j]) {\n            ok = false;\n          }\n        }\n      \
    \  if (ok && (!best || b < *best)) {\n          best = b;\n        }\n      }\n\
    \    }\n    assert(best == consecutive_target_sum_chain(a, tar));\n    ++checks;\n\
    \  }\n  assert(deque_take_and_return_budget({-10, 8, 2, 1, 2, 6}, 4).value ==\
    \ 14LL);\n  ++samples;\n  assert(deque_take_and_return_budget({-6, -100, 50, -2,\
    \ -5, -3}, 4).value == 44LL);\n  ++samples;\n  assert(deque_take_and_return_budget({-6,\
    \ -100, 50, -2, -5, -3}, 3).value == 0LL);\n  ++samples;\n  assert(RecursiveBurgerLayers(2).prefix(7LL)\
    \ == 4LL);\n  ++samples;\n  assert(RecursiveBurgerLayers(1).prefix(1LL) == 0LL);\n\
    \  ++samples;\n  assert(RecursiveBurgerLayers(50).prefix(4321098765432109LL) ==\
    \ 2160549382716056LL);\n  ++samples;\n  assert(adjacent_product_bound_word_counts(3,\
    \ 2) == 5);\n  ++samples;\n  assert(adjacent_product_bound_word_counts(10, 3)\
    \ == 147);\n  ++samples;\n  assert(adjacent_product_bound_word_counts(314159265,\
    \ 35) == 457397712);\n  ++samples;\n  assert(scored_take_away_game(10, {1, 4}).points.back()\
    \ == 5);\n  ++samples;\n  assert(scored_take_away_game(11, {1, 2, 3, 6}).points.back()\
    \ == 8);\n  ++samples;\n  assert(scored_take_away_game(10000, {1, 2, 4, 8, 16,\
    \ 32, 64, 128, 256, 512}).points.back() ==\n         5136);\n  ++samples;\n  assert(self_loop_die_board_expectations({1,\
    \ 1})[0] == 4);\n  ++samples;\n  assert(self_loop_die_board_expectations({3, 1,\
    \ 2, 1})[0] == 332748122);\n  ++samples;\n  assert(knockout_prize_allocation({{0,\
    \ 2, 5}, {0, 6, 5}, {0, 2, 1}, {0, 7, 9}}).best == 15LL);\n  ++samples;\n  assert(knockout_prize_allocation({{0,\
    \ 1, 1, 1},\n                                    {0, 1, 1, 1},\n             \
    \                       {0, 1, 1, 1},\n                                    {0,\
    \ 1, 1, 1},\n                                    {0, 1, 1, 1},\n             \
    \                       {0, 1, 1, 1},\n                                    {0,\
    \ 1, 1, 1},\n                                    {0, 1, 1, 1}})\n            \
    \ .best == 4LL);\n  ++samples;\n  assert(bool(consecutive_target_sum_chain({1,\
    \ 3, 2, 2, 2, 3, 1, 4, 3, 2}, {5, 7, 5})) == true);\n  ++samples;\n  assert(bool(consecutive_target_sum_chain({31,\
    \ 41, 59, 26, 53, 58, 97, 93, 23},\n                                         \
    \  {100, 101, 100})) == false);\n  ++samples;\n  assert(bool(consecutive_target_sum_chain({1,\
    \ 1, 1, 1, 1, 1, 1}, {1, 1, 1})) == true);\n  ++samples;\n  std::cout << checks\
    \ << \" independent checks and \" << samples << \" AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DequeTakeAndReturnBudget.hpp
  - daily/algorithm/UpperBoundedXorSumChoice.hpp
  - daily/algorithm/RecursiveBurgerLayers.hpp
  - daily/algorithm/AdjacentProductBoundWordCounts.hpp
  - daily/algorithm/ScoredTakeAwayGame.hpp
  - daily/algorithm/SelfLoopDieBoardExpectations.hpp
  - daily/algorithm/KnockoutPrizeAllocation.hpp
  - daily/algorithm/ConsecutiveTargetSumChain.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_41.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_41.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_41.cpp
- /library/tests/sequence_transforms/range2_41.cpp.html
title: tests/sequence_transforms/range2_41.cpp
---
