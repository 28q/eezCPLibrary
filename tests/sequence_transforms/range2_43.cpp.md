---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/PairwiseXorCollapseQueries.hpp
    title: "\u533A\u9593\u5185\u306E\u90E8\u5206\u5217\u3092\u96A3\u63A5 XOR \u3067\
      \u7573\u307F\u8FBC\u3093\u3060\u6700\u5927\u5024\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ScheduledResetMarkDeadline.hpp
    title: "\u6307\u5B9A\u65E5\u306E\u30EA\u30BB\u30C3\u30C8\u3068\u81EA\u7531\u306A\
      \u6E1B\u7B97\u30FB\u5B8C\u4E86\u5370\u3067\u5168\u9805\u3092\u7D42\u3048\u308B\
      \u6700\u521D\u306E\u65E5"
  - icon: ':warning:'
    path: daily/algorithm/SeparatedOrSelectionScore.hpp
    title: "\u524D\u5F8C\u306B K \u9805\u305A\u3064\u53D6\u3063\u305F\u4E8C\u3064\u306E\
      \ OR \u306E XOR \u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayDistinctSquareProfile.hpp
    title: "\u5404\u53F3\u7AEF\u3067\u533A\u9593\u306E\u76F8\u7570\u5024\u6570\u306E\
      \u4E8C\u4E57\u3092\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubsequenceChangeBudgetProfile.hpp
    title: "\u5024\u304C\u5207\u308A\u66FF\u308F\u308B\u56DE\u6570\u3092\u5236\u9650\
      \u3057\u305F\u6700\u9577\u90E8\u5206\u5217\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoRowMonotoneWindow.hpp
    title: "\u5404\u4F4D\u7F6E\u3067\u4E8C\u5019\u88DC\u304B\u3089\u9078\u3093\u3067\
      \u6700\u9577\u306E\u975E\u6E1B\u5C11\u533A\u9593\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WindowTopFrequencyWeight.hpp
    title: "\u5404\u7A93\u3067\u51FA\u73FE\u983B\u5EA6\u4E0A\u4F4D X \u7A2E\u306E\u5024\
      \u306E\u7DCF\u548C\u3092\u6C42\u3081\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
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
    \ daily/algorithm/ScheduledResetMarkDeadline.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/ScheduledResetMarkDeadline.hpp\"\n#include \"\
    daily/algorithm/PairwiseXorCollapseQueries.hpp\"\n#include \"daily/algorithm/SubsequenceChangeBudgetProfile.hpp\"\
    \n#include \"daily/algorithm/SeparatedOrSelectionScore.hpp\"\n#include \"daily/algorithm/SubarrayDistinctSquareProfile.hpp\"\
    \n#include \"daily/algorithm/WindowTopFrequencyWeight.hpp\"\n#include \"daily/algorithm/TwoRowMonotoneWindow.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using I = std::int64_t;\nusing U = std::uint32_t;\nusing P = std::pair<int, int>;\n\
    int main() {\n  std::mt19937 g(430131);\n  int checks = 0, samples = 0;\n  for\
    \ (int t = 0; t < 640; ++t) {\n    int n = g() % 5, d = g() % 10;\n    V a(n),\
    \ c(d);\n    for (int &x : a) {\n      x = g() % 4;\n    }\n    for (int &x :\
    \ c) {\n      x = int(g() % (n + 1)) - 1;\n    }\n    std::set<V> v{a};\n    auto\
    \ done = [](const V &a) {\n      return std::all_of(a.begin(), a.end(), [](int\
    \ x) { return x < 0; });\n    };\n    std::optional<int> best;\n    if (done(a))\
    \ {\n      best = 0;\n    }\n    for (int i = 0; i < d && !best; ++i) {\n    \
    \  auto w = v;\n      for (auto z : v) {\n        for (int j = 0; j < n; ++j)\
    \ {\n          if (z[j] >= 0) {\n            V h = z;\n            --h[j];\n \
    \           w.insert(h);\n          }\n        }\n        if (c[i] >= 0 && z[c[i]]\
    \ > 0) {\n          z[c[i]] = 0;\n          w.insert(z);\n        }\n      }\n\
    \      for (const V &z : w) {\n        if (done(z)) {\n          best = i + 1;\n\
    \        }\n      }\n      v.swap(w);\n    }\n    assert(scheduled_reset_mark_deadline(a,\
    \ c) == best);\n    ++checks;\n  }\n  for (int t = 0; t < 580; ++t) {\n    int\
    \ n = 1 + g() % 10;\n    std::vector<U> a(n);\n    for (U &x : a) {\n      x =\
    \ g() % 255;\n    }\n    std::vector<P> inp;\n    for (int l = 0; l < n; ++l)\
    \ {\n      for (int r = l + 1; r <= n; ++r) {\n        inp.emplace_back(l, r);\n\
    \      }\n    }\n    auto out = pairwise_xor_collapse_queries(a, inp);\n    for\
    \ (int j = 0; j < int(inp.size()); ++j) {\n      auto [l, r] = inp[j];\n     \
    \ bool first = true;\n      XorCollapseWindow best{};\n      for (int p = l; p\
    \ < r; ++p) {\n        for (int q = p + 1; q <= r; ++q) {\n          std::vector<U>\
    \ v(a.begin() + p, a.begin() + q);\n          while (v.size() > 1) {\n       \
    \     std::vector<U> w;\n            for (int i = 1; i < int(v.size()); ++i) {\n\
    \              w.push_back(v[i - 1] ^ v[i]);\n            }\n            v.swap(w);\n\
    \          }\n          if (first || v[0] > best.value) {\n            first =\
    \ false;\n            best = {v[0], p, q};\n          }\n        }\n      }\n\
    \      assert(out[j].l == best.l && out[j].r == best.r && out[j].value == best.value);\n\
    \      ++checks;\n    }\n  }\n  for (int t = 0; t < 540; ++t) {\n    int n = g()\
    \ % 13, k = g() % (n + 1);\n    V a(n), ref(k + 1);\n    for (int &x : a) {\n\
    \      x = g() % 5;\n    }\n    for (unsigned s = 0; s < (1u << n); ++s) {\n \
    \     int last = -1, changes = 0, sz = 0;\n      for (int i = 0; i < n; ++i) {\n\
    \        if (s >> i & 1) {\n          changes += last >= 0 && last != a[i];\n\
    \          last = a[i];\n          ++sz;\n        }\n      }\n      for (int j\
    \ = changes; j <= k; ++j) {\n        ref[j] = std::max(ref[j], sz);\n      }\n\
    \    }\n    assert(subsequence_change_budget_profile(a, k) == ref);\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 780; ++t) {\n    int n = 2 + g() % 10, k = 1 + g()\
    \ % (n / 2), b = g() % 6;\n    V a(n);\n    for (int &x : a) {\n      x = g()\
    \ % (1 << b);\n    }\n    int best = -1;\n    std::set<std::tuple<int, int, int>>\
    \ good;\n    for (unsigned mask = 0; mask < (1u << n); ++mask) {\n      if (std::popcount(mask)\
    \ == 2 * k) {\n        int l = 0, r = 0, seen = 0, last = -1;\n        for (int\
    \ i = 0; i < n; ++i) {\n          if (mask >> i & 1) {\n            if (seen <\
    \ k) {\n              l |= a[i];\n              last = i;\n            } else\
    \ {\n              r |= a[i];\n            }\n            ++seen;\n          }\n\
    \        }\n        int first = last + 1;\n        while (!(mask >> first & 1))\
    \ {\n          ++first;\n        }\n        for (int j = last + 1; j <= first;\
    \ ++j) {\n          good.emplace(l, r, j);\n        }\n        best = std::max(best,\
    \ l ^ r);\n      }\n    }\n    auto q = separated_or_selection_score(a, k, b);\n\
    \    assert(q.value == best && good.count({q.left_or, q.right_or, q.split}));\n\
    \    ++checks;\n  }\n  for (int t = 0; t < 1200; ++t) {\n    int n = g() % 27,\
    \ m = 1 + g() % 65;\n    V a(n), ref(n);\n    for (int &x : a) {\n      x = int(g()\
    \ % 13) - 6;\n    }\n    I sum = 0;\n    for (int l = 0; l < n; ++l) {\n     \
    \ std::set<int> v;\n      for (int r = l; r < n; ++r) {\n        v.insert(a[r]);\n\
    \        int z = int(v.size());\n        ref[r] = (ref[r] + z * z) % m;\n    \
    \    sum = (sum + z * z) % m;\n      }\n    }\n    auto q = subarray_distinct_square_profile(a,\
    \ m);\n    assert(q.ending == ref && q.total == sum);\n    ++checks;\n  }\n  for\
    \ (int t = 0; t < 1300; ++t) {\n    int n = 1 + g() % 32, k = 1 + g() % n, x =\
    \ g() % (k + 4);\n    V a(n);\n    for (int &v : a) {\n      v = int(g() % 17)\
    \ - 8;\n    }\n    std::vector<I> ref;\n    for (int l = 0; l + k <= n; ++l) {\n\
    \      std::map<int, int> f;\n      for (int i = l; i < l + k; ++i) {\n      \
    \  ++f[a[i]];\n      }\n      std::vector<P> order;\n      for (auto [v, ct] :\
    \ f) {\n        order.emplace_back(ct, v);\n      }\n      std::sort(order.rbegin(),\
    \ order.rend());\n      I z = 0;\n      for (int j = 0; j < std::min(x, int(order.size()));\
    \ ++j) {\n        z += I(order[j].first) * order[j].second;\n      }\n      ref.push_back(z);\n\
    \    }\n    assert(ref == window_top_frequency_weight(a, k, x));\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 680; ++t) {\n    int n = g() % 11;\n    std::vector<std::array<int,\
    \ 2>> a(n);\n    for (auto &row : a) {\n      for (int &x : row) {\n        x\
    \ = int(g() % 9) - 4;\n      }\n    }\n    int len = 0, left = 0;\n    for (int\
    \ l = 0; l < n; ++l) {\n      for (int r = l + 1; r <= n; ++r) {\n        if (r\
    \ - l > len) {\n          bool ok = false;\n          for (int s = 0; s < (1 <<\
    \ (r - l)) && !ok; ++s) {\n            bool yes = true;\n            for (int\
    \ j = l + 1; j < r; ++j) {\n              if (a[j - 1][(s >> (j - 1 - l)) & 1]\
    \ > a[j][(s >> (j - l)) & 1]) {\n                yes = false;\n              }\n\
    \            }\n            ok = yes;\n          }\n          if (ok) {\n    \
    \        len = r - l;\n            left = l;\n          }\n        }\n      }\n\
    \    }\n    auto q = two_row_monotone_window(a);\n    assert(q.l == left && q.r\
    \ - q.l == len && int(q.row.size()) == len);\n    for (int i = 0; i < len; ++i)\
    \ {\n      assert(q.row[i] == 0 || q.row[i] == 1);\n      if (i) {\n        assert(a[q.l\
    \ + i - 1][q.row[i - 1]] <= a[q.l + i][q.row[i]]);\n      }\n    }\n    ++checks;\n\
    \  }\n  assert(scheduled_reset_mark_deadline({3, 2, 3}, {0, 2, 1, 1, 1, 1, 2})\
    \ == 6);\n  ++samples;\n  assert(scheduled_reset_mark_deadline({0, 0, 1, 2}, {0,\
    \ 1, 0, 1, 0, 1, 0, 1}) == 7);\n  ++samples;\n  assert(!scheduled_reset_mark_deadline({1,\
    \ 2, 3}, {0, 1, 2}));\n  ++samples;\n  {\n    auto q = pairwise_xor_collapse_queries({2,\
    \ 8, 4, 32, 16, 1}, {{0, 3}, {1, 5}, {0, 6}});\n    assert(q[0].value == 12 &&\
    \ q[1].value == 60 && q[2].value == 60);\n    ++samples;\n  }\n  assert(subsequence_change_budget_profile({1,\
    \ 2, 1, 1, 3}, 2).back() == 4);\n  ++samples;\n  assert(subsequence_change_budget_profile({1,\
    \ 2, 3, 4, 5, 1}, 0).back() == 2);\n  ++samples;\n  assert(separated_or_selection_score({2,\
    \ 6, 7}, 1, 3).value == 5);\n  ++samples;\n  assert(separated_or_selection_score({4,\
    \ 2, 5, 6, 7}, 2, 3).value == 2);\n  ++samples;\n  assert(subarray_distinct_square_profile({1,\
    \ 2, 1}).total == 15);\n  ++samples;\n  assert(subarray_distinct_square_profile({2,\
    \ 2}).total == 3);\n  ++samples;\n  assert(\n      (window_top_frequency_weight({1,\
    \ 1, 2, 2, 3, 4, 2, 3}, 6, 2) == std::vector<I>{6, 10, 12}));\n  ++samples;\n\
    \  for (const auto &a : std::vector<std::vector<std::array<int, 2>>>{\n      \
    \     {{2, 1}, {3, 2}, {1, 1}}, {{1, 2}, {3, 2}, {2, 3}, {1, 4}}, {{1, 2}, {1,\
    \ 2}}}) {\n    auto q = two_row_monotone_window(a);\n    assert(q.r - q.l == (a.size()\
    \ == 4 ? 4 : 2));\n    ++samples;\n  }\n  std::cout << checks << \" independent\
    \ checks and \" << samples << \" LeetCode fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ScheduledResetMarkDeadline.hpp
  - daily/algorithm/PairwiseXorCollapseQueries.hpp
  - daily/algorithm/SubsequenceChangeBudgetProfile.hpp
  - daily/algorithm/SeparatedOrSelectionScore.hpp
  - daily/algorithm/SubarrayDistinctSquareProfile.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/WindowTopFrequencyWeight.hpp
  - daily/algorithm/TwoRowMonotoneWindow.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_43.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_43.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_43.cpp
- /library/tests/sequence_transforms/range2_43.cpp.html
title: tests/sequence_transforms/range2_43.cpp
---
