---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingCouponRepeatCosts.hpp
    title: "\u5168 N \u8A18\u53F7\u304C\u51FA\u308B\u307E\u3067\u306E\u5FA9\u5143\u62BD\
      \u51FA\u306E\u91CD\u8907\u56DE\u6570\u306E\u671F\u5F85\u5024\uFF08\u624B\u756A\
      \u5225\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/CarryFreeWindowStarts.hpp
    title: "\u5168\u76F8\u7570\u9805\u5BFE\u306E bitwise AND \u304C0\u3068\u306A\u308B\
      \u533A\u9593\u306E\u6700\u5DE6\u7AEF"
  - icon: ':warning:'
    path: daily/algorithm/HistogramAnchorRectangles.hpp
    title: "\u6307\u5B9A\u6DFB\u5B57\u3092\u542B\u3080\u30D2\u30B9\u30C8\u30B0\u30E9\
      \u30E0\u5185\u306E\u6700\u5927\u9577\u65B9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/LowerMedianWindowCounts.hpp
    title: "\u4E0B\u5074\u4E2D\u592E\u5024\u304C\u6307\u5B9A\u5024\u306E\u9023\u7D9A\
      \u533A\u9593\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NondecreasingResidueChangeWords.hpp
    title: "\u96A3\u63A5\u5270\u4F59\u304C\u7570\u306A\u308B\u975E\u6E1B\u5C11\u6574\
      \u6570\u5217\u306E\u500B\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneTwoStepFinishLaw.hpp
    title: "1\u6B69\u307E\u305F\u306F2\u6B69\u3067\u521D\u3081\u3066\u76EE\u6A19\u4EE5\
      \u4E0A\u306B\u9054\u3059\u308B\u6642\u523B\u306E\u5206\u5E03\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ProductSignIntervalProfile.hpp
    title: "\u7A4D\u306E\u7B26\u53F7\u5225\u306B\u533A\u9593\u6570\u3068\u6700\u9577\
      \u533A\u9593\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayExtremaProfile.hpp
    title: "\u5168\u533A\u9593\u9577\u5225\u306E\u533A\u9593\u6700\u5C0F\u5024\u30FB\
      \u6700\u5927\u5024\u306E\u7DCF\u548C\u3068\u6975\u5024"
  - icon: ':warning:'
    path: daily/algorithm/WeightedFixedSpanCoverage.hpp
    title: "\u56FA\u5B9A\u5E45\u533A\u9593\u3067\u8986\u3046\u70B9\u306E\u91CD\u307F\
      \u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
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
    \ daily/algorithm/LowerMedianWindowCounts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/LowerMedianWindowCounts.hpp\"\n#include \"daily/algorithm/CarryFreeWindowStarts.hpp\"\
    \n#include \"daily/algorithm/WeightedFixedSpanCoverage.hpp\"\n#include \"daily/algorithm/HistogramAnchorRectangles.hpp\"\
    \n#include \"daily/algorithm/ProductSignIntervalProfile.hpp\"\n#include \"daily/algorithm/AlternatingCouponRepeatCosts.hpp\"\
    \n#include \"daily/algorithm/OneTwoStepFinishLaw.hpp\"\n#include \"daily/algorithm/NondecreasingResidueChangeWords.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <numeric>\n\
    using namespace eez::daily;\nusing V = std::vector<int>;\nusing M = ModInt<998244353>;\n\
    int main() {\n  int checks = 0, samples = 0;\n  std::mt19937 g(521922);\n  for\
    \ (int z = 0; z < 1300; ++z) {\n    int n = int(g() % 11), v = int(g() % 8) -\
    \ 4;\n    V a(n), h(n);\n    std::vector<std::uint32_t> u(n);\n    std::vector<std::pair<int,\
    \ int>> points;\n    for (int i = 0; i < n; ++i) {\n      a[i] = int(g() % 7)\
    \ - 3;\n      h[i] = int(g() % 9);\n      u[i] = (g() % 6 == 0 ? (1u << 31) :\
    \ 0u) | std::uint32_t(g() % 16);\n      points.emplace_back(a[i], h[i]);\n   \
    \ }\n    auto med = lower_median_window_counts(a, v);\n    auto carry = carry_free_window_starts(u);\n\
    \    auto hist = histogram_anchor_rectangles(h);\n    auto signs = product_sign_interval_profile(a);\n\
    \    V rhs(n), xmin(n);\n    std::vector<std::int64_t> area(n);\n    std::array<std::uint64_t,\
    \ 3> cnt{};\n    std::array<std::optional<std::pair<int, int>>, 3> longest{};\n\
    \    for (int r = 0; r < n; ++r) {\n      xmin[r] = r;\n      for (int l = 0;\
    \ l <= r; ++l) {\n        V c(a.begin() + l, a.begin() + r + 1);\n        std::sort(c.begin(),\
    \ c.end());\n        rhs[r] += c[(r - l) / 2] == v;\n        int sgn = 1, m =\
    \ 100;\n        bool ok = true;\n        std::uint32_t mask = 0;\n        for\
    \ (int j = l; j <= r; ++j) {\n          sgn *= int(a[j] > 0) - int(a[j] < 0);\n\
    \          m = std::min(m, h[j]);\n          if (mask & u[j]) {\n            ok\
    \ = false;\n          }\n          mask |= u[j];\n        }\n        if (ok) {\n\
    \          xmin[r] = std::min(xmin[r], l);\n        }\n        for (int j = l;\
    \ j <= r; ++j) {\n          area[j] = std::max(area[j], std::int64_t(m) * (r -\
    \ l + 1));\n        }\n        auto t = sgn + 1;\n        ++cnt[t];\n        if\
    \ (!longest[t] || r - l + 1 > longest[t]->second - longest[t]->first) {\n    \
    \      longest[t] = std::pair{l, r + 1};\n        }\n      }\n    }\n    assert(rhs\
    \ == med && carry == xmin);\n    assert(signs.count == cnt && signs.longest ==\
    \ longest);\n    checks += 4;\n    for (int i = 0; i < n; ++i) {\n      auto [s,\
    \ l, r] = hist[i];\n      assert(s == area[i] && l <= i && i < r && r <= n &&\n\
    \             s == std::int64_t(r - l) * (*std::min_element(h.begin() + l, h.begin()\
    \ + r)));\n      ++checks;\n    }\n    int k = int(g() % 4), w = int(g() % 6),\
    \ best = 0;\n    for (int mask = 0; mask < (1 << n); ++mask) {\n      if (std::popcount(unsigned(mask))\
    \ <= k) {\n        int sum = 0;\n        for (auto [p, val] : points) {\n    \
    \      bool hit = false;\n          for (int j = 0; j < n; ++j) {\n          \
    \  if ((mask >> j & 1) && a[j] <= p && p <= a[j] + w) {\n              hit = true;\n\
    \            }\n          }\n          if (hit) {\n            sum += val;\n \
    \         }\n        }\n        best = std::max(best, sum);\n      }\n    }\n\
    \    auto q = weighted_fixed_span_coverage(points, w, k);\n    assert(q.weight\
    \ == best && int(q.starts.size()) <= k);\n    int replay = 0;\n    for (auto [p,\
    \ val] : points) {\n      bool hit = false;\n      for (int s : q.starts) {\n\
    \        if (s <= p && p <= s + w) {\n          hit = true;\n        }\n     \
    \ }\n      if (hit) {\n        replay += val;\n      }\n    }\n    assert(replay\
    \ == best);\n    ++checks;\n  }\n  assert((lower_median_window_counts({std::numeric_limits<int>::max()},\n\
    \                                     std::numeric_limits<int>::max()) == V{1}));\n\
    \  auto edge = weighted_fixed_span_coverage(\n      {{std::numeric_limits<int>::min(),\
    \ 1}, {std::numeric_limits<int>::max(), 2}},\n      std::numeric_limits<std::int64_t>::max(),\
    \ 1);\n  assert(edge.weight == 3);\n  for (int h = 0; h < 40; ++h) {\n    for\
    \ (int p = 0; p <= 100; p += 10) {\n      auto ans = one_two_step_finish_law(h,\
    \ p);\n      std::vector<M> cur(h + 1);\n      cur[0] = 1;\n      M expectation\
    \ = 0;\n      for (int i = 0; i <= h; ++i) {\n        M finish = cur[h];\n   \
    \     assert(ans.probability[i] == int(finish.value()));\n        expectation\
    \ += M(i) * finish;\n        ++checks;\n        std::vector<M> next(h + 1);\n\
    \        for (int j = 0; j < h; ++j) {\n          next[j + 1] += cur[j] * M(100\
    \ - p) / M(100);\n          next[std::min(h, j + 2)] += cur[j] * M(p) / M(100);\n\
    \        }\n        cur.swap(next);\n      }\n      assert(ans.expected == int(expectation.value()));\n\
    \      ++checks;\n    }\n  }\n  for (int n = 1; n <= 8; ++n) {\n    auto z = alternating_coupon_repeat_costs(n);\n\
    \    M a = 0, b = 0;\n    assert(z[n].current == 0 && z[n].other == 0);\n    for\
    \ (int i = n - 1; i >= 0; --i) {\n      M p = M(i) / M(n), even = M(1) / (M(1)\
    \ + p), odd = p * even;\n      // Geometric repeat count T: E[ceil(T/2)] and E[floor(T/2)]\
    \ follow summing tail probabilities.\n      M own = p / (M(1) - p * p) + even\
    \ * b + odd * a;\n      M other = p * p / (M(1) - p * p) + even * a + odd * b;\n\
    \      assert(z[i].current == int(own.value()) && z[i].other == int(other.value()));\n\
    \      a = own;\n      b = other;\n      ++checks;\n    }\n  }\n  for (int n =\
    \ 1; n <= 8; ++n) {\n    for (int m = 0; m <= 12; ++m) {\n      int cnt = 0;\n\
    \      auto rec = [&](auto &&self, int i, int last) -> void {\n        if (i ==\
    \ n) {\n          ++cnt;\n          return;\n        }\n        for (int x = std::max(last,\
    \ 0); x <= m; ++x) {\n          if (last < 0 || x % 3 != last % 3) {\n       \
    \     self(self, i + 1, x);\n          }\n        }\n      };\n      rec(rec,\
    \ 0, -1);\n      assert(nondecreasing_residue_change_words(n, m) == cnt);\n  \
    \    ++checks;\n    }\n  }\n  auto lower = [&](V a, int k) {\n    auto z = lower_median_window_counts(a,\
    \ k);\n    return std::accumulate(z.begin(), z.end(), 0);\n  };\n  assert(lower({3,\
    \ 2, 1, 4, 5}, 4) == 3 && lower({2, 3, 1}, 3) == 1);\n  samples += 2;\n  auto\
    \ nice = [&](std::vector<std::uint32_t> u) {\n    auto z = carry_free_window_starts(u);\n\
    \    int b = 0;\n    for (int i = 0; i < int(u.size()); ++i) {\n      b = std::max(b,\
    \ i - z[i] + 1);\n    }\n    return b;\n  };\n  assert(nice({1, 3, 8, 48, 10})\
    \ == 3 && nice({3, 1, 5, 11, 13}) == 1);\n  samples += 2;\n  auto prizes = [&](V\
    \ a, int w) {\n    std::vector<std::pair<int, int>> t;\n    for (int x : a) {\n\
    \      t.emplace_back(x, 1);\n    }\n    return weighted_fixed_span_coverage(t,\
    \ w, 2).weight;\n  };\n  assert(prizes({1, 1, 2, 2, 3, 3, 5}, 2) == 7 && prizes({1,\
    \ 2, 3, 4}, 0) == 2);\n  samples += 2;\n  assert(histogram_anchor_rectangles({1,\
    \ 4, 3, 7, 4, 5})[3].area == 15 &&\n         histogram_anchor_rectangles({5, 5,\
    \ 4, 5, 4, 1, 1, 1})[0].area == 20);\n  samples += 2;\n  auto pos = [&](V a) {\n\
    \    auto t = product_sign_interval_profile(a).longest[2];\n    return t ? t->second\
    \ - t->first : 0;\n  };\n  assert(pos({1, -2, -3, 4}) == 4 && pos({0, 1, -2, -3,\
    \ -4}) == 3 && pos({-1, -2, -3, 0, 1}) == 2);\n  samples += 3;\n  {\n    auto\
    \ v = carry_free_window_starts({2, 5, 4, 6});\n    std::int64_t total = 0;\n \
    \   for (int j = 0; j < int(v.size()); ++j) {\n      total += j - v[j] + 1;\n\
    \    }\n    assert(total == 5);\n  }\n  ++samples;\n  {\n    auto v = carry_free_window_starts({0,\
    \ 0, 0, 0, 0, 0, 0, 0, 0});\n    std::int64_t total = 0;\n    for (int j = 0;\
    \ j < int(v.size()); ++j) {\n      total += j - v[j] + 1;\n    }\n    assert(total\
    \ == 45);\n  }\n  ++samples;\n  {\n    auto v = carry_free_window_starts(\n  \
    \      {885, 8, 1, 128, 83, 32, 256, 206, 639, 16, 4, 128, 689, 32, 8, 64, 885,\
    \ 969, 1});\n    std::int64_t total = 0;\n    for (int j = 0; j < int(v.size());\
    \ ++j) {\n      total += j - v[j] + 1;\n    }\n    assert(total == 37);\n  }\n\
    \  ++samples;\n  {\n    auto q = alternating_coupon_repeat_costs(1);\n    assert(q[0].current\
    \ == 0 && q[0].other == 0);\n  }\n  ++samples;\n  {\n    auto q = alternating_coupon_repeat_costs(2);\n\
    \    assert(q[0].current == 332748118 && q[0].other == 665496236);\n  }\n  ++samples;\n\
    \  {\n    auto q = alternating_coupon_repeat_costs(3);\n    assert(q[0].current\
    \ == 174692763 && q[0].other == 324429416);\n  }\n  ++samples;\n  assert(one_two_step_finish_law(3,\
    \ 10).expected == 229596204);\n  ++samples;\n  assert(one_two_step_finish_law(5,\
    \ 100).expected == 3);\n  ++samples;\n  assert(one_two_step_finish_law(280, 59).expected\
    \ == 567484387);\n  ++samples;\n  assert(nondecreasing_residue_change_words(3,\
    \ 4) == 8);\n  ++samples;\n  assert(nondecreasing_residue_change_words(276, 10000000)\
    \ == 909213205);\n  ++samples;\n  std::cout << checks << \" independent checks\
    \ and \" << samples << \" official samples passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/LowerMedianWindowCounts.hpp
  - daily/algorithm/CarryFreeWindowStarts.hpp
  - daily/algorithm/WeightedFixedSpanCoverage.hpp
  - daily/algorithm/HistogramAnchorRectangles.hpp
  - daily/algorithm/SubarrayExtremaProfile.hpp
  - daily/algorithm/ProductSignIntervalProfile.hpp
  - daily/algorithm/AlternatingCouponRepeatCosts.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/algorithm/OneTwoStepFinishLaw.hpp
  - daily/algorithm/NondecreasingResidueChangeWords.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_52.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_52.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_52.cpp
- /library/tests/sequence_transforms/range2_52.cpp.html
title: tests/sequence_transforms/range2_52.cpp
---
