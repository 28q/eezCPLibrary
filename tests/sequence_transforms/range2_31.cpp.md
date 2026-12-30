---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CommonRemainderLongestRange.hpp
    title: "\u5171\u901A\u306E\u6CD5\u3067\u5168\u8981\u7D20\u306E\u4F59\u308A\u304C\
      \u63C3\u3046\u6700\u9577\u533A\u9593"
  - icon: ':warning:'
    path: daily/algorithm/EndRemovalProductTrace.hpp
    title: "\u5DE6\u53F3\u7AEF\u3092\u6D88\u3059\u76F4\u524D\u306E\u5168\u4F53\u7A4D\
      \u3092\u9806\u306B\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EveryWindowMinimumLabel.hpp
    title: "\u5168\u3066\u306E\u9577\u3055 k \u306E\u7A93\u306B\u73FE\u308C\u308B\u6700\
      \u5C0F\u30E9\u30D9\u30EB\u3092\u9577\u3055\u5225\u306B\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntervalMajorityActivationTimes.hpp
    title: "\u5404\u533A\u9593\u3067\u904E\u534A\u6570\u306E\u4F4D\u7F6E\u304C\u521D\
      \u3081\u3066\u6709\u52B9\u306B\u306A\u308B\u6642\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/KnockoutWinnerRuleIndex.hpp
    title: "\u5B8C\u5168\u4E8C\u5206\u6728\u306E min/max/\u672A\u6307\u5B9A\u9078\u629E\
      \u306E\u4E00\u70B9\u66F4\u65B0\u3068\u6839\u306E\u53EF\u80FD\u5024\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp
    title: "\u63A5\u982D\u8F9E\u306E\u91CD\u8907\u6700\u5927\u5024\u3067\u7F6E\u63DB\
      \u3057\u7D9A\u3051\u305F\u5168\u72B6\u614B\u306E\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/SubarraySumMinusPeak.hpp
    title: "\u533A\u9593\u548C\u304B\u3089\u6700\u5927\u8981\u7D20\u4E00\u500B\u3092\
      \u9664\u3044\u305F\u5024\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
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
    \ daily/algorithm/EndRemovalProductTrace.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"daily/algorithm/EndRemovalProductTrace.hpp\"\n#include \"daily/algorithm/IntervalMajorityActivationTimes.hpp\"\
    \n#include \"daily/algorithm/SubarraySumMinusPeak.hpp\"\n#include \"daily/algorithm/EveryWindowMinimumLabel.hpp\"\
    \n#include \"daily/algorithm/KnockoutWinnerRuleIndex.hpp\"\n#include \"daily/algorithm/CommonRemainderLongestRange.hpp\"\
    \n#include \"daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp\"\n#include\
    \ <cassert>\n#include <deque>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <random>\n#include <set>\n#include <string>\nusing namespace eez::daily;\n\
    using I = std::int64_t;\nusing V = std::vector<int>;\nusing P = std::pair<int,\
    \ int>;\nstatic int champions(const std::string &s) {\n  int n = int(s.size())\
    \ + 1, i = 0;\n  std::vector<std::vector<int>> groups(n);\n  for (int j = 0; j\
    \ < n; ++j) {\n    groups[j] = {j};\n  }\n  while (groups.size() > 1) {\n    std::vector<std::vector<int>>\
    \ next;\n    for (int j = 0; j < (int)groups.size(); j += 2) {\n      std::set<int>\
    \ z;\n      for (int x : groups[j]) {\n        for (int y : groups[j + 1]) {\n\
    \          if (s[i] != '1') {\n            z.insert(std::min(x, y));\n       \
    \   }\n          if (s[i] != '0') {\n            z.insert(std::max(x, y));\n \
    \         }\n        }\n      }\n      ++i;\n      next.emplace_back(z.begin(),\
    \ z.end());\n    }\n    groups.swap(next);\n  }\n  return int(groups[0].size());\n\
    }\nint main() {\n  std::mt19937 rng(324814);\n  int checks = 0;\n  for (int t\
    \ = 0; t < 1100; ++t) {\n    int n = rng() % 20, m = 1 + rng() % 40;\n    V a(n);\n\
    \    for (int &i : a) {\n      i = int(rng() % 41) - 20;\n    }\n    std::deque<int>\
    \ q(a.begin(), a.end());\n    std::string s;\n    V out;\n    while (!q.empty())\
    \ {\n      I v = 1 % m;\n      for (int y : q) {\n        v = v * y % m;\n   \
    \   }\n      out.push_back(int((v + m) % m));\n      if (rng() % 2) {\n      \
    \  s += 'L';\n        q.pop_front();\n      } else {\n        s += 'R';\n    \
    \    q.pop_back();\n      }\n    }\n    assert(end_removal_product_trace(a, s,\
    \ m) == out);\n    ++checks;\n  }\n  for (int t = 0; t < 900; ++t) {\n    int\
    \ n = 1 + rng() % 10;\n    V events(rng() % 15);\n    for (int &v : events) {\n\
    \      v = rng() % n;\n    }\n    std::vector<P> ranges;\n    V ans;\n    for\
    \ (int l = 0; l <= n; ++l) {\n      for (int r = l; r <= n; ++r) {\n        V\
    \ active(n);\n        int res = -1;\n        for (int i = 0; i < (int)events.size();\
    \ ++i) {\n          active[events[i]] = 1;\n          if (std::accumulate(active.begin()\
    \ + l, active.begin() + r, 0) * 2 > r - l) {\n            res = i + 1;\n     \
    \       break;\n          }\n        }\n        ranges.emplace_back(l, r);\n \
    \       ans.push_back(res);\n        ++checks;\n      }\n    }\n    assert(interval_majority_activation_times(n,\
    \ events, ranges) == ans);\n  }\n  for (int t = 0; t < 1100; ++t) {\n    int n\
    \ = rng() % 18;\n    V a(n);\n    for (int &v : a) {\n      v = int(rng() % 21)\
    \ - 10;\n    }\n    I best = 0;\n    for (int l = 0; l < n; ++l) {\n      I s\
    \ = 0;\n      int m = INT32_MIN;\n      for (int r = l; r < n; ++r) {\n      \
    \  s += a[r];\n        m = std::max(m, a[r]);\n        best = std::max(best, s\
    \ - m);\n      }\n    }\n    auto p = subarray_sum_minus_peak(a);\n    if (n)\
    \ {\n      assert(p && p->score == best && p->l >= 0 && p->l < p->r && p->r <=\
    \ n);\n      I z = std::accumulate(a.begin() + p->l, a.begin() + p->r, I(0));\n\
    \      assert(z - *std::max_element(a.begin() + p->l, a.begin() + p->r) == best);\n\
    \    } else {\n      assert(!p);\n    }\n    ++checks;\n  }\n  for (int t = 0;\
    \ t < 700; ++t) {\n    int n = rng() % 13;\n    V a(n);\n    for (int &i : a)\
    \ {\n      i = int(rng() % 8) - 3;\n    }\n    std::set<int> vals(a.begin(), a.end());\n\
    \    std::vector<std::optional<int>> exp;\n    for (int k = 1; k <= n; ++k) {\n\
    \      std::optional<int> best;\n      for (int x : vals) {\n        bool ok =\
    \ true;\n        for (int j = 0; j + k <= n; ++j) {\n          if (std::find(a.begin()\
    \ + j, a.begin() + j + k, x) == a.begin() + j + k) {\n            ok = false;\n\
    \          }\n        }\n        if (ok) {\n          best = x;\n          break;\n\
    \        }\n      }\n      exp.push_back(best);\n    }\n    assert(every_window_minimum_label(a)\
    \ == exp);\n    ++checks;\n  }\n  for (int t = 0; t < 215; ++t) {\n    int n =\
    \ 1 << (rng() % 5);\n    std::string s(n - 1, '?');\n    auto next = [&]() { return\
    \ std::string(\"01?\")[rng() % 3]; };\n    for (char &c : s) {\n      c = next();\n\
    \    }\n    KnockoutWinnerRuleIndex idx(s);\n    for (int k = 0; k < 15; ++k)\
    \ {\n      assert(idx.count() == champions(s));\n      ++checks;\n      if (n\
    \ > 1) {\n        int j = rng() % (n - 1);\n        s[j] = next();\n        idx.set(j,\
    \ s[j]);\n      }\n    }\n  }\n  KnockoutWinnerRuleIndex idx(\"0110?11\");\n \
    \ std::vector<std::pair<int, char>> changes{{5, '1'}, {6, '?'}, {7, '?'},\n  \
    \                                          {1, '?'}, {5, '?'}, {1, '1'}};\n  V\
    \ sample;\n  for (auto [i, c] : changes) {\n    idx.set(i - 1, c);\n    sample.push_back(idx.count());\n\
    \  }\n  assert((sample == V{1, 2, 3, 3, 5, 4}));\n  for (int t = 0; t < 930; ++t)\
    \ {\n    int n = rng() % 14;\n    V a(n);\n    for (int &i : a) {\n      i = int(rng()\
    \ % 17) - 8;\n    }\n    auto p = common_remainder_longest_range(a);\n    int\
    \ lo = 0, len = 0;\n    for (int l = 0; l < n; ++l) {\n      for (int r = l +\
    \ 1; r <= n; ++r) {\n        bool ok = false;\n        for (int m = 2; m <= 17;\
    \ ++m) {\n          bool all = true;\n          for (int i = l + 1; i < r; ++i)\
    \ {\n            if ((a[i] - a[l]) % m) {\n              all = false;\n      \
    \      }\n          }\n          if (all) {\n            ok = true;\n        \
    \    break;\n          }\n        }\n        if (ok && r - l > len) {\n      \
    \    len = r - l;\n          lo = l;\n        }\n      }\n    }\n    assert(p.l\
    \ == lo && p.r == lo + len && p.modulus >= 2);\n    for (int i = p.l + 1; i <\
    \ p.r; ++i) {\n      assert((I(a[i]) - a[p.l]) % p.modulus == 0);\n    }\n   \
    \ ++checks;\n  }\n  assert(common_remainder_longest_range({INT32_MIN, INT32_MAX}).modulus\
    \ == 4294967295LL);\n  for (int t = 0; t < 940; ++t) {\n    int n = rng() % 16;\n\
    \    V a(n);\n    for (int &i : a) {\n      i = rng() % 9;\n    }\n    V v = a;\n\
    \    I expected = 0;\n    for (int i = 0; i <= n; ++i) {\n      I s = std::accumulate(v.begin(),\
    \ v.end(), I(0));\n      if (!s) {\n        break;\n      }\n      expected +=\
    \ s;\n      V w;\n      for (int j = 0; j < n; ++j) {\n        std::map<int, int>\
    \ freq;\n        for (int k = 0; k <= j; ++k) {\n          ++freq[v[k]];\n   \
    \     }\n        int largest = 0;\n        for (auto [x, c] : freq) {\n      \
    \    if (c >= 2) {\n            largest = std::max(largest, x);\n          }\n\
    \        }\n        w.push_back(largest);\n      }\n      v.swap(w);\n    }\n\
    \    assert(repeated_prefix_duplicate_maximum_sum(a) == expected);\n    ++checks;\n\
    \  }\n  std::cout << checks << \" independent checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/EndRemovalProductTrace.hpp
  - daily/algorithm/IntervalMajorityActivationTimes.hpp
  - daily/data-structure/WaveletMatrix.hpp
  - daily/algorithm/SubarraySumMinusPeak.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/EveryWindowMinimumLabel.hpp
  - daily/algorithm/KnockoutWinnerRuleIndex.hpp
  - daily/algorithm/CommonRemainderLongestRange.hpp
  - daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_31.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_31.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_31.cpp
- /library/tests/sequence_transforms/range2_31.cpp.html
title: tests/sequence_transforms/range2_31.cpp
---
