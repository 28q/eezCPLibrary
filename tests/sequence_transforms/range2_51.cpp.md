---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdditiveReservationPricing.hpp
    title: "\u5546\u54C1\u4FA1\u5024\u3092\u4E00\u5F8B\u52A0\u3048\u305F\u8CFC\u5165\
      \u4E0A\u9650\u304B\u3089\u58F2\u4E0A\u6700\u5927\u4FA1\u683C\u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneIncrementWindowEnds.hpp
    title: "\u52A0\u7B97\u4E88\u7B97\u5185\u3067\u975E\u6E1B\u5C11\u306B\u3067\u304D\
      \u308B\u9023\u7D9A\u533A\u9593\u306E\u7D42\u7AEF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NestedRootChoiceCounts.hpp
    title: "\u76F4\u524D\u5024\u306E\u5E73\u65B9\u6839\u4EE5\u4E0B\u3092\u9078\u3073\
      \u7D9A\u3051\u308B\u5217\u306E\u500B\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PairedRowLexicographicSubsequence.hpp
    title: "\u540C\u3058\u6DFB\u5B57\u3067\u5207\u308A\u51FA\u3057\u305F\u4E0A\u4E0B\
      \u4E8C\u5217\u3092\u9023\u7D50\u3057\u3066\u8F9E\u66F8\u9806\u6700\u5C0F\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedSequenceInversionCounts.hpp
    title: "\u540C\u3058\u5217\u3092\u6307\u5B9A\u56DE\u6570\u3060\u3051\u9023\u7D50\
      \u3057\u305F\u8EE2\u5012\u6570\u3092\u8A08\u7B97\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SavedPageStack.hpp
    title: "\u30B9\u30BF\u30C3\u30AF\u3092\u30DA\u30FC\u30B8\u5225\u306B\u4FDD\u5B58\
      \u30FB\u5FA9\u5E30\u3057\u3066\u672B\u5C3E\u5024\u3092\u53C2\u7167\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoFrontDeckOptimalPlay.hpp
    title: "\u4E8C\u5C71\u306E\u5148\u982D\u3092\u4EA4\u4E92\u306B\u53D6\u308B\u30B2\
      \u30FC\u30E0\u306E\u5F97\u70B9\u3068\u624B\u9806\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/MonotoneIncrementWindowEnds.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/MonotoneIncrementWindowEnds.hpp\"\n#include \"\
    daily/algorithm/NestedRootChoiceCounts.hpp\"\n#include \"daily/algorithm/TwoFrontDeckOptimalPlay.hpp\"\
    \n#include \"daily/algorithm/PairedRowLexicographicSubsequence.hpp\"\n#include\
    \ \"daily/algorithm/RepeatedSequenceInversionCounts.hpp\"\n#include \"daily/algorithm/SavedPageStack.hpp\"\
    \n#include \"daily/algorithm/AdditiveReservationPricing.hpp\"\n#include <cassert>\n\
    #include <cmath>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ U = std::uint64_t;\nusing I = std::int64_t;\nint main() {\n  std::mt19937 g(511852);\n\
    \  int checks = 0, samples = 0;\n  for (int it = 0; it < 1800; it++) {\n    int\
    \ n = 1 + g() % 12;\n    V a(n), b(n);\n    for (int &x : a) {\n      x = int(g()\
    \ % 7) - 3;\n    }\n    for (int &x : b) {\n      x = int(g() % 7) - 3;\n    }\n\
    \    int budget = g() % 12;\n    auto ends = monotone_increment_window_ends(a,\
    \ budget);\n    for (int l = 0; l < n; l++) {\n      int best = l;\n      for\
    \ (int r = l + 1; r <= n; r++) {\n        int v = a[l], cost = 0;\n        for\
    \ (int j = l; j < r; j++) {\n          v = std::max(v, a[j]);\n          cost\
    \ += v - a[j];\n        }\n        if (cost <= budget) {\n          best = r;\n\
    \        }\n      }\n      assert(ends[l] == best);\n      ++checks;\n    }\n\
    \    V best;\n    for (int mask = 1; mask < (1 << n); mask++) {\n      V t;\n\
    \      for (int j = 0; j < n; j++) {\n        if (mask >> j & 1) {\n         \
    \ t.push_back(a[j]);\n        }\n      }\n      for (int j = 0; j < n; j++) {\n\
    \        if (mask >> j & 1) {\n          t.push_back(b[j]);\n        }\n     \
    \ }\n      if (best.empty() || t < best) {\n        best = std::move(t);\n   \
    \   }\n    }\n    auto p = paired_row_lexicographic_subsequence(a, b);\n    V\
    \ witness;\n    for (int i : p.indices) {\n      witness.push_back(a[i]);\n  \
    \  }\n    for (int i : p.indices) {\n      witness.push_back(b[i]);\n    }\n \
    \   assert(std::is_sorted(p.indices.begin(), p.indices.end()) &&\n           std::adjacent_find(p.indices.begin(),\
    \ p.indices.end()) == p.indices.end() &&\n           witness == best && p.sequence\
    \ == best);\n    ++checks;\n    RepeatedSequenceInversionCounts inv(a);\n    int\
    \ k = g() % 7;\n    V all;\n    for (int i = 0; i < k; i++) {\n      all.insert(all.end(),\
    \ a.begin(), a.end());\n    }\n    int v = 0;\n    for (int j = 0; j < int(all.size());\
    \ j++) {\n      for (int i = 0; i < j; i++) {\n        v += all[i] > all[j];\n\
    \      }\n    }\n    assert(inv.count(k) == v);\n    ++checks;\n    V base = a;\n\
    \    for (int &x : base) {\n      x = std::abs(x) * 2;\n    }\n    AdditiveReservationPricing\
    \ shop(base);\n    for (int item = 0; item <= 9; item++) {\n      int mx = 0;\n\
    \      for (int price = 0; price < 20; price++) {\n        int sold =\n      \
    \      int(std::count_if(base.begin(), base.end(), [&](int x) { return x + item\
    \ >= price; }));\n        mx = std::max(mx, price * sold);\n      }\n      auto\
    \ q = shop.offer(item);\n      assert(q.revenue == mx && q.price * q.buyers ==\
    \ mx &&\n             q.buyers == std::count_if(base.begin(), base.end(),\n  \
    \                                     [&](int x) { return I(x) + item >= q.price;\
    \ }));\n      ++checks;\n    }\n  }\n  NestedRootChoiceCounts root(20000);\n \
    \ std::vector<U> ways(20001);\n  ways[1] = 1;\n  for (int x = 1; x <= 20000; x++)\
    \ {\n    if (x > 1) {\n      for (int j = 1; j * j <= x; j++) {\n        ways[x]\
    \ += ways[j];\n      }\n    }\n    assert(root.count(x) == ways[x]);\n    ++checks;\n\
    \  }\n  for (int it = 0; it < 620; it++) {\n    V a(g() % 6), b(g() % 6);\n  \
    \  for (int &x : a) {\n      x = int(g() % 15) - 7;\n    }\n    for (int &x :\
    \ b) {\n      x = int(g() % 15) - 7;\n    }\n    auto game = [&](auto &&self,\
    \ int i, int j) -> I {\n      if (i == int(a.size()) && j == int(b.size())) {\n\
    \        return 0;\n      }\n      I v = -10000;\n      if (i < int(a.size()))\
    \ {\n        v = std::max(v, I(a[i]) - self(self, i + 1, j));\n      }\n     \
    \ if (j < int(b.size())) {\n        v = std::max(v, I(b[j]) - self(self, i, j\
    \ + 1));\n      }\n      return v;\n    };\n    auto q = two_front_deck_optimal_play(a,\
    \ b);\n    assert(q.first - q.second == game(game, 0, 0));\n    int i = 0, j =\
    \ 0;\n    I s[2] = {};\n    for (int r = 0; r < int(q.decks.size()); r++) {\n\
    \      assert(q.decks[r] == 0 || q.decks[r] == 1);\n      s[r % 2] += q.decks[r]\
    \ == 0 ? a.at(i++) : b.at(j++);\n    }\n    assert(i == int(a.size()) && j ==\
    \ int(b.size()) && s[0] == q.first && s[1] == q.second);\n    ++checks;\n  }\n\
    \  for (int t = 0; t < 100; t++) {\n    SavedPageStack q;\n    V v;\n    std::map<int,\
    \ V> pages;\n    for (int i = 0; i < 250; i++) {\n      int c = g() % 4, x = int(g()\
    \ % 20) - 10;\n      switch (c) {\n      case 0:\n        q.append(x);\n     \
    \   v.push_back(x);\n        break;\n      case 1:\n        q.pop();\n       \
    \ if (!v.empty()) {\n          v.pop_back();\n        }\n        break;\n    \
    \  case 2:\n        q.save(x);\n        pages[x] = v;\n        break;\n      default:\n\
    \        q.load(x);\n        v = pages[x];\n      }\n      assert(q.values() ==\
    \ v &&\n             q.top() == (v.empty() ? std::optional<int>{} : std::optional<int>(v.back())));\n\
    \      ++checks;\n    }\n  }\n  auto c = [](V a, int k) {\n    auto b = monotone_increment_window_ends(a,\
    \ k);\n    int v = 0;\n    for (int i = 0; i < int(a.size()); i++) {\n      v\
    \ += b[i] - i;\n    }\n    return v;\n  };\n  assert(c({6, 3, 1, 2, 4, 4}, 7)\
    \ == 17 && c({6, 3, 1, 3, 6}, 4) == 12);\n  samples += 2;\n  {\n    NestedRootChoiceCounts\
    \ q(1000000000000000000ULL);\n    assert(q.count(16ULL) == 5ULL);\n    assert(q.count(1ULL)\
    \ == 1ULL);\n    assert(q.count(123456789012ULL) == 4555793983ULL);\n    assert(q.count(1000000000000000000ULL)\
    \ == 23561347048791096ULL);\n    ++samples;\n  }\n  {\n    assert(paired_row_lexicographic_subsequence({2,\
    \ 1, 3}, {1, 2, 2}).sequence == V({1, 2}));\n    ++samples;\n  }\n  {\n    assert(paired_row_lexicographic_subsequence({38,\
    \ 38, 80, 62, 62, 67, 38, 78, 74, 52},\n                                     \
    \           {53, 77, 59, 83, 74, 63, 80, 61, 68, 55})\n               .sequence\
    \ == V({38, 38, 38, 52, 53, 77, 80, 55}));\n    ++samples;\n  }\n  {\n    assert(paired_row_lexicographic_subsequence({52,\
    \ 73, 49, 63, 55, 74, 35, 68, 22, 22, 74, 50},\n                             \
    \                   {71, 60, 52, 62, 65, 54, 70, 59, 65, 54, 60, 52})\n      \
    \         .sequence == V({22, 22, 50, 65, 54, 52}));\n    ++samples;\n  }\n  {\n\
    \    assert(RepeatedSequenceInversionCounts({2, 1}).count(2ULL) == 3);\n    ++samples;\n\
    \  }\n  {\n    assert(RepeatedSequenceInversionCounts({1, 1, 1}).count(5ULL) ==\
    \ 0);\n    ++samples;\n  }\n  {\n    assert(RepeatedSequenceInversionCounts({10,\
    \ 9, 8, 7, 5, 6, 3, 4, 2, 1}).count(998244353ULL) ==\n           185297239);\n\
    \    ++samples;\n  }\n  {\n    SavedPageStack z;\n    V got;\n    z.append(3);\n\
    \    got.push_back(z.top().value_or(-1));\n    z.save(1);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.append(4);\n    got.push_back(z.top().value_or(-1));\n    z.save(2);\n\
    \    got.push_back(z.top().value_or(-1));\n    z.load(1);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.pop();\n    got.push_back(z.top().value_or(-1));\n    z.pop();\n    got.push_back(z.top().value_or(-1));\n\
    \    z.load(2);\n    got.push_back(z.top().value_or(-1));\n    z.save(1);\n  \
    \  got.push_back(z.top().value_or(-1));\n    z.load(3);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.load(1);\n    got.push_back(z.top().value_or(-1));\n    assert(got == V({3,\
    \ 3, 4, 4, 3, -1, -1, 4, 4, -1, 4}));\n    ++samples;\n  }\n  {\n    SavedPageStack\
    \ z;\n    V got;\n    z.append(4);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.append(3);\n    got.push_back(z.top().value_or(-1));\n    z.pop();\n  \
    \  got.push_back(z.top().value_or(-1));\n    z.append(10);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.load(7);\n    got.push_back(z.top().value_or(-1));\n    z.save(5);\n  \
    \  got.push_back(z.top().value_or(-1));\n    z.save(5);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.append(4);\n    got.push_back(z.top().value_or(-1));\n    z.append(4);\n\
    \    got.push_back(z.top().value_or(-1));\n    z.append(5);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.save(5);\n    got.push_back(z.top().value_or(-1));\n    z.append(2);\n\
    \    got.push_back(z.top().value_or(-1));\n    z.pop();\n    got.push_back(z.top().value_or(-1));\n\
    \    z.append(1);\n    got.push_back(z.top().value_or(-1));\n    z.save(5);\n\
    \    got.push_back(z.top().value_or(-1));\n    z.append(7);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.append(8);\n    got.push_back(z.top().value_or(-1));\n    z.pop();\n  \
    \  got.push_back(z.top().value_or(-1));\n    z.append(4);\n    got.push_back(z.top().value_or(-1));\n\
    \    z.pop();\n    got.push_back(z.top().value_or(-1));\n    z.load(5);\n    got.push_back(z.top().value_or(-1));\n\
    \    assert(got == V({4, 3, 4, 10, -1, -1, -1, 4, 4, 5, 5, 2, 5, 1, 1, 7, 8, 7,\
    \ 4, 7, 1}));\n    ++samples;\n  }\n  {\n    AdditiveReservationPricing shelf({100,\
    \ 200, 300, 400, 500});\n    assert(shelf.offer(120).revenue == 1280LL);\n   \
    \ assert(shelf.offer(370).revenue == 2350LL);\n    assert(shelf.offer(470).revenue\
    \ == 2850LL);\n    assert(shelf.offer(80).revenue == 1140LL);\n    ++samples;\n\
    \  }\n  {\n    AdditiveReservationPricing shelf({0, 2, 10, 2});\n    assert(shelf.offer(13).revenue\
    \ == 52LL);\n    assert(shelf.offer(13).revenue == 52LL);\n    assert(shelf.offer(0).revenue\
    \ == 10LL);\n    assert(shelf.offer(4).revenue == 18LL);\n    ++samples;\n  }\n\
    \  {\n    AdditiveReservationPricing shelf({16, 592, 222, 983, 729, 338, 747,\
    \ 61, 451, 815, 838, 281});\n    assert(shelf.offer(406).revenue == 6280LL);\n\
    \    assert(shelf.offer(319).revenue == 5466LL);\n    assert(shelf.offer(305).revenue\
    \ == 5382LL);\n    assert(shelf.offer(519).revenue == 7410LL);\n    assert(shelf.offer(317).revenue\
    \ == 5454LL);\n    assert(shelf.offer(590).revenue == 8120LL);\n    assert(shelf.offer(507).revenue\
    \ == 7290LL);\n    assert(shelf.offer(946).revenue == 11680LL);\n    assert(shelf.offer(365).revenue\
    \ == 5870LL);\n    assert(shelf.offer(5).revenue == 3670LL);\n    assert(shelf.offer(673).revenue\
    \ == 8950LL);\n    assert(shelf.offer(478).revenue == 7000LL);\n    assert(shelf.offer(340).revenue\
    \ == 5620LL);\n    assert(shelf.offer(176).revenue == 4608LL);\n    assert(shelf.offer(2).revenue\
    \ == 3655LL);\n    ++samples;\n  }\n  {\n    AdditiveReservationPricing shelf({1000000000,\
    \ 1000000000, 1000000000, 1000000000, 1000000000});\n    assert(shelf.offer(1000000000).revenue\
    \ == 10000000000LL);\n    assert(shelf.offer(1000000000).revenue == 10000000000LL);\n\
    \    assert(shelf.offer(1000000000).revenue == 10000000000LL);\n    assert(shelf.offer(1000000000).revenue\
    \ == 10000000000LL);\n    assert(shelf.offer(1000000000).revenue == 10000000000LL);\n\
    \    ++samples;\n  }\n  std::cout << checks << \" independent comparisons and\
    \ \" << samples << \" official fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/MonotoneIncrementWindowEnds.hpp
  - daily/algorithm/NestedRootChoiceCounts.hpp
  - daily/algorithm/TwoFrontDeckOptimalPlay.hpp
  - daily/algorithm/PairedRowLexicographicSubsequence.hpp
  - daily/algorithm/RepeatedSequenceInversionCounts.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/algorithm/SavedPageStack.hpp
  - daily/algorithm/AdditiveReservationPricing.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_51.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_51.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_51.cpp
- /library/tests/sequence_transforms/range2_51.cpp.html
title: tests/sequence_transforms/range2_51.cpp
---
