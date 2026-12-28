---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingTargetXorCuts.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u6307\u5B9A XOR \u304C\u4EA4\u4E92\u306B\u73FE\
      \u308C\u308B\u533A\u9593\u5206\u5272\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BoundedEvenOddWindowRatio.hpp
    title: "\u5076\u6570\u3068\u5947\u6570\u306E\u500B\u6570\u6BD4\u304C\u6307\u5B9A\
      \u5206\u6570\u4EE5\u4E0B\u306E\u533A\u9593\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctValueSumThresholdWindow.hpp
    title: "\u7570\u306A\u308B\u5024\u3092\u4E00\u5EA6\u305A\u3064\u8DB3\u3057\u305F\
      \u548C\u304C\u76EE\u6A19\u4EE5\u4E0A\u3068\u306A\u308B\u6700\u77ED\u533A\u9593"
  - icon: ':warning:'
    path: daily/algorithm/OneReplacementNondecreasingRun.hpp
    title: "\u4E00\u9805\u3092\u5909\u66F4\u3057\u3066\u5F97\u3089\u308C\u308B\u6700\
      \u9577\u975E\u6E1B\u5C11\u533A\u9593\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/QuotaCompleteDistinctWindows.hpp
    title: "\u3061\u3087\u3046\u3069 K \u7A2E\u985E\u304C\u5404 M \u56DE\u4EE5\u4E0A\
      \u3042\u308B\u533A\u9593\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RandomOrderedDifferenceMoments.hpp
    title: "\u7121\u4F5C\u70BA\u306B\u4E8C\u9805\u3092\u5DEE\u3067\u7E2E\u7D04\u3057\
      \u305F\u5217\u306E\u4E8C\u6B21\u30E2\u30FC\u30E1\u30F3\u30C8\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/SpacedZigzagScore.hpp
    title: "\u9593\u9694\u5236\u7D04\u3064\u304D\u4EA4\u4E92\u5897\u6E1B\u90E8\u5206\
      \u5217\u306E\u8981\u7D20\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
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
    \ daily/algorithm/DistinctValueSumThresholdWindow.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/DistinctValueSumThresholdWindow.hpp\"\n#include\
    \ \"daily/algorithm/AlternatingTargetXorCuts.hpp\"\n#include \"daily/algorithm/QuotaCompleteDistinctWindows.hpp\"\
    \n#include \"daily/algorithm/SpacedZigzagScore.hpp\"\n#include \"daily/algorithm/OneReplacementNondecreasingRun.hpp\"\
    \n#include \"daily/algorithm/BoundedEvenOddWindowRatio.hpp\"\n#include \"daily/algorithm/RandomOrderedDifferenceMoments.hpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n#include <set>\n\
    #include <map>\n#include <iostream>\n#include <functional>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing U = std::vector<std::uint32_t>;\nusing I =\
    \ std::int64_t;\nint main() {\n  int tests = 0, samples = 0;\n  std::mt19937 g(622788);\n\
    \  for (int it = 0; it < 1700; ++it) {\n    int n = g() % 10, K = 1 + g() % 5,\
    \ m = 1 + g() % 5, gap = 1 + g() % 6, A = g() % 5,\n        B = 1 + g() % 6, T\
    \ = int(g() % 16) - 2;\n    unsigned u = g() % 6, v = g() % 6;\n    V a(n), val(n);\n\
    \    U b(n);\n    for (int i = 0; i < n; ++i) {\n      a[i] = int(g() % 10) -\
    \ 5;\n      val[i] = g() % 7;\n      b[i] = g() % 8;\n    }\n    V ratio(n), quota(n);\n\
    \    int shortest = n + 1;\n    for (int l = 0; l < n; ++l) {\n      int ev =\
    \ 0, sum = 0;\n      std::set<int> vals;\n      std::map<int, int> freq;\n   \
    \   for (int r = l; r < n; ++r) {\n        ++freq[a[r]];\n        ev += (a[r]\
    \ % 2 == 0);\n        int od = r - l + 1 - ev;\n        if (od && ev * B <= od\
    \ * A) {\n          ++ratio[r];\n        }\n        if (vals.insert(val[r]).second)\
    \ {\n          sum += val[r];\n        }\n        if (sum >= T) {\n          shortest\
    \ = std::min(shortest, r - l + 1);\n        }\n        bool ok = int(freq.size())\
    \ == K;\n        for (auto [x, num] : freq) {\n          (void)x;\n          ok\
    \ = ok && num >= m;\n        }\n        quota[r] += ok;\n      }\n    }\n    auto\
    \ p = distinct_value_sum_threshold_window(val, T);\n    assert((p ? p->second\
    \ - p->first : n + 1) == shortest);\n    if (p) {\n      std::set<int> keys(val.begin()\
    \ + p->first, val.begin() + p->second);\n      assert(std::accumulate(keys.begin(),\
    \ keys.end(), 0) >= T);\n    }\n    assert(bounded_even_odd_window_ratio(a, A,\
    \ B) == ratio);\n    assert(quota_complete_distinct_windows(a, K, m) == quota);\n\
    \    tests += 3;\n    int odd = 0, even = (n == 0);\n    std::optional<I> zig;\n\
    \    for (int mask = 1; mask < (1 << n); ++mask) {\n      int dir = 0, last =\
    \ -1;\n      bool ok = true;\n      I sum = 0;\n      for (int i = 0; i < n; ++i)\
    \ {\n        if (mask >> i & 1) {\n          if (last >= 0) {\n            int\
    \ d = (a[last] < a[i]) - (a[last] > a[i]);\n            if (d == 0 || d == dir\
    \ || i - last < gap) {\n              ok = false;\n            }\n           \
    \ dir = d;\n          }\n          sum += a[i];\n          last = i;\n       \
    \ }\n      }\n      if (ok) {\n        zig = std::max(zig.value_or(-100000), sum);\n\
    \      }\n      if (!(mask >> (n - 1))) {\n        continue;\n      }\n      int\
    \ parts = 0;\n      unsigned xr = 0;\n      ok = true;\n      for (int i = 0;\
    \ i < n; ++i) {\n        xr ^= b[i];\n        if (mask >> i & 1) {\n         \
    \ if (xr != (parts % 2 ? v : u)) {\n            ok = false;\n          }\n   \
    \       xr = 0;\n          ++parts;\n        }\n      }\n      if (ok) {\n   \
    \     (parts % 2 ? odd : even)++;\n      }\n    }\n    auto z = spaced_zigzag_score(a,\
    \ gap);\n    assert(bool(z) == bool(zig));\n    if (z) {\n      I sc = 0;\n  \
    \    int pre = -1, dir = 0;\n      for (int j : z->positions) {\n        sc +=\
    \ a[j];\n        if (pre >= 0) {\n          int d = (a[pre] < a[j]) - (a[pre]\
    \ > a[j]);\n          assert(j - pre >= gap && d && d != dir);\n          dir\
    \ = d;\n        }\n        pre = j;\n      }\n      assert(sc == *zig && z->score\
    \ == sc);\n    }\n    auto c = alternating_target_xor_cuts(b, u, v);\n    assert(c.even\
    \ == even && c.odd == odd);\n    tests += 2;\n    int len = 0;\n    for (int j\
    \ = 0; j < n; ++j) {\n      for (int x = -6; x <= 5; ++x) {\n        auto cp =\
    \ a;\n        cp[j] = x;\n        int l = 0;\n        for (int r = 0; r < n; ++r)\
    \ {\n          if (r && cp[r - 1] > cp[r]) {\n            l = r;\n          }\n\
    \          len = std::max(len, r - l + 1);\n        }\n      }\n    }\n    auto\
    \ nr = one_replacement_nondecreasing_run(a);\n    assert(nr.end - nr.left == len);\n\
    \    if (nr.index >= 0) {\n      a[nr.index] = nr.value;\n    }\n    assert(std::is_sorted(a.begin()\
    \ + nr.left, a.begin() + nr.end));\n    ++tests;\n  }\n  constexpr I M = 998244353;\n\
    \  for (int it = 0; it < 100; ++it) {\n    int n = 1 + g() % 5;\n    V init(n);\n\
    \    for (int &x : init) {\n      x = int(g() % 11) - 5;\n    }\n    std::vector<I>\
    \ ct(n + 1), sq(n + 1), ss(n + 1);\n    std::function<void(const V &)> rec = [&](const\
    \ V &a) {\n      int k = int(a.size());\n      I sum = std::accumulate(a.begin(),\
    \ a.end(), I(0));\n      ++ct[k];\n      sq[k] += sum * sum;\n      for (int v\
    \ : a) {\n        ss[k] += v * v;\n      }\n      if (k <= 1) {\n        return;\n\
    \      }\n      for (int i = 0; i < k; ++i) {\n        for (int j = 0; j < k;\
    \ ++j) {\n          if (i != j) {\n            V z;\n            for (int a0 =\
    \ 0; a0 < k; ++a0) {\n              if (a0 != i && a0 != j) {\n              \
    \  z.push_back(a[a0]);\n              }\n            }\n            z.push_back(a[i]\
    \ - a[j]);\n            rec(z);\n          }\n        }\n      }\n    };\n   \
    \ rec(init);\n    auto out = random_ordered_difference_moments(init);\n    for\
    \ (int k = 1; k <= n; ++k) {\n      assert(sq[k] % M == ct[k] * out[k].sum_square\
    \ % M &&\n             ss[k] % M == ct[k] * out[k].squares_sum % M);\n      ++tests;\n\
    \    }\n  }\n  auto sample = [&](bool ok) {\n    assert(ok);\n    ++samples;\n\
    \  };\n  auto sw = [](V a, int t) {\n    auto p = distinct_value_sum_threshold_window(a,\
    \ t);\n    return p ? p->second - p->first : -1;\n  };\n  sample(sw({2, 2, 3,\
    \ 1}, 4) == 2);\n  sample(sw({3, 2, 3, 4}, 5) == 2);\n  sample(sw({5, 5, 4}, 5)\
    \ == 1);\n  auto ac = [](U a, unsigned u, unsigned v) {\n    auto c = alternating_target_xor_cuts(a,\
    \ u, v);\n    return c.odd + c.even;\n  };\n  sample(ac({2, 3, 1, 4}, 1, 5) ==\
    \ 1);\n  sample(ac({1, 0, 0}, 1, 0) == 3);\n  auto sum = [](V a) { return std::accumulate(a.begin(),\
    \ a.end(), 0); };\n  sample(sum(quota_complete_distinct_windows({1, 2, 1, 2, 2},\
    \ 2, 2)) == 2);\n  sample(sum(quota_complete_distinct_windows({3, 1, 2, 4}, 2,\
    \ 1)) == 3);\n  sample(spaced_zigzag_score({5, 4, 2}, 2)->score == 7);\n  sample(spaced_zigzag_score({3,\
    \ 5, 4, 2, 4}, 1)->score == 14);\n  sample(spaced_zigzag_score({5}, 1)->score\
    \ == 5);\n  auto nr = [](V a) {\n    auto p = one_replacement_nondecreasing_run(a);\n\
    \    return p.end - p.left;\n  };\n  sample(nr({1, 2, 3, 1, 2}) == 4);\n  sample(nr({2,\
    \ 2, 2, 2, 2}) == 5);\n  sample(sum(bounded_even_odd_window_ratio({1, 2, 1, 2},\
    \ 3, 2)) == 7);\n  sample(sum(bounded_even_odd_window_ratio({2, 2, 1}, 2, 1))\
    \ == 3);\n  sample(sum(bounded_even_odd_window_ratio({2, 2, 2}, 1, 1)) == 0);\n\
    \  sample(random_ordered_difference_moments({4, 5, 0})[1].sum_square == 665496263);\n\
    \  sample(random_ordered_difference_moments({450, 2026, 3, 21, 100})[1].sum_square\
    \ == 669406799);\n  std::cout << tests << \" independent comparisons, \" << samples\
    \ << \" official cases\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DistinctValueSumThresholdWindow.hpp
  - daily/algorithm/AlternatingTargetXorCuts.hpp
  - daily/algorithm/QuotaCompleteDistinctWindows.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/SpacedZigzagScore.hpp
  - daily/algorithm/OneReplacementNondecreasingRun.hpp
  - daily/algorithm/BoundedEvenOddWindowRatio.hpp
  - daily/algorithm/RandomOrderedDifferenceMoments.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_62.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_62.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_62.cpp
- /library/tests/sequence_transforms/range2_62.cpp.html
title: tests/sequence_transforms/range2_62.cpp
---
