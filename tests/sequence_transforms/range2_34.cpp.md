---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AudienceAndRoleAssignment.hpp
    title: "\u5F79\u5272\u5225\u91CD\u307F\u306E\u5358\u5C04\u5272\u5F53\u3068\u6B8B\
      \u4F59\u306E\u9AD8\u3005 K \u500B\u306E\u9078\u629E\u306E\u6700\u5927\u91CD\u307F\
      \u548C"
  - icon: ':warning:'
    path: daily/algorithm/CyclicUnequalNeighborColors.hpp
    title: "\u5186\u5468\u3067\u5024\u304C\u7570\u306A\u308B\u96A3\u4EBA\u3092\u7570\
      \u8272\u306B\u3059\u308B\u6700\u5C11\u5F69\u8272"
  - icon: ':warning:'
    path: daily/algorithm/GrowingStockResetDeadline.hpp
    title: "\u5897\u52A0\u5F8C\u306B\u4E00\u70B9\u3092\u30EA\u30BB\u30C3\u30C8\u3057\
      \u3066\u7DCF\u91CF\u3092\u3057\u304D\u3044\u5024\u4EE5\u4E0B\u306B\u3059\u308B\
      \u6700\u521D\u306E\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/HalfSubtractArrayBudget.hpp
    title: "\u5207\u308A\u4E0A\u3052\u534A\u6E1B\u30FB\u6761\u4EF6\u4ED8\u304D\u5B9A\
      \u6570\u6E1B\u7B97\u306E\u56DE\u6570\u5236\u7D04\u4ED8\u304D\u6700\u5C0F\u914D\
      \u5217\u548C"
  - icon: ':warning:'
    path: daily/algorithm/IndependentRangeClearPrefix.hpp
    title: "\u533A\u9593\u5185\u306E\u5404\u70B9\u3092\u72EC\u7ACB\u306B\u6E1B\u3089\
      \u3057\u3066\u5168\u8981\u7D20\u3092 0 \u306B\u3067\u304D\u308B\u6700\u77ED\u6307\
      \u793A\u5217"
  - icon: ':warning:'
    path: daily/algorithm/RightwardHigherMeetingIndex.hpp
    title: "\u53F3\u65B9\u5411\u306E\u53B3\u5BC6\u5897\u52A0\u5024\u3078\u306E\u79FB\
      \u52D5\u3067\u4E8C\u59CB\u70B9\u304B\u3089\u5171\u901A\u5230\u9054\u3059\u308B\
      \u6700\u5DE6\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/TreeLocalTwoColorBaskets.hpp
    title: "\u5404\u7FA4\u306E\u4E8C\u5024\u500B\u6570\u3092 K \u500B\u305A\u3064\u306E\
      \u540C\u5024\u307E\u305F\u306F\u540C\u4E00\u7FA4\u306B\u5206\u3051\u308B\u6700\
      \u5927\u7D44\u6570"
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
    \ daily/algorithm/GrowingStockResetDeadline.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"daily/algorithm/GrowingStockResetDeadline.hpp\"\n#include \"daily/algorithm/RightwardHigherMeetingIndex.hpp\"\
    \n#include \"daily/algorithm/IndependentRangeClearPrefix.hpp\"\n#include \"daily/algorithm/HalfSubtractArrayBudget.hpp\"\
    \n#include \"daily/algorithm/AudienceAndRoleAssignment.hpp\"\n#include \"daily/algorithm/CyclicUnequalNeighborColors.hpp\"\
    \n#include \"daily/algorithm/TreeLocalTwoColorBaskets.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;\nusing I = std::int64_t;\nusing V = std::vector<int>;\n\
    using P = std::pair<int, int>;\nstatic int fruit(std::vector<P> &a, int k) {\n\
    \  int best = 0, total = 0;\n  for (auto [r, b] : a) {\n    total += r + b;\n\
    \  }\n  if (total < k) {\n    return 0;\n  }\n  auto enumerate = [&](auto &&self,\
    \ int i, int left, bool colored, int sites, int mask) -> void {\n    if (!left)\
    \ {\n      if (sites == 1 || mask != 3) {\n        best = std::max(best, 1 + fruit(a,\
    \ k));\n      }\n      return;\n    }\n    if (i == (int)a.size()) {\n      return;\n\
    \    }\n    auto [r, b] = a[i];\n    for (int x = 0; x <= std::min(r, left); ++x)\
    \ {\n      for (int y = 0; y <= std::min(b, left - x); ++y) {\n        bool used\
    \ = x + y > 0;\n        int nextmask = mask | (x ? 1 : 0) | (y ? 2 : 0);\n   \
    \     if ((colored || used) && sites + used > 1 && nextmask == 3) {\n        \
    \  continue;\n        }\n        a[i] = {r - x, b - y};\n        self(self, i\
    \ + 1, left - x - y, colored || used, sites + used, nextmask);\n        a[i] =\
    \ {r, b};\n      }\n    }\n  };\n  enumerate(enumerate, 0, k, false, 0, 0);\n\
    \  return best;\n}\nint main() {\n  std::mt19937 rng(345712);\n  int checks =\
    \ 0;\n  for (int t = 0; t < 500; ++t) {\n    int n = rng() % 6, limit = int(rng()\
    \ % 27) - 2;\n    std::vector<P> a(n);\n    V v(n);\n    for (int i = 0; i < n;\
    \ ++i) {\n      a[i] = {int(rng() % 6), int(rng() % 5)};\n      v[i] = a[i].first;\n\
    \    }\n    std::set<V> states{v};\n    int ans = -1;\n    for (int k = 0; k <=\
    \ n; ++k) {\n      bool ok = false;\n      for (auto &s : states) {\n        if\
    \ (std::accumulate(s.begin(), s.end(), 0) <= limit) {\n          ok = true;\n\
    \        }\n      }\n      if (ok) {\n        ans = k;\n        break;\n     \
    \ }\n      std::set<V> next;\n      for (auto s : states) {\n        for (int\
    \ i = 0; i < n; ++i) {\n          s[i] += a[i].second;\n        }\n        next.insert(s);\n\
    \        for (int i = 0; i < n; ++i) {\n          int old = s[i];\n          s[i]\
    \ = 0;\n          next.insert(s);\n          s[i] = old;\n        }\n      }\n\
    \      states.swap(next);\n    }\n    auto p = growing_stock_reset_deadline(a,\
    \ limit);\n    assert(p.value_or(-1) == ans);\n    ++checks;\n  }\n  for (int\
    \ t = 0; t < 330; ++t) {\n    int n = 1 + rng() % 13;\n    V a(n);\n    for (int\
    \ &x : a) {\n      x = int(rng() % 8) - 4;\n    }\n    RightwardHigherMeetingIndex\
    \ p(a);\n    for (int k = 0; k < 6; ++k) {\n      std::vector<V> reachable(n,\
    \ V(n));\n      for (int i = 0; i < n; ++i) {\n        reachable[i][i] = 1;\n\
    \        for (int j = i; j < n; ++j) {\n          if (reachable[i][j]) {\n   \
    \         for (int z = j + 1; z < n; ++z) {\n              if (a[z] > a[j]) {\n\
    \                reachable[i][z] = 1;\n              }\n            }\n      \
    \    }\n        }\n      }\n      for (int i = 0; i < n; ++i) {\n        for (int\
    \ j = 0; j < n; ++j) {\n          int first = -1;\n          for (int z = 0; z\
    \ < n; ++z) {\n            if (reachable[i][z] && reachable[j][z]) {\n       \
    \       first = z;\n              break;\n            }\n          }\n       \
    \   assert(p.meet(i, j) == first);\n          ++checks;\n        }\n      }\n\
    \      int i = rng() % n, v = int(rng() % 8) - 4;\n      a[i] = v;\n      p.set(i,\
    \ v);\n    }\n  }\n  for (int t = 0; t < 720; ++t) {\n    int n = rng() % 8, q\
    \ = rng() % 12;\n    V a(n), cap(n);\n    for (int &x : a) {\n      x = rng()\
    \ % 8;\n    }\n    std::vector<std::array<int, 3>> ops;\n    for (int i = 0; i\
    \ < q; ++i) {\n      int l = rng() % (n + 1), r = l + rng() % (n - l + 1);\n \
    \     ops.push_back({l, r, int(rng() % 5)});\n    }\n    int ans = -1;\n    for\
    \ (int k = 0; k <= q; ++k) {\n      bool ok = true;\n      for (int i = 0; i <\
    \ n; ++i) {\n        if (cap[i] < a[i]) {\n          ok = false;\n        }\n\
    \      }\n      if (ok) {\n        ans = k;\n        break;\n      }\n      if\
    \ (k < q) {\n        auto [l, r, v] = ops[k];\n        for (int i = l; i < r;\
    \ ++i) {\n          cap[i] += v;\n        }\n      }\n    }\n    assert(independent_range_clear_prefix(a,\
    \ ops).value_or(-1) == ans);\n    ++checks;\n  }\n  for (int t = 0; t < 625; ++t)\
    \ {\n    int n = rng() % 8, k = rng() % 9, H = rng() % 6, S = rng() % 6;\n   \
    \ V a(n);\n    for (int &i : a) {\n      i = rng() % 16;\n    }\n    auto rec\
    \ = [&](auto &&self, int i, int h, int s) -> int {\n      if (i == n) {\n    \
    \    return 0;\n      }\n      int x = a[i], half = (x + 1) / 2, b = x + self(self,\
    \ i + 1, h, s);\n      if (h) {\n        b = std::min(b, half + self(self, i +\
    \ 1, h - 1, s));\n      }\n      if (s && x >= k) {\n        b = std::min(b, x\
    \ - k + self(self, i + 1, h, s - 1));\n      }\n      if (h && s && x >= k) {\n\
    \        b = std::min(b, (x - k + 1) / 2 + self(self, i + 1, h - 1, s - 1));\n\
    \      }\n      if (h && s && half >= k) {\n        b = std::min(b, half - k +\
    \ self(self, i + 1, h - 1, s - 1));\n      }\n      return b;\n    };\n    assert(half_subtract_array_budget(a,\
    \ k, H, S) == rec(rec, 0, H, S));\n    ++checks;\n  }\n  for (int t = 0; t < 720;\
    \ ++t) {\n    int n = rng() % 8, p = rng() % 4, k = rng() % 5;\n    V a(n);\n\
    \    std::vector<V> roles(n, V(p));\n    for (int i = 0; i < n; ++i) {\n     \
    \ a[i] = rng() % 12;\n      for (int &x : roles[i]) {\n        x = rng() % 12;\n\
    \      }\n    }\n    int best = -1;\n    auto rec = [&](auto &&self, int i, int\
    \ taken, int spec, int z) -> void {\n      if (i == n) {\n        if (taken ==\
    \ (1 << p) - 1) {\n          best = std::max(best, z);\n        }\n        return;\n\
    \      }\n      self(self, i + 1, taken, spec, z);\n      if (spec < k) {\n  \
    \      self(self, i + 1, taken, spec + 1, z + a[i]);\n      }\n      for (int\
    \ j = 0; j < p; ++j) {\n        if (!(taken >> j & 1)) {\n          self(self,\
    \ i + 1, taken | (1 << j), spec, z + roles[i][j]);\n        }\n      }\n    };\n\
    \    rec(rec, 0, 0, 0, 0);\n    assert(audience_and_role_assignment(a, roles,\
    \ p, k).value_or(-1) == best);\n    ++checks;\n  }\n  for (int t = 0; t < 590;\
    \ ++t) {\n    int n = rng() % 10;\n    V a(n), b(n);\n    for (int &x : a) {\n\
    \      x = rng() % 4;\n    }\n    auto ok = [&](const V &v) {\n      for (int\
    \ i = 0; i < n; ++i) {\n        int j = (i + 1) % n;\n        if (a[i] != a[j]\
    \ && v[i] == v[j]) {\n          return false;\n        }\n      }\n      return\
    \ true;\n    };\n    int optimum = !n ? 0 : 1;\n    for (; optimum <= 3; ++optimum)\
    \ {\n      auto rec = [&](auto &&self, int i) -> bool {\n        if (i == n) {\n\
    \          return ok(b);\n        }\n        for (int c = 0; c < optimum; ++c)\
    \ {\n          b[i] = c;\n          if (self(self, i + 1)) {\n            return\
    \ true;\n          }\n        }\n        return false;\n      };\n      if (rec(rec,\
    \ 0)) {\n        break;\n      }\n    }\n    auto c = cyclic_unequal_neighbor_colors(a);\n\
    \    assert(c.count == optimum && (int)c.color.size() == n && ok(c.color));\n\
    \    for (int z : c.color) {\n      assert(z >= 0 && z < optimum);\n    }\n  \
    \  ++checks;\n  }\n  for (int t = 0; t < 310; ++t) {\n    int n = rng() % 4, k\
    \ = 2 + rng() % 4;\n    std::vector<P> a(n);\n    for (auto &[r, b] : a) {\n \
    \     r = rng() % 3;\n      b = rng() % 3;\n    }\n    assert(tree_local_two_color_baskets(a,\
    \ k) == fruit(a, k));\n    ++checks;\n  }\n  assert(tree_local_two_color_baskets({{2,\
    \ 3}, {0, 3}}, 1) == 8);\n  std::cout << checks << \" independent checks\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/GrowingStockResetDeadline.hpp
  - daily/algorithm/RightwardHigherMeetingIndex.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/IndependentRangeClearPrefix.hpp
  - daily/algorithm/HalfSubtractArrayBudget.hpp
  - daily/algorithm/AudienceAndRoleAssignment.hpp
  - daily/algorithm/CyclicUnequalNeighborColors.hpp
  - daily/algorithm/TreeLocalTwoColorBaskets.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_34.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_34.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_34.cpp
- /library/tests/sequence_transforms/range2_34.cpp.html
title: tests/sequence_transforms/range2_34.cpp
---
