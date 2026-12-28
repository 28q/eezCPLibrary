---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingSumCappedProduct.hpp
    title: "\u6307\u5B9A\u4EA4\u4E92\u548C\u306E\u975E\u7A7A\u90E8\u5206\u5217\u306E\
      \u7A4D\u3092\u4E0A\u9650\u5185\u3067\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BalancedParityXorWindow.hpp
    title: "\u5076\u5947\u500B\u6570\u5DEE\u3068 XOR \u304C\u3068\u3082\u306B\u6307\
      \u5B9A\u5024\u306B\u7B49\u3057\u3044\u6700\u9577\u533A\u9593\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/CappedSubsetTargetProfile.hpp
    title: "\u5024\u3092\u5207\u308A\u8A70\u3081\u308B\u5168\u4E0A\u9650\u306B\u3064\
      \u3044\u3066\u76EE\u6A19\u90E8\u5206\u96C6\u5408\u548C\u3092\u5224\u5B9A\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualEndpointsInteriorSums.hpp
    title: "\u4E21\u7AEF\u304C\u5185\u90E8\u548C\u306B\u7B49\u3057\u3044\u533A\u9593\
      \u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LargestWindowSpreadIntervals.hpp
    title: "\u533A\u9593\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\
      \u304C\u5927\u304D\u3044\u9806\u306B\u4E0A\u4F4D\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimaxBlockXorCuts.hpp
    title: "\u6307\u5B9A\u672C\u6570\u306B\u5206\u5272\u3057\u3066\u30D6\u30ED\u30C3\
      \u30AF XOR \u306E\u6700\u5927\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StrictBowlEndpoints.hpp
    title: "\u4E21\u7AEF\u304C\u5168\u5185\u70B9\u3088\u308A\u9AD8\u3044\u533A\u9593\
      \u3092\u5217\u6319\u3059\u308B"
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
    \ daily/algorithm/AlternatingSumCappedProduct.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/AlternatingSumCappedProduct.hpp\"\n#include \"\
    daily/algorithm/MinimaxBlockXorCuts.hpp\"\n#include \"daily/algorithm/LargestWindowSpreadIntervals.hpp\"\
    \n#include \"daily/algorithm/CappedSubsetTargetProfile.hpp\"\n#include \"daily/algorithm/EqualEndpointsInteriorSums.hpp\"\
    \n#include \"daily/algorithm/StrictBowlEndpoints.hpp\"\n#include \"daily/algorithm/BalancedParityXorWindow.hpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n#include <set>\n\
    #include <map>\n#include <iostream>\n#include <functional>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing U = std::vector<std::uint32_t>;\nusing I =\
    \ std::int64_t;\nint main() {\n  std::mt19937 g(612991);\n  int tests = 0, samples\
    \ = 0;\n  for (int it = 0; it < 1600; ++it) {\n    int n = g() % 10, q = g() %\
    \ 12, K = g() % 17, alt = int(g() % 29) - 14, lim = g() % 80,\n        bal = int(g()\
    \ % 11) - 5;\n    unsigned xr = g() % 16;\n    V a(n), v(n);\n    U b(n);\n  \
    \  for (int i = 0; i < n; ++i) {\n      a[i] = g() % 9;\n      b[i] = g() % 16;\n\
    \      v[i] = int(g() % 11) - 5;\n    }\n    std::optional<int> prod;\n    std::vector<bool>\
    \ caps(n);\n    I mx = 1LL << 32;\n    for (int m = 0; m < (1 << n); ++m) {\n\
    \      I p = 1;\n      int s = 0, j = 0;\n      V ss(n);\n      for (int i = 0;\
    \ i < n; ++i) {\n        if (m >> i & 1) {\n          p *= a[i];\n          s\
    \ += (j++ % 2 ? -1 : 1) * a[i];\n          for (int x = 1; x <= n; ++x) {\n  \
    \          ss[x - 1] += std::min(x, a[i]);\n          }\n        }\n      }\n\
    \      if (j && s == alt && p <= lim) {\n        prod = std::max(prod.value_or(-1),\
    \ int(p));\n      }\n      for (int x = 0; x < n; ++x) {\n        if (ss[x] ==\
    \ K) {\n          caps[x] = true;\n        }\n      }\n      if (!n) {\n     \
    \   if (!q) {\n          mx = 0;\n        }\n        continue;\n      }\n    \
    \  if (!(m >> (n - 1)) || j != q) {\n        continue;\n      }\n      unsigned\
    \ peak = 0, t = 0;\n      for (int i = 0; i < n; ++i) {\n        t ^= b[i];\n\
    \        if (m >> i & 1) {\n          peak = std::max(peak, t);\n          t =\
    \ 0;\n        }\n      }\n      mx = std::min<I>(mx, peak);\n    }\n    assert(alternating_sum_capped_product(a,\
    \ alt, lim) == prod);\n    assert(capped_subset_target_profile(a, K) == caps);\n\
    \    auto f = minimax_block_xor_cuts(b, q);\n    assert((f ? I(f->peak) : 1LL\
    \ << 32) == mx);\n    if (f) {\n      int pos = 0;\n      unsigned actual = 0;\n\
    \      for (int r : f->ends) {\n        unsigned t = 0;\n        assert(pos <\
    \ r);\n        while (pos < r) {\n          t ^= b[pos++];\n        }\n      \
    \  actual = std::max(actual, t);\n      }\n      assert(pos == n && int(f->ends.size())\
    \ == q && actual == f->peak);\n    }\n    tests += 3;\n    std::set<std::pair<int,\
    \ int>> bowls;\n    V counts(n), spread;\n    int longest = 0;\n    for (int l\
    \ = 0; l < n; ++l) {\n      for (int r = l; r < n; ++r) {\n        int p = 0;\n\
    \        unsigned x = 0;\n        for (int j = l; j <= r; ++j) {\n          p\
    \ += b[j] % 2 ? -1 : 1;\n          x ^= b[j];\n        }\n        if (p == bal\
    \ && x == xr) {\n          longest = std::max(longest, r - l + 1);\n        }\n\
    \        auto mm = std::minmax_element(v.begin() + l, v.begin() + r + 1);\n  \
    \      spread.push_back(*mm.second - *mm.first);\n        if (r - l >= 2) {\n\
    \          if (std::min(v[l], v[r]) > *std::max_element(v.begin() + l + 1, v.begin()\
    \ + r)) {\n            bowls.emplace(l, r + 1);\n          }\n          counts[r]\
    \ +=\n              (v[l] == v[r] && v[l] == std::accumulate(v.begin() + l + 1,\
    \ v.begin() + r, 0));\n        }\n      }\n    }\n    int count = g() % 51;\n\
    \    std::sort(spread.rbegin(), spread.rend());\n    spread.resize(std::min(spread.size(),\
    \ std::size_t(count)));\n    auto got = largest_window_spread_intervals(v, count);\n\
    \    assert(got.size() == spread.size());\n    std::set<std::pair<int, int>> uniq;\n\
    \    for (std::size_t i = 0; i < got.size(); ++i) {\n      auto z = got[i];\n\
    \      assert(z.spread == spread[i] && uniq.emplace(z.left, z.end).second);\n\
    \      auto mm = std::minmax_element(v.begin() + z.left, v.begin() + z.end);\n\
    \      assert(*mm.second - *mm.first == z.spread);\n    }\n    auto list = strict_bowl_endpoints(v);\n\
    \    assert(decltype(bowls)(list.begin(), list.end()) == bowls && list.size()\
    \ == bowls.size());\n    auto pp = balanced_parity_xor_window(b, xr, bal);\n \
    \   assert((pp ? pp->second - pp->first : 0) == longest);\n    assert(equal_endpoints_interior_sums(v)\
    \ == counts);\n    tests += 4;\n  }\n  auto sample = [&](bool ok) {\n    assert(ok);\n\
    \    ++samples;\n  };\n  sample(alternating_sum_capped_product({1, 2, 3}, 2, 10)\
    \ == 6);\n  sample(minimax_block_xor_cuts({1, 2, 3}, 2)->peak == 1);\n  sample(minimax_block_xor_cuts({2,\
    \ 3, 3, 2}, 3)->peak == 2);\n  sample(minimax_block_xor_cuts({1, 1, 2, 3, 1},\
    \ 2)->peak == 0);\n  auto total = [](V a, int k) {\n    I s = 0;\n    for (auto\
    \ z : largest_window_spread_intervals(a, k)) {\n      s += z.spread;\n    }\n\
    \    return s;\n  };\n  sample(total({1, 3, 2}, 2) == 4);\n  sample(total({4,\
    \ 2, 5, 1}, 3) == 12);\n  sample(capped_subset_target_profile({4, 3, 2, 4}, 5)\
    \ ==\n         std::vector<bool>({false, false, true, true}));\n  auto eq = [](V\
    \ a) {\n    auto x = equal_endpoints_interior_sums(a);\n    return std::accumulate(x.begin(),\
    \ x.end(), 0);\n  };\n  sample(eq({9, 3, 3, 3, 9}) == 2);\n  sample(eq({1, 2,\
    \ 3, 4, 5}) == 0);\n  sample(eq({-4, 4, 0, 0, -8, -4}) == 1);\n  sample(strict_bowl_endpoints({2,\
    \ 5, 3, 1, 4}).size() == 2);\n  sample(strict_bowl_endpoints({5, 1, 2, 3, 4}).size()\
    \ == 3);\n  sample(strict_bowl_endpoints({1000000000, 999999999, 999999998}).empty());\n\
    \  auto balanced = [](U a) {\n    auto p = balanced_parity_xor_window(a);\n  \
    \  return p ? p->second - p->first : 0;\n  };\n  sample(balanced({3, 1, 3, 2,\
    \ 0}) == 4);\n  sample(balanced({3, 2, 8, 5, 4, 14, 9, 15}) == 8);\n  sample(balanced({0})\
    \ == 0);\n  assert(alternating_sum_capped_product({100, 100, 0}, 0, 1) == 0);\n\
    \  assert(minimax_block_xor_cuts({0xffffffffu}, 1)->peak == 0xffffffffu);\n  tests\
    \ += 2;\n  std::cout << tests << \" independent comparisons, \" << samples <<\
    \ \" official cases\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AlternatingSumCappedProduct.hpp
  - daily/algorithm/MinimaxBlockXorCuts.hpp
  - daily/algorithm/LargestWindowSpreadIntervals.hpp
  - daily/algorithm/CappedSubsetTargetProfile.hpp
  - daily/algorithm/EqualEndpointsInteriorSums.hpp
  - daily/algorithm/StrictBowlEndpoints.hpp
  - daily/algorithm/BalancedParityXorWindow.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_61.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_61.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_61.cpp
- /library/tests/sequence_transforms/range2_61.cpp.html
title: tests/sequence_transforms/range2_61.cpp
---
