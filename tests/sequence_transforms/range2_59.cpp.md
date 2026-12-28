---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DistinctDivisibilityBudgetWindows.hpp
    title: "\u500D\u6570\u306E\u500B\u6570\u304C\u5236\u9650\u5185\u306B\u3042\u308B\
      \u7570\u306A\u308B\u9023\u7D9A\u5024\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualPairThresholdEnds.hpp
    title: "\u540C\u3058\u5024\u306E\u6DFB\u5B57\u5BFE\u3092\u6240\u5B9A\u6570\u542B\
      \u3080\u6700\u77ED\u53F3\u7AEF\u3068\u5168\u533A\u9593\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ForwardJumpEndpointScores.hpp
    title: "\u8DDD\u96E2\u306B\u51FA\u767A\u70B9\u307E\u305F\u306F\u5230\u7740\u70B9\
      \u306E\u5024\u3092\u639B\u3051\u305F\u524D\u9032\u5F97\u70B9\u3092\u6700\u5927\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LowerBoundedLabeledBipartitions.hpp
    title: "\u5DE6\u53F3\u306E\u548C\u304C\u5225\u3005\u306E\u4E0B\u9650\u4EE5\u4E0A\
      \u3068\u306A\u308B\u5206\u914D\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SeparatedCoprimeRollSequences.hpp
    title: "\u96A3\u63A5\u304C\u4E92\u3044\u306B\u7D20\u3067\u8FD1\u63A5\u518D\u4F7F\
      \u7528\u3057\u306A\u3044\u51FA\u76EE\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubsequenceSumUnionBits.hpp
    title: "\u5168\u90E8\u5206\u5217\u548C\u306E\u3069\u308C\u304B\u3067\u7ACB\u3064\
      \u30D3\u30C3\u30C8\u306E\u96C6\u5408\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SuffixOrSaturationWidths.hpp
    title: "\u63A5\u5C3E\u8F9E\u306E OR \u304C\u521D\u3081\u3066\u63C3\u3046\u533A\
      \u9593\u5E45\u3092\u5168\u59CB\u70B9\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnequispacedThreeColorTriplets.hpp
    title: "\u7B49\u9593\u9694\u3067\u306A\u3044\u7570\u8272\u4E09\u3064\u7D44\u3092\
      \u4E2D\u592E\u4F4D\u7F6E\u5225\u306B\u6570\u3048\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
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
    \ daily/algorithm/EqualPairThresholdEnds.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/EqualPairThresholdEnds.hpp\"\n#include \"daily/algorithm/SuffixOrSaturationWidths.hpp\"\
    \n#include \"daily/algorithm/DistinctDivisibilityBudgetWindows.hpp\"\n#include\
    \ \"daily/algorithm/SeparatedCoprimeRollSequences.hpp\"\n#include \"daily/algorithm/SubsequenceSumUnionBits.hpp\"\
    \n#include \"daily/algorithm/LowerBoundedLabeledBipartitions.hpp\"\n#include \"\
    daily/algorithm/ForwardJumpEndpointScores.hpp\"\n#include \"daily/algorithm/UnequispacedThreeColorTriplets.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <functional>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing U = std::vector<std::uint32_t>;\nusing I =\
    \ std::int64_t;\nint main() {\n  int checks = 0, official = 0;\n  std::mt19937\
    \ g(59223);\n  for (int trial = 0; trial < 1500; ++trial) {\n    int n = g() %\
    \ 11;\n    V a(n);\n    U b(n);\n    for (int i = 0; i < n; ++i) {\n      a[i]\
    \ = int(g() % 9) - 4;\n      b[i] = g() % 512;\n    }\n    int k = g() % 13, p\
    \ = 1 + g() % 6;\n    auto w = equal_pair_threshold_ends(a, k);\n    auto orw\
    \ = suffix_or_saturation_widths(b);\n    I total = 0;\n    std::set<V> distinct;\n\
    \    for (int l = 0; l < n; ++l) {\n      int end = -1, pairs = 0, mul = 0;\n\
    \      std::uint32_t best = 0, cur = 0;\n      int olen = 1;\n      for (int j\
    \ = l; j < n; ++j) {\n        best |= b[j];\n      }\n      for (int r = l; r\
    \ < n; ++r) {\n        cur |= b[r];\n        if (cur < best) {\n          olen\
    \ = r - l + 2;\n        }\n        for (int q = l; q < r; ++q) {\n          pairs\
    \ += a[q] == a[r];\n        }\n        if (pairs >= k) {\n          ++total;\n\
    \          if (end < 0) {\n            end = r + 1;\n          }\n        }\n\
    \        mul += a[r] % p == 0;\n        if (mul <= k) {\n          distinct.insert(V(a.begin()\
    \ + l, a.begin() + r + 1));\n        }\n      }\n      assert(w.first_end[l] ==\
    \ end && orw[l] == olen);\n      checks += 2;\n    }\n    assert(w.count == total\
    \ && distinct_divisibility_budget_windows(a, k, p) == I(distinct.size()));\n \
    \   checks += 2;\n    int left = g() % 15, right = g() % 15;\n    V fees;\n  \
    \  for (int x : a) {\n      fees.push_back(x + 4);\n    }\n    auto allcost =\
    \ std::accumulate(fees.begin(), fees.end(), 0);\n    int valid = 0;\n    std::uint64_t\
    \ united = 0;\n    I best[2] = {-100000, -100000};\n    if (!n) {\n      best[0]\
    \ = best[1] = 0;\n    }\n    for (int mask = 0; mask < (1 << n); ++mask) {\n \
    \     int used = 0;\n      std::uint64_t bits = 0;\n      std::vector<int> path;\n\
    \      for (int i = 0; i < n; ++i) {\n        if (mask >> i & 1) {\n         \
    \ used += fees[i];\n          bits += b[i];\n          path.push_back(i);\n  \
    \      }\n      }\n      united |= bits;\n      valid += used >= left && allcost\
    \ - used >= right;\n      if (path.empty() || path.front() != 0 || path.back()\
    \ != n - 1) {\n        continue;\n      }\n      I sc[2] = {};\n      for (std::size_t\
    \ i = 1; i < path.size(); ++i) {\n        int l = path[i - 1], r = path[i];\n\
    \        sc[0] += I(r - l) * a[l];\n        sc[1] += I(r - l) * a[r];\n      }\n\
    \      for (int q = 0; q < 2; ++q) {\n        best[q] = std::max(best[q], sc[q]);\n\
    \      }\n    }\n    assert(subsequence_sum_union_bits(b) == united &&\n     \
    \      lower_bounded_labeled_bipartitions(fees, left, right) == valid);\n    checks\
    \ += 2;\n    for (int mode = 0; mode < 2; ++mode) {\n      auto path = forward_jump_endpoint_scores(a,\
    \ mode);\n      assert(best[mode] == path.score);\n      I replay = 0;\n     \
    \ if (n) {\n        assert(path.positions.front() == 0 && path.positions.back()\
    \ == n - 1);\n      } else {\n        assert(path.positions.empty());\n      }\n\
    \      for (std::size_t t = 1; t < path.positions.size(); ++t) {\n        int\
    \ l = path.positions[t - 1], r = path.positions[t];\n        assert(r > l);\n\
    \        replay += I(r - l) * a[mode ? r : l];\n      }\n      assert(replay ==\
    \ path.score);\n      ++checks;\n    }\n    V col(n);\n    for (auto &x : col)\
    \ {\n      x = g() % 3;\n    }\n    std::vector<I> triple(n);\n    for (int i\
    \ = 0; i < n; ++i) {\n      for (int j = i + 1; j < n; ++j) {\n        for (int\
    \ t = j + 1; t < n; ++t) {\n          if (col[i] != col[j] && col[i] != col[t]\
    \ && col[j] != col[t] && j - i != t - j) {\n            ++triple[j];\n       \
    \   }\n        }\n      }\n    }\n    assert(unequispaced_three_color_triplets(col)\
    \ == triple);\n    ++checks;\n  }\n  for (int n = 0; n <= 10; ++n) {\n    int\
    \ ct = 0;\n    V seq;\n    std::function<void()> rec = [&] {\n      if (int(seq.size())\
    \ == n) {\n        ++ct;\n        return;\n      }\n      for (int f = 1; f <=\
    \ 6; ++f) {\n        if (!seq.empty() && (std::gcd(seq.back(), f) != 1 || seq.back()\
    \ == f)) {\n          continue;\n        }\n        if (seq.size() >= 2 && seq[seq.size()\
    \ - 2] == f) {\n          continue;\n        }\n        seq.push_back(f);\n  \
    \      rec();\n        seq.pop_back();\n      }\n    };\n    rec();\n    assert(separated_coprime_roll_sequences(n)\
    \ == ct);\n    ++checks;\n  }\n  auto sample = [&](bool v) {\n    assert(v);\n\
    \    ++official;\n  };\n  sample(distinct_divisibility_budget_windows({2, 3, 3,\
    \ 2, 2}, 2, 2) == 11);\n  sample(distinct_divisibility_budget_windows({1, 2, 3,\
    \ 4}, 4, 1) == 10);\n  sample(separated_coprime_roll_sequences(4) == 184);\n \
    \ sample(separated_coprime_roll_sequences(2) == 22);\n  sample(suffix_or_saturation_widths({1,\
    \ 0, 2, 1, 3}) == V({3, 3, 2, 2, 1}));\n  sample(suffix_or_saturation_widths({1,\
    \ 2}) == V({2, 1}));\n  sample(equal_pair_threshold_ends({1, 1, 1, 1, 1}, 10).count\
    \ == 1);\n  sample(equal_pair_threshold_ends({3, 1, 4, 3, 2, 2, 4}, 2).count ==\
    \ 4);\n  sample(lower_bounded_labeled_bipartitions({1, 2, 3, 4}, 4, 4) == 6);\n\
    \  sample(lower_bounded_labeled_bipartitions({3, 3, 3}, 4, 4) == 0);\n  sample(lower_bounded_labeled_bipartitions({6,\
    \ 6}, 2, 2) == 2);\n  sample(forward_jump_endpoint_scores({1, 3, 1, 5}).score\
    \ == 7);\n  sample(forward_jump_endpoint_scores({4, 3, 1, 3, 2}).score == 16);\n\
    \  auto rgb = unequispaced_three_color_triplets({0, 0, 1, 2});\n  sample(std::accumulate(rgb.begin(),\
    \ rgb.end(), I(0)) == 1);\n  assert(subsequence_sum_union_bits({0xffffffffu, 0xffffffffu})\
    \ == 0x1ffffffffull);\n  ++checks;\n  std::cout << checks << \" independent checks;\
    \ \" << official << \" official samples\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/EqualPairThresholdEnds.hpp
  - daily/algorithm/SuffixOrSaturationWidths.hpp
  - daily/algorithm/DistinctDivisibilityBudgetWindows.hpp
  - daily/string/SuffixIndex.hpp
  - daily/algorithm/SeparatedCoprimeRollSequences.hpp
  - daily/algorithm/SubsequenceSumUnionBits.hpp
  - daily/algorithm/LowerBoundedLabeledBipartitions.hpp
  - daily/algorithm/ForwardJumpEndpointScores.hpp
  - daily/algorithm/UnequispacedThreeColorTriplets.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_59.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_59.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_59.cpp
- /library/tests/sequence_transforms/range2_59.cpp.html
title: tests/sequence_transforms/range2_59.cpp
---
