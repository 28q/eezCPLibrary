---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ActivationBouquetPacking.hpp
    title: "\u5404\u8981\u7D20\u306E\u6709\u52B9\u5316\u6642\u523B\u304B\u3089\u9577\
      \u3055 K \u306E\u975E\u4EA4\u5DEE\u533A\u9593 M \u500B\u3092\u9078\u3079\u308B\
      \u6700\u5C0F\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/BandedFenceConstruction.hpp
    title: "\u5404\u8981\u7D20\u306E\u533A\u9593\u5236\u7D04\u3068\u96A3\u63A5\u7D76\
      \u5BFE\u5DEE\u4E0A\u9650\u3092\u6E80\u305F\u3059\u5217\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/BreakoutLogRepairs.hpp
    title: "\u30EA\u30BB\u30C3\u30C8\u5F8C\u306E\u7D4C\u904E\u6642\u523B\u5217\u3092\
      \u6574\u5408\u3055\u305B\u308B\u6700\u5C0F\u8A02\u6B63\u6570\uFF08\u30EA\u30BB\
      \u30C3\u30C8\u56DE\u6570\u5225\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/CheapestNeighborMarks.hpp
    title: "\u672A\u51E6\u7406\u6700\u5C0F\u8981\u7D20\u3068\u5143\u306E\u96A3\u63A5\
      \u4F4D\u7F6E\u3092\u524A\u9664\u3059\u308B\u9806\u5E8F"
  - icon: ':warning:'
    path: daily/algorithm/EqualOrRunTiling.hpp
    title: "\u540C\u50242\u30FB3\u9805\u307E\u305F\u306F\u516C\u5DEE1\u306E3\u9805\
      \u3078\u306E\u9023\u7D9A\u5206\u5272\u306E\u53EF\u5426"
  - icon: ':warning:'
    path: daily/algorithm/IntervalPreferenceResets.hpp
    title: "\u5404\u8981\u7D20\u306E\u8A31\u5BB9\u533A\u9593\u3092\u6E80\u305F\u3059\
      \u5217\u306E\u96A3\u63A5\u5909\u5316\u6570\u306E\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MedianOverwriteConsensus.hpp
    title: "\u533A\u9593\u3092\u4E0B\u5074\u4E2D\u592E\u5024\u3067\u4E0A\u66F8\u304D\
      \u3057\u3066\u6307\u5B9A\u5024\u306B\u63C3\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PrefixSolventRetention.hpp
    title: "\u7D2F\u7A4D\u6B8B\u9AD8\u3092\u8CA0\u306B\u305B\u305A\u6700\u5927\u500B\
      \u6570\u306E\u5897\u6E1B\u3092\u63A1\u7528\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RangeDigitSumRewrites.hpp
    title: "\u533A\u9593\u306E\u5404\u6574\u6570\u3092\u6841\u548C\u3067\u7F6E\u63DB\
      \u3057\u3001\u4EFB\u610F\u306E\u4F4D\u7F6E\u3092\u8AAD\u3080"
  - icon: ':warning:'
    path: daily/algorithm/ReflectedHousePainting.hpp
    title: "\u96A3\u63A5\u4F4D\u7F6E\u3068\u5DE6\u53F3\u5BFE\u79F0\u4F4D\u7F6E\u304C\
      \u7570\u8272\u306B\u306A\u308B3\u5F69\u8272\u306E\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/TwoTrackRisePartition.hpp
    title: "\u4E8C\u3064\u306E\u90E8\u5206\u5217\u3078\u306E\u632F\u308A\u5206\u3051\
      \u3067\u5897\u52A0\u3059\u308B\u96A3\u63A5\u5BFE\u3092\u6700\u5C11\u5316\u3059\
      \u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BandedFenceConstruction.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BandedFenceConstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BandedFenceConstruction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> banded_fence_construction(const std::vector<int>\
    \ &a,\n                                                                 const\
    \ std::vector<int> &hi,\n                                                    \
    \             const std::vector<int> &step) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != hi.size() || step.size() != (a.empty() ? 0 : a.size() - 1)) {\n    throw\
    \ std::invalid_argument(\"band count\");\n  }\n  for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n    if (a[i] > hi[i]) {\n      throw std::invalid_argument(\"reversed\
    \ range\");\n    }\n  }\n  for (int v : step) {\n    if (v < 0) {\n      throw\
    \ std::invalid_argument(\"negative slope\");\n    }\n  }\n  if (a.empty()) {\n\
    \    return std::vector<int>{};\n  }\n  std::vector<int> l = a, r = hi;\n  for\
    \ (std::size_t i = 1; i < a.size(); ++i) {\n    l[i] = static_cast<int>(std::max<std::int64_t>(l[i],\
    \ std::int64_t(l[i - 1]) - step[i - 1]));\n    r[i] = static_cast<int>(std::min<std::int64_t>(r[i],\
    \ std::int64_t(r[i - 1]) + step[i - 1]));\n    if (l[i] > r[i]) {\n      return\
    \ std::nullopt;\n    }\n  }\n  std::vector<int> out(a.size());\n  out.back() =\
    \ l.back();\n  for (std::size_t i = a.size() - 1; i > 0; --i) {\n    out[i - 1]\
    \ = std::clamp(out[i], l[i - 1], r[i - 1]);\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/MedianOverwriteConsensus.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MedianOverwriteConsensus.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MedianOverwriteConsensus.hpp.html\n\
    #line 10 \"daily/algorithm/MedianOverwriteConsensus.hpp\"\n\nnamespace eez::daily\
    \ {\ninline bool median_overwrite_consensus(const std::vector<int> &a, int target)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return true;\n  }\n  if (std::find(a.begin(), a.end(), target) == a.end())\
    \ {\n    return false;\n  }\n  if (a.size() == 1) {\n    return true;\n  }\n \
    \ int last = -3;\n  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n \
    \   if (a[i] >= target) {\n      if (i - last <= 2) {\n        return true;\n\
    \      }\n      last = i;\n    }\n  }\n  return false;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TwoTrackRisePartition.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTrackRisePartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTrackRisePartition.hpp.html\n\
    #line 5 \"daily/algorithm/TwoTrackRisePartition.hpp\"\n#include <array>\n#line\
    \ 11 \"daily/algorithm/TwoTrackRisePartition.hpp\"\n\nnamespace eez::daily {\n\
    struct TwoTrackRisePlan {\n  int rises;\n  std::vector<int> track;\n};\ninline\
    \ TwoTrackRisePlan two_track_rise_partition(const std::vector<int> &a) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  std::array<std::int64_t,\
    \ 2> ends{std::numeric_limits<std::int64_t>::max(),\n                        \
    \           std::numeric_limits<std::int64_t>::max()};\n  TwoTrackRisePlan out{0,\
    \ {}};\n  out.track.reserve(a.size());\n  for (int v : a) {\n    int small = (ends[0]\
    \ <= ends[1] ? 0 : 1), large = 1 - small;\n    int slot = (ends[small] >= v ||\
    \ ends[large] < v) ? small : large;\n    out.rises += ends[slot] < v;\n    ends[slot]\
    \ = v;\n    out.track.push_back(slot);\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/PrefixSolventRetention.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixSolventRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixSolventRetention.hpp.html\n\
    #line 8 \"daily/algorithm/PrefixSolventRetention.hpp\"\n#include <queue>\n#line\
    \ 10 \"daily/algorithm/PrefixSolventRetention.hpp\"\n#include <utility>\n#line\
    \ 12 \"daily/algorithm/PrefixSolventRetention.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<int> prefix_solvent_retention(const std::vector<int> &a, int\
    \ initial = 0) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (initial\
    \ < 0) {\n    throw std::invalid_argument(\"negative initial balance\");\n  }\n\
    \  std::int64_t balance = initial;\n  std::priority_queue<std::pair<std::int64_t,\
    \ int>> cost;\n  std::vector<bool> keep(a.size(), true);\n  for (int i = 0; i\
    \ < static_cast<int>(a.size()); ++i) {\n    balance += a[i];\n    if (a[i] < 0)\
    \ {\n      cost.emplace(-std::int64_t(a[i]), i);\n    }\n    if (balance < 0)\
    \ {\n      int j = cost.top().second;\n      cost.pop();\n      balance -= a[j];\n\
    \      keep[j] = false;\n    }\n  }\n  std::vector<int> out;\n  for (int i = 0;\
    \ i < static_cast<int>(a.size()); ++i) {\n    if (keep[i]) {\n      out.push_back(i);\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IntervalPreferenceResets.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalPreferenceResets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalPreferenceResets.hpp.html\n\
    #line 11 \"daily/algorithm/IntervalPreferenceResets.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PreferenceBlock {\n  int end, value;\n};\ninline std::vector<PreferenceBlock>\n\
    interval_preference_resets(const std::vector<std::pair<int, int>> &a) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<PreferenceBlock>\
    \ out;\n  int l = 0, r = 0;\n  for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n    auto [lo, hi] = a[i];\n    if (lo > hi) {\n      throw std::invalid_argument(\"\
    empty band\");\n    }\n    if (i == 0) {\n      l = lo;\n      r = hi;\n     \
    \ continue;\n    }\n    if (hi < l || r < lo) {\n      out.push_back({i, l});\n\
    \      l = lo;\n      r = hi;\n    } else {\n      l = std::max(l, lo);\n    \
    \  r = std::min(r, hi);\n    }\n  }\n  if (!a.empty()) {\n    out.push_back({static_cast<int>(a.size()),\
    \ l});\n  }\n  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RangeDigitSumRewrites.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeDigitSumRewrites.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeDigitSumRewrites.hpp.html\n\
    #line 6 \"daily/algorithm/RangeDigitSumRewrites.hpp\"\n#include <set>\n#line 9\
    \ \"daily/algorithm/RangeDigitSumRewrites.hpp\"\n\nnamespace eez::daily {\nclass\
    \ RangeDigitSumRewrites {\n  std::vector<int> a_;\n  std::set<int> active_;\n\n\
    public:\n  explicit RangeDigitSumRewrites(const std::vector<int> &a) : a_(a) {\n\
    \    static_assert(std::numeric_limits<int>::digits == 31, \"32-bit int required\"\
    );\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int i = 0; i < static_cast<int>(a.size()); ++i) {\n      if (a[i] < 0) {\n\
    \        throw std::invalid_argument(\"negative value\");\n      }\n      if (a[i]\
    \ >= 10) {\n        active_.insert(i);\n      }\n    }\n  }\n  int at(int i) const\
    \ { return a_.at(static_cast<std::size_t>(i)); }\n  int apply(int l, int r) {\n\
    \    if (l < 0 || l > r || r > static_cast<int>(a_.size())) {\n      throw std::out_of_range(\"\
    bad interval\");\n    }\n    int count = 0;\n    for (auto it = active_.lower_bound(l);\
    \ it != active_.end() && *it < r;) {\n      int i = *it, x = a_[i], sum = 0;\n\
    \      while (x) {\n        sum += x % 10;\n        x /= 10;\n      }\n      a_[i]\
    \ = sum;\n      ++count;\n      if (sum < 10) {\n        it = active_.erase(it);\n\
    \      } else {\n        ++it;\n      }\n    }\n    return count;\n  }\n};\n}\
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/ReflectedHousePainting.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectedHousePainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectedHousePainting.hpp.html\n\
    #line 11 \"daily/algorithm/ReflectedHousePainting.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::int64_t reflected_house_painting(const std::vector<std::array<int,\
    \ 3>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ % 2) {\n    throw std::invalid_argument(\"even sequence required\");\n  }\n\
    \  constexpr auto inf = std::numeric_limits<std::int64_t>::max();\n  using Table\
    \ = std::array<std::array<std::int64_t, 3>, 3>;\n  Table dp{};\n  for (std::size_t\
    \ i = 0; i < a.size() / 2; ++i) {\n    Table nd;\n    for (auto &row : nd) {\n\
    \      row.fill(inf);\n    }\n    for (int x = 0; x < 3; ++x) {\n      for (int\
    \ y = 0; y < 3; ++y) {\n        if (x != y) {\n          std::int64_t best = inf;\n\
    \          for (int u = 0; u < 3; ++u) {\n            for (int v = 0; v < 3; ++v)\
    \ {\n              if (u != x && v != y) {\n                best = std::min(best,\
    \ dp[u][v]);\n              }\n            }\n          }\n          if (best\
    \ != inf) {\n            nd[x][y] = best + a[i][x] + a[a.size() - 1 - i][y];\n\
    \          }\n        }\n      }\n    }\n    dp = nd;\n  }\n  std::int64_t best\
    \ = inf;\n  for (auto &row : dp) {\n    best = std::min(best, *std::min_element(row.begin(),\
    \ row.end()));\n  }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/EqualOrRunTiling.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualOrRunTiling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualOrRunTiling.hpp.html\n\
    #line 11 \"daily/algorithm/EqualOrRunTiling.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::vector<int>> equal_or_run_tiling(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<int> prev(n + 1, -1);\n  prev[0]\
    \ = 0;\n  for (int k = 2; k <= n; ++k) {\n    if (prev[k - 2] != -1 && a[k - 2]\
    \ == a[k - 1]) {\n      prev[k] = k - 2;\n    }\n    if (k < 3 || prev[k - 3]\
    \ == -1) {\n      continue;\n    }\n    auto x = std::int64_t(a[k - 3]), y = std::int64_t(a[k\
    \ - 2]), z = std::int64_t(a[k - 1]);\n    if ((x == y && y == z) || (x + 1 ==\
    \ y && y + 1 == z)) {\n      prev[k] = k - 3;\n    }\n  }\n  if (prev[n] == -1)\
    \ {\n    return std::nullopt;\n  }\n  std::vector<int> out;\n  for (int i = n;\
    \ i; i = prev[i]) {\n    out.push_back(i);\n  }\n  std::reverse(out.begin(), out.end());\n\
    \  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ActivationBouquetPacking.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActivationBouquetPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ActivationBouquetPacking.hpp.html\n\
    #line 11 \"daily/algorithm/ActivationBouquetPacking.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ActivationBouquetPlan {\n  int day;\n  std::vector<int> starts;\n\
    };\ninline std::optional<ActivationBouquetPlan> activation_bouquet_packing(const\
    \ std::vector<int> &a,\n                                                     \
    \                  int bouquets, int width) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (bouquets\
    \ < 0 || width <= 0 || std::any_of(a.begin(), a.end(), [](int x) { return x <\
    \ 0; })) {\n    throw std::invalid_argument(\"invalid bouquet condition\");\n\
    \  }\n  if (!bouquets) {\n    return ActivationBouquetPlan{0, {}};\n  }\n  if\
    \ (std::int64_t(bouquets) * width > static_cast<std::int64_t>(a.size())) {\n \
    \   return std::nullopt;\n  }\n  auto pack = [&](int day, std::vector<int> *out)\
    \ {\n    int streak = 0, got = 0;\n    for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n      streak = (a[i] <= day ? streak + 1 : 0);\n      if (streak ==\
    \ width) {\n        if (out) {\n          out->push_back(i - width + 1);\n   \
    \     }\n        streak = 0;\n        if (++got == bouquets) {\n          return\
    \ true;\n        }\n      }\n    }\n    return false;\n  };\n  int lo = 0, hi\
    \ = *std::max_element(a.begin(), a.end());\n  while (lo < hi) {\n    int m = lo\
    \ + (hi - lo) / 2;\n    if (pack(m, nullptr)) {\n      hi = m;\n    } else {\n\
    \      lo = m + 1;\n    }\n  }\n  ActivationBouquetPlan ans{lo, {}};\n  pack(lo,\
    \ &ans.starts);\n  return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CheapestNeighborMarks.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestNeighborMarks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestNeighborMarks.hpp.html\n\
    #line 8 \"daily/algorithm/CheapestNeighborMarks.hpp\"\n#include <numeric>\n#line\
    \ 11 \"daily/algorithm/CheapestNeighborMarks.hpp\"\n\nnamespace eez::daily {\n\
    struct CheapestMarkPlan {\n  std::int64_t score;\n  std::vector<int> picked;\n\
    };\ninline CheapestMarkPlan cheapest_neighbor_marks(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<int>\
    \ order(a.size());\n  std::iota(order.begin(), order.end(), 0);\n  std::sort(order.begin(),\
    \ order.end(),\n            [&](int x, int y) { return a[x] != a[y] ? a[x] < a[y]\
    \ : x < y; });\n  std::vector<bool> marked(a.size());\n  CheapestMarkPlan res{0,\
    \ {}};\n  for (int i : order) {\n    if (!marked[i]) {\n      marked[i] = true;\n\
    \      if (i) {\n        marked[i - 1] = true;\n      }\n      if (i + 1 < static_cast<int>(a.size()))\
    \ {\n        marked[i + 1] = true;\n      }\n      res.score += a[i];\n      res.picked.push_back(i);\n\
    \    }\n  }\n  return res;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BreakoutLogRepairs.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreakoutLogRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BreakoutLogRepairs.hpp.html\n\
    #line 10 \"daily/algorithm/BreakoutLogRepairs.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<int> breakout_log_repairs(const std::vector<int> &a) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  for (int x : a) {\n\
    \    if (x < -1) {\n      throw std::invalid_argument(\"negative day record\"\
    );\n    }\n  }\n  int n = static_cast<int>(a.size()), inf = n + 1;\n  std::vector<int>\
    \ dp(n + 1, inf), ans(n + 1, -1);\n  dp[0] = 0;\n  if (n == 0) {\n    ans[0] =\
    \ 0;\n    return ans;\n  }\n  for (int k = 1; k <= n; ++k) {\n    std::vector<int>\
    \ nx(n + 1, inf);\n    for (int j = k - 1; j < n; ++j) {\n      if (dp[j] != inf)\
    \ {\n        int cost = dp[j];\n        for (int i = j; i < n; ++i) {\n      \
    \    cost += a[i] != -1 && a[i] != i - j;\n          nx[i + 1] = std::min(nx[i\
    \ + 1], cost);\n        }\n      }\n    }\n    dp.swap(nx);\n    ans[k] = dp[n];\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily\n#line 12 \"tests/sequence_transforms/range2_04.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <cstdlib>\n\
    #include <iostream>\n#line 18 \"tests/sequence_transforms/range2_04.cpp\"\n#include\
    \ <random>\n#line 20 \"tests/sequence_transforms/range2_04.cpp\"\n#include <string>\n\
    using namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using P = std::pair<int, int>;\nusing II = std::vector<P>;\nstatic std::vector<V>\
    \ words(int n, int alph, int offset = 0) {\n  std::vector<V> w(1);\n  while (n--)\
    \ {\n    std::vector<V> v;\n    for (auto a : w) {\n      a.push_back(0);\n  \
    \    for (int i = 0; i < alph; ++i) {\n        a.back() = i + offset;\n      \
    \  v.push_back(a);\n      }\n    }\n    w.swap(v);\n  }\n  return w;\n}\nstatic\
    \ bool fence(const V &x, const V &l, const V &h, const V &e) {\n  for (int i =\
    \ 0; i < (int)x.size(); ++i) {\n    if (x[i] < l[i] || x[i] > h[i]) {\n      return\
    \ false;\n    }\n    if (i && std::abs(x[i] - x[i - 1]) > e[i - 1]) {\n      return\
    \ false;\n    }\n  }\n  return true;\n}\nstatic std::set<int> consensus(const\
    \ V &src) {\n  std::set<V> seen{src};\n  std::vector<V> active{src};\n  std::set<int>\
    \ result;\n  while (!active.empty()) {\n    V a = active.back();\n    active.pop_back();\n\
    \    if (std::all_of(a.begin(), a.end(), [&](int x) { return x == a.front(); }))\
    \ {\n      result.insert(a[0]);\n    }\n    for (int i = 0; i < (int)a.size();\
    \ ++i) {\n      V w;\n      for (int j = i; j < (int)a.size(); ++j) {\n      \
    \  w.push_back(a[j]);\n        V s = w;\n        std::sort(s.begin(), s.end());\n\
    \        V x = a;\n        std::fill(x.begin() + i, x.begin() + j + 1, s[(s.size()\
    \ - 1) / 2]);\n        if (seen.insert(x).second) {\n          active.push_back(x);\n\
    \        }\n      }\n    }\n  }\n  return result;\n}\nstatic int rises(const V\
    \ &a, const V &tracks) {\n  int cost = 0;\n  L last[]{LLONG_MAX, LLONG_MAX};\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    int s = tracks[i];\n    assert(s\
    \ == 0 || s == 1);\n    cost += last[s] < a[i];\n    last[s] = a[i];\n  }\n  return\
    \ cost;\n}\nstatic int solvent(const V &a, int b, int m) {\n  int count = 0;\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    if (m >> i & 1) {\n      if\
    \ ((b += a[i]) < 0) {\n        return -1;\n      }\n      ++count;\n    }\n  }\n\
    \  return count;\n}\nstatic int preference(const V &x, const II &bands) {\n  int\
    \ count = 0;\n  for (int i = 0; i < (int)x.size(); ++i) {\n    if (x[i] < bands[i].first\
    \ || x[i] > bands[i].second) {\n      return INT_MAX;\n    }\n    count += !i\
    \ || x[i - 1] != x[i];\n  }\n  return count;\n}\nstatic bool tiling(const V &a,\
    \ int i = 0) {\n  if (i == (int)a.size()) {\n    return true;\n  }\n  if (i +\
    \ 1 < (int)a.size() && a[i] == a[i + 1] && tiling(a, i + 2)) {\n    return true;\n\
    \  }\n  if (i + 2 < (int)a.size() &&\n      ((a[i] == a[i + 1] && a[i] == a[i\
    \ + 2]) || (a[i + 1] == a[i] + 1 && a[i + 2] == a[i] + 2)) &&\n      tiling(a,\
    \ i + 3)) {\n    return true;\n  }\n  return false;\n}\nstatic bool bouquet(const\
    \ V &days, int m, int k, int cutoff, int i = 0) {\n  if (!m) {\n    return true;\n\
    \  }\n  for (; i + k <= (int)days.size(); ++i) {\n    if (*std::max_element(days.begin()\
    \ + i, days.begin() + i + k) <= cutoff &&\n        bouquet(days, m - 1, k, cutoff,\
    \ i + k)) {\n      return true;\n    }\n  }\n  return false;\n}\nstatic std::vector<int>\
    \ marked(const V &a) {\n  V b(a.size()), out;\n  while (true) {\n    int x = -1;\n\
    \    for (int i = 0; i < (int)a.size(); ++i) {\n      if (!b[i] && (x < 0 || a[i]\
    \ < a[x])) {\n        x = i;\n      }\n    }\n    if (x < 0) {\n      return out;\n\
    \    }\n    out.push_back(x);\n    for (int i = std::max(0, x - 1); i <= std::min(x\
    \ + 1, (int)a.size() - 1); ++i) {\n      b[i] = 1;\n    }\n  }\n}\nint main()\
    \ {\n  std::mt19937 rng(270004);\n  int checks = 0;\n  for (int n = 1; n <= 6;\
    \ ++n) {\n    const auto small = words(n, 3, -1), flags = words(n, 2);\n    V\
    \ d(n);\n    for (auto &a : small) {\n      auto q = consensus(a);\n      for\
    \ (int t = -2; t <= 2; ++t) {\n        assert(median_overwrite_consensus(a, t)\
    \ == (q.count(t) > 0));\n        ++checks;\n      }\n      auto out = two_track_rise_partition(a);\n\
    \      int best = INT_MAX;\n      for (auto &f : flags) {\n        best = std::min(best,\
    \ rises(a, f));\n      }\n      assert(out.rises == best && rises(a, out.track)\
    \ == best);\n      ++checks;\n      for (int b = 0; b < 3; ++b) {\n        auto\
    \ p = prefix_solvent_retention(a, b);\n        int v = 0;\n        for (int m\
    \ = 0; m < 1 << n; ++m) {\n          v = std::max(v, solvent(a, b, m));\n    \
    \    }\n        int mask = 0;\n        for (auto i : p) {\n          assert(!(mask\
    \ >> i & 1));\n          mask |= 1 << i;\n        }\n        assert(static_cast<int>(p.size())\
    \ == v && solvent(a, b, mask) == v &&\n               std::is_sorted(p.begin(),\
    \ p.end()));\n        ++checks;\n      }\n      auto tile = equal_or_run_tiling(a);\n\
    \      assert(bool(tile) == tiling(a));\n      if (tile) {\n        int l = 0;\n\
    \        for (int r : *tile) {\n          assert(l < r && r <= n && (r - l ==\
    \ 2 || r - l == 3));\n          V s(a.begin() + l, a.begin() + r);\n         \
    \ assert(tiling(s));\n          l = r;\n        }\n        assert(l == n);\n \
    \     }\n      ++checks;\n      auto seq = cheapest_neighbor_marks(a);\n     \
    \ assert(seq.picked == marked(a));\n      L score = 0;\n      for (int i : seq.picked)\
    \ {\n        score += a[i];\n      }\n      assert(seq.score == score);\n    \
    \  ++checks;\n    }\n    for (int rep = 0; rep < 70; ++rep) {\n      V l(n), h(n),\
    \ g(n - 1);\n      II bands(n);\n      for (int i = 0; i < n; ++i) {\n       \
    \ int x = (int)(rng() % 3) - 1, y = (int)(rng() % 3) - 1;\n        l[i] = std::min(x,\
    \ y);\n        h[i] = std::max(x, y);\n        bands[i] = {l[i], h[i]};\n    \
    \    if (i) {\n          g[i - 1] = rng() % 3;\n        }\n      }\n      bool\
    \ ok = false;\n      int blocks = INT_MAX;\n      for (auto &a : small) {\n  \
    \      ok |= fence(a, l, h, g);\n        blocks = std::min(blocks, preference(a,\
    \ bands));\n      }\n      auto f = banded_fence_construction(l, h, g);\n    \
    \  assert(bool(f) == ok && (!f || fence(*f, l, h, g)));\n      ++checks;\n   \
    \   auto b = interval_preference_resets(bands);\n      int start = 0;\n      V\
    \ settings(n);\n      for (auto x : b) {\n        assert(start < x.end && x.end\
    \ <= n);\n        std::fill(settings.begin() + start, settings.begin() + x.end,\
    \ x.value);\n        start = x.end;\n      }\n      assert(start == n && (int)b.size()\
    \ == blocks && preference(settings, bands) == blocks);\n      ++checks;\n    \
    \  V a(n);\n      for (int &x : a) {\n        x = int(rng() & INT_MAX);\n    \
    \  }\n      RangeDigitSumRewrites digit(a);\n      for (int q = 0; q < 12; ++q)\
    \ {\n        int l = rng() % (n + 1), r = rng() % (n + 1);\n        if (l > r)\
    \ {\n          std::swap(l, r);\n        }\n        int changed = 0;\n       \
    \ for (int i = l; i < r; ++i) {\n          int y = 0;\n          for (char c :\
    \ std::to_string(a[i])) {\n            y += c - '0';\n          }\n          changed\
    \ += y != a[i];\n          a[i] = y;\n        }\n        assert(digit.apply(l,\
    \ r) == changed);\n        for (int i = 0; i < n; ++i) {\n          assert(digit.at(i)\
    \ == a[i]);\n        }\n        ++checks;\n      }\n      for (int &v : a) {\n\
    \        v = rng() % 6;\n      }\n      int m = rng() % (n + 2), k = 1 + rng()\
    \ % (n + 1);\n      auto flowers = activation_bouquet_packing(a, m, k);\n    \
    \  int day = 0;\n      while (day <= 5 && !bouquet(a, m, k, day)) {\n        ++day;\n\
    \      }\n      assert(bool(flowers) == (day <= 5));\n      if (flowers) {\n \
    \       assert(flowers->day == day && (int)flowers->starts.size() == m);\n   \
    \     int r = 0;\n        for (int s : flowers->starts) {\n          assert(s\
    \ >= r && s + k <= n &&\n                 *std::max_element(a.begin() + s, a.begin()\
    \ + s + k) <= day);\n          r = s + k;\n        }\n      }\n      ++checks;\n\
    \      for (int &v : a) {\n        v = (int)(rng() % (n + 2)) - 1;\n      }\n\
    \      auto fixes = breakout_log_repairs(a);\n      V minfix(n + 1, -1);\n   \
    \   for (int mask = 1; mask < 1 << n; mask += 2) {\n        int age = -1, cost\
    \ = 0, k = std::popcount((unsigned)mask);\n        for (int i = 0; i < n; ++i)\
    \ {\n          age = (mask >> i & 1) ? 0 : age + 1;\n          cost += a[i] !=\
    \ -1 && a[i] != age;\n        }\n        if (minfix[k] < 0 || cost < minfix[k])\
    \ {\n          minfix[k] = cost;\n        }\n      }\n      assert(fixes == minfix);\n\
    \      ++checks;\n      if (n % 2 == 0) {\n        std::vector<std::array<int,\
    \ 3>> col(n);\n        for (auto &row : col) {\n          for (int &x : row) {\n\
    \            x = (int)(rng() % 15) - 7;\n          }\n        }\n        L value\
    \ = LLONG_MAX;\n        for (auto w : small) {\n          L cost = 0;\n      \
    \    bool good = true;\n          for (int i = 0; i < n; ++i) {\n            good\
    \ &= (!i || w[i] != w[i - 1]) && w[i] != w[n - 1 - i];\n            cost += col[i][w[i]\
    \ + 1];\n          }\n          if (good) {\n            value = std::min(value,\
    \ cost);\n          }\n        }\n        assert(reflected_house_painting(col)\
    \ == value);\n        ++checks;\n      }\n    }\n  }\n  // Official statements:\
    \ USACO Taming the Herd (Gold), LC3429, 2369, 1482, 2593.\n  assert(breakout_log_repairs({1,\
    \ 1, 2, 0, 0, 1}) == V({-1, 4, 2, 1, 2, 3, 4}));\n  assert(reflected_house_painting({{3,\
    \ 5, 7}, {6, 2, 9}, {4, 8, 1}, {7, 3, 5}}) == 9);\n  assert(equal_or_run_tiling({4,\
    \ 4, 4, 5, 6}).has_value() && !equal_or_run_tiling({1, 1, 1, 2}));\n  assert(activation_bouquet_packing({1,\
    \ 10, 3, 10, 2}, 3, 1)->day == 3 &&\n         !activation_bouquet_packing({1,\
    \ 10, 3, 10, 2}, 3, 2));\n  assert(cheapest_neighbor_marks({2, 1, 3, 4, 5, 2}).score\
    \ == 7);\n  assert(median_overwrite_consensus({}, 5) && reflected_house_painting({})\
    \ == 0 &&\n         breakout_log_repairs({}) == V({0}));\n  RangeDigitSumRewrites\
    \ z({INT_MAX, 0});\n  assert(z.apply(0, 2) == 1 && z.at(0) == 46);\n  assert(!banded_fence_construction({INT_MIN,\
    \ INT_MAX}, {INT_MIN, INT_MAX}, {INT_MAX}));\n  assert(prefix_solvent_retention({INT_MIN,\
    \ INT_MAX, 0}, INT_MAX) == V({1, 2}));\n  std::cout << checks << \" range edit\
    \ 04 oracle comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/BandedFenceConstruction.hpp\"\n#include \"daily/algorithm/MedianOverwriteConsensus.hpp\"\
    \n#include \"daily/algorithm/TwoTrackRisePartition.hpp\"\n#include \"daily/algorithm/PrefixSolventRetention.hpp\"\
    \n#include \"daily/algorithm/IntervalPreferenceResets.hpp\"\n#include \"daily/algorithm/RangeDigitSumRewrites.hpp\"\
    \n#include \"daily/algorithm/ReflectedHousePainting.hpp\"\n#include \"daily/algorithm/EqualOrRunTiling.hpp\"\
    \n#include \"daily/algorithm/ActivationBouquetPacking.hpp\"\n#include \"daily/algorithm/CheapestNeighborMarks.hpp\"\
    \n#include \"daily/algorithm/BreakoutLogRepairs.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <climits>\n#include <cstdlib>\n#include <iostream>\n#include\
    \ <numeric>\n#include <random>\n#include <set>\n#include <string>\nusing namespace\
    \ eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\nusing P =\
    \ std::pair<int, int>;\nusing II = std::vector<P>;\nstatic std::vector<V> words(int\
    \ n, int alph, int offset = 0) {\n  std::vector<V> w(1);\n  while (n--) {\n  \
    \  std::vector<V> v;\n    for (auto a : w) {\n      a.push_back(0);\n      for\
    \ (int i = 0; i < alph; ++i) {\n        a.back() = i + offset;\n        v.push_back(a);\n\
    \      }\n    }\n    w.swap(v);\n  }\n  return w;\n}\nstatic bool fence(const\
    \ V &x, const V &l, const V &h, const V &e) {\n  for (int i = 0; i < (int)x.size();\
    \ ++i) {\n    if (x[i] < l[i] || x[i] > h[i]) {\n      return false;\n    }\n\
    \    if (i && std::abs(x[i] - x[i - 1]) > e[i - 1]) {\n      return false;\n \
    \   }\n  }\n  return true;\n}\nstatic std::set<int> consensus(const V &src) {\n\
    \  std::set<V> seen{src};\n  std::vector<V> active{src};\n  std::set<int> result;\n\
    \  while (!active.empty()) {\n    V a = active.back();\n    active.pop_back();\n\
    \    if (std::all_of(a.begin(), a.end(), [&](int x) { return x == a.front(); }))\
    \ {\n      result.insert(a[0]);\n    }\n    for (int i = 0; i < (int)a.size();\
    \ ++i) {\n      V w;\n      for (int j = i; j < (int)a.size(); ++j) {\n      \
    \  w.push_back(a[j]);\n        V s = w;\n        std::sort(s.begin(), s.end());\n\
    \        V x = a;\n        std::fill(x.begin() + i, x.begin() + j + 1, s[(s.size()\
    \ - 1) / 2]);\n        if (seen.insert(x).second) {\n          active.push_back(x);\n\
    \        }\n      }\n    }\n  }\n  return result;\n}\nstatic int rises(const V\
    \ &a, const V &tracks) {\n  int cost = 0;\n  L last[]{LLONG_MAX, LLONG_MAX};\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    int s = tracks[i];\n    assert(s\
    \ == 0 || s == 1);\n    cost += last[s] < a[i];\n    last[s] = a[i];\n  }\n  return\
    \ cost;\n}\nstatic int solvent(const V &a, int b, int m) {\n  int count = 0;\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    if (m >> i & 1) {\n      if\
    \ ((b += a[i]) < 0) {\n        return -1;\n      }\n      ++count;\n    }\n  }\n\
    \  return count;\n}\nstatic int preference(const V &x, const II &bands) {\n  int\
    \ count = 0;\n  for (int i = 0; i < (int)x.size(); ++i) {\n    if (x[i] < bands[i].first\
    \ || x[i] > bands[i].second) {\n      return INT_MAX;\n    }\n    count += !i\
    \ || x[i - 1] != x[i];\n  }\n  return count;\n}\nstatic bool tiling(const V &a,\
    \ int i = 0) {\n  if (i == (int)a.size()) {\n    return true;\n  }\n  if (i +\
    \ 1 < (int)a.size() && a[i] == a[i + 1] && tiling(a, i + 2)) {\n    return true;\n\
    \  }\n  if (i + 2 < (int)a.size() &&\n      ((a[i] == a[i + 1] && a[i] == a[i\
    \ + 2]) || (a[i + 1] == a[i] + 1 && a[i + 2] == a[i] + 2)) &&\n      tiling(a,\
    \ i + 3)) {\n    return true;\n  }\n  return false;\n}\nstatic bool bouquet(const\
    \ V &days, int m, int k, int cutoff, int i = 0) {\n  if (!m) {\n    return true;\n\
    \  }\n  for (; i + k <= (int)days.size(); ++i) {\n    if (*std::max_element(days.begin()\
    \ + i, days.begin() + i + k) <= cutoff &&\n        bouquet(days, m - 1, k, cutoff,\
    \ i + k)) {\n      return true;\n    }\n  }\n  return false;\n}\nstatic std::vector<int>\
    \ marked(const V &a) {\n  V b(a.size()), out;\n  while (true) {\n    int x = -1;\n\
    \    for (int i = 0; i < (int)a.size(); ++i) {\n      if (!b[i] && (x < 0 || a[i]\
    \ < a[x])) {\n        x = i;\n      }\n    }\n    if (x < 0) {\n      return out;\n\
    \    }\n    out.push_back(x);\n    for (int i = std::max(0, x - 1); i <= std::min(x\
    \ + 1, (int)a.size() - 1); ++i) {\n      b[i] = 1;\n    }\n  }\n}\nint main()\
    \ {\n  std::mt19937 rng(270004);\n  int checks = 0;\n  for (int n = 1; n <= 6;\
    \ ++n) {\n    const auto small = words(n, 3, -1), flags = words(n, 2);\n    V\
    \ d(n);\n    for (auto &a : small) {\n      auto q = consensus(a);\n      for\
    \ (int t = -2; t <= 2; ++t) {\n        assert(median_overwrite_consensus(a, t)\
    \ == (q.count(t) > 0));\n        ++checks;\n      }\n      auto out = two_track_rise_partition(a);\n\
    \      int best = INT_MAX;\n      for (auto &f : flags) {\n        best = std::min(best,\
    \ rises(a, f));\n      }\n      assert(out.rises == best && rises(a, out.track)\
    \ == best);\n      ++checks;\n      for (int b = 0; b < 3; ++b) {\n        auto\
    \ p = prefix_solvent_retention(a, b);\n        int v = 0;\n        for (int m\
    \ = 0; m < 1 << n; ++m) {\n          v = std::max(v, solvent(a, b, m));\n    \
    \    }\n        int mask = 0;\n        for (auto i : p) {\n          assert(!(mask\
    \ >> i & 1));\n          mask |= 1 << i;\n        }\n        assert(static_cast<int>(p.size())\
    \ == v && solvent(a, b, mask) == v &&\n               std::is_sorted(p.begin(),\
    \ p.end()));\n        ++checks;\n      }\n      auto tile = equal_or_run_tiling(a);\n\
    \      assert(bool(tile) == tiling(a));\n      if (tile) {\n        int l = 0;\n\
    \        for (int r : *tile) {\n          assert(l < r && r <= n && (r - l ==\
    \ 2 || r - l == 3));\n          V s(a.begin() + l, a.begin() + r);\n         \
    \ assert(tiling(s));\n          l = r;\n        }\n        assert(l == n);\n \
    \     }\n      ++checks;\n      auto seq = cheapest_neighbor_marks(a);\n     \
    \ assert(seq.picked == marked(a));\n      L score = 0;\n      for (int i : seq.picked)\
    \ {\n        score += a[i];\n      }\n      assert(seq.score == score);\n    \
    \  ++checks;\n    }\n    for (int rep = 0; rep < 70; ++rep) {\n      V l(n), h(n),\
    \ g(n - 1);\n      II bands(n);\n      for (int i = 0; i < n; ++i) {\n       \
    \ int x = (int)(rng() % 3) - 1, y = (int)(rng() % 3) - 1;\n        l[i] = std::min(x,\
    \ y);\n        h[i] = std::max(x, y);\n        bands[i] = {l[i], h[i]};\n    \
    \    if (i) {\n          g[i - 1] = rng() % 3;\n        }\n      }\n      bool\
    \ ok = false;\n      int blocks = INT_MAX;\n      for (auto &a : small) {\n  \
    \      ok |= fence(a, l, h, g);\n        blocks = std::min(blocks, preference(a,\
    \ bands));\n      }\n      auto f = banded_fence_construction(l, h, g);\n    \
    \  assert(bool(f) == ok && (!f || fence(*f, l, h, g)));\n      ++checks;\n   \
    \   auto b = interval_preference_resets(bands);\n      int start = 0;\n      V\
    \ settings(n);\n      for (auto x : b) {\n        assert(start < x.end && x.end\
    \ <= n);\n        std::fill(settings.begin() + start, settings.begin() + x.end,\
    \ x.value);\n        start = x.end;\n      }\n      assert(start == n && (int)b.size()\
    \ == blocks && preference(settings, bands) == blocks);\n      ++checks;\n    \
    \  V a(n);\n      for (int &x : a) {\n        x = int(rng() & INT_MAX);\n    \
    \  }\n      RangeDigitSumRewrites digit(a);\n      for (int q = 0; q < 12; ++q)\
    \ {\n        int l = rng() % (n + 1), r = rng() % (n + 1);\n        if (l > r)\
    \ {\n          std::swap(l, r);\n        }\n        int changed = 0;\n       \
    \ for (int i = l; i < r; ++i) {\n          int y = 0;\n          for (char c :\
    \ std::to_string(a[i])) {\n            y += c - '0';\n          }\n          changed\
    \ += y != a[i];\n          a[i] = y;\n        }\n        assert(digit.apply(l,\
    \ r) == changed);\n        for (int i = 0; i < n; ++i) {\n          assert(digit.at(i)\
    \ == a[i]);\n        }\n        ++checks;\n      }\n      for (int &v : a) {\n\
    \        v = rng() % 6;\n      }\n      int m = rng() % (n + 2), k = 1 + rng()\
    \ % (n + 1);\n      auto flowers = activation_bouquet_packing(a, m, k);\n    \
    \  int day = 0;\n      while (day <= 5 && !bouquet(a, m, k, day)) {\n        ++day;\n\
    \      }\n      assert(bool(flowers) == (day <= 5));\n      if (flowers) {\n \
    \       assert(flowers->day == day && (int)flowers->starts.size() == m);\n   \
    \     int r = 0;\n        for (int s : flowers->starts) {\n          assert(s\
    \ >= r && s + k <= n &&\n                 *std::max_element(a.begin() + s, a.begin()\
    \ + s + k) <= day);\n          r = s + k;\n        }\n      }\n      ++checks;\n\
    \      for (int &v : a) {\n        v = (int)(rng() % (n + 2)) - 1;\n      }\n\
    \      auto fixes = breakout_log_repairs(a);\n      V minfix(n + 1, -1);\n   \
    \   for (int mask = 1; mask < 1 << n; mask += 2) {\n        int age = -1, cost\
    \ = 0, k = std::popcount((unsigned)mask);\n        for (int i = 0; i < n; ++i)\
    \ {\n          age = (mask >> i & 1) ? 0 : age + 1;\n          cost += a[i] !=\
    \ -1 && a[i] != age;\n        }\n        if (minfix[k] < 0 || cost < minfix[k])\
    \ {\n          minfix[k] = cost;\n        }\n      }\n      assert(fixes == minfix);\n\
    \      ++checks;\n      if (n % 2 == 0) {\n        std::vector<std::array<int,\
    \ 3>> col(n);\n        for (auto &row : col) {\n          for (int &x : row) {\n\
    \            x = (int)(rng() % 15) - 7;\n          }\n        }\n        L value\
    \ = LLONG_MAX;\n        for (auto w : small) {\n          L cost = 0;\n      \
    \    bool good = true;\n          for (int i = 0; i < n; ++i) {\n            good\
    \ &= (!i || w[i] != w[i - 1]) && w[i] != w[n - 1 - i];\n            cost += col[i][w[i]\
    \ + 1];\n          }\n          if (good) {\n            value = std::min(value,\
    \ cost);\n          }\n        }\n        assert(reflected_house_painting(col)\
    \ == value);\n        ++checks;\n      }\n    }\n  }\n  // Official statements:\
    \ USACO Taming the Herd (Gold), LC3429, 2369, 1482, 2593.\n  assert(breakout_log_repairs({1,\
    \ 1, 2, 0, 0, 1}) == V({-1, 4, 2, 1, 2, 3, 4}));\n  assert(reflected_house_painting({{3,\
    \ 5, 7}, {6, 2, 9}, {4, 8, 1}, {7, 3, 5}}) == 9);\n  assert(equal_or_run_tiling({4,\
    \ 4, 4, 5, 6}).has_value() && !equal_or_run_tiling({1, 1, 1, 2}));\n  assert(activation_bouquet_packing({1,\
    \ 10, 3, 10, 2}, 3, 1)->day == 3 &&\n         !activation_bouquet_packing({1,\
    \ 10, 3, 10, 2}, 3, 2));\n  assert(cheapest_neighbor_marks({2, 1, 3, 4, 5, 2}).score\
    \ == 7);\n  assert(median_overwrite_consensus({}, 5) && reflected_house_painting({})\
    \ == 0 &&\n         breakout_log_repairs({}) == V({0}));\n  RangeDigitSumRewrites\
    \ z({INT_MAX, 0});\n  assert(z.apply(0, 2) == 1 && z.at(0) == 46);\n  assert(!banded_fence_construction({INT_MIN,\
    \ INT_MAX}, {INT_MIN, INT_MAX}, {INT_MAX}));\n  assert(prefix_solvent_retention({INT_MIN,\
    \ INT_MAX, 0}, INT_MAX) == V({1, 2}));\n  std::cout << checks << \" range edit\
    \ 04 oracle comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BandedFenceConstruction.hpp
  - daily/algorithm/MedianOverwriteConsensus.hpp
  - daily/algorithm/TwoTrackRisePartition.hpp
  - daily/algorithm/PrefixSolventRetention.hpp
  - daily/algorithm/IntervalPreferenceResets.hpp
  - daily/algorithm/RangeDigitSumRewrites.hpp
  - daily/algorithm/ReflectedHousePainting.hpp
  - daily/algorithm/EqualOrRunTiling.hpp
  - daily/algorithm/ActivationBouquetPacking.hpp
  - daily/algorithm/CheapestNeighborMarks.hpp
  - daily/algorithm/BreakoutLogRepairs.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_04.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_04.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_04.cpp
- /library/tests/sequence_transforms/range2_04.cpp.html
title: tests/sequence_transforms/range2_04.cpp
---
