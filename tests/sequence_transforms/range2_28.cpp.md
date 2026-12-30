---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp
    title: "\u96A3\u63A5\u3059\u308B\u8A31\u53EF\u30DA\u30A2\u3092\u6D88\u3057\u304D\
      \u308B\u624B\u9806\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ErasureRunSumSpectrum.hpp
    title: "\u6B8B\u308B\u7DCF\u548C\u3054\u3068\u306E\u6700\u5C11\u9023\u7D9A\u533A\
      \u9593\u524A\u9664\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NandFoldSubarrayIndex.hpp
    title: "\u5DE6\u304B\u3089 NAND \u3092\u7573\u3093\u3067 1 \u306B\u306A\u308B\u90E8\
      \u5206\u533A\u9593\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OrdinalDivisiblePartitions.hpp
    title: "\u7B2C k \u533A\u9593\u306E\u548C\u304C k \u306E\u500D\u6570\u306B\u306A\
      \u308B\u5206\u5272"
  - icon: ':warning:'
    path: daily/algorithm/RatedIntervalIncrementBatch.hpp
    title: "\u5024\u304C\u6307\u5B9A\u533A\u9593\u5185\u306E\u8981\u7D20\u3059\u3079\
      \u3066\u3078\u306E +1 \u306E\u4E00\u62EC\u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/RightwardTriggerSurvivorCounts.hpp
    title: "\u53F3\u5411\u304D\u534A\u958B\u533A\u9593\u3078\u306E\u518D\u5E30\u524A\
      \u9664\u5F8C\u306E\u76F8\u7570\u306A\u308B\u6B8B\u5B58\u70B9\u96C6\u5408\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SiteStrideHopCounts.hpp
    title: "\u73FE\u5728\u5730\u306E\u6B69\u5E45\u306E\u6B63\u306E\u500D\u6570\u3060\
      \u3051\u9032\u3080\u7D4C\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TwoQuotaSensorCover.hpp
    title: "\u5404\u533A\u9593\u9577\u3092\u4E8C\u7A2E\u306E\u9577\u3055\u306E\u6709\
      \u9650\u500B\u6570\u3067\u8986\u3046\u6700\u5C0F\u8CBB\u7528"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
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
    \ daily/algorithm/RightwardTriggerSurvivorCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/RightwardTriggerSurvivorCounts.hpp\"\n#include\
    \ \"daily/algorithm/OrdinalDivisiblePartitions.hpp\"\n#include \"daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp\"\
    \n#include \"daily/algorithm/ErasureRunSumSpectrum.hpp\"\n#include \"daily/algorithm/NandFoldSubarrayIndex.hpp\"\
    \n#include \"daily/algorithm/TwoQuotaSensorCover.hpp\"\n#include \"daily/algorithm/SiteStrideHopCounts.hpp\"\
    \n#include \"daily/algorithm/RatedIntervalIncrementBatch.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <queue>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ I = std::int64_t;\nusing P = std::pair<int, int>;\nstatic int trigger(const\
    \ std::vector<P> &a, int mask, int i) {\n  int done = 0, active = 1 << i;\n  while\
    \ (active) {\n    int b = std::countr_zero((unsigned)active);\n    active &= ~(1\
    \ << b);\n    done |= 1 << b;\n    for (int j = b + 1; j < (int)a.size(); ++j)\
    \ {\n      if ((mask >> j & 1) && !(done >> j & 1) && a[j].first < a[b].first\
    \ + a[b].second) {\n        active |= 1 << j;\n      }\n    }\n  }\n  return mask\
    \ & ~done;\n}\nstatic int erase_histories(V v, const std::set<P> &ok) {\n  if\
    \ (v.empty()) {\n    return 1;\n  }\n  int x = 0;\n  for (int i = 0; i + 1 < (int)v.size();\
    \ ++i) {\n    if (ok.count({v[i], v[i + 1]})) {\n      V w = v;\n      w.erase(w.begin()\
    \ + i, w.begin() + i + 2);\n      x += erase_histories(w, ok);\n    }\n  }\n \
    \ return x;\n}\nstatic int nand_count(const V &a, int l, int r) {\n  int z = 0;\n\
    \  for (int i = l; i < r; ++i) {\n    int b = a[i];\n    z += b;\n    for (int\
    \ j = i + 1; j < r; ++j) {\n      b = !(b && a[j]);\n      z += b;\n    }\n  }\n\
    \  return z;\n}\nint main() {\n  std::mt19937 rng(280741);\n  int checks = 0,\
    \ samples = 0;\n  for (int t = 0; t < 820; ++t) {\n    int n = rng() % 9, mod\
    \ = 1 + rng() % 55;\n    std::vector<P> a(n);\n    for (int i = 0, x = 0; i <\
    \ n; ++i) {\n      x += 1 + rng() % 4;\n      a[i] = {x, (int)(rng() % 14)};\n\
    \    }\n    int full = (1 << n) - 1;\n    std::queue<int> q;\n    q.push(full);\n\
    \    std::set<int> seen{full};\n    while (!q.empty()) {\n      int s = q.front();\n\
    \      q.pop();\n      for (int i = 0; i < n; ++i) {\n        if (s >> i & 1)\
    \ {\n          int k = trigger(a, s, i);\n          if (seen.insert(k).second)\
    \ {\n            q.push(k);\n          }\n        }\n      }\n    }\n    auto\
    \ b = a;\n    std::shuffle(b.begin(), b.end(), rng);\n    auto p = rightward_trigger_survivors(b,\
    \ mod);\n    assert(p.ways == (int)(seen.size() % mod));\n    for (int i = 0;\
    \ i < n; ++i) {\n      int z = trigger(a, full, i), j = i;\n      while (j < n\
    \ && !(z >> j & 1)) {\n        ++j;\n      }\n      assert(p.end[i] == j);\n \
    \   }\n    ++checks;\n  }\n  for (int t = 0; t < 700; ++t) {\n    int n = rng()\
    \ % 11, m = 1 + rng() % 19;\n    std::vector<I> a(n);\n    for (I &x : a) {\n\
    \      x = (int)(rng() % 20) - 10;\n    }\n    V ans(n + 1);\n    if (!n) {\n\
    \      ans[0] = 1 % m;\n    } else {\n      for (int mask = 0; mask < (1 << (n\
    \ - 1)); ++mask) {\n        int k = 1;\n        I sum = 0;\n        bool ok =\
    \ true;\n        for (int j = 0; j < n; ++j) {\n          sum += a[j];\n     \
    \     if (j + 1 == n || (mask >> j & 1)) {\n            if (sum % k) {\n     \
    \         ok = false;\n            }\n            ++k;\n            sum = 0;\n\
    \          }\n        }\n        if (ok) {\n          ans[k - 1] = (ans[k - 1]\
    \ + 1) % m;\n        }\n      }\n    }\n    assert(ordinal_divisible_partitions(a,\
    \ m) == ans);\n    ++checks;\n  }\n  assert((ordinal_divisible_partitions({INT64_MIN,\
    \ INT64_MIN, INT64_MAX}) == V{0, 1, 0, 0}));\n  for (int t = 0; t < 600; ++t)\
    \ {\n    int n = 2 * (rng() % 6), m = 1 + rng() % 27;\n    std::set<P> ok;\n \
    \   std::vector<P> edges;\n    V v(n);\n    std::iota(v.begin(), v.end(), 0);\n\
    \    for (int i = 0; i < n; ++i) {\n      for (int j = i + 1; j < n; ++j) {\n\
    \        if (rng() % 3) {\n          ok.emplace(i, j);\n          edges.emplace_back(j,\
    \ i);\n          if (rng() % 3 == 0) {\n            edges.emplace_back(i, j);\n\
    \          }\n        }\n      }\n    }\n    assert(adjacent_friendly_pair_erase_histories(n,\
    \ edges, m) == erase_histories(v, ok) % m);\n    ++checks;\n  }\n  for (int t\
    \ = 0; t < 650; ++t) {\n    int n = rng() % 11, S = rng() % 20;\n    V a(n);\n\
    \    for (int &i : a) {\n      i = rng() % 8;\n    }\n    V best(S + 1, 100);\n\
    \    for (int s = 0; s < (1 << n); ++s) {\n      int z = 0, c = 0;\n      for\
    \ (int j = 0; j < n; ++j) {\n        if (s >> j & 1) {\n          if (!j || !(s\
    \ >> (j - 1) & 1)) {\n            ++c;\n          }\n        } else {\n      \
    \    z += a[j];\n        }\n      }\n      if (z <= S) {\n        best[z] = std::min(best[z],\
    \ c);\n      }\n    }\n    for (int &x : best) {\n      if (x == 100) {\n    \
    \    x = -1;\n      }\n    }\n    assert(erasure_run_sum_spectrum(a, S) == best);\n\
    \    ++checks;\n  }\n  for (int t = 0; t < 350; ++t) {\n    int n = 1 + rng()\
    \ % 12;\n    V a(n);\n    for (int &i : a) {\n      i = rng() % 2;\n    }\n  \
    \  NandFoldSubarrayIndex p(a);\n    for (int step = 0; step < 6; ++step) {\n \
    \     assert(p.total() == nand_count(a, 0, n));\n      for (int i = 0; i <= n;\
    \ ++i) {\n        for (int j = i; j <= n; ++j) {\n          assert(p.count(i,\
    \ j) == nand_count(a, i, j));\n          ++checks;\n        }\n      }\n     \
    \ int i = rng() % n;\n      a[i] ^= 1;\n      p.set(i, a[i]);\n    }\n  }\n  for\
    \ (int t = 0; t < 720; ++t) {\n    int n = rng() % 6;\n    SensorCoverType f{int(1\
    \ + rng() % 5), int(rng() % 6), int(rng() % 5)},\n        s{int(1 + rng() % 5),\
    \ int(rng() % 6), int(rng() % 5)};\n    V L(n);\n    for (int &i : L) {\n    \
    \  i = rng() % 12;\n    }\n    std::set<P> feasible;\n    auto rec = [&](auto\
    \ &&self, int i, int x, int y) -> void {\n      if (i == n) {\n        feasible.emplace(x,\
    \ y);\n        return;\n      }\n      for (int j = 0; j <= f.stock - x; ++j)\
    \ {\n        for (int k = 0; k <= s.stock - y; ++k) {\n          if (j * f.length\
    \ + k * s.length >= L[i]) {\n            self(self, i + 1, x + j, y + k);\n  \
    \        }\n        }\n      }\n    };\n    rec(rec, 0, 0, 0);\n    auto p = two_quota_sensor_cover(L,\
    \ f, s);\n    assert(bool(p) == !feasible.empty());\n    if (p) {\n      int best\
    \ = 1000;\n      for (auto [x, y] : feasible) {\n        best = std::min(best,\
    \ x * f.price + y * s.price);\n      }\n      assert(feasible.count({p->first,\
    \ p->second}) && p->cost == best &&\n             p->first * f.price + p->second\
    \ * s.price == best);\n    }\n    ++checks;\n  }\n  for (int t = 0; t < 550; ++t)\
    \ {\n    int n = rng() % 14, m = 1 + rng() % 63;\n    V a(n), cnt(n);\n    for\
    \ (int &i : a) {\n      i = 1 + rng() % 12;\n    }\n    for (int i = 0; i < n;\
    \ ++i) {\n      auto rec = [&](auto &&self, int j) -> int {\n        int v = 1;\n\
    \        for (int k = j + 1; k < n; ++k) {\n          if ((k - j) % a[j] == 0)\
    \ {\n            v += self(self, k);\n          }\n        }\n        return v;\n\
    \      };\n      cnt[i] = rec(rec, i) % m;\n    }\n    assert(site_stride_hop_counts(a,\
    \ m) == cnt);\n    ++checks;\n  }\n  for (int t = 0; t < 890; ++t) {\n    int\
    \ n = rng() % 13, k = rng() % 20;\n    V a(n);\n    for (int &i : a) {\n     \
    \ i = (int)(rng() % 14) - 7;\n    }\n    std::vector<I> out(a.begin(), a.end());\n\
    \    std::vector<P> b;\n    for (int i = 0; i < k; ++i) {\n      int l = (int)(rng()\
    \ % 16) - 8, r = l + rng() % 9;\n      b.emplace_back(l, r);\n      for (I &x\
    \ : out) {\n        if (l <= x && x <= r) {\n          ++x;\n        }\n     \
    \ }\n    }\n    assert(rated_interval_increment_batch(a, b) == out);\n    ++checks;\n\
    \  }\n  assert((rated_interval_increment_batch({INT32_MAX, INT32_MIN},\n     \
    \                                    {{INT32_MIN, INT32_MAX}, {INT32_MAX, INT32_MAX}})\
    \ ==\n          std::vector<I>{I(INT32_MAX) + 1, I(INT32_MIN) + 1}));\n  assert((rightward_trigger_survivors({{1,\
    \ 5}, {3, 3}}).ways == 3));\n  ++samples;\n  assert((rightward_trigger_survivors({{6,\
    \ 5}, {-1, 10}, {3, 3}}).ways == 5));\n  ++samples;\n  assert((rightward_trigger_survivors({{7,\
    \ 10}, {-10, 3}, {4, 3}, {-4, 3}}).ways == 16));\n  ++samples;\n  assert((rightward_trigger_survivors({{-8,\
    \ 1},  {26, 4},   {0, 5},    {9, 1},    {19, 4},\n                           \
    \            {22, 20}, {28, 27},  {11, 8},   {-3, 20},  {-25, 17},\n         \
    \                              {10, 4},  {-18, 27}, {24, 28},  {-11, 19}, {2,\
    \ 27},\n                                       {-2, 18}, {-1, 12},  {-24, 29},\
    \ {31, 29},  {29, 7}})\n              .ways == 110));\n  ++samples;\n  assert(([&]()\
    \ {\n    auto d = ordinal_divisible_partitions({1, 2, 3, 4});\n    return std::accumulate(d.begin(),\
    \ d.end(), std::int64_t(0)) % 1000000007 == 3;\n  }()));\n  ++samples;\n  assert(([&]()\
    \ {\n    auto d = ordinal_divisible_partitions({8, 6, 3, 3, 3});\n    return std::accumulate(d.begin(),\
    \ d.end(), std::int64_t(0)) % 1000000007 == 5;\n  }()));\n  ++samples;\n  assert(([&]()\
    \ {\n    auto d = ordinal_divisible_partitions(\n        {791754273866483, 706434917156797,\
    \ 714489398264550, 918142301070506, 559125109706263,\n         694445720452148,\
    \ 648739025948445, 869006293795825, 718343486637033, 934236559762733});\n    return\
    \ std::accumulate(d.begin(), d.end(), std::int64_t(0)) % 1000000007 == 15;\n \
    \ }()));\n  ++samples;\n  assert((adjacent_friendly_pair_erase_histories(4, {{0,\
    \ 1}, {0, 3}, {1, 2}}) == 1));\n  ++samples;\n  assert((adjacent_friendly_pair_erase_histories(4,\
    \ {{0, 1}, {2, 3}}) == 2));\n  ++samples;\n  assert((adjacent_friendly_pair_erase_histories(4,\
    \ {{0, 2}, {1, 3}}) == 0));\n  ++samples;\n  assert(([&]() {\n    auto z = erasure_run_sum_spectrum({1,\
    \ 2, 3, 4}, 5);\n    return V(z.begin() + 1, z.end()) == V{1, 2, 1, 1, 1};\n \
    \ }()));\n  ++samples;\n  assert(([&]() {\n    auto z = erasure_run_sum_spectrum({3},\
    \ 5);\n    return V(z.begin() + 1, z.end()) == V{-1, -1, 0, -1, -1};\n  }()));\n\
    \  ++samples;\n  assert(([&]() {\n    auto z = erasure_run_sum_spectrum({2, 5,\
    \ 6, 5, 2, 1, 7, 9, 7, 2, 5, 5}, 20);\n    return V(z.begin() + 1, z.end()) ==\n\
    \           V{2, 1, 2, 2, 1, 2, 1, 2, 2, 1, 2, 1, 1, 1, 2, 2, 1, 1, 1, 1};\n \
    \ }()));\n  ++samples;\n  assert((NandFoldSubarrayIndex({0, 0, 1, 1, 0}).total()\
    \ == 9));\n  ++samples;\n  assert((NandFoldSubarrayIndex({1, 0, 1, 0, 1, 0, 0,\
    \ 0, 0, 1, 0, 0, 1, 0, 1,\n                                 0, 1, 1, 0, 1, 0,\
    \ 0, 1, 1, 0, 0, 0, 0, 1, 0})\n              .total() == 326));\n  ++samples;\n\
    \  assert(([&]() {\n    auto z = two_quota_sensor_cover({3, 5, 10}, {4, 3, 3},\
    \ {2, 2, 6});\n    return (z ? z->cost : -1) == 17;\n  }()));\n  ++samples;\n\
    \  assert(([&]() {\n    auto z = two_quota_sensor_cover({3, 5, 10}, {4, 3, 3},\
    \ {2, 2, 3});\n    return (z ? z->cost : -1) == -1;\n  }()));\n  ++samples;\n\
    \  assert(([&]() {\n    auto z = two_quota_sensor_cover({4, 8}, {3, 1, 100}, {4,\
    \ 10000, 100});\n    return (z ? z->cost : -1) == 5;\n  }()));\n  ++samples;\n\
    \  assert((site_stride_hop_counts({1, 2, 3, 1, 1})[0] == 8));\n  ++samples;\n\
    \  assert((site_stride_hop_counts({200000})[0] == 1));\n  ++samples;\n  assert((site_stride_hop_counts({1,\
    \ 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,\n                 \
    \                 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1})[0]\
    \ ==\n          721419738));\n  ++samples;\n  assert((rated_interval_increment_batch({3,\
    \ 2, 5}, {{1, 5}, {1, 3}, {3, 6}, {2, 4}, {4, 7}}) ==\n          std::vector<I>{6,\
    \ 6, 8}));\n  ++samples;\n  assert(\n      (rated_interval_increment_batch({1,\
    \ 1995, 2000, 2399, 500000, 2799, 1000}, {{1, 1999},\n                       \
    \                                                           {1, 1999},\n     \
    \                                                                            \
    \ {1200, 2399},\n                                                            \
    \                      {1, 1999},\n                                          \
    \                                        {1, 1999},\n                        \
    \                                                          {1, 1999},\n      \
    \                                                                            {2000,\
    \ 500000},\n                                                                 \
    \                 {1, 1999},\n                                               \
    \                                   {1, 1999},\n                             \
    \                                                     {1600, 2799}}) ==\n    \
    \   std::vector<I>{8, 2002, 2003, 2402, 500001, 2800, 1007}));\n  ++samples;\n\
    \  assert((rated_interval_increment_batch(\n              {287940, 296263, 224593,\
    \ 101449, 336991, 390310, 323355, 177068, 11431, 8580},\n              {{260522,\
    \ 414575},\n               {436426, 479445},\n               {148772, 190081},\n\
    \               {190629, 433447},\n               {47202, 203497},\n         \
    \      {394325, 407775},\n               {304784, 463982},\n               {302156,\
    \ 468417},\n               {131932, 235902},\n               {78537, 395728},\n\
    \               {223857, 330739},\n               {286918, 329211},\n        \
    \       {39679, 238506},\n               {63340, 186568},\n               {160016,\
    \ 361868}}) == std::vector<I>{287946, 296269, 224599, 101453, 336997, 390315,\n\
    \                                                    323363, 177075, 11431, 8580}));\n\
    \  ++samples;\n  std::cout << checks << \" independent checks and \" << samples\
    \ << \" official AtCoder fixtures\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/RightwardTriggerSurvivorCounts.hpp
  - daily/algorithm/OrdinalDivisiblePartitions.hpp
  - daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp
  - daily/algorithm/ErasureRunSumSpectrum.hpp
  - daily/algorithm/NandFoldSubarrayIndex.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/TwoQuotaSensorCover.hpp
  - daily/algorithm/SiteStrideHopCounts.hpp
  - daily/algorithm/RatedIntervalIncrementBatch.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_28.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_28.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_28.cpp
- /library/tests/sequence_transforms/range2_28.cpp.html
title: tests/sequence_transforms/range2_28.cpp
---
