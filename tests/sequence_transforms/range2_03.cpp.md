---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingSegmentRestarts.hpp
    title: "\u533A\u9593\u306E\u5148\u982D\u3067\u7B26\u53F7\u3092\u30EA\u30BB\u30C3\
      \u30C8\u3057\u3066\u4EA4\u4EE3\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AverageBarrierDeletions.hpp
    title: "\u5168\u3066\u306E\u6B8B\u5B58\u9023\u7D9A\u533A\u9593\u306E\u5E73\u5747\
      \u4E0B\u9650\u3092\u5B88\u308B\u6700\u5C11\u306E\u5207\u308C\u76EE\u3092\u7F6E\
      \u304F"
  - icon: ':warning:'
    path: daily/algorithm/BoundedCarpetCoverage.hpp
    title: "\u9577\u3055 L \u4EE5\u4E0B\u306E\u533A\u9593\u3092\u9AD8\u3005 C \u500B\
      \u9078\u3076\u672A\u88AB\u8986\u91CD\u307F\u548C\u306E\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/CapacityExpandingMerge.hpp
    title: "0\u306E\u51FA\u73FE\u3067\u8A31\u5BB9\u4E0A\u9650\u304C\u5897\u3048\u308B\
      \u4E8C\u5217\u306E\u9806\u5E8F\u4ED8\u304D\u30DE\u30FC\u30B8"
  - icon: ':warning:'
    path: daily/algorithm/ConsecutiveSpellDemands.hpp
    title: "0\u3078\u306E\u30EA\u30BB\u30C3\u30C8\u3068\u5358\u4F4D\u5897\u52A0\u3067\
      \u6642\u523B\u5225\u4E0B\u9650\u5236\u7D04\u3092\u6E80\u305F\u3059\u7DCF\u548C\
      \u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/DailySnowMelt.hpp
    title: "\u5404\u6642\u523B\u306B\u8981\u7D20\u3092\u8FFD\u52A0\u3057\u5168\u6B8B\
      \u5B58\u5024\u304B\u3089\u4E00\u5B9A\u91CF\u3092\u6E1B\u7B97\u3059\u308B\u7DCF\
      \u6E1B\u5C11\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/EqualXorBlockPartition.hpp
    title: "\u5168\u30D6\u30ED\u30C3\u30AF\u306EXOR\u304C\u7B49\u3057\u3044\u9023\u7D9A\
      \u5206\u5272\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneRightAbsorption.hpp
    title: "\u53F3\u304C\u5DE6\u4EE5\u4E0A\u306E\u96A3\u63A5\u5BFE\u3092\u8DB3\u3057\
      \u5408\u308F\u305B\u3066\u6700\u5927\u306E\u4E00\u8981\u7D20\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NondecreasingEdgeFilterPreimage.hpp
    title: "\u524D\u306E\u5024\u4EE5\u4E0A\u306E\u9805\u3060\u3051\u6B8B\u3057\u305F\
      \u51FA\u529B\u304B\u3089\u6700\u77ED\u306E\u5165\u529B\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedRadiusAttackPlan.hpp
    title: "\u56FA\u5B9A\u534A\u5F84\u306E\u4E00\u62EC\u6E1B\u7B97\u3067\u5168\u70B9\
      \u306E\u5024\u30920\u4EE5\u4E0B\u306B\u3059\u308B\u6700\u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RoundedSleepSchedule.hpp
    title: "\u5468\u671F H \u306E\u7D2F\u7A4D\u5024\u3092\u6307\u5B9A\u533A\u9593\u306B\
      \u53CE\u3081\u308B\u56DE\u6570\u306E\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/UnitEditProgression.hpp
    title: "\u5404\u70B9\u3092\u4E00\u5EA6\u3060\u30511\u5897\u6E1B\u3057\u3066\u7B49\
      \u5DEE\u5217\u3092\u6700\u5C0F\u8CBB\u7528\u3067\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ValidSumSplitTree.hpp
    title: "\u4E21\u5074\u306E\u548C\u306E\u4E0B\u9650\u3092\u5B88\u3063\u3066\u5168\
      \u5217\u3092\u5358\u70B9\u3078\u5206\u5272\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OrderedRadiusAttackPlan.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedRadiusAttackPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRadiusAttackPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RadiusAttackPlan {\n  std::int64_t attacks;\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> batches;\n};\n// Each hit centered at x damages every target\
    \ in [x-radius,x+radius].\ninline RadiusAttackPlan ordered_radius_attack_plan(std::vector<std::pair<int,\
    \ int>> points,\n                                                   int radius,\
    \ int damage) {\n  if (radius < 0 || damage <= 0) {\n    throw std::invalid_argument(\"\
    invalid attack parameters\");\n  }\n  if (points.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many targets\");\n  }\n  std::sort(points.begin(),\
    \ points.end());\n  RadiusAttackPlan ans{0, {}};\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> active;\n  std::size_t first = 0;\n  std::int64_t units = 0;\n\
    \  for (auto [x, hp] : points) {\n    if (hp < 0) {\n      throw std::invalid_argument(\"\
    negative health\");\n    }\n    while (first < active.size() && active[first].first\
    \ < x) {\n      units -= active[first].second;\n      ++first;\n    }\n    auto\
    \ need = (std::int64_t(hp) + damage - 1) / damage;\n    if (need > units) {\n\
    \      auto more = need - units;\n      const auto center = std::int64_t(x) +\
    \ radius;\n      ans.attacks += more;\n      ans.batches.emplace_back(center,\
    \ more);\n      active.emplace_back(center + radius, more);\n      units = need;\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RoundedSleepSchedule.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedSleepSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSleepSchedule.hpp.html\n\
    #line 9 \"daily/algorithm/RoundedSleepSchedule.hpp\"\n\nnamespace eez::daily {\n\
    inline int rounded_sleep_schedule(const std::vector<int> &durations, int cycle,\
    \ int low, int high) {\n  if (cycle <= 0 || low < 0 || high < low || high >= cycle)\
    \ {\n    throw std::invalid_argument(\"invalid good time window\");\n  }\n  if\
    \ (durations.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many days\");\n  }\n  std::vector<int>\
    \ cur(cycle, -1), next(cycle, -1);\n  cur[0] = 0;\n  for (int len : durations)\
    \ {\n    if (len < 1) {\n      throw std::invalid_argument(\"sleep lengths must\
    \ be positive\");\n    }\n    std::fill(next.begin(), next.end(), -1);\n    for\
    \ (int h = 0; h < cycle; ++h) {\n      if (cur[h] >= 0) {\n        for (int skip\
    \ = 0; skip <= 1; ++skip) {\n          const int t = static_cast<int>((static_cast<long\
    \ long>(h) + len - skip) % cycle);\n          next[t] = std::max(next[t], cur[h]\
    \ + int(low <= t && t <= high));\n        }\n      }\n    }\n    next.swap(cur);\n\
    \  }\n  return *std::max_element(cur.begin(), cur.end());\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ConsecutiveSpellDemands.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveSpellDemands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveSpellDemands.hpp.html\n\
    #line 11 \"daily/algorithm/ConsecutiveSpellDemands.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RampSpellPlan {\n  std::int64_t mana;\n  std::vector<std::pair<std::int64_t,\
    \ std::int64_t>> runs;\n};\n// At integer time t, strength is 0 when idle, or\
    \ 1 when restarting, or previous strength + 1 when\n// continuing. Charge mana\
    \ equal to strength on each active tick. Demands impose LOWER bounds.\ninline\
    \ RampSpellPlan consecutive_spell_demands(const std::vector<std::pair<int, int>>\
    \ &demands) {\n  if (demands.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many demands\");\n  }\n  using I\
    \ = std::int64_t;\n  std::vector<std::pair<I, I>> ranges;\n  for (auto [t, p]\
    \ : demands) {\n    if (p < 0) {\n      throw std::invalid_argument(\"negative\
    \ demand\");\n    }\n    if (p) {\n      ranges.emplace_back(I(t) - p + 1, I(t)\
    \ + 1);\n    }\n  }\n  std::sort(ranges.begin(), ranges.end());\n  RampSpellPlan\
    \ out{0, {}};\n  for (auto [l, r] : ranges) {\n    if (out.runs.empty() || out.runs.back().second\
    \ <= l) {\n      out.runs.emplace_back(l, r);\n    } else {\n      out.runs.back().second\
    \ = std::max(out.runs.back().second, r);\n    }\n  }\n  for (auto [l, r] : out.runs)\
    \ {\n    const I len = r - l;\n    const I a = len % 2 == 0 ? len / 2 : len, b\
    \ = len % 2 == 0 ? len + 1 : (len + 1) / 2;\n    if (a > (std::numeric_limits<I>::max()\
    \ - out.mana) / b) {\n      throw std::overflow_error(\"total mana exceeds int64\"\
    );\n    }\n    out.mana += a * b;\n  }\n  return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/BoundedCarpetCoverage.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedCarpetCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCarpetCoverage.hpp.html\n\
    #line 8 \"daily/algorithm/BoundedCarpetCoverage.hpp\"\n#include <numeric>\n#line\
    \ 11 \"daily/algorithm/BoundedCarpetCoverage.hpp\"\n\nnamespace eez::daily {\n\
    inline std::int64_t minimum_uncovered_carpet_weight(const std::vector<int> &weight,\n\
    \                                                    int carpet_count, int max_length)\
    \ {\n  if (carpet_count < 0 || max_length < 1 ||\n      std::any_of(weight.begin(),\
    \ weight.end(), [](int x) { return x < 0; })) {\n    throw std::invalid_argument(\"\
    invalid carpet input\");\n  }\n  if (weight.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(weight.size());\n  if (carpet_count >= n / max_length +\
    \ (n % max_length != 0)) {\n    return 0;\n  }\n  std::vector<std::int64_t> old(n\
    \ + 1), next(n + 1);\n  old[0] = 0;\n  for (int i = 0; i < n; ++i) {\n    old[i\
    \ + 1] = old[i] + weight[i];\n  }\n  for (int j = 0; j < carpet_count; ++j) {\n\
    \    next[0] = 0;\n    for (int i = 1; i <= n; ++i) {\n      next[i] = std::min(next[i\
    \ - 1] + weight[i - 1], old[std::max(0, i - max_length)]);\n    }\n    next.swap(old);\n\
    \  }\n  return old[n];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ValidSumSplitTree.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValidSumSplitTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ValidSumSplitTree.hpp.html\n\
    #line 8 \"daily/algorithm/ValidSumSplitTree.hpp\"\n#include <optional>\n#line\
    \ 12 \"daily/algorithm/ValidSumSplitTree.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ SumSplitStep {\n  int left, middle, right;\n};\n// A child may be an arbitrary\
    \ singleton; larger children must have sum >= threshold.\ninline std::optional<std::vector<SumSplitStep>>\
    \ valid_sum_split_tree(const std::vector<int> &a,\n                          \
    \                                           std::int64_t threshold) {\n  if (std::any_of(a.begin(),\
    \ a.end(), [](int x) { return x < 0; })) {\n    throw std::invalid_argument(\"\
    negative entry\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  std::vector<SumSplitStep> out;\n  if (n <=\
    \ 1) {\n    return out;\n  }\n  if (n == 2) {\n    out.push_back({0, 1, 2});\n\
    \    return out;\n  }\n  int p = 0;\n  while (p + 1 < n && std::int64_t(a[p])\
    \ + a[p + 1] < threshold) {\n    ++p;\n  }\n  if (p + 1 >= n) {\n    return std::nullopt;\n\
    \  }\n  for (int i = 0; i < p; ++i) {\n    out.push_back({i, i + 1, n});\n  }\n\
    \  for (int r = n; r > p + 2; --r) {\n    out.push_back({p, r - 1, r});\n  }\n\
    \  out.push_back({p, p + 1, p + 2});\n  return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/AlternatingSegmentRestarts.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSegmentRestarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSegmentRestarts.hpp.html\n\
    #line 10 \"daily/algorithm/AlternatingSegmentRestarts.hpp\"\n\nnamespace eez::daily\
    \ {\n// The first term of each block is positive, and the signs alternate inside\
    \ it.\ninline std::int64_t alternating_segment_restarts(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  if (a.empty())\
    \ {\n    return 0;\n  }\n  std::int64_t plus = a.front(), best = plus;\n  for\
    \ (std::size_t i = 1; i < a.size(); ++i) {\n    const auto next = best + a[i],\
    \ minus = plus - a[i];\n    plus = next;\n    best = std::max(next, minus);\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EqualXorBlockPartition.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorBlockPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorBlockPartition.hpp.html\n\
    #line 11 \"daily/algorithm/EqualXorBlockPartition.hpp\"\n\nnamespace eez::daily\
    \ {\n// At least two nonempty consecutive parts, all with the same XOR.\ninline\
    \ std::optional<std::vector<int>>\nequal_xor_block_partition(const std::vector<std::uint32_t>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (n < 2) {\n    return std::nullopt;\n\
    \  }\n  std::uint32_t all = 0;\n  for (auto x : a) {\n    all ^= x;\n  }\n  if\
    \ (all == 0) {\n    return std::vector<int>{1, n};\n  }\n  std::uint32_t pref\
    \ = 0;\n  int first = -1;\n  for (int i = 0; i + 1 < n; ++i) {\n    pref ^= a[i];\n\
    \    if (first < 0 && pref == all) {\n      first = i + 1;\n    } else if (first\
    \ >= 0 && pref == 0) {\n      return std::vector<int>{first, i + 1, n};\n    }\n\
    \  }\n  return std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CapacityExpandingMerge.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityExpandingMerge.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityExpandingMerge.hpp.html\n\
    #line 10 \"daily/algorithm/CapacityExpandingMerge.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CapacityMergeStep {\n  bool from_second;\n  int index;\n};\n// Zero\
    \ increases capacity by one; positive commands must not exceed current capacity.\n\
    inline std::optional<std::vector<CapacityMergeStep>>\ncapacity_expanding_merge(const\
    \ std::vector<int> &a, const std::vector<int> &b, int capacity) {\n  if (capacity\
    \ < 0) {\n    throw std::invalid_argument(\"negative capacity\");\n  }\n  for\
    \ (const auto *v : {&a, &b}) {\n    if (v->size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"too many commands\");\n    }\n    for\
    \ (int x : *v) {\n      if (x < 0) {\n        throw std::invalid_argument(\"negative\
    \ command\");\n      }\n    }\n  }\n  int i = 0, j = 0;\n  std::int64_t cap =\
    \ capacity;\n  std::vector<CapacityMergeStep> out;\n  while (i < static_cast<int>(a.size())\
    \ || j < static_cast<int>(b.size())) {\n    if (i < static_cast<int>(a.size())\
    \ && a[i] <= cap) {\n      out.push_back({false, i});\n      cap += a[i++] ==\
    \ 0;\n    } else if (j < static_cast<int>(b.size()) && b[j] <= cap) {\n      out.push_back({true,\
    \ j});\n      cap += b[j++] == 0;\n    } else {\n      return std::nullopt;\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MonotoneRightAbsorption.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneRightAbsorption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneRightAbsorption.hpp.html\n\
    #line 10 \"daily/algorithm/MonotoneRightAbsorption.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RightAbsorptionPeak {\n  std::int64_t value;\n  int left, right;\n\
    };\n// Merge x,y -> x+y only if x <= y. Return a maximum survivor and the interval\
    \ it absorbed.\ninline RightAbsorptionPeak monotone_right_absorption(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  RightAbsorptionPeak\
    \ best{0, 0, 0};\n  std::int64_t s = 0;\n  int r = static_cast<int>(a.size());\n\
    \  for (int i = r - 1; i >= 0; --i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative mass\");\n    }\n    if (a[i] > s) {\n      r = i + 1;\n      s = 0;\n\
    \    }\n    s += a[i];\n    if (s > best.value || best.left == best.right) {\n\
    \      best = {s, i, r};\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/UnitEditProgression.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitEditProgression.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitEditProgression.hpp.html\n\
    #line 12 \"daily/algorithm/UnitEditProgression.hpp\"\n\nnamespace eez::daily {\n\
    struct UnitEditProgression {\n  std::int64_t cost;\n  std::vector<std::int64_t>\
    \ values;\n};\ninline std::optional<UnitEditProgression> unit_edit_progression(const\
    \ std::vector<int> &a,\n                                                     \
    \           const std::vector<int> &down,\n                                  \
    \                              const std::vector<int> &up) {\n  if (a.size() !=\
    \ down.size() || a.size() != up.size()) {\n    throw std::invalid_argument(\"\
    price length mismatch\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    if (down[i] < 0 || up[i] < 0) {\n      throw\
    \ std::invalid_argument(\"negative edit price\");\n    }\n  }\n  if (a.size()\
    \ < 3) {\n    return UnitEditProgression{0, std::vector<std::int64_t>(a.begin(),\
    \ a.end())};\n  }\n  std::optional<UnitEditProgression> best;\n  for (int s =\
    \ -1; s <= 1; ++s) {\n    for (int t = -1; t <= 1; ++t) {\n      std::int64_t\
    \ v = std::int64_t(a[0]) + s, step = std::int64_t(a[1]) + t - v, cost = 0;\n \
    \     std::vector<std::int64_t> out;\n      out.reserve(a.size());\n      for\
    \ (std::size_t i = 0; i < a.size(); ++i, v += step) {\n        const auto d =\
    \ v - a[i];\n        if (d < -1 || d > 1) {\n          break;\n        }\n   \
    \     out.push_back(v);\n        cost += d < 0 ? down[i] : (d > 0 ? up[i] : 0);\n\
    \      }\n      if (out.size() == a.size() && (!best || cost < best->cost)) {\n\
    \        best = UnitEditProgression{cost, std::move(out)};\n      }\n    }\n \
    \ }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DailySnowMelt.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailySnowMelt.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailySnowMelt.hpp.html\n\
    #line 10 \"daily/algorithm/DailySnowMelt.hpp\"\n\nnamespace eez::daily {\n// At\
    \ start of day i, a new pile appears; then every live pile independently loses\
    \ up to heat[i].\ninline std::vector<std::int64_t> daily_snow_melt(const std::vector<int>\
    \ &piles,\n                                                 const std::vector<int>\
    \ &heat) {\n  if (piles.size() != heat.size()) {\n    throw std::invalid_argument(\"\
    mismatched days\");\n  }\n  if (piles.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many days\");\n  }\n  const int n\
    \ = static_cast<int>(piles.size());\n  std::vector<std::int64_t> prefix(n + 1),\
    \ extra(n), out(n);\n  std::vector<int> delta(n + 1);\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (heat[i] < 0 || piles[i] < 0) {\n      throw std::invalid_argument(\"\
    negative snow or heat\");\n    }\n    prefix[i + 1] = prefix[i] + heat[i];\n \
    \ }\n  for (int i = 0; i < n; ++i) {\n    const auto limit = prefix[i] + piles[i];\n\
    \    const auto it = std::upper_bound(prefix.begin() + i, prefix.end(), limit);\n\
    \    const int j = static_cast<int>(it - prefix.begin()) - 1; // full melt on\
    \ [i,j)\n    ++delta[i];\n    --delta[j];\n    if (j < n) {\n      extra[j] +=\
    \ limit - prefix[j];\n    }\n  }\n  int active = 0;\n  for (int i = 0; i < n;\
    \ ++i) {\n    active += delta[i];\n    out[i] = std::int64_t(active) * heat[i]\
    \ + extra[i];\n  }\n  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NondecreasingEdgeFilterPreimage.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp.html\n\
    #line 8 \"daily/algorithm/NondecreasingEdgeFilterPreimage.hpp\"\n\nnamespace eez::daily\
    \ {\n// Filter emits first entry and each later entry at least as large as its\
    \ immediate predecessor.\ninline std::vector<int> nondecreasing_edge_filter_preimage(const\
    \ std::vector<int> &output) {\n  if (output.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many items\");\n  }\n  std::vector<int>\
    \ a;\n  for (int x : output) {\n    if (!a.empty() && a.back() > x) {\n      a.push_back(x);\n\
    \    }\n    a.push_back(x);\n  }\n  return a;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/AverageBarrierDeletions.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AverageBarrierDeletions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AverageBarrierDeletions.hpp.html\n\
    #line 9 \"daily/algorithm/AverageBarrierDeletions.hpp\"\n\nnamespace eez::daily\
    \ {\n// Delete positions as BARRIERS: segments across a deleted element are not\
    \ joined.\ninline std::vector<int> average_barrier_deletions(const std::vector<int>\
    \ &a, int threshold) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many items\");\n  }\n  int last =\
    \ -1;\n  std::vector<int> out;\n  for (int r = 1; r < static_cast<int>(a.size());\
    \ ++r) {\n    const auto two = std::int64_t(a[r - 1]) + a[r];\n    const bool\
    \ bad2 = r - 1 > last && two < 2LL * threshold;\n    const bool bad3 = r - 2 >\
    \ last && two + a[r - 2] < 3LL * threshold;\n    if (bad2 || bad3) {\n      out.push_back(r);\n\
    \      last = r;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n#line\
    \ 14 \"tests/sequence_transforms/range2_03.cpp\"\n#include <bit>\n#include <cassert>\n\
    #include <climits>\n#include <iostream>\n#include <map>\n#line 20 \"tests/sequence_transforms/range2_03.cpp\"\
    \n#include <random>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using L = std::int64_t;\nusing LV = std::vector<L>;\nusing II = std::pair<int,\
    \ int>;\nstatic std::vector<V> words(int n, int k, int off = 0) {\n  std::vector<V>\
    \ w(1);\n  while (n--) {\n    std::vector<V> f;\n    for (auto x : w) {\n    \
    \  x.push_back(0);\n      for (int j = 0; j < k; ++j) {\n        x.back() = off\
    \ + j;\n        f.push_back(x);\n      }\n    }\n    w.swap(f);\n  }\n  return\
    \ w;\n}\nstatic int cast(const std::vector<II> &a, int r, int d) {\n  V hp;\n\
    \  for (auto v : a) {\n    hp.push_back(v.second);\n  }\n  std::set<V> layer{hp},\
    \ seen{hp};\n  int count = 0;\n  for (;; ++count) {\n    std::set<V> f;\n    for\
    \ (auto q : layer) {\n      if (std::all_of(q.begin(), q.end(), [](int x) { return\
    \ x == 0; })) {\n        return count;\n      }\n      for (int x = -3; x <= 8;\
    \ ++x) {\n        V v = q;\n        for (int i = 0; i < int(v.size()); ++i) {\n\
    \          if (std::abs(a[i].first - x) <= r) {\n            v[i] = std::max(0,\
    \ v[i] - d);\n          }\n        }\n        if (seen.insert(v).second) {\n \
    \         f.insert(v);\n        }\n      }\n    }\n    layer.swap(f);\n  }\n}\n\
    static int rest(const V &a, int h, int l, int r) {\n  int n = int(a.size()), best\
    \ = 0;\n  for (int m = 0; m < 1 << n; ++m) {\n    int t = 0, s = 0;\n    for (int\
    \ i = 0; i < n; ++i) {\n      t = (t + a[i] - (m >> i & 1)) % h;\n      s += l\
    \ <= t && t <= r;\n    }\n    best = std::max(best, s);\n  }\n  return best;\n\
    }\nstatic int spell(const std::vector<II> &a) {\n  V demand(8);\n  for (auto [t,\
    \ p] : a) {\n    demand[t] = std::max(demand[t], p);\n  }\n  V dp(9, 1000), nx;\n\
    \  dp[0] = 0;\n  for (int t = 0; t < 8; ++t) {\n    nx.assign(9, 1000);\n    for\
    \ (int p = 0; p <= t; ++p) {\n      for (int q : {0, 1, p + 1}) {\n        if\
    \ (q >= demand[t]) {\n          nx[q] = std::min(nx[q], dp[p] + q);\n        }\n\
    \      }\n    }\n    dp.swap(nx);\n  }\n  return *std::min_element(dp.begin(),\
    \ dp.end());\n}\nstatic int carpet(const V &a, int k, int len) {\n  int n = int(a.size());\n\
    \  int low = std::accumulate(a.begin(), a.end(), 0);\n  for (int m = 0; m < (1\
    \ << n); ++m) {\n    if (std::popcount(unsigned(m)) <= k) {\n      int score =\
    \ 0;\n      for (int i = 0; i < n; ++i) {\n        bool hit = false;\n       \
    \ for (int j = 0; j <= i; ++j) {\n          hit |= (m >> j & 1) && i - j < len;\n\
    \        }\n        if (!hit) {\n          score += a[i];\n        }\n      }\n\
    \      low = std::min(low, score);\n    }\n  }\n  return low;\n}\nstatic bool\
    \ split(const V &a, int t, int l, int r, bool root) {\n  if (r - l <= 1) {\n \
    \   return true;\n  }\n  if (!root && std::accumulate(a.begin() + l, a.begin()\
    \ + r, 0) < t) {\n    return false;\n  }\n  for (int i = l + 1; i < r; ++i) {\n\
    \    if (split(a, t, l, i, false) && split(a, t, i, r, false)) {\n      return\
    \ true;\n    }\n  }\n  return false;\n}\nstatic L score(const V &a, int mask)\
    \ {\n  L s = 0;\n  int sign = 1;\n  for (int i = 0; i < int(a.size()); ++i) {\n\
    \    if (i == 0 || (mask >> (i - 1) & 1)) {\n      sign = 1;\n    }\n    s +=\
    \ sign * a[i];\n    sign = -sign;\n  }\n  return s;\n}\nstatic bool xorcut(const\
    \ V &a, int mask) {\n  V b;\n  int v = 0;\n  for (int i = 0; i < int(a.size());\
    \ ++i) {\n    v ^= a[i];\n    if (i + 1 == int(a.size()) || (mask >> i & 1)) {\n\
    \      b.push_back(v);\n      v = 0;\n    }\n  }\n  return b.size() >= 2 && std::all_of(b.begin(),\
    \ b.end(), [&](int x) { return x == b[0]; });\n}\nstatic bool mergeable(const\
    \ V &a, const V &b, int cap, int i = 0, int j = 0) {\n  if (i == int(a.size())\
    \ && j == int(b.size())) {\n    return true;\n  }\n  return (i < int(a.size())\
    \ && a[i] <= cap && mergeable(a, b, cap + (a[i] == 0), i + 1, j)) ||\n       \
    \  (j < int(b.size()) && b[j] <= cap && mergeable(a, b, cap + (b[j] == 0), i,\
    \ j + 1));\n}\nstatic int absorb(const V &a) {\n  int best = *std::max_element(a.begin(),\
    \ a.end());\n  for (int i = 1; i < int(a.size()); ++i) {\n    if (a[i - 1] <=\
    \ a[i]) {\n      V b = a;\n      b[i] += b[i - 1];\n      b.erase(b.begin() +\
    \ i - 1);\n      best = std::max(best, absorb(b));\n    }\n  }\n  return best;\n\
    }\nstatic bool avg_ok(const V &a, int t, int mask) {\n  for (int i = 0; i < int(a.size());\
    \ ++i) {\n    int s = 0;\n    for (int j = i; j < int(a.size()) && !(mask >> j\
    \ & 1); ++j) {\n      s += a[j];\n      if (j > i && s < t * (j + 1 - i)) {\n\
    \        return false;\n      }\n    }\n  }\n  return true;\n}\nint main() {\n\
    \  long long checks = 0;\n  std::mt19937 rng(17872);\n  for (int n = 1; n <= 6;\
    \ ++n) {\n    auto w = words(n, 3);\n    for (int z = 0; z < 220; ++z) {\n   \
    \   V a = w[rng() % w.size()], b = a;\n      int h = 1 + rng() % 6, l = rng()\
    \ % h, r = l + rng() % (h - l);\n      for (auto &x : b) {\n        ++x;\n   \
    \   }\n      assert(rounded_sleep_schedule(b, h, l, r) == rest(b, h, l, r));\n\
    \      ++checks;\n      int k = rng() % 4, len = 1 + rng() % 4;\n      assert(minimum_uncovered_carpet_weight(a,\
    \ k, len) == carpet(a, k, len));\n      ++checks;\n      V heat(n);\n      for\
    \ (int &x : heat) {\n        x = rng() % 5;\n      }\n      auto snow = daily_snow_melt(a,\
    \ heat);\n      V piles;\n      LV literal;\n      for (int i = 0; i < n; ++i)\
    \ {\n        piles.push_back(a[i]);\n        int s = 0;\n        for (int &x :\
    \ piles) {\n          auto melt = std::min(heat[i], x);\n          s += melt;\n\
    \          x -= melt;\n        }\n        literal.push_back(s);\n      }\n   \
    \   assert(snow == literal);\n      ++checks;\n      b = w[rng() % w.size()];\n\
    \      int cap = rng() % 3;\n      auto m = capacity_expanding_merge(a, b, cap);\n\
    \      assert(bool(m) == mergeable(a, b, cap));\n      if (m) {\n        int i\
    \ = 0, j = 0;\n        for (auto s : *m) {\n          int v = 0;\n          if\
    \ (s.from_second) {\n            assert(j == s.index);\n            v = b[j++];\n\
    \          } else {\n            assert(i == s.index);\n            v = a[i++];\n\
    \          }\n          assert(v <= cap);\n          cap += v == 0;\n        }\n\
    \        assert(i == n && j == n);\n      }\n      ++checks;\n      auto sig =\
    \ a;\n      for (int &x : sig) {\n        --x;\n      }\n      auto neg = w[rng()\
    \ % w.size()], pos = w[rng() % w.size()];\n      auto u = unit_edit_progression(sig,\
    \ neg, pos);\n      int best = INT_MAX;\n      for (auto change : w) {\n     \
    \   V f(n);\n        int cost = 0;\n        for (int i = 0; i < n; ++i) {\n  \
    \        int d = change[i] - 1;\n          f[i] = sig[i] + d;\n          cost\
    \ += d < 0 ? neg[i] : (d > 0 ? pos[i] : 0);\n        }\n        bool ap = true;\n\
    \        for (int i = 2; i < n; ++i) {\n          ap &= f[i] - f[i - 1] == f[1]\
    \ - f[0];\n        }\n        if (ap) {\n          best = std::min(best, cost);\n\
    \        }\n      }\n      assert(bool(u) == (best != INT_MAX));\n      if (u)\
    \ {\n        assert(u->cost == best);\n        L cost = 0;\n        for (int i\
    \ = 0; i < n; ++i) {\n          L d = u->values[i] - sig[i];\n          assert(-1\
    \ <= d && d <= 1);\n          cost += d < 0 ? neg[i] : (d > 0 ? pos[i] : 0);\n\
    \          if (i >= 2) {\n            assert(u->values[i] - u->values[i - 1] ==\
    \ u->values[1] - u->values[0]);\n          }\n        }\n        assert(cost ==\
    \ best);\n      }\n      ++checks;\n    }\n    for (auto a : w) {\n      for (int\
    \ t = 0; t <= 3; ++t) {\n        auto x = valid_sum_split_tree(a, t);\n      \
    \  assert(bool(x) == split(a, t, 0, n, true));\n        if (x) {\n          std::set<II>\
    \ blocks{{0, n}};\n          for (auto [l, m, r] : *x) {\n            assert(blocks.erase({l,\
    \ r}) == 1 && l < m && m < r);\n            assert(m - l == 1 || std::accumulate(a.begin()\
    \ + l, a.begin() + m, 0) >= t);\n            assert(r - m == 1 || std::accumulate(a.begin()\
    \ + m, a.begin() + r, 0) >= t);\n            blocks.emplace(l, m);\n         \
    \   blocks.emplace(m, r);\n          }\n          assert(int(blocks.size()) ==\
    \ n);\n        }\n        ++checks;\n      }\n      auto ar = a;\n      for (int\
    \ &x : ar) {\n        --x;\n      }\n      L best = LLONG_MIN;\n      bool valid\
    \ = false;\n      for (int m = 0; m < 1 << (n - 1); ++m) {\n        best = std::max(best,\
    \ score(ar, m));\n        valid |= xorcut(a, m);\n      }\n      assert(alternating_segment_restarts(ar)\
    \ == best);\n      ++checks;\n      std::vector<std::uint32_t> ua(a.begin(), a.end());\n\
    \      auto xp = equal_xor_block_partition(ua);\n      assert(bool(xp) == valid);\n\
    \      if (xp) {\n        int mask = 0;\n        for (int r : *xp) {\n       \
    \   if (r < n) {\n            mask |= 1 << (r - 1);\n          }\n        }\n\
    \        assert(xorcut(a, mask));\n      }\n      ++checks;\n      auto ab = monotone_right_absorption(a);\n\
    \      assert(ab.value == absorb(a));\n      L v = a[ab.right - 1];\n      for\
    \ (int i = ab.right - 2; i >= ab.left; --i) {\n        assert(a[i] <= v);\n  \
    \      v += a[i];\n      }\n      assert(ab.value == v);\n      ++checks;\n  \
    \    for (int t = 0; t <= 2; ++t) {\n        auto ix = average_barrier_deletions(a,\
    \ t);\n        int bestdel = n;\n        for (int m = 0; m < 1 << n; ++m) {\n\
    \          if (avg_ok(a, t, m)) {\n            bestdel = std::min(bestdel, std::popcount(unsigned(m)));\n\
    \          }\n        }\n        int mask = 0;\n        for (auto i : ix) {\n\
    \          mask |= 1 << i;\n        }\n        assert(avg_ok(a, t, mask) && int(ix.size())\
    \ == bestdel);\n        ++checks;\n      }\n    }\n  }\n  // Independent minimum\
    \ length table by emitting the filter on every short source.\n  std::map<V, int>\
    \ first;\n  for (int n = 0; n <= 8; ++n) {\n    for (auto a : words(n, 3)) {\n\
    \      V y;\n      for (int i = 0; i < n; ++i) {\n        if (!i || a[i] >= a[i\
    \ - 1]) {\n          y.push_back(a[i]);\n        }\n      }\n      first.emplace(y,\
    \ n);\n    }\n  }\n  for (auto [y, n] : first) {\n    auto a = nondecreasing_edge_filter_preimage(y);\n\
    \    V seen;\n    for (int i = 0; i < int(a.size()); ++i) {\n      if (i == 0\
    \ || a[i] >= a[i - 1]) {\n        seen.push_back(a[i]);\n      }\n    }\n    assert(seen\
    \ == y && int(a.size()) == n);\n    ++checks;\n  }\n  for (int i = 0; i < 500;\
    \ ++i) {\n    std::vector<II> a;\n    for (int j = 0; j < 4; ++j) {\n      a.emplace_back(int(rng()\
    \ % 6), int(rng() % 5));\n    }\n    int rad = rng() % 3, d = 1 + rng() % 3;\n\
    \    auto x = ordered_radius_attack_plan(a, rad, d);\n    assert(x.attacks ==\
    \ cast(a, rad, d));\n    for (auto [pt, hp] : a) {\n      L dam = 0;\n      for\
    \ (auto [c, b] : x.batches) {\n        if (std::llabs(c - pt) <= rad) {\n    \
    \      dam += b * d;\n        }\n      }\n      assert(dam >= hp);\n    }\n  \
    \  ++checks;\n    a.clear();\n    for (int j = 0; j < 6; ++j) {\n      int t =\
    \ rng() % 8;\n      a.emplace_back(t, int(rng() % (t + 2)));\n    }\n    auto\
    \ s = consecutive_spell_demands(a);\n    assert(s.mana == spell(a));\n    ++checks;\n\
    \  }\n  const std::vector<int> huge{INT_MAX, INT_MAX};\n  assert(minimum_uncovered_carpet_weight(huge,\
    \ 0, 1) == 2LL * INT_MAX);\n  assert(ordered_radius_attack_plan({{INT_MAX, INT_MAX}},\
    \ INT_MAX, 1).batches[0].first ==\n         2LL * INT_MAX);\n  assert(daily_snow_melt({INT_MAX,\
    \ INT_MAX}, {0, INT_MAX}) == LV({0, 2LL * INT_MAX}));\n  std::cout << checks <<\
    \ \" range edit 03 oracle comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/OrderedRadiusAttackPlan.hpp\"\n#include \"daily/algorithm/RoundedSleepSchedule.hpp\"\
    \n#include \"daily/algorithm/ConsecutiveSpellDemands.hpp\"\n#include \"daily/algorithm/BoundedCarpetCoverage.hpp\"\
    \n#include \"daily/algorithm/ValidSumSplitTree.hpp\"\n#include \"daily/algorithm/AlternatingSegmentRestarts.hpp\"\
    \n#include \"daily/algorithm/EqualXorBlockPartition.hpp\"\n#include \"daily/algorithm/CapacityExpandingMerge.hpp\"\
    \n#include \"daily/algorithm/MonotoneRightAbsorption.hpp\"\n#include \"daily/algorithm/UnitEditProgression.hpp\"\
    \n#include \"daily/algorithm/DailySnowMelt.hpp\"\n#include \"daily/algorithm/NondecreasingEdgeFilterPreimage.hpp\"\
    \n#include \"daily/algorithm/AverageBarrierDeletions.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <climits>\n#include <iostream>\n#include <map>\n#include\
    \ <numeric>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nusing LV = std::vector<L>;\n\
    using II = std::pair<int, int>;\nstatic std::vector<V> words(int n, int k, int\
    \ off = 0) {\n  std::vector<V> w(1);\n  while (n--) {\n    std::vector<V> f;\n\
    \    for (auto x : w) {\n      x.push_back(0);\n      for (int j = 0; j < k; ++j)\
    \ {\n        x.back() = off + j;\n        f.push_back(x);\n      }\n    }\n  \
    \  w.swap(f);\n  }\n  return w;\n}\nstatic int cast(const std::vector<II> &a,\
    \ int r, int d) {\n  V hp;\n  for (auto v : a) {\n    hp.push_back(v.second);\n\
    \  }\n  std::set<V> layer{hp}, seen{hp};\n  int count = 0;\n  for (;; ++count)\
    \ {\n    std::set<V> f;\n    for (auto q : layer) {\n      if (std::all_of(q.begin(),\
    \ q.end(), [](int x) { return x == 0; })) {\n        return count;\n      }\n\
    \      for (int x = -3; x <= 8; ++x) {\n        V v = q;\n        for (int i =\
    \ 0; i < int(v.size()); ++i) {\n          if (std::abs(a[i].first - x) <= r) {\n\
    \            v[i] = std::max(0, v[i] - d);\n          }\n        }\n        if\
    \ (seen.insert(v).second) {\n          f.insert(v);\n        }\n      }\n    }\n\
    \    layer.swap(f);\n  }\n}\nstatic int rest(const V &a, int h, int l, int r)\
    \ {\n  int n = int(a.size()), best = 0;\n  for (int m = 0; m < 1 << n; ++m) {\n\
    \    int t = 0, s = 0;\n    for (int i = 0; i < n; ++i) {\n      t = (t + a[i]\
    \ - (m >> i & 1)) % h;\n      s += l <= t && t <= r;\n    }\n    best = std::max(best,\
    \ s);\n  }\n  return best;\n}\nstatic int spell(const std::vector<II> &a) {\n\
    \  V demand(8);\n  for (auto [t, p] : a) {\n    demand[t] = std::max(demand[t],\
    \ p);\n  }\n  V dp(9, 1000), nx;\n  dp[0] = 0;\n  for (int t = 0; t < 8; ++t)\
    \ {\n    nx.assign(9, 1000);\n    for (int p = 0; p <= t; ++p) {\n      for (int\
    \ q : {0, 1, p + 1}) {\n        if (q >= demand[t]) {\n          nx[q] = std::min(nx[q],\
    \ dp[p] + q);\n        }\n      }\n    }\n    dp.swap(nx);\n  }\n  return *std::min_element(dp.begin(),\
    \ dp.end());\n}\nstatic int carpet(const V &a, int k, int len) {\n  int n = int(a.size());\n\
    \  int low = std::accumulate(a.begin(), a.end(), 0);\n  for (int m = 0; m < (1\
    \ << n); ++m) {\n    if (std::popcount(unsigned(m)) <= k) {\n      int score =\
    \ 0;\n      for (int i = 0; i < n; ++i) {\n        bool hit = false;\n       \
    \ for (int j = 0; j <= i; ++j) {\n          hit |= (m >> j & 1) && i - j < len;\n\
    \        }\n        if (!hit) {\n          score += a[i];\n        }\n      }\n\
    \      low = std::min(low, score);\n    }\n  }\n  return low;\n}\nstatic bool\
    \ split(const V &a, int t, int l, int r, bool root) {\n  if (r - l <= 1) {\n \
    \   return true;\n  }\n  if (!root && std::accumulate(a.begin() + l, a.begin()\
    \ + r, 0) < t) {\n    return false;\n  }\n  for (int i = l + 1; i < r; ++i) {\n\
    \    if (split(a, t, l, i, false) && split(a, t, i, r, false)) {\n      return\
    \ true;\n    }\n  }\n  return false;\n}\nstatic L score(const V &a, int mask)\
    \ {\n  L s = 0;\n  int sign = 1;\n  for (int i = 0; i < int(a.size()); ++i) {\n\
    \    if (i == 0 || (mask >> (i - 1) & 1)) {\n      sign = 1;\n    }\n    s +=\
    \ sign * a[i];\n    sign = -sign;\n  }\n  return s;\n}\nstatic bool xorcut(const\
    \ V &a, int mask) {\n  V b;\n  int v = 0;\n  for (int i = 0; i < int(a.size());\
    \ ++i) {\n    v ^= a[i];\n    if (i + 1 == int(a.size()) || (mask >> i & 1)) {\n\
    \      b.push_back(v);\n      v = 0;\n    }\n  }\n  return b.size() >= 2 && std::all_of(b.begin(),\
    \ b.end(), [&](int x) { return x == b[0]; });\n}\nstatic bool mergeable(const\
    \ V &a, const V &b, int cap, int i = 0, int j = 0) {\n  if (i == int(a.size())\
    \ && j == int(b.size())) {\n    return true;\n  }\n  return (i < int(a.size())\
    \ && a[i] <= cap && mergeable(a, b, cap + (a[i] == 0), i + 1, j)) ||\n       \
    \  (j < int(b.size()) && b[j] <= cap && mergeable(a, b, cap + (b[j] == 0), i,\
    \ j + 1));\n}\nstatic int absorb(const V &a) {\n  int best = *std::max_element(a.begin(),\
    \ a.end());\n  for (int i = 1; i < int(a.size()); ++i) {\n    if (a[i - 1] <=\
    \ a[i]) {\n      V b = a;\n      b[i] += b[i - 1];\n      b.erase(b.begin() +\
    \ i - 1);\n      best = std::max(best, absorb(b));\n    }\n  }\n  return best;\n\
    }\nstatic bool avg_ok(const V &a, int t, int mask) {\n  for (int i = 0; i < int(a.size());\
    \ ++i) {\n    int s = 0;\n    for (int j = i; j < int(a.size()) && !(mask >> j\
    \ & 1); ++j) {\n      s += a[j];\n      if (j > i && s < t * (j + 1 - i)) {\n\
    \        return false;\n      }\n    }\n  }\n  return true;\n}\nint main() {\n\
    \  long long checks = 0;\n  std::mt19937 rng(17872);\n  for (int n = 1; n <= 6;\
    \ ++n) {\n    auto w = words(n, 3);\n    for (int z = 0; z < 220; ++z) {\n   \
    \   V a = w[rng() % w.size()], b = a;\n      int h = 1 + rng() % 6, l = rng()\
    \ % h, r = l + rng() % (h - l);\n      for (auto &x : b) {\n        ++x;\n   \
    \   }\n      assert(rounded_sleep_schedule(b, h, l, r) == rest(b, h, l, r));\n\
    \      ++checks;\n      int k = rng() % 4, len = 1 + rng() % 4;\n      assert(minimum_uncovered_carpet_weight(a,\
    \ k, len) == carpet(a, k, len));\n      ++checks;\n      V heat(n);\n      for\
    \ (int &x : heat) {\n        x = rng() % 5;\n      }\n      auto snow = daily_snow_melt(a,\
    \ heat);\n      V piles;\n      LV literal;\n      for (int i = 0; i < n; ++i)\
    \ {\n        piles.push_back(a[i]);\n        int s = 0;\n        for (int &x :\
    \ piles) {\n          auto melt = std::min(heat[i], x);\n          s += melt;\n\
    \          x -= melt;\n        }\n        literal.push_back(s);\n      }\n   \
    \   assert(snow == literal);\n      ++checks;\n      b = w[rng() % w.size()];\n\
    \      int cap = rng() % 3;\n      auto m = capacity_expanding_merge(a, b, cap);\n\
    \      assert(bool(m) == mergeable(a, b, cap));\n      if (m) {\n        int i\
    \ = 0, j = 0;\n        for (auto s : *m) {\n          int v = 0;\n          if\
    \ (s.from_second) {\n            assert(j == s.index);\n            v = b[j++];\n\
    \          } else {\n            assert(i == s.index);\n            v = a[i++];\n\
    \          }\n          assert(v <= cap);\n          cap += v == 0;\n        }\n\
    \        assert(i == n && j == n);\n      }\n      ++checks;\n      auto sig =\
    \ a;\n      for (int &x : sig) {\n        --x;\n      }\n      auto neg = w[rng()\
    \ % w.size()], pos = w[rng() % w.size()];\n      auto u = unit_edit_progression(sig,\
    \ neg, pos);\n      int best = INT_MAX;\n      for (auto change : w) {\n     \
    \   V f(n);\n        int cost = 0;\n        for (int i = 0; i < n; ++i) {\n  \
    \        int d = change[i] - 1;\n          f[i] = sig[i] + d;\n          cost\
    \ += d < 0 ? neg[i] : (d > 0 ? pos[i] : 0);\n        }\n        bool ap = true;\n\
    \        for (int i = 2; i < n; ++i) {\n          ap &= f[i] - f[i - 1] == f[1]\
    \ - f[0];\n        }\n        if (ap) {\n          best = std::min(best, cost);\n\
    \        }\n      }\n      assert(bool(u) == (best != INT_MAX));\n      if (u)\
    \ {\n        assert(u->cost == best);\n        L cost = 0;\n        for (int i\
    \ = 0; i < n; ++i) {\n          L d = u->values[i] - sig[i];\n          assert(-1\
    \ <= d && d <= 1);\n          cost += d < 0 ? neg[i] : (d > 0 ? pos[i] : 0);\n\
    \          if (i >= 2) {\n            assert(u->values[i] - u->values[i - 1] ==\
    \ u->values[1] - u->values[0]);\n          }\n        }\n        assert(cost ==\
    \ best);\n      }\n      ++checks;\n    }\n    for (auto a : w) {\n      for (int\
    \ t = 0; t <= 3; ++t) {\n        auto x = valid_sum_split_tree(a, t);\n      \
    \  assert(bool(x) == split(a, t, 0, n, true));\n        if (x) {\n          std::set<II>\
    \ blocks{{0, n}};\n          for (auto [l, m, r] : *x) {\n            assert(blocks.erase({l,\
    \ r}) == 1 && l < m && m < r);\n            assert(m - l == 1 || std::accumulate(a.begin()\
    \ + l, a.begin() + m, 0) >= t);\n            assert(r - m == 1 || std::accumulate(a.begin()\
    \ + m, a.begin() + r, 0) >= t);\n            blocks.emplace(l, m);\n         \
    \   blocks.emplace(m, r);\n          }\n          assert(int(blocks.size()) ==\
    \ n);\n        }\n        ++checks;\n      }\n      auto ar = a;\n      for (int\
    \ &x : ar) {\n        --x;\n      }\n      L best = LLONG_MIN;\n      bool valid\
    \ = false;\n      for (int m = 0; m < 1 << (n - 1); ++m) {\n        best = std::max(best,\
    \ score(ar, m));\n        valid |= xorcut(a, m);\n      }\n      assert(alternating_segment_restarts(ar)\
    \ == best);\n      ++checks;\n      std::vector<std::uint32_t> ua(a.begin(), a.end());\n\
    \      auto xp = equal_xor_block_partition(ua);\n      assert(bool(xp) == valid);\n\
    \      if (xp) {\n        int mask = 0;\n        for (int r : *xp) {\n       \
    \   if (r < n) {\n            mask |= 1 << (r - 1);\n          }\n        }\n\
    \        assert(xorcut(a, mask));\n      }\n      ++checks;\n      auto ab = monotone_right_absorption(a);\n\
    \      assert(ab.value == absorb(a));\n      L v = a[ab.right - 1];\n      for\
    \ (int i = ab.right - 2; i >= ab.left; --i) {\n        assert(a[i] <= v);\n  \
    \      v += a[i];\n      }\n      assert(ab.value == v);\n      ++checks;\n  \
    \    for (int t = 0; t <= 2; ++t) {\n        auto ix = average_barrier_deletions(a,\
    \ t);\n        int bestdel = n;\n        for (int m = 0; m < 1 << n; ++m) {\n\
    \          if (avg_ok(a, t, m)) {\n            bestdel = std::min(bestdel, std::popcount(unsigned(m)));\n\
    \          }\n        }\n        int mask = 0;\n        for (auto i : ix) {\n\
    \          mask |= 1 << i;\n        }\n        assert(avg_ok(a, t, mask) && int(ix.size())\
    \ == bestdel);\n        ++checks;\n      }\n    }\n  }\n  // Independent minimum\
    \ length table by emitting the filter on every short source.\n  std::map<V, int>\
    \ first;\n  for (int n = 0; n <= 8; ++n) {\n    for (auto a : words(n, 3)) {\n\
    \      V y;\n      for (int i = 0; i < n; ++i) {\n        if (!i || a[i] >= a[i\
    \ - 1]) {\n          y.push_back(a[i]);\n        }\n      }\n      first.emplace(y,\
    \ n);\n    }\n  }\n  for (auto [y, n] : first) {\n    auto a = nondecreasing_edge_filter_preimage(y);\n\
    \    V seen;\n    for (int i = 0; i < int(a.size()); ++i) {\n      if (i == 0\
    \ || a[i] >= a[i - 1]) {\n        seen.push_back(a[i]);\n      }\n    }\n    assert(seen\
    \ == y && int(a.size()) == n);\n    ++checks;\n  }\n  for (int i = 0; i < 500;\
    \ ++i) {\n    std::vector<II> a;\n    for (int j = 0; j < 4; ++j) {\n      a.emplace_back(int(rng()\
    \ % 6), int(rng() % 5));\n    }\n    int rad = rng() % 3, d = 1 + rng() % 3;\n\
    \    auto x = ordered_radius_attack_plan(a, rad, d);\n    assert(x.attacks ==\
    \ cast(a, rad, d));\n    for (auto [pt, hp] : a) {\n      L dam = 0;\n      for\
    \ (auto [c, b] : x.batches) {\n        if (std::llabs(c - pt) <= rad) {\n    \
    \      dam += b * d;\n        }\n      }\n      assert(dam >= hp);\n    }\n  \
    \  ++checks;\n    a.clear();\n    for (int j = 0; j < 6; ++j) {\n      int t =\
    \ rng() % 8;\n      a.emplace_back(t, int(rng() % (t + 2)));\n    }\n    auto\
    \ s = consecutive_spell_demands(a);\n    assert(s.mana == spell(a));\n    ++checks;\n\
    \  }\n  const std::vector<int> huge{INT_MAX, INT_MAX};\n  assert(minimum_uncovered_carpet_weight(huge,\
    \ 0, 1) == 2LL * INT_MAX);\n  assert(ordered_radius_attack_plan({{INT_MAX, INT_MAX}},\
    \ INT_MAX, 1).batches[0].first ==\n         2LL * INT_MAX);\n  assert(daily_snow_melt({INT_MAX,\
    \ INT_MAX}, {0, INT_MAX}) == LV({0, 2LL * INT_MAX}));\n  std::cout << checks <<\
    \ \" range edit 03 oracle comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/OrderedRadiusAttackPlan.hpp
  - daily/algorithm/RoundedSleepSchedule.hpp
  - daily/algorithm/ConsecutiveSpellDemands.hpp
  - daily/algorithm/BoundedCarpetCoverage.hpp
  - daily/algorithm/ValidSumSplitTree.hpp
  - daily/algorithm/AlternatingSegmentRestarts.hpp
  - daily/algorithm/EqualXorBlockPartition.hpp
  - daily/algorithm/CapacityExpandingMerge.hpp
  - daily/algorithm/MonotoneRightAbsorption.hpp
  - daily/algorithm/UnitEditProgression.hpp
  - daily/algorithm/DailySnowMelt.hpp
  - daily/algorithm/NondecreasingEdgeFilterPreimage.hpp
  - daily/algorithm/AverageBarrierDeletions.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_03.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_03.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_03.cpp
- /library/tests/sequence_transforms/range2_03.cpp.html
title: tests/sequence_transforms/range2_03.cpp
---
