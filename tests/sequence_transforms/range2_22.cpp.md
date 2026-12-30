---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingWaterEqualization.hpp
    title: "\u5947\u6570\u56DE\u306F +1\u30FB\u5076\u6570\u56DE\u306F +2 \u306E\u4E00\
      \u70B9\u52A0\u7B97\u306B\u3088\u308B\u7B49\u5024\u5316\u306E\u6700\u5C0F\u56DE\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/LexMaximumMexCut.hpp
    title: "\u63A5\u982D\u533A\u9593MEX\u3092\u4E26\u3079\u305F\u5217\u3092\u8F9E\u66F8\
      \u9806\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NarrowWeightIntervalCover.hpp
    title: "\u91CD\u307F\u306E\u5E45\u3092\u6700\u5C0F\u5316\u3057\u3066\u7AEF\u304B\
      \u3089\u7AEF\u307E\u3067\u533A\u9593\u3092\u3064\u306A\u3050"
  - icon: ':warning:'
    path: daily/algorithm/OccurrenceSpanPartition.hpp
    title: "\u540C\u5024\u306E\u6700\u521D\u3068\u6700\u5F8C\u306E\u8DDD\u96E2\u548C\
      \u304C\u6700\u5C0F\u306B\u306A\u308B\u3088\u3046\u306B\u5206\u5272\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneSwapPairDrain.hpp
    title: "\u96A3\u63A5\u4EA4\u63DB\u3092\u4E00\u5EA6\u3060\u3051\u8A31\u3057\u3066\
      \u96A3\u63A5\u30DA\u30A2\u6D88\u53BB\u3067\u5168\u70B9\u3092\u7A7A\u306B\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedTwoSidedQuotaGuests.hpp
    title: "\u5404\u8981\u7D20\u306E\u9078\u629E\u524D\u5F8C\u306E\u500B\u6570\u4E0A\
      \u9650\u3092\u6E80\u305F\u3059\u6700\u9577\u90E8\u5206\u5217"
  - icon: ':warning:'
    path: daily/algorithm/TwoSubsequenceRunExtremes.hpp
    title: "\u4E8C\u90E8\u5206\u5217\u3078\u306E\u5206\u5272\u306B\u304A\u3051\u308B\
      \u540C\u5024\u9023\u7D9A\u533A\u9593\u6570\u306E\u548C\u306E\u6700\u5C0F\u30FB\
      \u6700\u5927"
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
    \ daily/algorithm/TwoSubsequenceRunExtremes.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/TwoSubsequenceRunExtremes.hpp\"\n#include \"daily/algorithm/OneSwapPairDrain.hpp\"\
    \n#include \"daily/algorithm/OccurrenceSpanPartition.hpp\"\n#include \"daily/algorithm/NarrowWeightIntervalCover.hpp\"\
    \n#include \"daily/algorithm/LexMaximumMexCut.hpp\"\n#include \"daily/algorithm/AlternatingWaterEqualization.hpp\"\
    \n#include \"daily/algorithm/OrderedTwoSidedQuotaGuests.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing P = std::pair<int, int>;\nusing I = std::int64_t;\n\
    static bool drain(V a) {\n  std::set<V> seen;\n  auto rec = [&](auto &&self, const\
    \ V &v) -> bool {\n    if (!seen.insert(v).second) {\n      return false;\n  \
    \  }\n    if (std::all_of(v.begin(), v.end(), [](int x) { return !x; })) {\n \
    \     return true;\n    }\n    for (int i = 1; i < (int)v.size(); ++i) {\n   \
    \   if (v[i - 1] && v[i]) {\n        auto w = v;\n        --w[i];\n        --w[i\
    \ - 1];\n        if (self(self, w)) {\n          return true;\n        }\n   \
    \   }\n    }\n    return false;\n  };\n  return rec(rec, a);\n}\nstatic int water(const\
    \ V &a) {\n  if (a.empty()) {\n    return 0;\n  }\n  std::set<V> now{a};\n  int\
    \ max = *std::max_element(a.begin(), a.end());\n  for (int d = 0;; ++d) {\n  \
    \  for (auto &v : now) {\n      if (std::all_of(v.begin(), v.end(), [&](int x)\
    \ { return x == v[0]; })) {\n        return d;\n      }\n    }\n    auto next\
    \ = now;\n    for (auto v : now) {\n      for (int i = 0; i < (int)v.size(); ++i)\
    \ {\n        auto w = v;\n        w[i] += d % 2 + 1;\n        if (w[i] <= max\
    \ + 2) {\n          next.insert(w);\n        }\n      }\n    }\n    now.swap(next);\n\
    \  }\n}\nstatic bool cover_ok(const std::vector<WeightedCoverSegment> &a, int\
    \ d, int mask) {\n  V c(d);\n  for (int i = 0; i < (int)a.size(); ++i) {\n   \
    \ if (mask >> i & 1) {\n      for (int j = a[i].l; j < a[i].r; ++j) {\n      \
    \  c[j] = 1;\n      }\n    }\n  }\n  return std::all_of(c.begin(), c.end(), [](int\
    \ x) { return x; });\n}\nint main() {\n  std::mt19937 rng(6112);\n  int checks\
    \ = 0;\n  for (int t = 0; t < 1200; ++t) {\n    int n = rng() % 9;\n    V a(n);\n\
    \    for (int &x : a) {\n      x = (int)(rng() % 5) - 1;\n    }\n    auto ex =\
    \ two_subsequence_run_extremes(a);\n    int best = n, worst = 0;\n    for (int\
    \ m = 0; m < (1 << n); ++m) {\n      int last[]{1000, 1000}, s = 0;\n      for\
    \ (int i = 0; i < n; ++i) {\n        int j = m >> i & 1;\n        s += last[j]\
    \ != a[i];\n        last[j] = a[i];\n      }\n      best = std::min(best, s);\n\
    \      worst = std::max(worst, s);\n    }\n    assert((ex == P{best, worst}));\n\
    \    ++checks;\n    auto mex = lex_maximum_mex_cut(a);\n    V lex;\n    for (int\
    \ mask = 0; mask < (1 << std::max(0, n - 1)); ++mask) {\n      V v;\n      std::set<int>\
    \ chunk;\n      for (int i = 0; i < n; ++i) {\n        chunk.insert(a[i]);\n \
    \       if (i + 1 == n || (mask >> i & 1)) {\n          int z = 0;\n         \
    \ while (chunk.count(z)) {\n            ++z;\n          }\n          v.push_back(z);\n\
    \          chunk.clear();\n        }\n      }\n      lex = std::max(lex, v);\n\
    \    }\n    assert(mex.values == lex && mex.ends.size() == lex.size());\n    int\
    \ last_end = 0;\n    for (int j = 0; j < (int)lex.size(); ++j) {\n      int e\
    \ = mex.ends[j];\n      assert(e > last_end && e <= n);\n      std::set<int> chunk(a.begin()\
    \ + last_end, a.begin() + e);\n      int z = 0;\n      while (chunk.count(z))\
    \ {\n        ++z;\n      }\n      assert(z == lex[j]);\n      last_end = e;\n\
    \    }\n    assert(last_end == n);\n    ++checks;\n    if (n) {\n      int k =\
    \ 1 + rng() % n, mincost = n * n;\n      for (int mask = 0; mask < (1 << (n -\
    \ 1)); ++mask) {\n        int groups = 0, cost = 0;\n        std::map<int, P>\
    \ loc;\n        for (int i = 0; i < n; ++i) {\n          auto [it, ok] = loc.try_emplace(a[i],\
    \ i, i);\n          if (!ok) {\n            it->second.second = i;\n         \
    \ }\n          if (i + 1 == n || (mask >> i & 1)) {\n            ++groups;\n \
    \           for (auto [v, b] : loc) {\n              (void)v;\n              cost\
    \ += b.second - b.first;\n            }\n            loc.clear();\n          }\n\
    \        }\n        if (groups == k) {\n          mincost = std::min(mincost,\
    \ cost);\n        }\n      }\n      assert(occurrence_span_partition(a, k) ==\
    \ mincost);\n      ++checks;\n    }\n    std::vector<P> qs(n);\n    for (auto\
    \ &[l, r] : qs) {\n      l = rng() % 5;\n      r = rng() % 5;\n    }\n    auto\
    \ res = ordered_two_sided_quota_guests(qs);\n    auto good = [&](const V &v) {\n\
    \      for (int j = 0; j < (int)v.size(); ++j) {\n        if (j > qs[v[j]].first\
    \ || (int)v.size() - 1 - j > qs[v[j]].second) {\n          return false;\n   \
    \     }\n      }\n      return true;\n    };\n    assert(std::is_sorted(res.begin(),\
    \ res.end()) && good(res));\n    best = 0;\n    for (int mask = 0; mask < (1 <<\
    \ n); ++mask) {\n      V v;\n      for (int i = 0; i < n; ++i) {\n        if (mask\
    \ >> i & 1) {\n          v.push_back(i);\n        }\n      }\n      if (good(v))\
    \ {\n        best = std::max(best, (int)v.size());\n      }\n    }\n    assert((int)res.size()\
    \ == best);\n    ++checks;\n    int d = 1 + rng() % 8;\n    std::vector<WeightedCoverSegment>\
    \ seg(n);\n    for (auto &x : seg) {\n      x.l = rng() % d;\n      x.r = x.l\
    \ + 1 + rng() % (d - x.l);\n      x.weight = (int)(rng() % 12) - 6;\n    }\n \
    \   int spread = 999;\n    for (int mask = 1; mask < (1 << n); ++mask) {\n   \
    \   if (cover_ok(seg, d, mask)) {\n        int l = 100, h = -100;\n        for\
    \ (int i = 0; i < n; ++i) {\n          if (mask >> i & 1) {\n            l = std::min(l,\
    \ seg[i].weight);\n            h = std::max(h, seg[i].weight);\n          }\n\
    \        }\n        spread = std::min(spread, h - l);\n      }\n    }\n    auto\
    \ band = narrow_weight_interval_cover(d, seg);\n    assert(band.has_value() ==\
    \ (spread != 999));\n    if (band) {\n      assert(band->width == spread);\n \
    \     int s = 0, lo = 100, hi = -100;\n      for (int i : band->chosen) {\n  \
    \      assert(i >= 0 && i < n && !(s >> i & 1));\n        s |= 1 << i;\n     \
    \   lo = std::min(lo, seg[i].weight);\n        hi = std::max(hi, seg[i].weight);\n\
    \      }\n      assert(cover_ok(seg, d, s) && hi - lo == spread);\n    }\n   \
    \ ++checks;\n    if (n <= 6) {\n      for (int &v : a) {\n        v = rng() %\
    \ 4;\n      }\n      bool ok = drain(a);\n      for (int j = 1; j < n && !ok;\
    \ ++j) {\n        std::swap(a[j - 1], a[j]);\n        ok = drain(a);\n       \
    \ std::swap(a[j - 1], a[j]);\n      }\n      auto p = one_swap_pair_drain(a);\n\
    \      assert(p.has_value() == ok);\n      if (p) {\n        V v = a;\n      \
    \  if (p->swap_left >= 0) {\n          std::swap(v.at(p->swap_left), v.at(p->swap_left\
    \ + 1));\n        }\n        assert((int)p->edge_count.size() == std::max(0, n\
    \ - 1));\n        for (int i = 0; i + 1 < n; ++i) {\n          int x = p->edge_count[i];\n\
    \          assert(x >= 0 && x <= v[i] && x <= v[i + 1]);\n          v[i] -= x;\n\
    \          v[i + 1] -= x;\n        }\n        assert(std::all_of(v.begin(), v.end(),\
    \ [](int x) { return !x; }));\n      }\n      ++checks;\n      if (n <= 4) {\n\
    \        assert(alternating_water_equalization(a).days == water(a));\n       \
    \ ++checks;\n      }\n    }\n  }\n  std::cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TwoSubsequenceRunExtremes.hpp
  - daily/algorithm/OneSwapPairDrain.hpp
  - daily/algorithm/OccurrenceSpanPartition.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/NarrowWeightIntervalCover.hpp
  - daily/algorithm/LexMaximumMexCut.hpp
  - daily/algorithm/AlternatingWaterEqualization.hpp
  - daily/algorithm/OrderedTwoSidedQuotaGuests.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_22.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_22.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_22.cpp
- /library/tests/sequence_transforms/range2_22.cpp.html
title: tests/sequence_transforms/range2_22.cpp
---
