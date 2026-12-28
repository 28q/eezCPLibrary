---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BatchedQuarterReductionRounds.hpp
    title: "\u6574\u6570\u533A\u9593\u3092\u540C\u6642\u4E8C\u9805\u306E\u56DB\u5206\
      \u306E\u4E00\u5207\u308A\u6368\u3066\u3067\u30BC\u30ED\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FatigueLimitedParallelWork.hpp
    title: "\u4ED5\u4E8B\u6642\u9593\u304C\u4E00\u5358\u4F4D\u3054\u3068\u5897\u3048\
      \u308B\u4E26\u5217\u62C5\u5F53\u8005\u3078\u6574\u6570\u4ED5\u4E8B\u3092\u914D\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/NearbyPickupOrFabrication.hpp
    title: "\u96A3\u63A5\u79FB\u52D5\u3068\u65B0\u898F\u914D\u7F6E\u3067\u4E2D\u5FC3\
      \u306B\u6307\u5B9A\u500B\u6570\u3092\u56DE\u53CE\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RatioBoundedPairXor.hpp
    title: "\u4E8C\u500D\u4EE5\u5185\u306E\u4E8C\u5024\u304B\u3089\u6392\u4ED6\u7684\
      \u8AD6\u7406\u548C\u304C\u6700\u5927\u306E\u7D44\u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/TwoGlobalHoleReplacements.hpp
    title: "\u4E8C\u3064\u306E\u5171\u901A\u7F6E\u63DB\u5024\u3067\u6B20\u640D\u5217\
      \u306E\u6700\u5927\u96A3\u63A5\u5DEE\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ValueWindowPresenceCounts.hpp
    title: "\u5404\u5024\u304C\u4F55\u500B\u306E\u56FA\u5B9A\u5E45\u7A93\u306B\u73FE\
      \u308C\u308B\u304B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WidestWeakRiseWitness.hpp
    title: "\u5024\u304C\u4E0B\u304C\u3089\u306A\u3044\u6700\u3082\u96E2\u308C\u305F\
      \u4E8C\u4F4D\u7F6E\u3092\u5FA9\u5143\u3059\u308B"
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
    \ daily/algorithm/BatchedQuarterReductionRounds.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/BatchedQuarterReductionRounds.hpp\"\n#include\
    \ \"daily/algorithm/TwoGlobalHoleReplacements.hpp\"\n#include \"daily/algorithm/NearbyPickupOrFabrication.hpp\"\
    \n#include \"daily/algorithm/ValueWindowPresenceCounts.hpp\"\n#include \"daily/algorithm/WidestWeakRiseWitness.hpp\"\
    \n#include \"daily/algorithm/RatioBoundedPairXor.hpp\"\n#include \"daily/algorithm/FatigueLimitedParallelWork.hpp\"\
    \n#include <cassert>\n#include <functional>\n#include <iostream>\n#include <map>\n\
    #include <numeric>\n#include <queue>\n#include <random>\n#include <set>\n#include\
    \ <tuple>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing I =\
    \ std::int64_t;\nint main() {\n  int checks = 0, official = 0;\n  std::mt19937\
    \ g(60787);\n  for (int low = 1; low <= 24; ++low) {\n    for (int n = 2; n <=\
    \ 5; ++n) {\n      V a;\n      for (int j = 0; j < n; ++j) {\n        a.push_back(low\
    \ + j);\n      }\n      std::map<V, int> memo;\n      std::function<int(V)> rec\
    \ = [&](V z) {\n        if (z.back() == 0) {\n          return 0;\n        }\n\
    \        if (auto it = memo.find(z); it != memo.end()) {\n          return it->second;\n\
    \        }\n        int ans = 1000;\n        for (int i = 0; i < n; ++i) {\n \
    \         for (int j = i + 1; j < n; ++j) {\n            if (!z[i] && !z[j]) {\n\
    \              continue;\n            }\n            auto q = z;\n           \
    \ q[i] /= 4;\n            q[j] /= 4;\n            std::sort(q.begin(), q.end());\n\
    \            ans = std::min(ans, 1 + rec(q));\n          }\n        }\n      \
    \  return memo[z] = ans;\n      };\n      assert(batched_quarter_reduction_rounds({{unsigned(low),\
    \ unsigned(low + n - 1)}})[0] ==\n             unsigned(rec(a)));\n      ++checks;\n\
    \    }\n  }\n  for (int it = 0; it < 750; ++it) {\n    int n = g() % 8;\n    V\
    \ a(n);\n    for (auto &x : a) {\n      x = g() % 2 ? -1 : int(1 + g() % 7);\n\
    \    }\n    int ans = 100;\n    auto eval = [](const V &z) {\n      int m = 0;\n\
    \      for (int i = 1; i < int(z.size()); ++i) {\n        m = std::max(m, std::abs(z[i]\
    \ - z[i - 1]));\n      }\n      return m;\n    };\n    for (int x = 1; x <= 7;\
    \ ++x) {\n      for (int y = x; y <= 7; ++y) {\n        V b = a;\n        std::function<void(int)>\
    \ rec = [&](int i) {\n          if (i == n) {\n            ans = std::min(ans,\
    \ eval(b));\n            return;\n          }\n          if (a[i] != -1) {\n \
    \           rec(i + 1);\n            return;\n          }\n          b[i] = x;\n\
    \          rec(i + 1);\n          b[i] = y;\n          rec(i + 1);\n        };\n\
    \        rec(0);\n      }\n    }\n    auto f = two_global_hole_replacements(a);\n\
    \    assert(f.difference == ans && eval(f.values) == ans);\n    for (int i = 0;\
    \ i < n; ++i) {\n      assert(a[i] == -1 ? (f.values[i] == f.low || f.values[i]\
    \ == f.high) : a[i] == f.values[i]);\n    }\n    ++checks;\n  }\n  for (int it\
    \ = 0; it < 310; ++it) {\n    int n = 1 + g() % 6, k = g() % 5, c = g() % 4;\n\
    \    V a(n);\n    int mask = 0;\n    for (int i = 0; i < n; ++i) {\n      a[i]\
    \ = g() % 2;\n      mask += a[i] << i;\n    }\n    int ans = 100;\n    for (int\
    \ pivot = 0; pivot < n; ++pivot) {\n      using S = std::tuple<int, int, int>;\n\
    \      std::queue<S> q;\n      std::map<S, int> dist;\n      S init{mask & ~(1\
    \ << pivot), a[pivot], 0};\n      dist[init] = 0;\n      q.push(init);\n     \
    \ while (!q.empty()) {\n        auto s = q.front();\n        q.pop();\n      \
    \  auto [m, got, used] = s;\n        int dd = dist[s];\n        if (got >= k)\
    \ {\n          ans = std::min(ans, dd);\n          break;\n        }\n       \
    \ auto put = [&](int bits, int get, int u) {\n          S t{bits, get, u};\n \
    \         if (dist.emplace(t, dd + 1).second) {\n            q.push(t);\n    \
    \      }\n        };\n        for (int j = 0; j < n; ++j) {\n          if (j !=\
    \ pivot && used < c && !(m >> j & 1)) {\n            put(m | (1 << j), got, used\
    \ + 1);\n          }\n          for (int dif : {-1, 1}) {\n            int t =\
    \ j + dif;\n            if (t >= 0 && t < n && (m >> j & 1) && !(m >> t & 1))\
    \ {\n              int next = m ^ (1 << j);\n              if (t == pivot) {\n\
    \                put(next, got + 1, used);\n              } else {\n         \
    \       put(next | (1 << t), got, used);\n              }\n            }\n   \
    \       }\n        }\n      }\n    }\n    auto r = nearby_pickup_or_fabrication(a,\
    \ k, c);\n    assert((r ? r->moves : 100) == ans);\n    ++checks;\n  }\n  for\
    \ (int it = 0; it < 1300; ++it) {\n    int n = 1 + g() % 20, k = 1 + g() % n;\n\
    \    V a(n);\n    std::vector<std::uint32_t> b(n);\n    for (int i = 0; i < n;\
    \ ++i) {\n      a[i] = int(g() % 11) - 5;\n      b[i] = g() % 35;\n    }\n   \
    \ std::map<int, int> want;\n    for (int l = 0; l + k <= n; ++l) {\n      std::set<int>\
    \ distinct(a.begin() + l, a.begin() + l + k);\n      for (int v : distinct) {\n\
    \        ++want[v];\n      }\n    }\n    assert(value_window_presence_counts(a,\
    \ k) == want);\n    int width = 0;\n    std::uint32_t bx = 0;\n    for (int i\
    \ = 0; i < n; ++i) {\n      for (int j = 0; j < n; ++j) {\n        if (i < j &&\
    \ a[i] <= a[j]) {\n          width = std::max(width, j - i);\n        }\n    \
    \    if (std::max(b[i], b[j]) <= 2ull * std::min(b[i], b[j])) {\n          bx\
    \ = std::max(bx, b[i] ^ b[j]);\n        }\n      }\n    }\n    auto w = widest_weak_rise_witness(a);\n\
    \    assert((w ? w->second - w->first : 0) == width);\n    if (w) {\n      assert(a[w->first]\
    \ <= a[w->second]);\n    }\n    auto pr = ratio_bounded_pair_xor(b);\n    assert(pr\
    \ && pr->value == bx && (b[pr->first] ^ b[pr->second]) == bx &&\n           std::max(b[pr->first],\
    \ b[pr->second]) <= 2ull * std::min(b[pr->first], b[pr->second]));\n    checks\
    \ += 3;\n  }\n  for (int it = 0; it < 600; ++it) {\n    int people = 1 + g() %\
    \ 7, h = g() % 18;\n    V rates(people);\n    for (auto &x : rates) {\n      x\
    \ = 1 + g() % 7;\n    }\n    std::vector<I> end;\n    for (int t : rates) {\n\
    \      for (int v = 1; v <= h; ++v) {\n        end.push_back(I(t) * v * (v + 1)\
    \ / 2);\n      }\n    }\n    std::sort(end.begin(), end.end());\n    auto p =\
    \ fatigue_limited_parallel_work(rates, h);\n    assert(p.time == (h ? end[h -\
    \ 1] : 0) &&\n           std::accumulate(p.units.begin(), p.units.end(), 0) ==\
    \ h);\n    for (int j = 0; j < people; ++j) {\n      assert(I(rates[j]) * p.units[j]\
    \ * (p.units[j] + 1) / 2 <= p.time);\n    }\n    ++checks;\n  }\n  auto samp =\
    \ [&](bool ok) {\n    assert(ok);\n    ++official;\n  };\n  auto a = batched_quarter_reduction_rounds({{1,\
    \ 2}, {2, 4}});\n  samp(a[0] + a[1] == 3);\n  samp(batched_quarter_reduction_rounds({{2,\
    \ 6}})[0] == 4);\n  samp(two_global_hole_replacements({1, 2, -1, 10, 8}).difference\
    \ == 4);\n  samp(two_global_hole_replacements({-1, -1, -1}).difference == 0);\n\
    \  samp(two_global_hole_replacements({-1, 10, -1, 8}).difference == 1);\n  samp(nearby_pickup_or_fabrication({1,\
    \ 1, 0, 0, 0, 1, 1, 0, 0, 1}, 3, 1)->moves == 3);\n  samp(nearby_pickup_or_fabrication({0,\
    \ 0, 0, 0}, 2, 3)->moves == 4);\n  auto maxonce = [](const V &a, int k) {\n  \
    \  int ans = -1;\n    for (auto [v, num] : value_window_presence_counts(a, k))\
    \ {\n      if (num == 1) {\n        ans = v;\n      }\n    }\n    return ans;\n\
    \  };\n  samp(maxonce({3, 9, 2, 1, 7}, 3) == 7);\n  samp(maxonce({3, 9, 7, 2,\
    \ 1, 7}, 4) == 3);\n  samp(maxonce({0, 0}, 1) == -1);\n  auto width = [](const\
    \ V &v) {\n    auto p = widest_weak_rise_witness(v);\n    return p ? p->second\
    \ - p->first : 0;\n  };\n  samp(width({6, 0, 8, 2, 1, 5}) == 4);\n  samp(width({9,\
    \ 8, 1, 0, 1, 9, 4, 0, 4, 1}) == 7);\n  samp(ratio_bounded_pair_xor({1, 2, 3,\
    \ 4, 5})->value == 7);\n  samp(ratio_bounded_pair_xor({10, 100})->value == 0);\n\
    \  samp(ratio_bounded_pair_xor({500, 520, 2500, 3000})->value == 1020);\n  samp(fatigue_limited_parallel_work({2,\
    \ 1, 1}, 4).time == 3);\n  samp(fatigue_limited_parallel_work({3, 2, 2, 4}, 10).time\
    \ == 12);\n  samp(fatigue_limited_parallel_work({1}, 5).time == 15);\n  std::cout\
    \ << checks << \" independent comparisons; \" << official << \" official examples\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/BatchedQuarterReductionRounds.hpp
  - daily/algorithm/TwoGlobalHoleReplacements.hpp
  - daily/algorithm/NearbyPickupOrFabrication.hpp
  - daily/algorithm/ValueWindowPresenceCounts.hpp
  - daily/algorithm/WidestWeakRiseWitness.hpp
  - daily/algorithm/RatioBoundedPairXor.hpp
  - daily/algorithm/FatigueLimitedParallelWork.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_60.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_60.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_60.cpp
- /library/tests/sequence_transforms/range2_60.cpp.html
title: tests/sequence_transforms/range2_60.cpp
---
