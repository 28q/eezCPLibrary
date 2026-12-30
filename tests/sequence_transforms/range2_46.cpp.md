---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ActivationRunLastTimes.hpp
    title: "\u5404\u9023\u7D9A\u6210\u5206\u30B5\u30A4\u30BA\u304C\u6700\u5F8C\u306B\
      \u5B58\u5728\u3059\u308B\u6D3B\u6027\u5316\u6642\u523B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AdditiveTripleSubsequence.hpp
    title: "\u76F4\u524D\u4E8C\u9805\u306E\u548C\u3092\u6B21\u9805\u3068\u3059\u308B\
      \u6700\u9577\u90E8\u5206\u5217\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BalancedTwoRowIntervalSelections.hpp
    title: "\u4E8C\u5217\u306E\u5404\u4F4D\u7F6E\u304B\u3089\u4E00\u65B9\u3092\u9078\
      \u3093\u3067\u9078\u629E\u5143\u3054\u3068\u306E\u548C\u304C\u7B49\u3057\u3044\
      \u533A\u9593\u6570"
  - icon: ':warning:'
    path: daily/algorithm/EqualSumSplitWithThreeOmissions.hpp
    title: "\u4E09\u70B9\u3092\u533A\u5207\u308A\u3068\u3057\u3066\u9664\u304D\u3001\
      \u56DB\u3064\u306E\u533A\u9593\u306E\u548C\u3092\u305D\u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualXorAdjacentPairSplits.hpp
    title: "\u9023\u7D9A\u4E8C\u533A\u9593\u306E XOR \u304C\u7B49\u3057\u3044\u5206\
      \u3051\u65B9\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FaceRunCappedRollCounts.hpp
    title: "\u5404\u8A18\u53F7\u306E\u6700\u5927\u9023\u7D9A\u51FA\u73FE\u56DE\u6570\
      \u5236\u7D04\u3092\u6E80\u305F\u3059\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ReversalVariationMaximum.hpp
    title: "\u533A\u9593\u53CD\u8EE2\u4E00\u56DE\u3067\u96A3\u63A5\u7D76\u5BFE\u5DEE\
      \u306E\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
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
    \ daily/algorithm/EqualSumSplitWithThreeOmissions.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/EqualSumSplitWithThreeOmissions.hpp\"\n#include\
    \ \"daily/algorithm/ActivationRunLastTimes.hpp\"\n#include \"daily/algorithm/EqualXorAdjacentPairSplits.hpp\"\
    \n#include \"daily/algorithm/FaceRunCappedRollCounts.hpp\"\n#include \"daily/algorithm/ReversalVariationMaximum.hpp\"\
    \n#include \"daily/algorithm/BalancedTwoRowIntervalSelections.hpp\"\n#include\
    \ \"daily/algorithm/AdditiveTripleSubsequence.hpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <numeric>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily;\nusing V = std::vector<int>;\nusing I = std::int64_t;\nusing U =\
    \ std::uint64_t;\nint main() {\n  std::mt19937 gen(460233);\n  int checks = 0,\
    \ samples = 0;\n  for (int t = 0; t < 1350; ++t) {\n    int n = gen() % 11;\n\
    \    V a(n), b(n);\n    for (int &i : a) {\n      i = int(gen() % 9) - 4;\n  \
    \  }\n    for (int &i : b) {\n      i = int(gen() % 9) - 4;\n    }\n    auto sum\
    \ = [&](int l, int r) { return std::accumulate(a.begin() + l, a.begin() + r, I(0));\
    \ };\n    std::set<std::array<int, 3>> eq;\n    for (int i = 1; i < n; i++) {\n\
    \      for (int j = i + 2; j < n; j++) {\n        for (int k = j + 2; k + 1 <\
    \ n; k++) {\n          if (sum(0, i) == sum(i + 1, j) && sum(0, i) == sum(j +\
    \ 1, k) &&\n              sum(0, i) == sum(k + 1, n)) {\n            eq.insert({i,\
    \ j, k});\n          }\n        }\n      }\n    }\n    auto cuts = equal_sum_split_with_three_omissions(a);\n\
    \    assert(bool(cuts) == !eq.empty() && (!cuts || eq.contains(*cuts)));\n   \
    \ ++checks;\n    V order(n), last(n + 1, -1), act(n);\n    std::iota(order.begin(),\
    \ order.end(), 0);\n    std::shuffle(order.begin(), order.end(), gen);\n    for\
    \ (int i = 0; i < n; i++) {\n      act[order[i]] = 1;\n      int len = 0;\n  \
    \    for (int j = 0; j <= n; j++) {\n        if (j < n && act[j]) {\n        \
    \  ++len;\n        } else if (len) {\n          last[len] = i + 1;\n         \
    \ len = 0;\n        }\n      }\n    }\n    assert(last == activation_run_last_times(order));\n\
    \    checks += n;\n    std::vector<std::uint32_t> ux;\n    for (int z : a) {\n\
    \      ux.push_back(std::uint32_t(z));\n    }\n    std::vector<U> ec(n);\n   \
    \ for (int r = 0; r < n; r++) {\n      for (int l = 0; l <= r; l++) {\n      \
    \  for (int m = l + 1; m <= r; m++) {\n          std::uint32_t x = 0, y = 0;\n\
    \          for (int i = l; i < m; i++) {\n            x ^= ux[i];\n          }\n\
    \          for (int i = m; i <= r; i++) {\n            y ^= ux[i];\n         \
    \ }\n          if (x == y) {\n            ++ec[r];\n          }\n        }\n \
    \     }\n    }\n    assert(ec == equal_xor_adjacent_pair_splits(ux));\n    checks\
    \ += n;\n    I best = 0;\n    std::pair<int, int> sel{0, 0};\n    auto cost =\
    \ [](const V &x) {\n      I v = 0;\n      for (int i = 1; i < int(x.size()); i++)\
    \ {\n        v += std::abs(I(x[i]) - x[i - 1]);\n      }\n      return v;\n  \
    \  };\n    best = cost(a);\n    for (int l = 0; l < n; l++) {\n      for (int\
    \ r = l + 1; r <= n; r++) {\n        auto x = a;\n        std::reverse(x.begin()\
    \ + l, x.begin() + r);\n        I v = cost(x);\n        if (v > best) {\n    \
    \      best = v;\n          sel = {l, r};\n        }\n      }\n    }\n    auto\
    \ rp = reversal_variation_maximum(a);\n    assert(rp.variation == best && (std::pair{rp.l,\
    \ rp.r} == sel));\n    ++checks;\n    V expected(n);\n    for (int l = 0; l <\
    \ n; l++) {\n      for (int r = l; r < n; r++) {\n        for (int m = 0; m <\
    \ (1 << (r - l + 1)); m++) {\n          int z = 0;\n          for (int j = l;\
    \ j <= r; j++) {\n            z += (m >> (j - l) & 1) ? a[j] : -b[j];\n      \
    \    }\n          if (!z) {\n            ++expected[r];\n          }\n       \
    \ }\n      }\n    }\n    assert(expected == balanced_two_row_interval_selections(a,\
    \ b));\n    checks += n;\n    int longest = 0;\n    for (int m = 0; m < (1 <<\
    \ n); m++) {\n      V seq;\n      for (int i = 0; i < n; i++) {\n        if (m\
    \ >> i & 1) {\n          seq.push_back(a[i]);\n        }\n      }\n      bool\
    \ ok = seq.size() >= 3;\n      for (int i = 2; i < int(seq.size()); i++) {\n \
    \       if (seq[i - 2] + seq[i - 1] != seq[i]) {\n          ok = false;\n    \
    \    }\n      }\n      if (ok) {\n        longest = std::max(longest, int(seq.size()));\n\
    \      }\n    }\n    auto f = additive_triple_subsequence(a);\n    assert(int(f.size())\
    \ == longest);\n    for (int i = 0; i < int(f.size()); i++) {\n      assert(f[i]\
    \ >= 0 && f[i] < n && (i == 0 || f[i - 1] < f[i]));\n      if (i >= 2) {\n   \
    \     assert(a[f[i - 2]] + a[f[i - 1]] == a[f[i]]);\n      }\n    }\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 500; t++) {\n    int n = gen() % 8, faces = gen()\
    \ % 5;\n    V cap(faces);\n    for (int &z : cap) {\n      z = gen() % 5;\n  \
    \  }\n    V ending(faces);\n    int total = 0;\n    auto fill = [&](auto &&self,\
    \ int pos, int last, int run) -> void {\n      if (pos == n) {\n        if (last\
    \ >= 0) {\n          ++ending[last];\n        }\n        ++total;\n        return;\n\
    \      }\n      for (int j = 0; j < faces; j++) {\n        int k = last == j ?\
    \ run + 1 : 1;\n        if (k <= cap[j]) {\n          self(self, pos + 1, j, k);\n\
    \        }\n      }\n    };\n    fill(fill, 0, -1, 0);\n    auto q = face_run_capped_roll_counts(n,\
    \ cap);\n    assert(q.total == total && q.ending == ending);\n    ++checks;\n\
    \  }\n  bool bad = false;\n  try {\n    activation_run_last_times({0, 0});\n \
    \ } catch (const std::invalid_argument &) {\n    bad = true;\n  }\n  assert(bad);\n\
    \  assert(balanced_two_row_interval_selections({0}, {0}) == V{2});\n  auto group\
    \ = [](V a, int k) {\n    for (int &x : a) {\n      --x;\n    }\n    return activation_run_last_times(a)[k];\n\
    \  };\n  assert(group({3, 5, 1, 2, 4}, 1) == 4);\n  assert(group({3, 1, 5, 4,\
    \ 2}, 2) == -1);\n  samples += 2;\n  auto total = [](std::vector<std::uint32_t>\
    \ a) {\n    auto v = equal_xor_adjacent_pair_splits(a);\n    return std::accumulate(v.begin(),\
    \ v.end(), U(0));\n  };\n  assert(total({2, 3, 1, 6, 7}) == 4 && total({1, 1,\
    \ 1, 1, 1}) == 10);\n  samples += 2;\n  assert(face_run_capped_roll_counts(2,\
    \ {1, 1, 2, 2, 2, 3}).total == 34);\n  assert(face_run_capped_roll_counts(2, {1,\
    \ 1, 1, 1, 1, 1}).total == 30);\n  assert(face_run_capped_roll_counts(3, {1, 1,\
    \ 1, 2, 2, 3}).total == 181);\n  samples += 3;\n  assert(reversal_variation_maximum({2,\
    \ 3, 1, 5, 4}).variation == 10);\n  assert(reversal_variation_maximum({2, 4, 9,\
    \ 24, 2, 1, 10}).variation == 68);\n  samples += 2;\n  assert(additive_triple_subsequence({1,\
    \ 2, 3, 4, 5, 6, 7, 8}).size() == 5 &&\n         additive_triple_subsequence({1,\
    \ 3, 7, 11, 12, 14, 18}).size() == 3);\n  samples += 2;\n  std::cout << checks\
    \ << \" independent comparisons and \" << samples << \" LeetCode fixtures\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/EqualSumSplitWithThreeOmissions.hpp
  - daily/algorithm/ActivationRunLastTimes.hpp
  - daily/algorithm/EqualXorAdjacentPairSplits.hpp
  - daily/algorithm/FaceRunCappedRollCounts.hpp
  - daily/algorithm/ReversalVariationMaximum.hpp
  - daily/algorithm/BalancedTwoRowIntervalSelections.hpp
  - daily/algorithm/AdditiveTripleSubsequence.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_46.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_46.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_46.cpp
- /library/tests/sequence_transforms/range2_46.cpp.html
title: tests/sequence_transforms/range2_46.cpp
---
