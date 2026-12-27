---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdaptiveAttemptBudget.hpp
    title: "\u7D50\u679C\u3092\u898B\u3066\u6B21\u306E\u6311\u6226\u3092\u9078\u3076\
      \u3068\u304D\u306E\u6700\u5927\u671F\u5F85\u5F97\u70B9\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AdjacentColorRepeatDistribution.hpp
    title: "\u540C\u8272\u306E\u96A3\u63A5\u5BFE\u306E\u500B\u6570\u5225\u306B\u5217\
      \u306E\u5857\u308A\u5206\u3051\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AsymmetricSlopeLowering.hpp
    title: "\u5404\u8FBA\u306E\u4E0A\u308A\u5E45\u30FB\u4E0B\u308A\u5E45\u306E\u5236\
      \u9650\u306B\u5408\u308F\u305B\u3066\u9AD8\u3055\u3092\u524A\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedPickResidueMaxima.hpp
    title: "\u3061\u3087\u3046\u3069 K \u9805\u3092\u9078\u3093\u3060\u548C\u306E\u6700\
      \u5927\u5024\u3092\u5270\u4F59\u5225\u306B\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntervalStepWalkCounts.hpp
    title: "\u6B69\u5E45\u306E\u96C6\u5408\u3092\u533A\u9593\u3067\u6307\u5B9A\u3057\
      \u3066\u5404\u4F4D\u7F6E\u3078\u306E\u7D4C\u8DEF\u6570\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MatchingHeightPairs.hpp
    title: "\u4E0A\u4E0B\u306E\u9AD8\u3055\u3092\u524A\u3063\u3066\u5408\u8A08\u3092\
      \u305D\u308D\u3048\u3001\u4E0A\u5217\u306E\u50BE\u304D\u3082\u6291\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NeighborDistinctFaceChoices.hpp
    title: "\u4E21\u9762\u30AB\u30FC\u30C9\u306E\u96A3\u540C\u58EB\u304C\u7570\u306A\
      \u308B\u5411\u304D\u306E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicModularRiseIndex.hpp
    title: "\u5468\u671F\u5897\u5206\u3067\u5270\u4F59\u304C\u5897\u3048\u308B\u30B9\
      \u30C6\u30C3\u30D7\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedPrefixWalkEnvelope.hpp
    title: "\u5404\u63A5\u982D\u8F9E\u3092\u9806\u306B\u305F\u3069\u308B\u6B69\u884C\
      \u306E\u6700\u5C0F\u30FB\u6700\u5927\u5EA7\u6A19\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/PeriodicModularRiseIndex.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/PeriodicModularRiseIndex.hpp\"\n#include \"daily/algorithm/MatchingHeightPairs.hpp\"\
    \n#include \"daily/algorithm/IntervalStepWalkCounts.hpp\"\n#include \"daily/algorithm/NeighborDistinctFaceChoices.hpp\"\
    \n#include \"daily/algorithm/RepeatedPrefixWalkEnvelope.hpp\"\n#include \"daily/algorithm/AdjacentColorRepeatDistribution.hpp\"\
    \n#include \"daily/algorithm/FixedPickResidueMaxima.hpp\"\n#include \"daily/algorithm/AdaptiveAttemptBudget.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    #include <cmath>\n#include <bit>\nusing namespace eez::daily;\nusing I = std::int64_t;\n\
    using V = std::vector<int>;\nusing A = std::array<int, 3>;\nint main() {\n  std::mt19937\
    \ g(375239);\n  int checks = 0, samples = 0;\n  for (int t = 0; t < 560; ++t)\
    \ {\n    int d = 1 + g() % 8, m = 1 + g() % 12;\n    V a(d);\n    for (int &z\
    \ : a) {\n      z = int(g() % 37) - 18;\n    }\n    PeriodicModularRiseIndex f(a,\
    \ m);\n    for (int x = -10; x <= 10; ++x) {\n      int rem = (x % m + m) % m,\
    \ cnt = 0;\n      for (int n = 1; n < 45; ++n) {\n        assert(f.count(n, x)\
    \ == cnt);\n        ++checks;\n        int nxt = ((rem + a[(n - 1) % d]) % m +\
    \ m) % m;\n        cnt += rem < nxt;\n        rem = nxt;\n      }\n    }\n  }\n\
    \  for (int t = 0; t < 1200; ++t) {\n    int n = 1 + g() % 6, x = g() % 5;\n \
    \   V u(n), d(n);\n    for (int j = 0; j < n; ++j) {\n      u[j] = g() % 5;\n\
    \      d[j] = g() % 5;\n    }\n    auto q = matching_height_pairs(u, d, x);\n\
    \    I best = -1, s = 0;\n    for (int i = 0; i < n; ++i) {\n      assert(0 <=\
    \ q.upper[i] && q.upper[i] <= u[i] && 0 <= q.lower[i] && q.lower[i] <= d[i] &&\n\
    \             q.upper[i] + q.lower[i] == q.height);\n      if (i) {\n        assert(std::abs(q.upper[i]\
    \ - q.upper[i - 1]) <= x);\n      }\n      s += u[i] + d[i];\n    }\n    auto\
    \ dfs = [&](auto &&self, int i, int last, int H) -> void {\n      if (i == n)\
    \ {\n        best = std::max<I>(best, H);\n        return;\n      }\n      for\
    \ (int v = 0; v <= u[i]; ++v) {\n        if (H - v >= 0 && H - v <= d[i] && (i\
    \ == 0 || std::abs(v - last) <= x)) {\n          self(self, i + 1, v, H);\n  \
    \      }\n      }\n    };\n    for (int H = 0; H <= 8; ++H) {\n      dfs(dfs,\
    \ 0, 0, H);\n    }\n    assert(q.height == best && q.removed == s - best * n);\n\
    \    ++checks;\n  }\n  for (int t = 0; t < 1300; ++t) {\n    int n = g() % 32,\
    \ m = 1 + g() % 20;\n    std::vector<std::pair<int, int>> a;\n    std::set<int>\
    \ legs;\n    for (int j = g() % 8; j; --j) {\n      int l = 1 + g() % 10, r =\
    \ l + g() % 4;\n      a.emplace_back(l, r);\n      for (int x = l; x <= r; ++x)\
    \ {\n        legs.insert(x);\n      }\n    }\n    V v(n);\n    if (n) {\n    \
    \  v[0] = 1 % m;\n    }\n    for (int i = 0; i < n; ++i) {\n      for (int z :\
    \ legs) {\n        if (i + z < n) {\n          v[i + z] = (v[i] + v[i + z]) %\
    \ m;\n        }\n      }\n    }\n    assert(interval_step_walk_counts(n, a, m)\
    \ == v);\n    ++checks;\n  }\n  for (int t = 0; t < 900; ++t) {\n    int n = g()\
    \ % 12, m = 1 + g() % 1000;\n    std::vector<std::array<int, 2>> a(n);\n    for\
    \ (auto &b : a) {\n      for (int &z : b) {\n        z = int(g() % 5) - 2;\n \
    \     }\n    }\n    int cnt = 0;\n    for (int mask = 0; mask < (1 << n); ++mask)\
    \ {\n      bool good = true;\n      for (int i = 1; i < n; ++i) {\n        if\
    \ (a[i][mask >> i & 1] == a[i - 1][(mask >> (i - 1)) & 1]) {\n          good =\
    \ false;\n        }\n      }\n      cnt += good;\n    }\n    assert(cnt % m ==\
    \ neighbor_distinct_face_choices(a, m));\n    ++checks;\n  }\n  for (int t = 0;\
    \ t < 900; ++t) {\n    int n = g() % 25;\n    V a(n);\n    for (int &v : a) {\n\
    \      v = int(g() % 31) - 15;\n    }\n    I pos = 0, lo = 0, hi = 0;\n    for\
    \ (int i = 0; i < n; ++i) {\n      for (int j = 0; j <= i; ++j) {\n        pos\
    \ += a[j];\n        lo = std::min(lo, pos);\n        hi = std::max(hi, pos);\n\
    \      }\n    }\n    auto q = repeated_prefix_walk_envelope(a);\n    assert(q.low\
    \ == lo && q.high == hi && q.final == pos);\n    ++checks;\n  }\n  for (int n\
    \ = 1; n <= 8; ++n) {\n    for (int c = 0; c <= 5; ++c) {\n      V hist(n);\n\
    \      auto run = [&](auto &&self, int i, int last, int k) -> void {\n       \
    \ if (i == n) {\n          ++hist[k];\n          return;\n        }\n        for\
    \ (int x = 0; x < c; ++x) {\n          self(self, i + 1, x, k + (x == last));\n\
    \        }\n      };\n      run(run, 0, -1, 0);\n      assert(hist == adjacent_color_repeat_distribution(n,\
    \ c));\n      ++checks;\n    }\n  }\n  for (int t = 0; t < 900; ++t) {\n    int\
    \ n = g() % 12, k = g() % (n + 1), d = 1 + g() % 9;\n    V a(n);\n    for (int\
    \ &v : a) {\n      v = int(g() % 19) - 9;\n    }\n    std::vector<std::optional<I>>\
    \ b(d);\n    for (unsigned s = 0; s < (1u << n); ++s) {\n      if (std::popcount(s)\
    \ == k) {\n        I sum = 0;\n        for (int i = 0; i < n; ++i) {\n       \
    \   if (s >> i & 1) {\n            sum += a[i];\n          }\n        }\n    \
    \    int r = int((sum % d + d) % d);\n        if (!b[r] || sum > *b[r]) {\n  \
    \        b[r] = sum;\n        }\n      }\n    }\n    assert(b == fixed_pick_residue_maxima(a,\
    \ k, d));\n    ++checks;\n  }\n  for (int t = 0; t < 220; ++t) {\n    int n =\
    \ g() % 3, B = g() % 6;\n    std::vector<A> a(n);\n    for (auto &u : a) {\n \
    \     u = {int(g() % 10), 1 + int(g() % 3), int(g() % 101)};\n    }\n    std::vector<bool>\
    \ seen(n);\n    auto dfs = [&](auto &&self, int cash) -> long double {\n     \
    \ long double best = 0;\n      for (int i = 0; i < n; ++i) {\n        if (!seen[i]\
    \ && cash >= a[i][1]) {\n          auto [v, c, p] = a[i];\n          auto fail\
    \ = self(self, cash - c);\n          seen[i] = true;\n          auto win = v +\
    \ self(self, cash - c);\n          seen[i] = false;\n          best = std::max(best,\
    \ fail + (win - fail) * p / 100);\n        }\n      }\n      return best;\n  \
    \  };\n    assert(std::abs(dfs(dfs, B) - adaptive_attempt_budget(a, B)) < 1e-12L);\n\
    \    ++checks;\n  }\n\n  assert(PeriodicModularRiseIndex({3, 1, 4}, 2).count(5,\
    \ 3) == 1);\n  ++samples;\n  assert(PeriodicModularRiseIndex({27, 18, 28, 18,\
    \ 28, 46, 1000000000}, 7).count(1000000000, 1) ==\n         224489796);\n  assert(PeriodicModularRiseIndex({27,\
    \ 18, 28, 18, 28, 46, 1000000000}, 10).count(1000000000, 2) ==\n         214285714);\n\
    \  assert(PeriodicModularRiseIndex({27, 18, 28, 18, 28, 46, 1000000000}, 12).count(1000000000,\
    \ 3) ==\n         559523809);\n  ++samples;\n  assert(matching_height_pairs({3,\
    \ 4, 5, 2}, {1, 1, 9, 6}, 3).removed == 15LL);\n  ++samples;\n  assert(matching_height_pairs({3,\
    \ 3, 3, 3}, {3, 3, 3, 3}, 1000000000).removed == 0LL);\n  ++samples;\n  assert(matching_height_pairs({1000000000,\
    \ 1000000000, 1000000000, 1},\n                               {1000000000, 1000000000,\
    \ 1000000000, 1}, 1)\n             .removed == 5999999994LL);\n  ++samples;\n\
    \  assert(matching_height_pairs(\n             {748, 586, 972, 432, 408, 138,\
    \ 656, 632, 984, 404, 155, 832, 353, 387, 567},\n             {169, 329, 529,\
    \ 519, 587, 249, 114, 299, 755, 772, 506, 854, 465, 374, 385}, 128)\n        \
    \     .removed == 9460LL);\n  ++samples;\n  assert(interval_step_walk_counts(5,\
    \ {{1, 1}, {3, 4}}).back() == 4);\n  ++samples;\n  assert(interval_step_walk_counts(5,\
    \ {{3, 3}, {5, 5}}).back() == 0);\n  ++samples;\n  assert(interval_step_walk_counts(5,\
    \ {{1, 2}}).back() == 5);\n  ++samples;\n  assert(interval_step_walk_counts(60,\
    \ {{5, 8}, {1, 3}, {10, 15}}).back() == 221823067);\n  ++samples;\n  assert(neighbor_distinct_face_choices({{1,\
    \ 2}, {4, 2}, {3, 4}}) == 4);\n  ++samples;\n  assert(neighbor_distinct_face_choices({{1,\
    \ 5}, {2, 6}, {3, 7}, {4, 8}}) == 16);\n  ++samples;\n  assert(neighbor_distinct_face_choices({{877914575,\
    \ 602436426},\n                                         {861648772, 623690081},\n\
    \                                         {476190629, 262703497},\n          \
    \                               {971407775, 628894325},\n                    \
    \                     {822804784, 450968417},\n                              \
    \           {161735902, 822804784},\n                                        \
    \ {161735902, 822804784},\n                                         {822804784,\
    \ 161735902}}) == 48);\n  ++samples;\n  assert(repeated_prefix_walk_envelope({2,\
    \ -1, -2}).high == 5);\n  ++samples;\n  assert(repeated_prefix_walk_envelope({-2,\
    \ 1, 3, -1, -1}).high == 2);\n  ++samples;\n  assert(repeated_prefix_walk_envelope({-1000,\
    \ -1000, -1000, -1000, -1000}).high == 0);\n  ++samples;\n  assert(fixed_pick_residue_maxima({1,\
    \ 2, 3, 4}, 2, 2)[0].value_or(-1) == 6);\n  ++samples;\n  assert(fixed_pick_residue_maxima({1,\
    \ 3, 5}, 1, 2)[0].value_or(-1) == -1);\n  ++samples;\n  assert(std::abs(adaptive_attempt_budget({{100,\
    \ 1, 50}, {200, 1, 20}, {1000, 1, 1}}, 2) - 95.0L) <\n         1e-8L);\n  ++samples;\n\
    \  assert(std::abs(adaptive_attempt_budget({{100, 3, 50}, {100, 2, 50}}, 7) -\
    \ 125.0L) < 1e-8L);\n  ++samples;\n  assert(std::abs(adaptive_attempt_budget(\n\
    \                      {{500, 9, 57}, {300, 4, 8}, {300, 3, 32}, {300, 7, 99},\
    \ {100, 8, 69}}, 32) -\n                  953.976967020096L) < 1e-8L);\n  ++samples;\n\
    \  assert(std::abs(adaptive_attempt_budget({{100, 1, 100},\n                 \
    \                          {200, 2, 90},\n                                   \
    \        {300, 3, 80},\n                                           {400, 4, 60},\n\
    \                                           {450, 5, 50},\n                  \
    \                         {525, 6, 30},\n                                    \
    \       {650, 7, 1}},\n                                          78) -\n     \
    \             1976.2441416041121021L) < 1e-8L);\n  ++samples;\n  {\n    auto a\
    \ = adjacent_color_repeat_distribution(3, 2);\n    I v = 0;\n    for (int j =\
    \ 0; j <= 1; ++j) {\n      v = (v + a[j]) % 998244353;\n    }\n    assert(v ==\
    \ 6);\n  }\n  ++samples;\n  {\n    auto a = adjacent_color_repeat_distribution(100,\
    \ 100);\n    I v = 0;\n    for (int j = 0; j <= 0; ++j) {\n      v = (v + a[j])\
    \ % 998244353;\n    }\n    assert(v == 73074801);\n  }\n  ++samples;\n  {\n  \
    \  auto a = adjacent_color_repeat_distribution(60522, 114575);\n    I v = 0;\n\
    \    for (int j = 0; j <= 7559; ++j) {\n      v = (v + a[j]) % 998244353;\n  \
    \  }\n    assert(v == 479519525);\n  }\n  ++samples;\n  std::cout << checks <<\
    \ \" independent checks and \" << samples << \" AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PeriodicModularRiseIndex.hpp
  - daily/algorithm/MatchingHeightPairs.hpp
  - daily/algorithm/AsymmetricSlopeLowering.hpp
  - daily/algorithm/IntervalStepWalkCounts.hpp
  - daily/algorithm/NeighborDistinctFaceChoices.hpp
  - daily/algorithm/RepeatedPrefixWalkEnvelope.hpp
  - daily/algorithm/AdjacentColorRepeatDistribution.hpp
  - daily/algorithm/FixedPickResidueMaxima.hpp
  - daily/algorithm/AdaptiveAttemptBudget.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_37.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_37.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_37.cpp
- /library/tests/sequence_transforms/range2_37.cpp.html
title: tests/sequence_transforms/range2_37.cpp
---
