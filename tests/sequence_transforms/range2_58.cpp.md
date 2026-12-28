---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingResidueSumSubsequence.hpp
    title: "\u96A3\u308A\u5408\u3046\u63A1\u7528\u5024\u306E\u548C\u304C\u5168\u3066\
      \u540C\u3058\u5270\u4F59\u306B\u306A\u308B\u6700\u9577\u90E8\u5206\u5217\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AndTargetBlockEndCost.hpp
    title: "\u5404\u533A\u9593\u306EAND\u304C\u6307\u5B9A\u5217\u306B\u7B49\u3057\u3044\
      \u5206\u5272\u3067\u672B\u5C3E\u5024\u306E\u548C\u3092\u6700\u5C0F\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ClusteredCutEntryCosts.hpp
    title: "\u5207\u308C\u76EE\u306E\u5E83\u304C\u308A\u3092\u5236\u9650\u3057\u3066\
      \u533A\u9593\u5148\u982D\u5024\u306E\u7DCF\u548C\u3092\u6700\u5C0F\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/DynamicStrictExtremaCounts.hpp
    title: "\u70B9\u5909\u66F4\u4ED8\u304D\u533A\u9593\u306E\u5185\u5074\u306E\u53B3\
      \u5BC6\u306A\u5C71\u3068\u8C37\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedInventoryRunCapWords.hpp
    title: "\u4E8C\u5024\u306E\u500B\u6570\u3068\u5404\u5024\u306E\u9023\u9577\u4E0A\
      \u9650\u3092\u56FA\u5B9A\u3057\u3066\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumWindowMexWidths.hpp
    title: "\u533A\u9593\u9577\u3054\u3068\u306E\u6700\u5C0FMEX\u3068\u5B9F\u73FE\u3059\
      \u308B\u5DE6\u7AEF\u3092\u3059\u3079\u3066\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NoRepeatCyclicScoreLaw.hpp
    title: "\u9023\u7D9A\u540C\u624B\u3092\u7981\u6B62\u3057\u305F\u4E09\u3059\u304F\
      \u307F\u306E\u5F97\u70B9\u5DEE\u5206\u5E03\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/AndTargetBlockEndCost.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"daily/algorithm/AndTargetBlockEndCost.hpp\"\n#include \"daily/algorithm/AlternatingResidueSumSubsequence.hpp\"\
    \n#include \"daily/algorithm/NoRepeatCyclicScoreLaw.hpp\"\n#include \"daily/algorithm/FixedInventoryRunCapWords.hpp\"\
    \n#include \"daily/algorithm/ClusteredCutEntryCosts.hpp\"\n#include \"daily/algorithm/DynamicStrictExtremaCounts.hpp\"\
    \n#include \"daily/algorithm/MinimumWindowMexWidths.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily;\nusing I = std::int64_t;\nusing V = std::vector<int>;\nint main()\
    \ {\n  int checks = 0, samples = 0;\n  std::mt19937 g(581783);\n  for (int it\
    \ = 0; it < 640; ++it) {\n    int n = 1 + g() % 9, k = 1 + g() % n;\n    V a(n),\
    \ want(k);\n    for (int &x : a) {\n      x = g() % 8;\n    }\n    for (int &x\
    \ : want) {\n      x = g() % 8;\n    }\n    if (g() % 2) {\n      want.clear();\n\
    \      int v = a[0];\n      for (int i = 1; i <= n; ++i) {\n        if (i == n\
    \ || g() % 3 == 0) {\n          want.push_back(v);\n          if (i < n) {\n \
    \           v = a[i];\n          }\n        } else {\n          v &= a[i];\n \
    \       }\n      }\n    }\n    I best = 100000;\n    for (int m = 0; m < 1 <<\
    \ (n - 1); ++m) {\n      if (std::popcount(unsigned(m)) + 1 == int(want.size()))\
    \ {\n        V labels;\n        int v = a[0], cost = 0;\n        for (int i =\
    \ 0; i < n; ++i) {\n          v &= a[i];\n          if (i + 1 == n || (m >> i\
    \ & 1)) {\n            labels.push_back(v);\n            cost += a[i];\n     \
    \       if (i + 1 < n) {\n              v = a[i + 1];\n            }\n       \
    \   }\n        }\n        if (labels == want) {\n          best = std::min(best,\
    \ I(cost));\n        }\n      }\n    }\n    auto cut = and_target_block_end_cost(a,\
    \ want);\n    assert(bool(cut) == (best < 100000));\n    if (cut) {\n      assert(cut->cost\
    \ == best && cut->ends.size() == want.size());\n      int l = 0, c = 0;\n    \
    \  for (std::size_t j = 0; j < want.size(); ++j) {\n        int r = cut->ends[j],\
    \ v = a[l];\n        assert(r > l && r <= n);\n        for (int p = l; p < r;\
    \ ++p) {\n          v &= a[p];\n        }\n        assert(v == want[j]);\n   \
    \     c += a[r - 1];\n        l = r;\n      }\n      assert(l == n && c == best);\n\
    \    }\n    ++checks;\n    int mod = 1 + g() % 6;\n    for (int &x : a) {\n  \
    \    x = int(g() % 10) - 5;\n    }\n    int maxlen = 0;\n    for (int m = 1; m\
    \ < 1 << n; ++m) {\n      V v;\n      for (int i = 0; i < n; ++i) {\n        if\
    \ (m >> i & 1) {\n          v.push_back(a[i]);\n        }\n      }\n      bool\
    \ ok = true;\n      for (int i = 2; i < int(v.size()); ++i) {\n        ok &= (v[i]\
    \ - v[i - 2]) % mod == 0;\n      }\n      if (ok) {\n        maxlen = std::max(maxlen,\
    \ int(v.size()));\n      }\n    }\n    auto alt = alternating_residue_sum_subsequence(a,\
    \ mod);\n    assert(int(alt.indices.size()) == maxlen);\n    for (int i = 1; i\
    \ < maxlen; ++i) {\n      assert(alt.indices[i - 1] < alt.indices[i]);\n     \
    \ int x = a[alt.indices[i]] + a[alt.indices[i - 1]];\n      assert((x - alt.residue)\
    \ % mod == 0);\n    }\n    ++checks;\n    int k1 = 1 + g() % n, dist = g() % n;\n\
    \    I cheap = 100000;\n    for (int m = 1; m < (1 << n); m += 2) {\n      if\
    \ (std::popcount(unsigned(m)) == k1) {\n        V s;\n        int sum = 0;\n \
    \       for (int i = 0; i < n; ++i) {\n          if (m >> i & 1) {\n         \
    \   s.push_back(i);\n            sum += a[i];\n          }\n        }\n      \
    \  if (k1 == 1 || s.back() - s[1] <= dist) {\n          cheap = std::min(cheap,\
    \ I(sum));\n        }\n      }\n    }\n    auto c = clustered_cut_entry_costs(a,\
    \ k1, dist);\n    assert(bool(c) == (cheap < 100000));\n    if (c) {\n      I\
    \ score = 0;\n      for (int i : c->starts) {\n        score += a[i];\n      }\n\
    \      assert(score == cheap && score == c->cost && c->starts.front() == 0 &&\n\
    \             int(c->starts.size()) == k1 && (k1 == 1 || c->starts.back() - c->starts[1]\
    \ <= dist));\n    }\n    ++checks;\n    auto z = minimum_window_mex_widths(a);\n\
    \    auto mex = [&](int l, int w) {\n      std::set<int> f(a.begin() + l, a.begin()\
    \ + l + w);\n      int x = 0;\n      while (f.contains(x)) {\n        ++x;\n \
    \     }\n      return x;\n    };\n    for (int w = 1; w <= n; ++w) {\n      int\
    \ v = n;\n      for (int l = 0; l + w <= n; ++l) {\n        v = std::min(v, mex(l,\
    \ w));\n      }\n      assert(z[w - 1].mex == v && mex(z[w - 1].left, w) == v);\n\
    \      ++checks;\n    }\n    DynamicStrictExtremaCounts idx(a);\n    for (int\
    \ turn = 0; turn < 15; ++turn) {\n      int pos = g() % n;\n      a[pos] = int(g()\
    \ % 7) - 3;\n      idx.set(pos, a[pos]);\n      int l = g() % (n + 1), r = l +\
    \ g() % (n - l + 1), p = 0, v = 0;\n      for (int i = l + 1; i + 1 < r; ++i)\
    \ {\n        p += a[i] > a[i - 1] && a[i] > a[i + 1];\n        v += a[i] < a[i\
    \ - 1] && a[i] < a[i + 1];\n      }\n      assert((idx.query(l, r) == std::pair{p,\
    \ v}));\n      ++checks;\n    }\n  }\n  for (int n = 0; n < 10; ++n) {\n    for\
    \ (int z = 0; z <= n; ++z) {\n      for (int c = 0; c <= 4; ++c) {\n        for\
    \ (int d = 0; d <= 4; ++d) {\n          int ways = 0;\n          for (int m =\
    \ 0; m < 1 << n; ++m) {\n            if (std::popcount(unsigned(m)) == n - z)\
    \ {\n              int run = 0, last = -1;\n              bool ok = true;\n  \
    \            for (int i = 0; i < n; ++i) {\n                int v = m >> i & 1;\n\
    \                run = v == last ? run + 1 : 1;\n                last = v;\n \
    \               if (run > (v ? d : c)) {\n                  ok = false;\n    \
    \            }\n              }\n              ways += ok;\n            }\n  \
    \        }\n          assert(fixed_inventory_run_cap_words(z, n - z, c, d, 29)\
    \ == ways % 29);\n          ++checks;\n        }\n      }\n    }\n  }\n  for (int\
    \ it = 0; it < 230; ++it) {\n    int n = int(g() % 9);\n    V opp(n), ways(2 *\
    \ n + 1);\n    for (int &x : opp) {\n      x = g() % 3;\n    }\n    auto rec =\
    \ [&](auto &&self, int i, int last, int score) -> void {\n      if (i == n) {\n\
    \        ++ways[n + score];\n        return;\n      }\n      for (int x = 0; x\
    \ < 3; ++x) {\n        if (x != last) {\n          int d = (x + 3 - opp[i]) %\
    \ 3;\n          self(self, i + 1, x, score + (d == 1) - (d == 2));\n        }\n\
    \      }\n    };\n    rec(rec, 0, -1, 0);\n    for (int &x : ways) {\n      x\
    \ %= 17;\n    }\n    auto z = no_repeat_cyclic_score_law(opp, 17);\n    assert(z.offset\
    \ == n && z.count == ways);\n    ++checks;\n  }\n  assert(and_target_block_end_cost({1,\
    \ 4, 3, 3, 2}, {0, 3, 3, 2})->cost == 12 &&\n         and_target_block_end_cost({2,\
    \ 3, 5, 7, 7, 7, 5}, {0, 7, 5})->cost == 17 &&\n         !and_target_block_end_cost({1,\
    \ 2, 3, 4}, {2}));\n  samples += 3;\n  assert(alternating_residue_sum_subsequence({1,\
    \ 2, 3, 4, 5}, 2).indices.size() == 5 &&\n         alternating_residue_sum_subsequence({1,\
    \ 4, 2, 3, 1, 4}, 3).indices.size() == 4);\n  samples += 2;\n  auto wins = [](V\
    \ a) {\n    auto p = no_repeat_cyclic_score_law(a);\n    int s = 0;\n    for (int\
    \ i = p.offset + 1; i < int(p.count.size()); ++i) {\n      s += p.count[i];\n\
    \    }\n    return s;\n  };\n  assert(wins({0, 0, 0}) == 3 && wins({0, 1, 2, 0,\
    \ 1}) == 18);\n  samples += 2;\n  assert(fixed_inventory_run_cap_words(1, 1, 2,\
    \ 2) == 2 &&\n         fixed_inventory_run_cap_words(1, 2, 1, 1) == 1 &&\n   \
    \      fixed_inventory_run_cap_words(3, 3, 2, 2) == 14);\n  samples += 3;\n  assert(clustered_cut_entry_costs({1,\
    \ 3, 2, 6, 4, 2}, 3, 3)->cost == 5 &&\n         clustered_cut_entry_costs({10,\
    \ 1, 2, 2, 2, 1}, 4, 3)->cost == 15 &&\n         clustered_cut_entry_costs({10,\
    \ 8, 18, 9}, 3, 1)->cost == 36);\n  samples += 3;\n  {\n    DynamicStrictExtremaCounts\
    \ z({3, 1, 4, 2, 5});\n    z.set(3, 4);\n    assert(z.query(0, 5).first == 0);\n\
    \  }\n  {\n    DynamicStrictExtremaCounts z({4, 1, 4, 2, 1, 5});\n    z.set(2,\
    \ 4);\n    assert(z.query(0, 3).first == 0 && z.query(0, 5).first == 1);\n  }\n\
    \  samples += 2;\n  assert(minimum_window_mex_widths({0, 0, 1})[1].mex == 1);\n\
    \  ++samples;\n  assert(minimum_window_mex_widths({1, 1, 1})[1].mex == 0);\n \
    \ ++samples;\n  assert(minimum_window_mex_widths({0, 1, 0})[1].mex == 2);\n  ++samples;\n\
    \  assert(minimum_window_mex_widths({0, 0, 1, 2, 0, 1, 0})[2].mex == 2);\n  ++samples;\n\
    \  std::cout << checks << \" independent checks and \" << samples << \" official\
    \ samples passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AndTargetBlockEndCost.hpp
  - daily/algorithm/AlternatingResidueSumSubsequence.hpp
  - daily/algorithm/NoRepeatCyclicScoreLaw.hpp
  - daily/algorithm/FixedInventoryRunCapWords.hpp
  - daily/algorithm/ClusteredCutEntryCosts.hpp
  - daily/algorithm/DynamicStrictExtremaCounts.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/MinimumWindowMexWidths.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_58.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_58.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_58.cpp
- /library/tests/sequence_transforms/range2_58.cpp.html
title: tests/sequence_transforms/range2_58.cpp
---
