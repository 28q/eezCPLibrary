---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentSumLuckyLabels.hpp
    title: "\u96A3\u63A5\u548C\u3092\u56FA\u5B9A\u3057\u3066\u597D\u304D\u306A\u5024\
      \u3068\u4E00\u81F4\u3059\u308B\u4F4D\u7F6E\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/BlankGapStampWidth.hpp
    title: "\u969C\u5BB3\u306B\u89E6\u308C\u306A\u3044\u5171\u901A\u5E45\u30B9\u30BF\
      \u30F3\u30D7\u3067\u7A7A\u767D\u3092\u57CB\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BundleRatioOfferBlocks.hpp
    title: "\u5404\u70B9\u306E\u500D\u6570\u30FB\u7D04\u6570\u6761\u4EF6\u306B\u5171\
      \u901A\u89E3\u304C\u3042\u308B\u6700\u5C11\u533A\u9593\u3078\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CircularNeighborFeedCover.hpp
    title: "\u5186\u74B0\u3067\u81EA\u5DF1\u3068\u6B21\u70B9\u306B\u914D\u308B\u8CFC\
      \u5165\u3067\u5168\u70B9\u3092\u6700\u5B89\u88AB\u8986"
  - icon: ':warning:'
    path: daily/algorithm/CompressedAccelerationPeak.hpp
    title: "\u7B49\u52A0\u901F\u5EA6\u306E\u533A\u9593\u5217\u304B\u3089\u4E8C\u91CD\
      \u7D2F\u7A4D\u548C\u306E\u6700\u9AD8\u4F4D\u7F6E\u3092\u8A08\u7B97"
  - icon: ':warning:'
    path: daily/algorithm/MandatoryCooldownWorkdays.hpp
    title: "\u4F11\u307F\u65E5\u6570\u3092\u5B88\u308B\u5168\u52E4\u52D9\u4E88\u5B9A\
      \u306B\u5171\u901A\u3059\u308B\u52E4\u52D9\u65E5"
  - icon: ':warning:'
    path: daily/algorithm/ParallelNeighborThresholdErasure.hpp
    title: "\u4E21\u96A3\u306E\u5024\u306E\u5408\u8A08\u304C\u8010\u91CF\u3092\u8D85\
      \u3048\u308B\u70B9\u3092\u540C\u6642\u6D88\u53BB"
  - icon: ':warning:'
    path: daily/algorithm/RampedAdditionMexTimeline.hpp
    title: "\u4F4D\u7F6E\u5225\u306E\u7B49\u5DEE\u52A0\u7B97\u3092\u4E00\u6589\u306B\
      \u7E70\u308A\u8FD4\u3057\u305F\u5404\u56DE\u306EMEX"
  - icon: ':warning:'
    path: daily/algorithm/RankWeightedRetention.hpp
    title: "\u9806\u5E8F\u3092\u4FDD\u3063\u3066K\u500B\u3092\u6B8B\u3057\u63A1\u7528\
      \u9806\u306E\u91CD\u307F\u3067\u5F97\u70B9\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/RepeatingThresholdPackages.hpp
    title: "\u5186\u74B0\u3092\u9806\u306B\u6D88\u8CBB\u3059\u308B\u5B9A\u91CF\u7BB1\
      \u8A70\u3081\u306E\u7B2CK\u7BB1"
  - icon: ':warning:'
    path: daily/algorithm/RewardedRunResetSequence.hpp
    title: "\u70B9\u3054\u3068\u306E\u63A1\u7528\u5F97\u70B9\u3068\u9023\u7D9A\u9577\
      \u306E\u30DC\u30FC\u30CA\u30B9\u3067\u7DCF\u5F97\u70B9\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SkipSetAddStream.hpp
    title: "\u4EE3\u5165\u3068\u52A0\u7B97\u306E\u547D\u4EE4\u5217\u304B\u3089\u306E\
      \u7701\u7565\u3067\u6700\u7D42\u5024\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/StableSortTailQueue.hpp
    title: "\u672A\u6574\u5217\u306E\u672B\u5C3E\u3092\u307E\u3068\u3081\u3066\u5B89\
      \u5B9A\u6574\u5217\u3067\u304D\u308B\u5F85\u3061\u884C\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ParallelNeighborThresholdErasure.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelNeighborThresholdErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelNeighborThresholdErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdErasureRounds\
    \ {\n  std::vector<std::vector<int>> rounds;\n  std::vector<int> survivors;\n\
    };\ninline ThresholdErasureRounds parallel_neighbor_threshold_erasure(const std::vector<int>\
    \ &a,\n                                                                  const\
    \ std::vector<int> &tol) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != tol.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::vector<int> l(n), r(n), cand(n);\n\
    \  std::vector<bool> alive(n, true);\n  std::vector<int> seen(n, -1);\n  for (int\
    \ i = 0; i < n; ++i) {\n    if (a[i] < 0 || tol[i] < 0) {\n      throw std::invalid_argument(\"\
    negative weight\");\n    }\n    l[i] = i - 1;\n    r[i] = i + 1;\n    cand[i]\
    \ = i;\n  }\n  ThresholdErasureRounds out;\n  while (!cand.empty()) {\n    std::vector<int>\
    \ gone, next;\n    for (int i : cand) {\n      auto w = (l[i] >= 0 ? std::int64_t(a[l[i]])\
    \ : 0) + (r[i] < n ? std::int64_t(a[r[i]]) : 0);\n      if (w > tol[i]) {\n  \
    \      gone.push_back(i);\n      }\n    }\n    if (gone.empty()) {\n      break;\n\
    \    }\n    for (int i : gone) {\n      alive[i] = false;\n    }\n    int round\
    \ = static_cast<int>(out.rounds.size());\n    for (int i : gone) {\n      for\
    \ (int j : {l[i], r[i]}) {\n        if (j >= 0 && j < n && alive[j] && seen[j]\
    \ != round) {\n          seen[j] = round;\n          next.push_back(j);\n    \
    \    }\n      }\n      if (l[i] >= 0) {\n        r[l[i]] = r[i];\n      }\n  \
    \    if (r[i] < n) {\n        l[r[i]] = l[i];\n      }\n    }\n    out.rounds.push_back(std::move(gone));\n\
    \    cand.swap(next);\n  }\n  for (int i = 0; i < n; ++i) {\n    if (alive[i])\
    \ {\n      out.survivors.push_back(i);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/MandatoryCooldownWorkdays.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryCooldownWorkdays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryCooldownWorkdays.hpp.html\n\
    #line 8 \"daily/algorithm/MandatoryCooldownWorkdays.hpp\"\n#include <optional>\n\
    #line 11 \"daily/algorithm/MandatoryCooldownWorkdays.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> mandatory_cooldown_workdays(const\
    \ std::vector<bool> &a,\n                                                    \
    \               int k, int cooldown) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0 || cooldown < 0) {\n    throw std::invalid_argument(\"negative schedule parameter\"\
    );\n  }\n  int n = static_cast<int>(a.size());\n  if (k > n) {\n    return std::nullopt;\n\
    \  }\n  std::vector<int> early, late, out;\n  for (std::int64_t i = 0; i < n &&\
    \ static_cast<int>(early.size()) < k; ++i) {\n    if (a[i]) {\n      early.push_back(static_cast<int>(i));\n\
    \      i += cooldown;\n    }\n  }\n  if (static_cast<int>(early.size()) < k) {\n\
    \    return std::nullopt;\n  }\n  for (std::int64_t i = n - 1; i >= 0 && static_cast<int>(late.size())\
    \ < k; --i) {\n    if (a[i]) {\n      late.push_back(static_cast<int>(i));\n \
    \     i -= cooldown;\n    }\n  }\n  for (int i = 0; i < k; ++i) {\n    if (early[i]\
    \ == late[k - 1 - i]) {\n      out.push_back(early[i]);\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BlankGapStampWidth.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlankGapStampWidth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BlankGapStampWidth.hpp.html\n\
    #line 10 \"daily/algorithm/BlankGapStampWidth.hpp\"\n\nnamespace eez::daily {\n\
    struct GapStampPlan {\n  int width, stamps;\n};\ninline GapStampPlan blank_gap_stamp_width(int\
    \ n, const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative length\");\n  }\n  auto sorted\
    \ = a;\n  for (int x : sorted) {\n    if (x < 0 || x >= n) {\n      throw std::invalid_argument(\"\
    blocked point outside line\");\n    }\n  }\n  std::sort(sorted.begin(), sorted.end());\n\
    \  sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());\n  std::vector<int>\
    \ gaps;\n  int start = 0;\n  for (int b : sorted) {\n    if (start < b) {\n  \
    \    gaps.push_back(b - start);\n    }\n    start = b + 1;\n  }\n  if (start <\
    \ n) {\n    gaps.push_back(n - start);\n  }\n  if (gaps.empty()) {\n    return\
    \ {0, 0};\n  }\n  int w = *std::min_element(gaps.begin(), gaps.end()), count =\
    \ 0;\n  for (int len : gaps) {\n    count += 1 + (len - 1) / w;\n  }\n  return\
    \ {w, count};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SkipSetAddStream.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkipSetAddStream.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SkipSetAddStream.hpp.html\n\
    #line 8 \"daily/algorithm/SkipSetAddStream.hpp\"\n#include <queue>\n#line 11 \"\
    daily/algorithm/SkipSetAddStream.hpp\"\n\nnamespace eez::daily {\nstruct SetOrAddStep\
    \ {\n  bool assignment;\n  int value;\n};\ninline std::int64_t skip_set_add_stream(const\
    \ std::vector<SetOrAddStep> &a, int k,\n                                     \
    \   int initial = 0) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative budget\");\n  }\n  std::priority_queue<int>\
    \ dropped;\n  std::int64_t tail = 0, best = std::numeric_limits<std::int64_t>::min();\n\
    \  for (int i = static_cast<int>(a.size()) - 1; i >= -1; --i) {\n    bool set\
    \ = (i < 0 || a[i].assignment);\n    int x = i < 0 ? initial : a[i].value;\n \
    \   if (set) {\n      best = std::max(best, tail + x);\n      if (i < 0 || k ==\
    \ 0) {\n        break;\n      }\n      --k;\n    } else if (x < 0) {\n      dropped.push(x);\n\
    \    } else {\n      tail += x;\n    }\n    while (static_cast<int>(dropped.size())\
    \ > k) {\n      tail += dropped.top();\n      dropped.pop();\n    }\n  }\n  return\
    \ best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CircularNeighborFeedCover.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularNeighborFeedCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularNeighborFeedCover.hpp.html\n\
    #line 5 \"daily/algorithm/CircularNeighborFeedCover.hpp\"\n#include <array>\n\
    #line 11 \"daily/algorithm/CircularNeighborFeedCover.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CircularFeedPlan {\n  std::int64_t cost;\n  std::vector<int> buys;\n\
    };\ninline CircularFeedPlan circular_neighbor_feed_cover(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative price\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return {0, {}};\n  }\n  constexpr auto\
    \ inf = std::numeric_limits<std::int64_t>::max();\n  int n = static_cast<int>(a.size());\n\
    \  CircularFeedPlan out{inf, {}};\n  for (int first = 0; first <= 1; ++first)\
    \ {\n    std::array<std::int64_t, 2> d{inf, inf};\n    d[first] = first ? a[0]\
    \ : 0;\n    std::vector<std::array<int, 2>> par(n);\n    for (int i = 1; i < n;\
    \ ++i) {\n      int cheap = d[0] <= d[1] ? 0 : 1;\n      par[i] = {1, cheap};\n\
    \      d = {d[1], d[cheap] + a[i]};\n    }\n    int end = !first || d[1] < d[0]\
    \ ? 1 : 0;\n    if (d[end] >= out.cost) {\n      continue;\n    }\n    out.cost\
    \ = d[end];\n    out.buys.clear();\n    for (int i = n - 1; i >= 0; --i) {\n \
    \     if (end) {\n        out.buys.push_back(i);\n      }\n      if (i) {\n  \
    \      end = par[i][end];\n      }\n    }\n    std::reverse(out.buys.begin(),\
    \ out.buys.end());\n  }\n  return out;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/AdjacentSumLuckyLabels.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumLuckyLabels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumLuckyLabels.hpp.html\n\
    #line 8 \"daily/algorithm/AdjacentSumLuckyLabels.hpp\"\n#include <map>\n#line\
    \ 11 \"daily/algorithm/AdjacentSumLuckyLabels.hpp\"\n\nnamespace eez::daily {\n\
    struct LuckyAdjacentSumPlan {\n  int count;\n  std::vector<std::int64_t> values;\n\
    };\ninline LuckyAdjacentSumPlan adjacent_sum_lucky_labels(const std::vector<int>\
    \ &a,\n                                                      const std::vector<int>\
    \ &targets) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  auto t\
    \ = targets;\n  std::sort(t.begin(), t.end());\n  t.erase(std::unique(t.begin(),\
    \ t.end()), t.end());\n  std::map<std::int64_t, int> cnt;\n  std::int64_t offset\
    \ = 0, initial = 0;\n  int best = 0, n = static_cast<int>(a.size()) + 1;\n  for\
    \ (int i = 0; i < n; ++i) {\n    for (int v : t) {\n      auto x = (i % 2 ? offset\
    \ - v : v - offset);\n      int c = ++cnt[x];\n      if (c > best) {\n       \
    \ best = c;\n        initial = x;\n      }\n    }\n    if (i + 1 < n) {\n    \
    \  offset = a[i] - offset;\n    }\n  }\n  std::vector<std::int64_t> values(n);\n\
    \  values[0] = initial;\n  for (int i = 1; i < n; ++i) {\n    values[i] = a[i\
    \ - 1] - values[i - 1];\n  }\n  return {best, values};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/RepeatingThresholdPackages.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingThresholdPackages.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingThresholdPackages.hpp.html\n\
    #line 10 \"daily/algorithm/RepeatingThresholdPackages.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ThresholdPackage {\n  int start;\n  std::uint64_t count;\n};\nclass\
    \ RepeatingThresholdPackages {\n  std::vector<ThresholdPackage> walk_;\n  std::size_t\
    \ loop_;\n\npublic:\n  RepeatingThresholdPackages(const std::vector<int> &a, std::uint64_t\
    \ target) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (a.empty() || target == 0) {\n      throw std::invalid_argument(\"positive target\
    \ and nonempty ring required\");\n    }\n    int n = static_cast<int>(a.size());\n\
    \    std::uint64_t sum = 0;\n    for (int w : a) {\n      if (w <= 0) {\n    \
    \    throw std::invalid_argument(\"nonpositive item\");\n      }\n      sum +=\
    \ w;\n    }\n    auto laps = (target - 1) / sum, rem = target - laps * sum;\n\
    \    std::uint64_t cur = 0;\n    int right = 0;\n    std::vector<int> next(n),\
    \ seen(n, -1);\n    std::vector<std::uint64_t> count(n);\n    for (int i = 0;\
    \ i < n; ++i) {\n      while (cur < rem) {\n        cur += a[right % n];\n   \
    \     ++right;\n      }\n      next[i] = right % n;\n      count[i] = laps * static_cast<unsigned>(n)\
    \ + static_cast<unsigned>(right - i);\n      cur -= a[i];\n    }\n    int p =\
    \ 0;\n    while (seen[p] < 0) {\n      seen[p] = static_cast<int>(walk_.size());\n\
    \      walk_.push_back({p, count[p]});\n      p = next[p];\n    }\n    loop_ =\
    \ static_cast<std::size_t>(seen[p]);\n  }\n  ThresholdPackage at(std::uint64_t\
    \ k) const {\n    if (!k) {\n      throw std::invalid_argument(\"box numbers start\
    \ at one\");\n    }\n    --k;\n    if (k >= walk_.size()) {\n      k = loop_ +\
    \ (k - loop_) % (walk_.size() - loop_);\n    }\n    return walk_[static_cast<std::size_t>(k)];\n\
    \  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RewardedRunResetSequence.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewardedRunResetSequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RewardedRunResetSequence.hpp.html\n\
    #line 10 \"daily/algorithm/RewardedRunResetSequence.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::int64_t rewarded_run_reset_sequence(const std::vector<int> &a,\n\
    \                                                const std::vector<int> &bonus)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<std::int64_t> d(n + 1);\n  for (int\
    \ i = 0; i < n; ++i) {\n    auto reset = *std::max_element(d.begin(), d.begin()\
    \ + i + 1);\n    for (int j = i + 1; j >= 1; --j) {\n      d[j] = d[j - 1] + a[i]\
    \ + (static_cast<std::size_t>(j) <= bonus.size() ? bonus[j - 1] : 0);\n    }\n\
    \    d[0] = reset;\n  }\n  return *std::max_element(d.begin(), d.end());\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/RankWeightedRetention.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankWeightedRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankWeightedRetention.hpp.html\n\
    #line 11 \"daily/algorithm/RankWeightedRetention.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::int64_t> rank_weighted_retention(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative quota\");\n  }\n  if (static_cast<std::size_t>(k)\
    \ > a.size()) {\n    return std::nullopt;\n  }\n  std::vector<std::int64_t> d(k\
    \ + 1);\n  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    for (int\
    \ j = std::min(k, i + 1); j >= 1; --j) {\n      auto x = d[j - 1], y = std::int64_t(j)\
    \ * a[i];\n      if ((y > 0 && x > std::numeric_limits<std::int64_t>::max() -\
    \ y) ||\n          (y < 0 && x < std::numeric_limits<std::int64_t>::min() - y))\
    \ {\n        throw std::overflow_error(\"score too large\");\n      }\n      auto\
    \ val = x + y;\n      if (j == i + 1 || val > d[j]) {\n        d[j] = val;\n \
    \     }\n    }\n  }\n  return d[k];\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/RampedAdditionMexTimeline.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RampedAdditionMexTimeline.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RampedAdditionMexTimeline.hpp.html\n\
    #line 10 \"daily/algorithm/RampedAdditionMexTimeline.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> ramped_addition_mex_timeline(const std::vector<int>\
    \ &a, int rounds) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (rounds\
    \ < 0) {\n    throw std::invalid_argument(\"negative rounds\");\n  }\n  if (rounds\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too\
    \ many rounds\");\n  }\n  int n = static_cast<int>(a.size());\n  std::vector<std::vector<int>>\
    \ seen(rounds + 1);\n  for (int i = 1; i <= n; ++i) {\n    auto x = std::int64_t(a[i\
    \ - 1]);\n    auto l = std::max<std::int64_t>(1, x < 0 ? (-x + i - 1) / i : 1);\n\
    \    for (auto j = l; j <= rounds && x + j * i < n; ++j) {\n      seen[j].push_back(static_cast<int>(x\
    \ + j * i));\n    }\n  }\n  std::vector<int> last(n, -1), out;\n  for (int j =\
    \ 1; j <= rounds; ++j) {\n    for (int v : seen[j]) {\n      last[v] = j;\n  \
    \  }\n    int m = 0;\n    while (m < n && last[m] == j) {\n      ++m;\n    }\n\
    \    out.push_back(m);\n  }\n  return out;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/CompressedAccelerationPeak.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompressedAccelerationPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CompressedAccelerationPeak.hpp.html\n\
    #line 10 \"daily/algorithm/CompressedAccelerationPeak.hpp\"\n#include <utility>\n\
    #line 12 \"daily/algorithm/CompressedAccelerationPeak.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AccelerationPeak {\n  std::int64_t position;\n  int step;\n};\ninline\
    \ std::optional<AccelerationPeak>\ncompressed_acceleration_peak(const std::vector<std::pair<int,\
    \ int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::int64_t\
    \ v = 0, p = 0;\n  int time = 0;\n  std::optional<AccelerationPeak> best;\n  for\
    \ (auto [acc, len] : a) {\n    if (acc < -4 || acc > 4 || len < 0 || len > 1000000000\
    \ - time) {\n      throw std::invalid_argument(\"run beyond safe acceleration\
    \ bounds\");\n    }\n    if (!len) {\n      continue;\n    }\n    auto value =\
    \ [&](std::int64_t t) { return p + v * t + acc * (t * (t + 1) / 2); };\n    auto\
    \ consider = [&](std::int64_t t) {\n      if (t < 1 || t > len) {\n        return;\n\
    \      }\n      auto z = value(t);\n      int step = time + static_cast<int>(t);\n\
    \      if (!best || z > best->position || (z == best->position && step < best->step))\
    \ {\n        best = AccelerationPeak{z, step};\n      }\n    };\n    consider(1);\n\
    \    consider(len);\n    if (acc < 0 && v >= 0) {\n      auto t = v / (-acc);\n\
    \      consider(t);\n      consider(t - 1);\n      consider(t + 1);\n    }\n \
    \   p = value(len);\n    v += std::int64_t(acc) * len;\n    time += len;\n  }\n\
    \  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BundleRatioOfferBlocks.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BundleRatioOfferBlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BundleRatioOfferBlocks.hpp.html\n\
    #line 8 \"daily/algorithm/BundleRatioOfferBlocks.hpp\"\n#include <numeric>\n#line\
    \ 12 \"daily/algorithm/BundleRatioOfferBlocks.hpp\"\n\nnamespace eez::daily {\n\
    struct BundleRatioBlock {\n  int end;\n  std::int64_t common;\n};\ninline std::vector<BundleRatioBlock>\n\
    bundle_ratio_offer_blocks(const std::vector<std::pair<int, int>> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  std::vector<BundleRatioBlock>\
    \ out;\n  std::int64_t lcm = 1, g = 0;\n  for (int i = 0; i < static_cast<int>(a.size());\
    \ ++i) {\n    auto [u, v] = a[i];\n    if (u <= 0 || v <= 0) {\n      throw std::invalid_argument(\"\
    positive offers required\");\n    }\n    auto product = std::int64_t(u) * v, ng\
    \ = std::gcd(g, product),\n         factor = v / std::gcd(lcm, std::int64_t(v));\n\
    \    if (lcm > ng / factor || ng % (lcm * factor) != 0) {\n      out.push_back({i,\
    \ lcm});\n      lcm = v;\n      g = product;\n    } else {\n      lcm *= factor;\n\
    \      g = ng;\n    }\n  }\n  if (!a.empty()) {\n    out.push_back({static_cast<int>(a.size()),\
    \ lcm});\n  }\n  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StableSortTailQueue.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StableSortTailQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StableSortTailQueue.hpp.html\n\
    #line 7 \"daily/algorithm/StableSortTailQueue.hpp\"\n#include <deque>\n#include\
    \ <functional>\n#line 15 \"daily/algorithm/StableSortTailQueue.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct StableQueueItem {\n  int value, added;\n};\nclass StableSortTailQueue\
    \ {\n  using P = std::pair<int, int>;\n  std::priority_queue<P, std::vector<P>,\
    \ std::greater<P>> sorted_;\n  std::deque<P> fresh_;\n  int serial_ = 0;\n\npublic:\n\
    \  void push(int x) {\n    if (serial_ >= std::numeric_limits<int>::max() / 2)\
    \ {\n      throw std::length_error(\"too many insertions\");\n    }\n    fresh_.emplace_back(x,\
    \ serial_++);\n  }\n  void sort_all() {\n    for (auto p : fresh_) {\n      sorted_.push(p);\n\
    \    }\n    fresh_.clear();\n  }\n  std::optional<StableQueueItem> pop() {\n \
    \   P p;\n    if (!sorted_.empty()) {\n      p = sorted_.top();\n      sorted_.pop();\n\
    \    } else if (!fresh_.empty()) {\n      p = fresh_.front();\n      fresh_.pop_front();\n\
    \    } else {\n      return std::nullopt;\n    }\n    return StableQueueItem{p.first,\
    \ p.second};\n  }\n};\n} // namespace eez::daily\n#line 14 \"tests/sequence_transforms/range2_07.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <random>\n#include <set>\n#line 21 \"tests/sequence_transforms/range2_07.cpp\"\
    \nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using II = std::pair<int, int>;\nstatic bool work(const std::vector<bool> &a,\
    \ int m, int k, int rest) {\n  if (std::popcount((unsigned)m) != k) {\n    return\
    \ false;\n  }\n  int prev = -100;\n  for (int i = 0; i < (int)a.size(); ++i) {\n\
    \    if (m >> i & 1) {\n      if (i - prev <= rest || !a[i]) {\n        return\
    \ false;\n      }\n      prev = i;\n    }\n  }\n  return true;\n}\nstatic int\
    \ beststamp(int n, int bad) {\n  int all = (1 << n) - 1, ans = 1000;\n  for (int\
    \ k = 1; k <= n; ++k) {\n    V dist(1 << n, 1000);\n    dist[bad] = 0;\n    for\
    \ (int m = 0; m <= all; ++m) {\n      if (dist[m] < 1000) {\n        for (int\
    \ j = 0; j + k <= n; ++j) {\n          int stamp = ((1 << k) - 1) << j;\n    \
    \      if (!(bad & stamp)) {\n            dist[m | stamp] = std::min(dist[m |\
    \ stamp], dist[m] + 1);\n          }\n        }\n      }\n    }\n    ans = std::min(ans,\
    \ dist[all]);\n  }\n  return n ? ans : 0;\n}\nstatic int bundles(const std::vector<II>\
    \ &a, int mask) {\n  int l = 0, c = 0, n = (int)a.size();\n  for (int r = 1; r\
    \ <= n; ++r) {\n    if (r == n || (mask >> (r - 1) & 1)) {\n      bool ok = false;\n\
    \      for (int x = 1; x <= 36; ++x) {\n        bool pass = true;\n        for\
    \ (int i = l; i < r; ++i) {\n          pass &= x % a[i].second == 0 && a[i].first\
    \ * a[i].second % x == 0;\n        }\n        ok |= pass;\n      }\n      if (!ok)\
    \ {\n        return INT_MAX;\n      }\n      l = r;\n      ++c;\n    }\n  }\n\
    \  return c;\n}\nint main() {\n  std::mt19937 g(270007);\n  int tests = 0;\n \
    \ for (int n = 0; n <= 7; ++n) {\n    for (int bad = 0; bad < (1 << n); ++bad)\
    \ {\n      V b;\n      for (int i = 0; i < n; ++i) {\n        if (bad >> i & 1)\
    \ {\n          b.push_back(i);\n        }\n      }\n      auto s = blank_gap_stamp_width(n,\
    \ b);\n      assert(s.stamps == beststamp(n, bad));\n      ++tests;\n    }\n \
    \   for (int rep = 0; rep < 140; ++rep) {\n      V a(n), b(n);\n      for (int\
    \ i = 0; i < n; ++i) {\n        a[i] = g() % 6;\n        b[i] = g() % 12;\n  \
    \    }\n      auto erosion = parallel_neighbor_threshold_erasure(a, b);\n    \
    \  V live(n);\n      std::iota(live.begin(), live.end(), 0);\n      std::vector<V>\
    \ trace;\n      while (true) {\n        V keep, drop;\n        for (int j = 0;\
    \ j < (int)live.size(); ++j) {\n          int i = live[j],\n              total\
    \ = (j ? a[live[j - 1]] : 0) + (j + 1 < (int)live.size() ? a[live[j + 1]] : 0);\n\
    \          (total > b[i] ? drop : keep).push_back(i);\n        }\n        if (drop.empty())\
    \ {\n          break;\n        }\n        trace.push_back(drop);\n        live\
    \ = keep;\n      }\n      for (auto &layer : erosion.rounds) {\n        std::sort(layer.begin(),\
    \ layer.end());\n      }\n      assert(erosion.rounds == trace && erosion.survivors\
    \ == live);\n      ++tests;\n      std::vector<bool> open(n);\n      for (int\
    \ i = 0; i < n; ++i) {\n        open[i] = g() & 1;\n      }\n      int k = g()\
    \ % (n + 2), c = g() % 5, mask = (1 << n) - 1;\n      bool any = false;\n    \
    \  for (int m = 0; m < 1 << n; ++m) {\n        if (work(open, m, k, c)) {\n  \
    \        mask &= m;\n          any = true;\n        }\n      }\n      auto fixed\
    \ = mandatory_cooldown_workdays(open, k, c);\n      assert(bool(fixed) == any);\n\
    \      if (fixed) {\n        V v;\n        for (int i = 0; i < n; ++i) {\n   \
    \       if (mask >> i & 1) {\n            v.push_back(i);\n          }\n     \
    \   }\n        assert(*fixed == v);\n      }\n      ++tests;\n      auto feed\
    \ = circular_neighbor_feed_cover(a);\n      int best = INT_MAX, actual = 0, f\
    \ = 0;\n      for (int m = 0; m < 1 << n; ++m) {\n        bool ok = true;\n  \
    \      int cost = 0;\n        for (int i = 0; i < n; ++i) {\n          ok &= (m\
    \ >> i & 1) || (m >> ((i + n - 1) % n) & 1);\n          if (m >> i & 1) {\n  \
    \          cost += a[i];\n          }\n        }\n        if (ok) {\n        \
    \  best = std::min(best, cost);\n        }\n      }\n      for (int i : feed.buys)\
    \ {\n        actual += a[i];\n        f |= 1 << i;\n      }\n      for (int i\
    \ = 0; i < n; ++i) {\n        assert((f >> i & 1) || (f >> ((i + n - 1) % n) &\
    \ 1));\n      }\n      assert(feed.cost == best && actual == best);\n      ++tests;\n\
    \      V bonus = b;\n      for (auto &x : a) {\n        x -= 3;\n      }\n   \
    \   for (auto &x : bonus) {\n        x -= 6;\n      }\n      int rank = g() %\
    \ (n + 2), profit = INT_MIN, schedule = INT_MIN;\n      for (int m = 0; m < 1\
    \ << n; ++m) {\n        int val = 0, streak = 0, items = 0, ret = 0;\n       \
    \ for (int i = 0; i < n; ++i) {\n          if (m >> i & 1) {\n            val\
    \ += a[i] + bonus[streak++];\n            ret += a[i] * (++items);\n         \
    \ } else {\n            streak = 0;\n          }\n        }\n        if (items\
    \ == rank) {\n          profit = std::max(profit, ret);\n        }\n        schedule\
    \ = std::max(schedule, val);\n      }\n      auto rr = rank_weighted_retention(a,\
    \ rank);\n      assert(bool(rr) == (rank <= n) && (!rr || *rr == profit));\n \
    \     ++tests;\n      assert(rewarded_run_reset_sequence(a, bonus) == schedule);\n\
    \      ++tests;\n      std::vector<SetOrAddStep> stream;\n      for (int x : a)\
    \ {\n        stream.push_back({bool(g() & 1), x});\n      }\n      int init =\
    \ (int)(g() % 11) - 5, limit = g() % (n + 2);\n      best = INT_MIN;\n      for\
    \ (int m = 0; m < 1 << n; ++m) {\n        if (std::popcount((unsigned)m) <= limit)\
    \ {\n          int v = init;\n          for (int i = 0; i < n; ++i) {\n      \
    \      if (!(m >> i & 1)) {\n              auto op = stream[i];\n            \
    \  v = op.assignment ? op.value : v + op.value;\n            }\n          }\n\
    \          best = std::max(best, v);\n        }\n      }\n      assert(skip_set_add_stream(stream,\
    \ limit, init) == best);\n      ++tests;\n      V tar;\n      for (int i = 0;\
    \ i < n; ++i) {\n        tar.push_back((int)(g() % 9) - 4);\n      }\n      auto\
    \ lucky = adjacent_sum_lucky_labels(a, tar);\n      best = 0;\n      for (int\
    \ seed = -35; seed <= 35; ++seed) {\n        int w = 0, x = seed;\n        for\
    \ (int j = 0; j <= n; ++j) {\n          w += std::find(tar.begin(), tar.end(),\
    \ x) != tar.end();\n          if (j < n) {\n            x = a[j] - x;\n      \
    \    }\n        }\n        best = std::max(best, w);\n      }\n      int score\
    \ = 0;\n      for (int i = 0; i <= n; ++i) {\n        score += std::find(tar.begin(),\
    \ tar.end(), lucky.values[i]) != tar.end();\n        if (i < n) {\n          assert(lucky.values[i]\
    \ + lucky.values[i + 1] == a[i]);\n        }\n      }\n      assert(score == best\
    \ && lucky.count == best);\n      ++tests;\n      int rounds = g() % 17;\n   \
    \   V before = a, brute;\n      for (int j = 1; j <= rounds; ++j) {\n        for\
    \ (int i = 0; i < n; ++i) {\n          before[i] += i + 1;\n        }\n      \
    \  int mex = 0;\n        while (std::find(before.begin(), before.end(), mex) !=\
    \ before.end()) {\n          ++mex;\n        }\n        brute.push_back(mex);\n\
    \      }\n      assert(ramped_addition_mex_timeline(a, rounds) == brute);\n  \
    \    ++tests;\n      std::vector<II> runs, offers;\n      int v = 0, p = 0, time\
    \ = 0;\n      std::optional<AccelerationPeak> peak;\n      for (int i = 0; i <\
    \ n; ++i) {\n        int acc = (int)(g() % 9) - 4, len = g() % 8;\n        runs.emplace_back(acc,\
    \ len);\n        for (int j = 0; j < len; ++j) {\n          v += acc;\n      \
    \    p += v;\n          ++time;\n          if (!peak || p > peak->position) {\n\
    \            peak = AccelerationPeak{p, time};\n          }\n        }\n     \
    \   offers.emplace_back(1 + g() % 6, 1 + g() % 6);\n      }\n      auto z = compressed_acceleration_peak(runs);\n\
    \      assert(bool(z) == bool(peak) &&\n             (!z || (z->position == peak->position\
    \ && z->step == peak->step)));\n      ++tests;\n      auto pack = bundle_ratio_offer_blocks(offers);\n\
    \      best = INT_MAX;\n      for (int m = 0; m < 1 << n; ++m) {\n        best\
    \ = std::min(best, bundles(offers, m));\n      }\n      assert((int)pack.size()\
    \ == best);\n      int from = 0;\n      for (auto seg : pack) {\n        assert(seg.end\
    \ > from && seg.end <= n);\n        for (int j = from; j < seg.end; ++j) {\n \
    \         auto [u, w] = offers[j];\n          assert(seg.common % w == 0 && u\
    \ * w % seg.common == 0);\n        }\n        from = seg.end;\n      }\n     \
    \ assert(from == n);\n      ++tests;\n      if (n) {\n        for (auto &x : a)\
    \ {\n          x = 1 + g() % 8;\n        }\n        int target = 1 + g() % 20;\n\
    \        RepeatingThresholdPackages ix(a, target);\n        int pos = 0;\n   \
    \     for (int j = 1; j <= 40; ++j) {\n          int st = pos, sum = 0, count\
    \ = 0;\n          while (sum < target) {\n            sum += a[pos];\n       \
    \     pos = (pos + 1) % n;\n            ++count;\n          }\n          auto\
    \ q = ix.at(j);\n          assert(q.start == st && q.count == (unsigned)count);\n\
    \          ++tests;\n        }\n      }\n    }\n  }\n  for (int r = 0; r < 150;\
    \ ++r) {\n    StableSortTailQueue q;\n    std::vector<II> src;\n    int serial\
    \ = 0;\n    for (int i = 0; i < 80; ++i) {\n      int k = g() % 3;\n      if (k\
    \ == 0) {\n        int v = g() % 6;\n        src.emplace_back(v, serial++);\n\
    \        q.push(v);\n      } else if (k == 1) {\n        std::stable_sort(src.begin(),\
    \ src.end(), [](II x, II y) { return x.first < y.first; });\n        q.sort_all();\n\
    \      } else {\n        auto item = q.pop();\n        assert(bool(item) == !src.empty());\n\
    \        if (item) {\n          assert(II(item->value, item->added) == src.front());\n\
    \          src.erase(src.begin());\n        }\n      }\n      ++tests;\n    }\n\
    \  }\n  // 11 official AtCoder sample 1 inputs, zero-based adapter where needed.\n\
    \  std::vector<bool> open;\n  for (char c : std::string(\"ooxxxoxxxoo\")) {\n\
    \    open.push_back(c == 'o');\n  }\n  assert(mandatory_cooldown_workdays(open,\
    \ 3, 2) == V({5}));\n  assert(blank_gap_stamp_width(5, {0, 2}).stamps == 3);\n\
    \  assert(skip_set_add_stream({{false, 4}, {false, -3}, {true, 2}, {false, 1},\
    \ {false, -3}}, 1) ==\n         3);\n  assert(circular_neighbor_feed_cover({2,\
    \ 5, 3, 2, 5}).cost == 7);\n  assert(adjacent_sum_lucky_labels({2, 3, 3, 4, -4,\
    \ -7, -4, -1}, {-1, 5}).count == 4);\n  RepeatingThresholdPackages boxes({3, 4,\
    \ 1}, 5);\n  assert(boxes.at(1).count == 2 && boxes.at(2).count == 3);\n  assert(rewarded_run_reset_sequence({2,\
    \ 7, 1, 8, 2, 8}, {0, 10, 1, 0, 5}) == 48);\n  assert(rank_weighted_retention({5,\
    \ 4, -1, 8}, 2) == 21);\n  assert(ramped_addition_mex_timeline({-1, -1, -6}, 3)\
    \ == V({2, 2, 0}));\n  assert(compressed_acceleration_peak({{-1, 2}, {2, 3}, {-3,\
    \ 2}})->position == 4);\n  assert(compressed_acceleration_peak({{-4, 12},\n  \
    \                                     {1, 29},\n                             \
    \          {2, 77},\n                                       {-1, 86},\n      \
    \                                 {0, 51},\n                                 \
    \      {3, 81},\n                                       {3, 17},\n           \
    \                            {-2, 31},\n                                     \
    \  {-4, 65},\n                                       {4, 23}})\n             ->position\
    \ == 53910);\n  assert(compressed_acceleration_peak({{4, 1000000000}})->position\
    \ == 2000000002000000000LL);\n  StableSortTailQueue queue;\n  for (int v : {4,\
    \ 3, 2, 1}) {\n    queue.push(v);\n  }\n  queue.sort_all();\n  assert(queue.pop()->value\
    \ == 1);\n  queue.push(0);\n  assert(queue.pop()->value == 2);\n  assert(RepeatingThresholdPackages({1},\
    \ UINT64_MAX).at(UINT64_MAX).count == UINT64_MAX);\n  std::cout << tests << \"\
    \ range edit 07 oracle comparisons passed; 11 official sample sets\\n\";\n}\n"
  code: "#include \"daily/algorithm/ParallelNeighborThresholdErasure.hpp\"\n#include\
    \ \"daily/algorithm/MandatoryCooldownWorkdays.hpp\"\n#include \"daily/algorithm/BlankGapStampWidth.hpp\"\
    \n#include \"daily/algorithm/SkipSetAddStream.hpp\"\n#include \"daily/algorithm/CircularNeighborFeedCover.hpp\"\
    \n#include \"daily/algorithm/AdjacentSumLuckyLabels.hpp\"\n#include \"daily/algorithm/RepeatingThresholdPackages.hpp\"\
    \n#include \"daily/algorithm/RewardedRunResetSequence.hpp\"\n#include \"daily/algorithm/RankWeightedRetention.hpp\"\
    \n#include \"daily/algorithm/RampedAdditionMexTimeline.hpp\"\n#include \"daily/algorithm/CompressedAccelerationPeak.hpp\"\
    \n#include \"daily/algorithm/BundleRatioOfferBlocks.hpp\"\n#include \"daily/algorithm/StableSortTailQueue.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <random>\n#include <set>\n#include <numeric>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nusing II = std::pair<int,\
    \ int>;\nstatic bool work(const std::vector<bool> &a, int m, int k, int rest)\
    \ {\n  if (std::popcount((unsigned)m) != k) {\n    return false;\n  }\n  int prev\
    \ = -100;\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (m >> i & 1) {\n\
    \      if (i - prev <= rest || !a[i]) {\n        return false;\n      }\n    \
    \  prev = i;\n    }\n  }\n  return true;\n}\nstatic int beststamp(int n, int bad)\
    \ {\n  int all = (1 << n) - 1, ans = 1000;\n  for (int k = 1; k <= n; ++k) {\n\
    \    V dist(1 << n, 1000);\n    dist[bad] = 0;\n    for (int m = 0; m <= all;\
    \ ++m) {\n      if (dist[m] < 1000) {\n        for (int j = 0; j + k <= n; ++j)\
    \ {\n          int stamp = ((1 << k) - 1) << j;\n          if (!(bad & stamp))\
    \ {\n            dist[m | stamp] = std::min(dist[m | stamp], dist[m] + 1);\n \
    \         }\n        }\n      }\n    }\n    ans = std::min(ans, dist[all]);\n\
    \  }\n  return n ? ans : 0;\n}\nstatic int bundles(const std::vector<II> &a, int\
    \ mask) {\n  int l = 0, c = 0, n = (int)a.size();\n  for (int r = 1; r <= n; ++r)\
    \ {\n    if (r == n || (mask >> (r - 1) & 1)) {\n      bool ok = false;\n    \
    \  for (int x = 1; x <= 36; ++x) {\n        bool pass = true;\n        for (int\
    \ i = l; i < r; ++i) {\n          pass &= x % a[i].second == 0 && a[i].first *\
    \ a[i].second % x == 0;\n        }\n        ok |= pass;\n      }\n      if (!ok)\
    \ {\n        return INT_MAX;\n      }\n      l = r;\n      ++c;\n    }\n  }\n\
    \  return c;\n}\nint main() {\n  std::mt19937 g(270007);\n  int tests = 0;\n \
    \ for (int n = 0; n <= 7; ++n) {\n    for (int bad = 0; bad < (1 << n); ++bad)\
    \ {\n      V b;\n      for (int i = 0; i < n; ++i) {\n        if (bad >> i & 1)\
    \ {\n          b.push_back(i);\n        }\n      }\n      auto s = blank_gap_stamp_width(n,\
    \ b);\n      assert(s.stamps == beststamp(n, bad));\n      ++tests;\n    }\n \
    \   for (int rep = 0; rep < 140; ++rep) {\n      V a(n), b(n);\n      for (int\
    \ i = 0; i < n; ++i) {\n        a[i] = g() % 6;\n        b[i] = g() % 12;\n  \
    \    }\n      auto erosion = parallel_neighbor_threshold_erasure(a, b);\n    \
    \  V live(n);\n      std::iota(live.begin(), live.end(), 0);\n      std::vector<V>\
    \ trace;\n      while (true) {\n        V keep, drop;\n        for (int j = 0;\
    \ j < (int)live.size(); ++j) {\n          int i = live[j],\n              total\
    \ = (j ? a[live[j - 1]] : 0) + (j + 1 < (int)live.size() ? a[live[j + 1]] : 0);\n\
    \          (total > b[i] ? drop : keep).push_back(i);\n        }\n        if (drop.empty())\
    \ {\n          break;\n        }\n        trace.push_back(drop);\n        live\
    \ = keep;\n      }\n      for (auto &layer : erosion.rounds) {\n        std::sort(layer.begin(),\
    \ layer.end());\n      }\n      assert(erosion.rounds == trace && erosion.survivors\
    \ == live);\n      ++tests;\n      std::vector<bool> open(n);\n      for (int\
    \ i = 0; i < n; ++i) {\n        open[i] = g() & 1;\n      }\n      int k = g()\
    \ % (n + 2), c = g() % 5, mask = (1 << n) - 1;\n      bool any = false;\n    \
    \  for (int m = 0; m < 1 << n; ++m) {\n        if (work(open, m, k, c)) {\n  \
    \        mask &= m;\n          any = true;\n        }\n      }\n      auto fixed\
    \ = mandatory_cooldown_workdays(open, k, c);\n      assert(bool(fixed) == any);\n\
    \      if (fixed) {\n        V v;\n        for (int i = 0; i < n; ++i) {\n   \
    \       if (mask >> i & 1) {\n            v.push_back(i);\n          }\n     \
    \   }\n        assert(*fixed == v);\n      }\n      ++tests;\n      auto feed\
    \ = circular_neighbor_feed_cover(a);\n      int best = INT_MAX, actual = 0, f\
    \ = 0;\n      for (int m = 0; m < 1 << n; ++m) {\n        bool ok = true;\n  \
    \      int cost = 0;\n        for (int i = 0; i < n; ++i) {\n          ok &= (m\
    \ >> i & 1) || (m >> ((i + n - 1) % n) & 1);\n          if (m >> i & 1) {\n  \
    \          cost += a[i];\n          }\n        }\n        if (ok) {\n        \
    \  best = std::min(best, cost);\n        }\n      }\n      for (int i : feed.buys)\
    \ {\n        actual += a[i];\n        f |= 1 << i;\n      }\n      for (int i\
    \ = 0; i < n; ++i) {\n        assert((f >> i & 1) || (f >> ((i + n - 1) % n) &\
    \ 1));\n      }\n      assert(feed.cost == best && actual == best);\n      ++tests;\n\
    \      V bonus = b;\n      for (auto &x : a) {\n        x -= 3;\n      }\n   \
    \   for (auto &x : bonus) {\n        x -= 6;\n      }\n      int rank = g() %\
    \ (n + 2), profit = INT_MIN, schedule = INT_MIN;\n      for (int m = 0; m < 1\
    \ << n; ++m) {\n        int val = 0, streak = 0, items = 0, ret = 0;\n       \
    \ for (int i = 0; i < n; ++i) {\n          if (m >> i & 1) {\n            val\
    \ += a[i] + bonus[streak++];\n            ret += a[i] * (++items);\n         \
    \ } else {\n            streak = 0;\n          }\n        }\n        if (items\
    \ == rank) {\n          profit = std::max(profit, ret);\n        }\n        schedule\
    \ = std::max(schedule, val);\n      }\n      auto rr = rank_weighted_retention(a,\
    \ rank);\n      assert(bool(rr) == (rank <= n) && (!rr || *rr == profit));\n \
    \     ++tests;\n      assert(rewarded_run_reset_sequence(a, bonus) == schedule);\n\
    \      ++tests;\n      std::vector<SetOrAddStep> stream;\n      for (int x : a)\
    \ {\n        stream.push_back({bool(g() & 1), x});\n      }\n      int init =\
    \ (int)(g() % 11) - 5, limit = g() % (n + 2);\n      best = INT_MIN;\n      for\
    \ (int m = 0; m < 1 << n; ++m) {\n        if (std::popcount((unsigned)m) <= limit)\
    \ {\n          int v = init;\n          for (int i = 0; i < n; ++i) {\n      \
    \      if (!(m >> i & 1)) {\n              auto op = stream[i];\n            \
    \  v = op.assignment ? op.value : v + op.value;\n            }\n          }\n\
    \          best = std::max(best, v);\n        }\n      }\n      assert(skip_set_add_stream(stream,\
    \ limit, init) == best);\n      ++tests;\n      V tar;\n      for (int i = 0;\
    \ i < n; ++i) {\n        tar.push_back((int)(g() % 9) - 4);\n      }\n      auto\
    \ lucky = adjacent_sum_lucky_labels(a, tar);\n      best = 0;\n      for (int\
    \ seed = -35; seed <= 35; ++seed) {\n        int w = 0, x = seed;\n        for\
    \ (int j = 0; j <= n; ++j) {\n          w += std::find(tar.begin(), tar.end(),\
    \ x) != tar.end();\n          if (j < n) {\n            x = a[j] - x;\n      \
    \    }\n        }\n        best = std::max(best, w);\n      }\n      int score\
    \ = 0;\n      for (int i = 0; i <= n; ++i) {\n        score += std::find(tar.begin(),\
    \ tar.end(), lucky.values[i]) != tar.end();\n        if (i < n) {\n          assert(lucky.values[i]\
    \ + lucky.values[i + 1] == a[i]);\n        }\n      }\n      assert(score == best\
    \ && lucky.count == best);\n      ++tests;\n      int rounds = g() % 17;\n   \
    \   V before = a, brute;\n      for (int j = 1; j <= rounds; ++j) {\n        for\
    \ (int i = 0; i < n; ++i) {\n          before[i] += i + 1;\n        }\n      \
    \  int mex = 0;\n        while (std::find(before.begin(), before.end(), mex) !=\
    \ before.end()) {\n          ++mex;\n        }\n        brute.push_back(mex);\n\
    \      }\n      assert(ramped_addition_mex_timeline(a, rounds) == brute);\n  \
    \    ++tests;\n      std::vector<II> runs, offers;\n      int v = 0, p = 0, time\
    \ = 0;\n      std::optional<AccelerationPeak> peak;\n      for (int i = 0; i <\
    \ n; ++i) {\n        int acc = (int)(g() % 9) - 4, len = g() % 8;\n        runs.emplace_back(acc,\
    \ len);\n        for (int j = 0; j < len; ++j) {\n          v += acc;\n      \
    \    p += v;\n          ++time;\n          if (!peak || p > peak->position) {\n\
    \            peak = AccelerationPeak{p, time};\n          }\n        }\n     \
    \   offers.emplace_back(1 + g() % 6, 1 + g() % 6);\n      }\n      auto z = compressed_acceleration_peak(runs);\n\
    \      assert(bool(z) == bool(peak) &&\n             (!z || (z->position == peak->position\
    \ && z->step == peak->step)));\n      ++tests;\n      auto pack = bundle_ratio_offer_blocks(offers);\n\
    \      best = INT_MAX;\n      for (int m = 0; m < 1 << n; ++m) {\n        best\
    \ = std::min(best, bundles(offers, m));\n      }\n      assert((int)pack.size()\
    \ == best);\n      int from = 0;\n      for (auto seg : pack) {\n        assert(seg.end\
    \ > from && seg.end <= n);\n        for (int j = from; j < seg.end; ++j) {\n \
    \         auto [u, w] = offers[j];\n          assert(seg.common % w == 0 && u\
    \ * w % seg.common == 0);\n        }\n        from = seg.end;\n      }\n     \
    \ assert(from == n);\n      ++tests;\n      if (n) {\n        for (auto &x : a)\
    \ {\n          x = 1 + g() % 8;\n        }\n        int target = 1 + g() % 20;\n\
    \        RepeatingThresholdPackages ix(a, target);\n        int pos = 0;\n   \
    \     for (int j = 1; j <= 40; ++j) {\n          int st = pos, sum = 0, count\
    \ = 0;\n          while (sum < target) {\n            sum += a[pos];\n       \
    \     pos = (pos + 1) % n;\n            ++count;\n          }\n          auto\
    \ q = ix.at(j);\n          assert(q.start == st && q.count == (unsigned)count);\n\
    \          ++tests;\n        }\n      }\n    }\n  }\n  for (int r = 0; r < 150;\
    \ ++r) {\n    StableSortTailQueue q;\n    std::vector<II> src;\n    int serial\
    \ = 0;\n    for (int i = 0; i < 80; ++i) {\n      int k = g() % 3;\n      if (k\
    \ == 0) {\n        int v = g() % 6;\n        src.emplace_back(v, serial++);\n\
    \        q.push(v);\n      } else if (k == 1) {\n        std::stable_sort(src.begin(),\
    \ src.end(), [](II x, II y) { return x.first < y.first; });\n        q.sort_all();\n\
    \      } else {\n        auto item = q.pop();\n        assert(bool(item) == !src.empty());\n\
    \        if (item) {\n          assert(II(item->value, item->added) == src.front());\n\
    \          src.erase(src.begin());\n        }\n      }\n      ++tests;\n    }\n\
    \  }\n  // 11 official AtCoder sample 1 inputs, zero-based adapter where needed.\n\
    \  std::vector<bool> open;\n  for (char c : std::string(\"ooxxxoxxxoo\")) {\n\
    \    open.push_back(c == 'o');\n  }\n  assert(mandatory_cooldown_workdays(open,\
    \ 3, 2) == V({5}));\n  assert(blank_gap_stamp_width(5, {0, 2}).stamps == 3);\n\
    \  assert(skip_set_add_stream({{false, 4}, {false, -3}, {true, 2}, {false, 1},\
    \ {false, -3}}, 1) ==\n         3);\n  assert(circular_neighbor_feed_cover({2,\
    \ 5, 3, 2, 5}).cost == 7);\n  assert(adjacent_sum_lucky_labels({2, 3, 3, 4, -4,\
    \ -7, -4, -1}, {-1, 5}).count == 4);\n  RepeatingThresholdPackages boxes({3, 4,\
    \ 1}, 5);\n  assert(boxes.at(1).count == 2 && boxes.at(2).count == 3);\n  assert(rewarded_run_reset_sequence({2,\
    \ 7, 1, 8, 2, 8}, {0, 10, 1, 0, 5}) == 48);\n  assert(rank_weighted_retention({5,\
    \ 4, -1, 8}, 2) == 21);\n  assert(ramped_addition_mex_timeline({-1, -1, -6}, 3)\
    \ == V({2, 2, 0}));\n  assert(compressed_acceleration_peak({{-1, 2}, {2, 3}, {-3,\
    \ 2}})->position == 4);\n  assert(compressed_acceleration_peak({{-4, 12},\n  \
    \                                     {1, 29},\n                             \
    \          {2, 77},\n                                       {-1, 86},\n      \
    \                                 {0, 51},\n                                 \
    \      {3, 81},\n                                       {3, 17},\n           \
    \                            {-2, 31},\n                                     \
    \  {-4, 65},\n                                       {4, 23}})\n             ->position\
    \ == 53910);\n  assert(compressed_acceleration_peak({{4, 1000000000}})->position\
    \ == 2000000002000000000LL);\n  StableSortTailQueue queue;\n  for (int v : {4,\
    \ 3, 2, 1}) {\n    queue.push(v);\n  }\n  queue.sort_all();\n  assert(queue.pop()->value\
    \ == 1);\n  queue.push(0);\n  assert(queue.pop()->value == 2);\n  assert(RepeatingThresholdPackages({1},\
    \ UINT64_MAX).at(UINT64_MAX).count == UINT64_MAX);\n  std::cout << tests << \"\
    \ range edit 07 oracle comparisons passed; 11 official sample sets\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ParallelNeighborThresholdErasure.hpp
  - daily/algorithm/MandatoryCooldownWorkdays.hpp
  - daily/algorithm/BlankGapStampWidth.hpp
  - daily/algorithm/SkipSetAddStream.hpp
  - daily/algorithm/CircularNeighborFeedCover.hpp
  - daily/algorithm/AdjacentSumLuckyLabels.hpp
  - daily/algorithm/RepeatingThresholdPackages.hpp
  - daily/algorithm/RewardedRunResetSequence.hpp
  - daily/algorithm/RankWeightedRetention.hpp
  - daily/algorithm/RampedAdditionMexTimeline.hpp
  - daily/algorithm/CompressedAccelerationPeak.hpp
  - daily/algorithm/BundleRatioOfferBlocks.hpp
  - daily/algorithm/StableSortTailQueue.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_07.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_07.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_07.cpp
- /library/tests/sequence_transforms/range2_07.cpp.html
title: tests/sequence_transforms/range2_07.cpp
---
