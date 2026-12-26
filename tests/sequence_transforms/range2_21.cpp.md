---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DecreasingLengthRisingSumChain.hpp
    title: "\u9577\u3055\u304C\u4E00\u3064\u305A\u3064\u6E1B\u308A\u548C\u304C\u5897\
      \u3048\u308B\u975E\u4EA4\u5DEE\u533A\u9593\u3092\u6700\u3082\u591A\u304F\u9078\
      \u3076"
  - icon: ':warning:'
    path: daily/algorithm/DisjointNonnegativeRetention.hpp
    title: "\u548C\u304C\u975E\u8CA0\u306E\u533A\u9593\u3060\u3051\u3092\u6B8B\u3057\
      \u3066\u4FDD\u6301\u70B9\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HeapNeighborSequenceFill.hpp
    title: "\u96A3\u304C\u4E8C\u5206\u30D2\u30FC\u30D7\u306E\u89AA\u5B50\u306B\u306A\
      \u308B\u3088\u3046\u306B\u6574\u6570\u5217\u306E\u7A74\u3092\u57CB\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/QuotientGrowthTargetPrizes.hpp
    title: "\u81EA\u5206\u306E\u5546\u3092\u8DB3\u3059\u70B9\u66F4\u65B0\u3067\u6307\
      \u5B9A\u5024\u306E\u7372\u5F97\u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RangeMinCollapseOutcomes.hpp
    title: "\u533A\u9593\u3092\u6700\u5C0F\u5024\u4E00\u500B\u3078\u6F70\u3057\u3066\
      \u5F97\u3089\u308C\u308B\u7570\u306A\u308B\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RankedRunPaintScores.hpp
    title: "\u9023\u7D9A\u3057\u3066\u5857\u3063\u305F\u5404\u6210\u5206\u306B\u5F97\
      \u70B9\u304C\u4ED8\u304F\u5857\u308A\u65B9\u306E\u4E0A\u4F4D\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/RequiredInsertVariation.hpp
    title: "\u5FC5\u9808\u5024\u3092\u633F\u5165\u3057\u305F\u5217\u306E\u7DCF\u5909\
      \u52D5\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SignedStepMinimumSpan.hpp
    title: "\u9577\u3055\u901A\u308A\u306B\u5DE6\u53F3\u3078\u9032\u3093\u3067\u901A\
      \u904E\u7BC4\u56F2\u306E\u5E45\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoSidedLengthBlockDecode.hpp
    title: "\u9577\u3055\u5370\u304C\u5DE6\u53F3\u3069\u3061\u3089\u306B\u3082\u7F6E\
      \u304B\u308C\u308B\u5217\u3092\u30D6\u30ED\u30C3\u30AF\u306B\u5FA9\u53F7\u3059\
      \u308B"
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
    \ daily/algorithm/RequiredInsertVariation.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/RequiredInsertVariation.hpp\"\n#include \"daily/algorithm/QuotientGrowthTargetPrizes.hpp\"\
    \n#include \"daily/algorithm/DecreasingLengthRisingSumChain.hpp\"\n#include \"\
    daily/algorithm/SignedStepMinimumSpan.hpp\"\n#include \"daily/algorithm/DisjointNonnegativeRetention.hpp\"\
    \n#include \"daily/algorithm/TwoSidedLengthBlockDecode.hpp\"\n#include \"daily/algorithm/HeapNeighborSequenceFill.hpp\"\
    \n#include \"daily/algorithm/RankedRunPaintScores.hpp\"\n#include \"daily/algorithm/RangeMinCollapseOutcomes.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    using namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using P = std::pair<int, int>;\nstatic L insert_cost(V a, V b) {\n  std::sort(b.begin(),\
    \ b.end());\n  L best = std::numeric_limits<L>::max();\n  do {\n    auto f = [&](auto\
    \ &&self, int i, int j, int last, bool started, L cost) -> void {\n      if (i\
    \ == (int)a.size() && j == (int)b.size()) {\n        best = std::min(best, cost);\n\
    \        return;\n      }\n      if (i < (int)a.size()) {\n        self(self,\
    \ i + 1, j, a[i], true, cost + (started ? std::abs(last - a[i]) : 0));\n     \
    \ }\n      if (j < (int)b.size()) {\n        self(self, i, j + 1, b[j], true,\
    \ cost + (started ? std::abs(last - b[j]) : 0));\n      }\n    };\n    f(f, 0,\
    \ 0, 0, false, 0);\n  } while (std::next_permutation(b.begin(), b.end()));\n \
    \ return best;\n}\nstatic int growth(const V &a, const V &p, int k) {\n  std::set<V>\
    \ states{V(a.size(), 1)};\n  for (int turn = 0; turn < k; ++turn) {\n    auto\
    \ next = states;\n    for (auto s : states) {\n      for (int i = 0; i < (int)a.size();\
    \ ++i) {\n        for (int x = 1; x <= s[i]; ++x) {\n          if (s[i] + s[i]\
    \ / x <= a[i]) {\n            auto u = s;\n            u[i] += u[i] / x;\n   \
    \         next.insert(u);\n          }\n        }\n      }\n    }\n    states.swap(next);\n\
    \  }\n  int best = 0;\n  for (auto v : states) {\n    int t = 0;\n    for (int\
    \ i = 0; i < (int)a.size(); ++i) {\n      if (v[i] == a[i]) {\n        t += p[i];\n\
    \      }\n    }\n    best = std::max(best, t);\n  }\n  return best;\n}\nstatic\
    \ bool chain(const V &a, int i, int len, L left) {\n  if (!len) {\n    return\
    \ true;\n  }\n  for (int j = i; j + len <= (int)a.size(); ++j) {\n    L s = std::accumulate(a.begin()\
    \ + j, a.begin() + j + len, L(0));\n    if (left < s && chain(a, j + len, len\
    \ - 1, s)) {\n      return true;\n    }\n  }\n  return false;\n}\nstatic int packed(const\
    \ V &a, int i) {\n  if (i == (int)a.size()) {\n    return 0;\n  }\n  int result\
    \ = packed(a, i + 1), sum = 0;\n  for (int j = i; j < (int)a.size(); ++j) {\n\
    \    sum += a[j];\n    if (sum >= 0) {\n      result = std::max(result, j + 1\
    \ - i + packed(a, j + 1));\n    }\n  }\n  return result;\n}\nstatic bool dec(const\
    \ V &a, int i) {\n  if (i == (int)a.size()) {\n    return true;\n  }\n  for (int\
    \ r = i + 2; r <= (int)a.size(); ++r) {\n    if ((a[i] == r - i - 1 || a[r - 1]\
    \ == r - i - 1) && dec(a, r)) {\n      return true;\n    }\n  }\n  return false;\n\
    }\nstatic bool heap_fill(const V &a, int cap, int i, int prev) {\n  if (i == (int)a.size())\
    \ {\n    return true;\n  }\n  for (int x = 1; x <= cap; ++x) {\n    if ((!a[i]\
    \ || x == a[i]) && (!i || x / 2 == prev || prev / 2 == x) &&\n        heap_fill(a,\
    \ cap, i + 1, x)) {\n      return true;\n    }\n  }\n  return false;\n}\nstatic\
    \ std::set<V> collapse(const V &a) {\n  std::queue<V> q;\n  q.push(a);\n  std::set<V>\
    \ seen{a};\n  while (!q.empty()) {\n    auto s = q.front();\n    q.pop();\n  \
    \  for (int l = 0; l < (int)s.size(); ++l) {\n      for (int r = l + 2; r <= (int)s.size();\
    \ ++r) {\n        V v(s.begin(), s.begin() + l);\n        v.push_back(*std::min_element(s.begin()\
    \ + l, s.begin() + r));\n        v.insert(v.end(), s.begin() + r, s.end());\n\
    \        if (seen.insert(v).second) {\n          q.push(v);\n        }\n     \
    \ }\n    }\n  }\n  return seen;\n}\nint main() {\n  std::mt19937 rng(60503);\n\
    \  int checks = 0;\n  for (int t = 0; t < 800; ++t) {\n    int n = rng() % 9;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = (int)(rng() % 11) - 5;\n    }\n\
    \    if (n <= 5) {\n      V b(rng() % 4);\n      for (auto &x : b) {\n       \
    \ x = (int)(rng() % 13) - 6;\n      }\n      assert(required_insert_variation(a,\
    \ b) == insert_cost(a, b));\n      ++checks;\n    }\n    int best = 0;\n    for\
    \ (int k = 1; k * (k + 1) / 2 <= n; ++k) {\n      if (chain(a, 0, k, std::numeric_limits<L>::min()))\
    \ {\n        best = k;\n      }\n    }\n    assert(decreasing_length_rising_sum_chain(a)\
    \ == best);\n    ++checks;\n    auto keep = disjoint_nonnegative_retention(a);\n\
    \    assert(keep.kept == packed(a, 0));\n    int pos = 0, sum = 0;\n    for (auto\
    \ [l, r] : keep.blocks) {\n      assert(pos <= l && l < r && r <= n && std::accumulate(a.begin()\
    \ + l, a.begin() + r, 0) >= 0);\n      pos = r;\n      sum += r - l;\n    }\n\
    \    assert(sum == keep.kept);\n    ++checks;\n    for (int &x : a) {\n      x\
    \ = (int)(rng() % 6) - 1;\n    }\n    auto dd = two_sided_length_block_decode(a);\n\
    \    assert(dd.has_value() == dec(a, 0));\n    if (dd) {\n      pos = 0;\n   \
    \   for (auto block : *dd) {\n        auto [l, r, f] = block;\n        assert(l\
    \ == pos && r > l + 1 && r <= n && (f == l || f == r - 1) && a[f] == r - l - 1);\n\
    \        pos = r;\n      }\n      assert(pos == n);\n    }\n    ++checks;\n  \
    \  int cap = 1 + rng() % 10;\n    for (int &x : a) {\n      x = rng() % 2 ? 0\
    \ : rng() % (cap + 1);\n    }\n    auto fill = heap_neighbor_sequence_fill(a,\
    \ cap);\n    assert(fill.has_value() == heap_fill(a, cap, 0, 0));\n    if (fill)\
    \ {\n      for (int i = 0; i < n; ++i) {\n        int z = (*fill)[i];\n      \
    \  assert(1 <= z && z <= cap && (!a[i] || a[i] == z));\n        if (i) {\n   \
    \       assert(z / 2 == (*fill)[i - 1] || (*fill)[i - 1] / 2 == z);\n        }\n\
    \      }\n    }\n    ++checks;\n    for (int &x : a) {\n      x = rng() % 8;\n\
    \    }\n    best = 999;\n    for (int mask = 0; mask < (1 << n); ++mask) {\n \
    \     int x = 0, lo = 0, hi = 0;\n      for (int i = 0; i < n; ++i) {\n      \
    \  x += (mask >> i & 1) ? a[i] : -a[i];\n        lo = std::min(lo, x);\n     \
    \   hi = std::max(hi, x);\n      }\n      best = std::min(best, hi - lo);\n  \
    \  }\n    assert(signed_step_minimum_span(a) == best);\n    ++checks;\n    if\
    \ (n <= 4) {\n      V p(n);\n      for (int &x : a) {\n        x = 1 + rng() %\
    \ 8;\n      }\n      for (int &x : p) {\n        x = rng() % 12;\n      }\n  \
    \    int k = rng() % 6;\n      assert(quotient_growth_target_prizes(a, p, k).reward\
    \ == growth(a, p, k));\n      ++checks;\n    }\n    std::vector<V> mat(n);\n \
    \   for (int i = 0; i < n; ++i) {\n      mat[i].resize(n - i);\n      for (int\
    \ &x : mat[i]) {\n        x = (int)(rng() % 21) - 10;\n      }\n    }\n    std::vector<L>\
    \ scores;\n    for (int mask = 0; mask < (1 << n); ++mask) {\n      L sc = 0;\n\
    \      for (int i = 0; i < n; ++i) {\n        if (mask >> i & 1) {\n         \
    \ int j = i;\n          while (j + 1 < n && (mask >> (j + 1) & 1)) {\n       \
    \     ++j;\n          }\n          sc += mat[i][j - i];\n          i = j;\n  \
    \      }\n      }\n      scores.push_back(sc);\n    }\n    std::sort(scores.rbegin(),\
    \ scores.rend());\n    int k = rng() % (2 + (1 << n));\n    scores.resize(std::min<std::size_t>(scores.size(),\
    \ k));\n    assert(ranked_run_paint_scores(mat, k) == scores);\n    ++checks;\n\
    \    if (n <= 7) {\n      std::iota(a.begin(), a.end(), -3);\n      std::shuffle(a.begin(),\
    \ a.end(), rng);\n      auto states = collapse(a);\n      for (int m : {1, 2,\
    \ 17, 998244353}) {\n        assert(range_min_collapse_outcomes(a, m) == (int)(states.size()\
    \ % m));\n        ++checks;\n      }\n    }\n  }\n  for (auto [a, k] : std::vector<std::pair<V,\
    \ int>>{{{1}, 1},\n                                                    {{1, 2,\
    \ 3}, 1},\n                                                    {{1, 1, 2, 2, 3},\
    \ 2},\n                                                    {{1, 2, 1, 1, 3, 2,\
    \ 6}, 3},\n                                                    {{9, 6, 7, 9, 7},\
    \ 1}}) {\n    assert(decreasing_length_rising_sum_chain(a) == k);\n    ++checks;\n\
    \  }\n  std::cout << checks << \" independent checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/RequiredInsertVariation.hpp
  - daily/algorithm/QuotientGrowthTargetPrizes.hpp
  - daily/algorithm/DecreasingLengthRisingSumChain.hpp
  - daily/algorithm/SignedStepMinimumSpan.hpp
  - daily/algorithm/DisjointNonnegativeRetention.hpp
  - daily/algorithm/TwoSidedLengthBlockDecode.hpp
  - daily/algorithm/HeapNeighborSequenceFill.hpp
  - daily/algorithm/RankedRunPaintScores.hpp
  - daily/algorithm/RangeMinCollapseOutcomes.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_21.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_21.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_21.cpp
- /library/tests/sequence_transforms/range2_21.cpp.html
title: tests/sequence_transforms/range2_21.cpp
---
