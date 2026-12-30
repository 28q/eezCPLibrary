---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DominatedOrBlockEraseCost.hpp
    title: "\u5927\u304D\u3044\u96A3\u63A5\u5024\u304C\u3042\u308B\u70B9\u306E\u5358\
      \u72EC\u524A\u9664\u3068\u56FA\u5B9A\u9577\u524A\u9664\u306B\u3088\u308B\u6700\
      \u5C0F\u90E8\u5206\u5217\u5FA9\u5143\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/EvenPositionReversalGain.hpp
    title: "\u4E00\u5EA6\u306E\u533A\u9593\u53CD\u8EE2\u3067\u5076\u6570\u6DFB\u5B57\
      \u306E\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExteriorSeatArrivalMaximum.hpp
    title: "\u56FA\u5B9A\u70B9\u6307\u5B9A\u3068\u9078\u629E\u70B9\u306E\u5DE6\u53F3\
      \u7AEF\u62E1\u5F35\u306B\u3088\u308B\u6700\u5927\u9078\u629E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FirstCandidateVoteTransfer.hpp
    title: "\u9664\u5916\u3057\u305F\u8981\u7D20\u306E\u5024\u3092\u6700\u5DE6\u6B8B\
      \u5B58\u8981\u7D20\u306B\u52A0\u3048\u308B\u64CD\u4F5C\u3067\u6700\u5927\u5024\
      \u306B\u3059\u308B\u6700\u5C0F\u9664\u5916\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ForcedStopSellerRemoval.hpp
    title: "\u56FA\u5B9A\u9593\u9694\u3068\u6307\u5B9A\u70B9\u3067\u306E\u8A2A\u554F\
      \u3092\u4E00\u4EF6\u9664\u5916\u3057\u305F\u3068\u304D\u306E\u6700\u5C0F\u8A2A\
      \u554F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PrefixQuestUnlockRewards.hpp
    title: "\u63A5\u982D\u8F9E\u89E3\u7981\u3068\u5024\u5225\u53CD\u5FA9\u9078\u629E\
      \u306B\u3088\u308B\u56DE\u6570\u5236\u9650\u4ED8\u304D\u6700\u5927\u5831\u916C"
  - icon: ':warning:'
    path: daily/algorithm/ProductEqualsPairedSumCount.hpp
    title: "\u7D44\u306E\u7B2C\u4E00\u6210\u5206\u306E\u7A4D\u304C\u7B2C\u4E8C\u6210\
      \u5206\u306E\u548C\u306B\u306A\u308B\u30DA\u30A2\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SequentialAttributeChecks.hpp
    title: "\u4E8C\u5909\u6570\u3078\u306E\u5358\u4F4D\u5897\u52A0\u5272\u5F53\u306B\
      \u3088\u308B\u6642\u7CFB\u5217\u306E\u4E0B\u9650\u5236\u7D04\u5145\u8DB3\u6570\
      \u6700\u5927\u5316"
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
    \ daily/algorithm/DominatedOrBlockEraseCost.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/DominatedOrBlockEraseCost.hpp\"\n#include \"daily/algorithm/EvenPositionReversalGain.hpp\"\
    \n#include \"daily/algorithm/ProductEqualsPairedSumCount.hpp\"\n#include \"daily/algorithm/ForcedStopSellerRemoval.hpp\"\
    \n#include \"daily/algorithm/PrefixQuestUnlockRewards.hpp\"\n#include \"daily/algorithm/FirstCandidateVoteTransfer.hpp\"\
    \n#include \"daily/algorithm/SequentialAttributeChecks.hpp\"\n#include \"daily/algorithm/ExteriorSeatArrivalMaximum.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ P = std::pair<int, int>;\nusing I = std::int64_t;\nint main() {\n  std::mt19937\
    \ g(320147);\n  int checks = 0;\n  for (int t = 0; t < 420; ++t) {\n    int n\
    \ = g() % 8, k = 1 + g() % 5, c = g() % 10, s = g() % 10, inf = 1000;\n    V a(n);\n\
    \    std::iota(a.begin(), a.end(), -3);\n    std::shuffle(a.begin(), a.end(),\
    \ g);\n    V dist(1 << n, inf);\n    dist.back() = 0;\n    for (int mask = (1\
    \ << n) - 1; mask >= 0; --mask) {\n      V seq;\n      for (int j = 0; j < n;\
    \ ++j) {\n        if (mask >> j & 1) {\n          seq.push_back(j);\n        }\n\
    \      }\n      for (int i = 0; i < (int)seq.size(); ++i) {\n        int v = seq[i];\n\
    \        if ((i && a[seq[i - 1]] > a[v]) || (i + 1 < (int)seq.size() && a[seq[i\
    \ + 1]] > a[v])) {\n          int nx = mask ^ (1 << v);\n          dist[nx] =\
    \ std::min(dist[nx], dist[mask] + s);\n        }\n        if (i + k <= (int)seq.size())\
    \ {\n          int nx = mask;\n          for (int r = i; r < i + k; ++r) {\n \
    \           nx ^= 1 << seq[r];\n          }\n          dist[nx] = std::min(dist[nx],\
    \ dist[mask] + c);\n        }\n      }\n    }\n    for (int mask = 0; mask < (1\
    \ << n); ++mask) {\n      V b;\n      for (int j = 0; j < n; ++j) {\n        if\
    \ (mask >> j & 1) {\n          b.push_back(a[j]);\n        }\n      }\n      auto\
    \ z = dominated_or_block_erase_cost(a, b, k, c, s);\n      assert(bool(z) == (dist[mask]\
    \ < inf));\n      if (z) {\n        assert(*z == dist[mask]);\n      }\n     \
    \ ++checks;\n    }\n  }\n  for (int t = 0; t < 1000; ++t) {\n    int n = g() %\
    \ 14;\n    V a(n);\n    for (int &i : a) {\n      i = int(g() % 12) - 6;\n   \
    \ }\n    auto sum = [](const V &v) {\n      I r = 0;\n      for (int i = 0; i\
    \ < (int)v.size(); i += 2) {\n        r += v[i];\n      }\n      return r;\n \
    \   };\n    I best = sum(a);\n    for (int i = 0; i < n; ++i) {\n      for (int\
    \ j = i + 1; j <= n; ++j) {\n        V v = a;\n        std::reverse(v.begin()\
    \ + i, v.begin() + j);\n        best = std::max(best, sum(v));\n      }\n    }\n\
    \    auto q = even_position_reversal_gain(a);\n    assert(q.l >= 0 && q.l <= q.r\
    \ && q.r <= n);\n    std::reverse(a.begin() + q.l, a.begin() + q.r);\n    assert(q.sum\
    \ == best && sum(a) == best);\n    ++checks;\n  }\n  for (int t = 0; t < 1200;\
    \ ++t) {\n    int n = 1 + g() % 45;\n    std::vector<P> a(n);\n    for (auto &[x,\
    \ b] : a) {\n      x = 1 + g() % (2 * n);\n      b = 1 + g() % n;\n    }\n   \
    \ if (t % 7 == 0) {\n      a[0].first = INT32_MAX;\n    }\n    I count = 0;\n\
    \    for (int i = 0; i < n; ++i) {\n      for (int j = 0; j < i; ++j) {\n    \
    \    if (I(a[i].first) * a[j].first == a[i].second + a[j].second) {\n        \
    \  ++count;\n        }\n      }\n    }\n    assert(product_equals_paired_sum_count(a)\
    \ == count);\n    ++checks;\n  }\n  for (int t = 0; t < 830; ++t) {\n    int n\
    \ = 1 + g() % 25, d = 1 + g() % 28;\n    V a;\n    for (int i = 1; i <= n; ++i)\
    \ {\n      if (g() % 4 == 0) {\n        a.push_back(i);\n      }\n    }\n    if\
    \ (a.empty()) {\n      a.push_back(1 + g() % n);\n    }\n    int best = 100;\n\
    \    V ids;\n    for (int skip = 0; skip < (int)a.size(); ++skip) {\n      std::set<int>\
    \ shops(a.begin(), a.end());\n      shops.erase(a[skip]);\n      int last = 1,\
    \ c = 1;\n      for (int j = 2; j <= n; ++j) {\n        if (shops.count(j) ||\
    \ j - last >= d) {\n          ++c;\n          last = j;\n        }\n      }\n\
    \      if (c < best) {\n        best = c;\n        ids.clear();\n      }\n   \
    \   if (c == best) {\n        ids.push_back(skip);\n      }\n    }\n    auto q\
    \ = forced_stop_seller_removal(n, d, a);\n    assert(q.stops == best && q.sellers\
    \ == ids);\n    ++checks;\n  }\n  for (int t = 0; t < 420; ++t) {\n    int n =\
    \ g() % 6, K = g() % 7;\n    std::vector<P> a(n);\n    for (auto &[x, y] : a)\
    \ {\n      x = g() % 8;\n      y = g() % 9;\n    }\n    auto dfs = [&](auto &&self,\
    \ int got, int rem) -> int {\n      int b = 0;\n      if (rem) {\n        if (got\
    \ < n) {\n          b = a[got].first + self(self, got + 1, rem - 1);\n       \
    \ }\n        for (int j = 0; j < got; ++j) {\n          b = std::max(b, a[j].second\
    \ + self(self, got, rem - 1));\n        }\n      }\n      return b;\n    };\n\
    \    auto p = prefix_quest_unlock_rewards(a, K);\n    assert(p.first_count >=\
    \ 0 && p.first_count <= n && p.first_count + p.repeat_count <= K);\n    I score\
    \ = 0;\n    for (int j = 0; j < p.first_count; ++j) {\n      score += a[j].first;\n\
    \    }\n    if (p.repeat_count) {\n      assert(p.repeat_index >= 0 && p.repeat_index\
    \ < p.first_count);\n      score += I(p.repeat_count) * a[p.repeat_index].second;\n\
    \    }\n    assert(score == p.score && p.score == dfs(dfs, 0, K));\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 650; ++t) {\n    int n = 1 + g() % 9, c = g() % 8;\n\
    \    V a(n), ans(n, n);\n    for (int &i : a) {\n      i = g() % 9;\n    }\n \
    \   for (int m = 1; m < (1 << n); ++m) {\n      int z = c, first = 0, keep = 0;\n\
    \      while (!(m >> first & 1)) {\n        ++first;\n      }\n      for (int\
    \ i = 0; i < n; ++i) {\n        if (m >> i & 1) {\n          ++keep;\n       \
    \ } else {\n          z += a[i];\n        }\n      }\n      int winner = first,\
    \ best = z + a[first];\n      for (int i = first + 1; i < n; ++i) {\n        if\
    \ ((m >> i & 1) && a[i] > best) {\n          winner = i;\n          best = a[i];\n\
    \        }\n      }\n      ans[winner] = std::min(ans[winner], n - keep);\n  \
    \  }\n    assert(first_candidate_vote_transfer(a, c) == ans);\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 950; ++t) {\n    int n = g() % 18;\n    V a(n);\n\
    \    for (int &i : a) {\n      i = (int)(g() % 7) - 3;\n    }\n    int m = int(std::count(a.begin(),\
    \ a.end(), 0));\n    int best = 0;\n    for (int s = 0; s < (1 << m); ++s) {\n\
    \      int ai = 0, bi = 0, k = 0, z = 0;\n      for (int x : a) {\n        if\
    \ (!x) {\n          if (s >> k & 1) {\n            ++ai;\n          } else {\n\
    \            ++bi;\n          }\n          ++k;\n        } else if (x > 0 && ai\
    \ >= x) {\n          ++z;\n        } else if (x < 0 && bi >= -x) {\n         \
    \ ++z;\n        }\n      }\n      best = std::max(best, z);\n    }\n    assert(sequential_attribute_checks(a)\
    \ == best);\n    ++checks;\n  }\n  assert(sequential_attribute_checks({INT32_MIN,\
    \ 0, INT32_MAX}) == 0);\n  for (int t = 0; t < 460; ++t) {\n    int m = 1 + g()\
    \ % 7, n = g() % 8;\n    V a(n);\n    for (int &x : a) {\n      int k = g() %\
    \ (m + 2);\n      x = k < m ? k + 1 : k == m ? -1 : -2;\n    }\n    int best =\
    \ 0;\n    std::sort(a.begin(), a.end());\n    do {\n      std::set<int> s;\n \
    \     for (int x : a) {\n        int v = x > 0     ? x\n                : x ==\
    \ -1 ? (s.empty() ? m : *s.begin() - 1)\n                          : (s.empty()\
    \ ? 1 : *s.rbegin() + 1);\n        if (v >= 1 && v <= m) {\n          s.insert(v);\n\
    \        }\n      }\n      best = std::max(best, (int)s.size());\n    } while\
    \ (std::next_permutation(a.begin(), a.end()));\n    assert(exterior_seat_arrival_maximum(m,\
    \ a) == best);\n    ++checks;\n  }\n  std::cout << checks << \" independent checks\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/DominatedOrBlockEraseCost.hpp
  - daily/algorithm/EvenPositionReversalGain.hpp
  - daily/algorithm/ProductEqualsPairedSumCount.hpp
  - daily/algorithm/ForcedStopSellerRemoval.hpp
  - daily/algorithm/PrefixQuestUnlockRewards.hpp
  - daily/algorithm/FirstCandidateVoteTransfer.hpp
  - daily/algorithm/SequentialAttributeChecks.hpp
  - daily/algorithm/ExteriorSeatArrivalMaximum.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_32.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_32.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_32.cpp
- /library/tests/sequence_transforms/range2_32.cpp.html
title: tests/sequence_transforms/range2_32.cpp
---
