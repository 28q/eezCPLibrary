---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CircularResidueDestinations.hpp
    title: "\u5186\u5468\u3092\u4E00\u5468\u672A\u6E80\u9032\u3093\u3067\u6240\u5B9A\
      \u306E\u5270\u4F59\u306B\u306A\u308B\u7D42\u70B9\u3092\u59CB\u70B9\u5225\u306B\
      \u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ContainedSubarrayTotal.hpp
    title: "\u6307\u5B9A\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u5168\u3066\u306E\
      \u9023\u7D9A\u90E8\u5206\u5217\u306E\u548C\u3092\u5408\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctRewardPartition.hpp
    title: "\u5404\u533A\u9593\u306E\u5024\u306E\u7A2E\u985E\u6570\u306E\u548C\u304C\
      \u6700\u5927\u306E\u5206\u5272\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DyadicBalancedAllocation.hpp
    title: "\u3069\u306E\u4E8C\u5206\u6728\u30EC\u30D9\u30EB\u3067\u3082\u548C\u304C\
      \u6700\u3082\u5747\u7B49\u306A\u6574\u6570\u5217\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FourColorPrecedenceWords.hpp
    title: "\u56DB\u7A2E\u985E\u306E\u5168\u51FA\u73FE\u306B\u304B\u304B\u308B\u5148\
      \u884C\u5236\u7D04\u3092\u6E80\u305F\u3059\u4E26\u3073\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LabeledGapErasureList.hpp
    title: "\u6307\u5B9A\u30E9\u30D9\u30EB\u76F4\u5F8C\u306E\u633F\u5165\u3068\u4E8C\
      \u30E9\u30D9\u30EB\u9593\u306E\u4E00\u62EC\u6D88\u53BB\u3092\u884C\u3046"
  - icon: ':warning:'
    path: daily/algorithm/OrderedPhaseSegmentAssignment.hpp
    title: "\u56FA\u5B9A\u9806\u306E\u5C40\u9762\u306B\u975E\u7A7A\u533A\u9593\u3092\
      \u4E00\u3064\u305A\u3064\u5272\u5F53\u3066\u308B\u6700\u9069\u5207\u308C\u76EE\
      \u3092\u6C42\u3081\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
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
    \ daily/algorithm/DistinctRewardPartition.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/DistinctRewardPartition.hpp\"\n#include \"daily/algorithm/ContainedSubarrayTotal.hpp\"\
    \n#include \"daily/algorithm/FourColorPrecedenceWords.hpp\"\n#include \"daily/algorithm/DyadicBalancedAllocation.hpp\"\
    \n#include \"daily/algorithm/OrderedPhaseSegmentAssignment.hpp\"\n#include \"\
    daily/algorithm/CircularResidueDestinations.hpp\"\n#include \"daily/algorithm/LabeledGapErasureList.hpp\"\
    \n#include <cassert>\n#include <bit>\n#include <iostream>\n#include <map>\n#include\
    \ <numeric>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing I = std::int64_t;\nusing U = std::uint64_t;\n\
    int main() {\n  int checks = 0, samples = 0;\n  std::mt19937 g(557771);\n  for\
    \ (int t = 0; t < 620; ++t) {\n    int n = 1 + g() % 9;\n    V a(n);\n    for\
    \ (int &x : a) {\n      x = int(g() % 9) - 4;\n    }\n    int k = 1 + g() % n;\n\
    \    std::vector<V> scores(k, V(n));\n    for (auto &v : scores) {\n      for\
    \ (int &x : v) {\n        x = int(g() % 15) - 7;\n      }\n    }\n    int b1 =\
    \ -1, b2 = -100000;\n    for (int m = 0; m < 1 << (n - 1); ++m) {\n      if (std::popcount(unsigned(m))\
    \ == k - 1) {\n        int d = 0, s = 0, row = 0;\n        std::set<int> f;\n\
    \        for (int i = 0; i < n; ++i) {\n          f.insert(a[i]);\n          s\
    \ += scores[row][i];\n          if (i + 1 == n || (m >> i & 1)) {\n          \
    \  d += int(f.size());\n            f.clear();\n            ++row;\n         \
    \ }\n        }\n        b1 = std::max(b1, d);\n        b2 = std::max(b2, s);\n\
    \      }\n    }\n    auto z = distinct_reward_partition(a, k);\n    auto q = ordered_phase_segment_assignment(scores);\n\
    \    assert(z && q && z->score == b1 && q->score == b2);\n    int p = 0, rs =\
    \ 0;\n    for (int j : z->ends) {\n      assert(j > p && j <= n);\n      rs +=\
    \ int(std::set<int>(a.begin() + p, a.begin() + j).size());\n      p = j;\n   \
    \ }\n    assert(rs == b1 && p == n);\n    p = rs = 0;\n    for (int i = 0; i <\
    \ k; ++i) {\n      assert(q->ends[i] > p && q->ends[i] <= n);\n      for (int\
    \ j = p; j < q->ends[i]; ++j) {\n        rs += scores[i][j];\n      }\n      p\
    \ = q->ends[i];\n    }\n    assert(rs == b2 && p == n);\n    checks += 2;\n  \
    \  ContainedSubarrayTotal idx(a);\n    for (int l = 0; l <= n; ++l) {\n      for\
    \ (int r = l; r <= n; ++r) {\n        I v = 0;\n        for (int i = l; i < r;\
    \ ++i) {\n          for (int j = i; j < r; ++j) {\n            v += std::accumulate(a.begin()\
    \ + i, a.begin() + j + 1, I(0));\n          }\n        }\n        assert(idx.total(l,\
    \ r) == v);\n        ++checks;\n      }\n    }\n    int mod = 1 + g() % 7, res\
    \ = int(g() % 11) - 5;\n    auto sol = circular_residue_destinations(a, mod, res);\n\
    \    for (int i = 0; i < n; ++i) {\n      int c = 0, v = 0;\n      for (int j\
    \ = 1; j < n; ++j) {\n        v += a[(i + j - 1) % n];\n        c += (v - res)\
    \ % mod == 0;\n      }\n      assert(c == sol[i]);\n      ++checks;\n    }\n \
    \ }\n  for (int a = 0; a < 4; ++a) {\n    for (int b = 0; b < 4; ++b) {\n    \
    \  for (int c = 0; c < 4; ++c) {\n        for (int d = 0; d < 4; ++d) {\n    \
    \      V v;\n          for (auto [k, m] : std::vector<std::pair<int, int>>{{0,\
    \ a}, {1, b}, {2, c}, {3, d}}) {\n            v.insert(v.end(), m, k);\n     \
    \     }\n          int ways = 0;\n          do {\n            bool ok = true;\n\
    \            for (int i = 0; i < int(v.size()); ++i) {\n              for (int\
    \ j = i + 1; j < int(v.size()); ++j) {\n                if ((v[i] == 2 && v[j]\
    \ == 0) || (v[i] == 3 && (v[j] == 0 || v[j] == 1))) {\n                  ok =\
    \ false;\n                }\n              }\n            }\n            ways\
    \ += ok;\n          } while (std::next_permutation(v.begin(), v.end()));\n   \
    \       assert(four_color_precedence_words(a, b, c, d) == ways);\n          ++checks;\n\
    \        }\n      }\n    }\n  }\n  for (int d = 0; d < 7; ++d) {\n    for (U total\
    \ = 0; total < 45; ++total) {\n      DyadicBalancedAllocation a(d, total);\n \
    \     std::vector<U> b;\n      for (U i = 0; i < a.size(); ++i) {\n        b.push_back(a.at(i));\n\
    \      }\n      U spread = 0;\n      for (int j = d; j >= 0; --j) {\n        auto\
    \ [lo, hi] = std::minmax_element(b.begin(), b.end());\n        spread = std::max(spread,\
    \ *hi - *lo);\n        for (int i = 0; i < int(b.size()); ++i) {\n          assert(a.subtree_sum(j,\
    \ U(i)) == b[i]);\n          ++checks;\n        }\n        std::vector<U> next;\n\
    \        for (std::size_t i = 0; i + 1 < b.size(); i += 2) {\n          next.push_back(b[i]\
    \ + b[i + 1]);\n        }\n        if (!j) {\n          assert(b[0] == total);\n\
    \        }\n        b.swap(next);\n      }\n      assert(spread == U(a.optimum_spread())\
    \ && spread == (total % a.size() != 0));\n    }\n  }\n  for (int rep = 0; rep\
    \ < 220; ++rep) {\n    V a{0};\n    LabeledGapErasureList s;\n    for (int j =\
    \ 1; j <= 80; ++j) {\n      if (a.size() < 2 || g() % 3) {\n        int pos =\
    \ g() % a.size();\n        s.insert_after(a[pos], j);\n        a.insert(a.begin()\
    \ + pos + 1, j);\n      } else {\n        int p = g() % a.size(), q = g() % a.size();\n\
    \        auto z = s.erase_between(a[p], a[q]);\n        if (p > q) {\n       \
    \   std::swap(p, q);\n        }\n        int sum = 0;\n        for (int i = p\
    \ + 1; i < q; ++i) {\n          sum += a[i];\n          assert(!s.contains(a[i]));\n\
    \        }\n        assert(z.count == std::max(0, q - p - 1) && z.sum == sum);\n\
    \        if (q > p) {\n          a.erase(a.begin() + p + 1, a.begin() + q);\n\
    \        }\n      }\n      ++checks;\n    }\n  }\n  assert(!distinct_reward_partition({1},\
    \ 2) && distinct_reward_partition({}, 0)->score == 0);\n  assert(!ordered_phase_segment_assignment({V{},\
    \ V{}}));\n  auto large = DyadicBalancedAllocation(63, std::numeric_limits<U>::max());\n\
    \  assert(large.at(0) == 2 && large.at(large.size() - 1) == 1);\n  {\n    assert(distinct_reward_partition({3,\
    \ 1, 4, 1, 5}, 3)->score == 5);\n  }\n  ++samples;\n  {\n    assert(distinct_reward_partition({2,\
    \ 5, 6, 4, 4, 1, 1, 3, 1, 4}, 3)->score == 9);\n  }\n  ++samples;\n  {\n    ContainedSubarrayTotal\
    \ idx({2, 1, 3, 3, 1});\n    assert(idx.total(1, 4) == 24);\n    assert(idx.total(0,\
    \ 4) == 44);\n    assert(idx.total(0, 5) == 74);\n    assert(idx.total(2, 3) ==\
    \ 3);\n  }\n  ++samples;\n  {\n    assert(four_color_precedence_words(1, 1, 1,\
    \ 1) == 5);\n  }\n  ++samples;\n  {\n    assert(four_color_precedence_words(1,\
    \ 2, 4, 8) == 2211);\n  }\n  ++samples;\n  {\n    assert(four_color_precedence_words(834150,\
    \ 21994, 467364, 994225) == 947921688);\n  }\n  ++samples;\n  {\n    DyadicBalancedAllocation\
    \ a(1, 11);\n    assert(a.optimum_spread() == 1);\n    U sum = 0;\n    for (U\
    \ j = 0; j < a.size(); ++j) {\n      sum += a.at(j);\n    }\n    assert(sum ==\
    \ 11);\n  }\n  ++samples;\n  {\n    DyadicBalancedAllocation a(3, 56);\n    assert(a.optimum_spread()\
    \ == 0);\n    U sum = 0;\n    for (U j = 0; j < a.size(); ++j) {\n      sum +=\
    \ a.at(j);\n    }\n    assert(sum == 56);\n  }\n  ++samples;\n  {\n    assert(ordered_phase_segment_assignment({{1,\
    \ 4, 2, 4, 3}, {2, 3, 4, 2, 2}, {3, 2, 4, 4, 3}})\n               ->score == 16);\n\
    \  }\n  ++samples;\n  {\n    assert(ordered_phase_segment_assignment({{1, 1, 1},\
    \ {1, 1, 1}, {1, 1, 1}})->score == 3);\n  }\n  ++samples;\n  {\n    assert(ordered_phase_segment_assignment(\n\
    \               {{2, 10, 7, 7, 7, 11}, {5, 7, 9, 10, 9, 12}, {6, 6, 7, 10, 12,\
    \ 7}})\n               ->score == 50);\n  }\n  ++samples;\n  {\n    auto z = circular_residue_destinations({2,\
    \ 1, 4, 3}, 3);\n    assert(std::accumulate(z.begin(), z.end(), I(0)) == 4);\n\
    \  }\n  ++samples;\n  {\n    auto z = circular_residue_destinations({1, 1}, 1000000);\n\
    \    assert(std::accumulate(z.begin(), z.end(), I(0)) == 0);\n  }\n  ++samples;\n\
    \  {\n    auto z = circular_residue_destinations({9, 9, 8, 2, 4, 4, 3, 5, 3},\
    \ 5);\n    assert(std::accumulate(z.begin(), z.end(), I(0)) == 11);\n  }\n  ++samples;\n\
    \  {\n    LabeledGapErasureList s;\n    s.insert_after(0, 1);\n    s.insert_after(1,\
    \ 2);\n    s.insert_after(0, 3);\n    assert(s.erase_between(2, 3).sum == 1);\n\
    \    s.insert_after(2, 5);\n    assert(s.erase_between(0, 5).sum == 5);\n  }\n\
    \  ++samples;\n  {\n    LabeledGapErasureList s;\n    s.insert_after(0, 1);\n\
    \    assert(s.erase_between(0, 1).sum == 0);\n  }\n  ++samples;\n  {\n    LabeledGapErasureList\
    \ s;\n    s.insert_after(0, 1);\n    s.insert_after(1, 2);\n    assert(s.erase_between(0,\
    \ 2).sum == 1);\n    assert(s.erase_between(0, 2).sum == 0);\n    s.insert_after(0,\
    \ 5);\n    s.insert_after(5, 6);\n    assert(s.erase_between(0, 5).sum == 0);\n\
    \    assert(s.erase_between(2, 6).sum == 0);\n    s.insert_after(6, 9);\n    s.insert_after(9,\
    \ 10);\n  }\n  ++samples;\n  std::cout << checks << \" independent checks and\
    \ \" << samples << \" official samples passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DistinctRewardPartition.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/ContainedSubarrayTotal.hpp
  - daily/algorithm/FourColorPrecedenceWords.hpp
  - daily/math/PrimeCombinatorics.hpp
  - daily/algorithm/DyadicBalancedAllocation.hpp
  - daily/algorithm/OrderedPhaseSegmentAssignment.hpp
  - daily/algorithm/CircularResidueDestinations.hpp
  - daily/algorithm/LabeledGapErasureList.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_55.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_55.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_55.cpp
- /library/tests/sequence_transforms/range2_55.cpp.html
title: tests/sequence_transforms/range2_55.cpp
---
