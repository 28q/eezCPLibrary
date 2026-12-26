---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentPairDecrementEquality.hpp
    title: "\u96A3\u63A5\u4E8C\u70B9\u306E\u540C\u6642\u6E1B\u7B97\u3060\u3051\u3067\
      \u5168\u70B9\u3092\u6700\u5C11\u624B\u6570\u3067\u63C3\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AdjacentSumPalindromeMerges.hpp
    title: "\u96A3\u63A5\u548C\u3078\u306E\u7E2E\u7D04\u3067\u56DE\u6587\u306E\u6574\
      \u6570\u5217\u3092\u6700\u5C11\u56DE\u6570\u3067\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BlockMaximumBroadcast.hpp
    title: "\u9577\u3055\u5236\u9650\u5185\u306E\u5404\u30D6\u30ED\u30C3\u30AF\u3092\
      \u6700\u5927\u5024\u3067\u5857\u308A\u7DCF\u548C\u3092\u6700\u5927\u306B\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/CoupledSuffixDialAlignment.hpp
    title: "\u5897\u52A0\u304C\u5F8C\u7D9A\u3078\u9023\u52D5\u3059\u308B\u5341\u9032\
      \u30C0\u30A4\u30E4\u30EB\u5217\u3092\u76EE\u6A19\u306B\u5408\u308F\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedWidthStampWordCount.hpp
    title: "\u56FA\u5B9A\u5E45\u306E\u5358\u8272\u30B9\u30BF\u30F3\u30D7\u3067\u5168\
      \u9762\u3092\u5857\u308C\u308B\u914D\u8272\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaximumStrictMountainRetention.hpp
    title: "\u90E8\u5206\u5217\u524A\u9664\u3067\u4E21\u659C\u9762\u3092\u6301\u3064\
      \u53B3\u5BC6\u306A\u5C71\u5F62\u3092\u6B8B\u3059"
  - icon: ':warning:'
    path: daily/algorithm/OrderedBrushGapIndex.hpp
    title: "\u6307\u5B9A\u533A\u9593\u3092\u5857\u3089\u305A\u306B\u6B8B\u3057\u305F\
      \u3068\u304D\u306B\u5FC5\u8981\u306A\u6FC3\u8272\u4E0A\u66F8\u304D\u306E\u7B46\
      \u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SameCostEndPairRemoval.hpp
    title: "\u5217\u306E\u7AEF\u304B\u3089\u540C\u3058\u548C\u306B\u306A\u308B\u4E8C\
      \u500B\u305A\u3064\u3092\u3067\u304D\u308B\u3060\u3051\u591A\u304F\u6D88\u3059"
  - icon: ':warning:'
    path: daily/algorithm/ThreeModeSwitchBudget.hpp
    title: "\u4E09\u3064\u306E\u8A2D\u5B9A\u3092\u4E88\u7B97\u5185\u3067\u5207\u308A\
      \u66FF\u3048\u3066\u6642\u523B\u5225\u306E\u5F97\u70B9\u3092\u6700\u5927\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ZeroAndSegmentPacking.hpp
    title: "\u5404\u30D6\u30ED\u30C3\u30AF\u306E AND \u306E\u7DCF\u548C\u3092\u6700\
      \u5C0F\u306B\u3057\u305F\u4E0A\u3067\u500B\u6570\u3092\u6700\u5927\u306B\u3059\
      \u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BlockMaximumBroadcast.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockMaximumBroadcast.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BlockMaximumBroadcast.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct MaximumBroadcastPlan\
    \ {\n  std::int64_t sum;\n  std::vector<int> ends;\n};\ninline MaximumBroadcastPlan\
    \ block_maximum_broadcast(const std::vector<int> &a, int limit) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (limit <= 0) {\n    throw\
    \ std::invalid_argument(\"nonpositive limit\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<std::int64_t> d(n + 1);\n  std::vector<int> prev(n + 1);\n  for\
    \ (int r = 1; r <= n; ++r) {\n    d[r] = std::numeric_limits<std::int64_t>::min();\n\
    \    int mx = std::numeric_limits<int>::min();\n    for (int j = r - 1; j >= std::max(0,\
    \ r - limit); --j) {\n      mx = std::max(mx, a[j]);\n      auto v = d[j] + std::int64_t(mx)\
    \ * (r - j);\n      if (v > d[r]) {\n        d[r] = v;\n        prev[r] = j;\n\
    \      }\n    }\n  }\n  std::vector<int> out;\n  for (int r = n; r; r = prev[r])\
    \ {\n    out.push_back(r);\n  }\n  std::reverse(out.begin(), out.end());\n  return\
    \ {d[n], out};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AdjacentSumPalindromeMerges.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumPalindromeMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumPalindromeMerges.hpp.html\n\
    #line 10 \"daily/algorithm/AdjacentSumPalindromeMerges.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PalindromeSumPlan {\n  int merges;\n  std::vector<int> ends;\n};\n\
    inline PalindromeSumPlan adjacent_sum_palindrome_merges(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"positive values\
    \ required\");\n    }\n  }\n  int n = static_cast<int>(a.size()), i = 0, j = n;\n\
    \  std::vector<int> head, tail;\n  while (i < j) {\n    if (i + 1 == j) {\n  \
    \    head.push_back(j);\n      break;\n    }\n    int l = i + 1, r = j - 1;\n\
    \    std::int64_t left = a[i], right = a[j - 1];\n    while (l < r && left !=\
    \ right) {\n      if (left < right) {\n        left += a[l++];\n      } else {\n\
    \        right += a[--r];\n      }\n    }\n    if (left != right) {\n      head.push_back(j);\n\
    \      break;\n    }\n    head.push_back(l);\n    tail.push_back(j);\n    i =\
    \ l;\n    j = r;\n  }\n  head.insert(head.end(), tail.rbegin(), tail.rend());\n\
    \  return {n - static_cast<int>(head.size()), head};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ZeroAndSegmentPacking.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroAndSegmentPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroAndSegmentPacking.hpp.html\n\
    #line 10 \"daily/algorithm/ZeroAndSegmentPacking.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ZeroAndPacking {\n  std::uint32_t minimum;\n  std::vector<int> ends;\n\
    };\ninline ZeroAndPacking zero_and_segment_packing(const std::vector<std::uint32_t>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return {0, {}};\n  }\n  const int n = static_cast<int>(a.size());\n \
    \ std::uint32_t global = ~std::uint32_t(0);\n  for (auto v : a) {\n    global\
    \ &= v;\n  }\n  if (global) {\n    return {global, {n}};\n  }\n  std::uint32_t\
    \ cur = ~std::uint32_t(0);\n  std::vector<int> ends;\n  for (int i = 0; i < n;\
    \ ++i) {\n    cur &= a[i];\n    if (!cur) {\n      ends.push_back(i + 1);\n  \
    \    cur = ~std::uint32_t(0);\n    }\n  }\n  ends.back() = n;\n  return {0, ends};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SameCostEndPairRemoval.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameCostEndPairRemoval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SameCostEndPairRemoval.hpp.html\n\
    #line 5 \"daily/algorithm/SameCostEndPairRemoval.hpp\"\n#include <array>\n#line\
    \ 11 \"daily/algorithm/SameCostEndPairRemoval.hpp\"\n\nnamespace eez::daily {\n\
    inline int same_cost_end_pair_removal(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  if (n < 2) {\n    return 0;\n  }\n  auto sum = [&](int i, int j) { return std::int64_t(a[i])\
    \ + a[j]; };\n  int best = 0;\n  for (auto t : std::array<std::int64_t, 3>{sum(0,\
    \ 1), sum(0, n - 1), sum(n - 2, n - 1)}) {\n    std::vector<int> d(n + 1);\n \
    \   for (int len = 2 + n % 2; len <= n; len += 2) {\n      for (int l = 0; l +\
    \ len <= n; ++l) {\n        int r = l + len - 1, v = 0;\n        if (sum(l, l\
    \ + 1) == t) {\n          v = std::max(v, 1 + d[l + 2]);\n        }\n        if\
    \ (sum(l, r) == t) {\n          v = std::max(v, 1 + d[l + 1]);\n        }\n  \
    \      if (sum(r - 1, r) == t) {\n          v = std::max(v, 1 + d[l]);\n     \
    \   }\n        d[l] = v;\n      }\n    }\n    best = std::max(best, d[0]);\n \
    \ }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MaximumStrictMountainRetention.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumStrictMountainRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumStrictMountainRetention.hpp.html\n\
    #line 8 \"daily/algorithm/MaximumStrictMountainRetention.hpp\"\n#include <optional>\n\
    #line 11 \"daily/algorithm/MaximumStrictMountainRetention.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>>\nmaximum_strict_mountain_retention(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<int> len(n), dec(n), prev(n, -1),\
    \ next(n, -1);\n  auto pass = [&](bool reverse, std::vector<int> &size, std::vector<int>\
    \ &parent) {\n    std::vector<int> vals, where;\n    for (int t = 0; t < n; ++t)\
    \ {\n      int i = reverse ? n - 1 - t : t;\n      auto p = static_cast<int>(std::lower_bound(vals.begin(),\
    \ vals.end(), a[i]) - vals.begin());\n      size[i] = p + 1;\n      if (p) {\n\
    \        parent[i] = where[p - 1];\n      }\n      if (p == static_cast<int>(vals.size()))\
    \ {\n        vals.push_back(a[i]);\n        where.push_back(i);\n      } else\
    \ {\n        vals[p] = a[i];\n        where[p] = i;\n      }\n    }\n  };\n  pass(false,\
    \ len, prev);\n  pass(true, dec, next);\n  int peak = -1;\n  for (int i = 0; i\
    \ < n; ++i) {\n    if (len[i] > 1 && dec[i] > 1 && (peak == -1 || len[i] + dec[i]\
    \ > len[peak] + dec[peak])) {\n      peak = i;\n    }\n  }\n  if (peak < 0) {\n\
    \    return std::nullopt;\n  }\n  std::vector<int> out;\n  for (int i = peak;\
    \ i >= 0; i = prev[i]) {\n    out.push_back(i);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  for (int i = next[peak]; i >= 0; i = next[i]) {\n    out.push_back(i);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CoupledSuffixDialAlignment.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoupledSuffixDialAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoupledSuffixDialAlignment.hpp.html\n\
    #line 8 \"daily/algorithm/CoupledSuffixDialAlignment.hpp\"\n#include <cstdlib>\n\
    #line 12 \"daily/algorithm/CoupledSuffixDialAlignment.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CoupledDialPlan {\n  std::int64_t cost;\n  std::vector<int> turns;\n\
    };\ninline CoupledDialPlan coupled_suffix_dial_alignment(const std::vector<int>\
    \ &a,\n                                                     const std::vector<int>\
    \ &target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != target.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::array<std::int64_t, 10> next{},\
    \ cur{};\n  std::vector<std::array<int, 10>> move(n);\n  for (int i = n - 1; i\
    \ >= 0; --i) {\n    if (a[i] < 0 || a[i] > 9 || target[i] < 0 || target[i] > 9)\
    \ {\n      throw std::invalid_argument(\"nondecimal digit\");\n    }\n    for\
    \ (int c = 0; c < 10; ++c) {\n      int up = (target[i] - a[i] - c + 20) % 10,\
    \ down = (10 - up) % 10;\n      auto x = up + next[(c + up) % 10], y = down +\
    \ next[c];\n      move[i][c] = x < y ? up : -down;\n      cur[c] = std::min(x,\
    \ y);\n    }\n    next = cur;\n  }\n  std::vector<int> turns;\n  int carry = 0;\n\
    \  for (auto &row : move) {\n    int q = row[carry];\n    turns.push_back(q);\n\
    \    if (q > 0) {\n      carry = (carry + q) % 10;\n    }\n  }\n  return {next[0],\
    \ turns};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FixedWidthStampWordCount.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWidthStampWordCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWidthStampWordCount.hpp.html\n\
    #line 10 \"daily/algorithm/FixedWidthStampWordCount.hpp\"\n\nnamespace eez::daily\
    \ {\ninline int fixed_width_stamp_word_count(int n, int colors, int width, int\
    \ mod) {\n  if (n < 0 || colors < 0 || width <= 0 || mod <= 0) {\n    throw std::invalid_argument(\"\
    invalid paint parameters\");\n  }\n  if (n > std::numeric_limits<int>::max() /\
    \ 2) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n == 0)\
    \ {\n    return 1 % mod;\n  }\n  if (width > n || !colors) {\n    return 0;\n\
    \  }\n  std::int64_t total = 1 % mod, window = 0;\n  std::vector<int> missing(n\
    \ + 1);\n  for (int i = 1; i <= n; ++i) {\n    total = total * colors % mod;\n\
    \    if (width == 1) {\n      continue;\n    }\n    missing[i] =\n        i <\
    \ width ? static_cast<int>(total) : static_cast<int>(window * (colors - 1) % mod);\n\
    \    window = (window + missing[i]) % mod;\n    if (i >= width) {\n      window\
    \ = (window - missing[i - width + 1] + mod) % mod;\n    }\n  }\n  return static_cast<int>((total\
    \ - missing[n] + mod) % mod);\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedBrushGapIndex.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBrushGapIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBrushGapIndex.hpp.html\n\
    #line 10 \"daily/algorithm/OrderedBrushGapIndex.hpp\"\n\nnamespace eez::daily\
    \ {\nclass OrderedBrushGapIndex {\n  std::vector<int> prefix_, suffix_;\n\npublic:\n\
    \  explicit OrderedBrushGapIndex(const std::vector<int> &a) {\n    if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n      throw\
    \ std::length_error(\"sequence too long\");\n    }\n    int n = static_cast<int>(a.size());\n\
    \    prefix_.assign(n + 1, 0);\n    suffix_.assign(n + 1, 0);\n    auto scan =\
    \ [&](bool back, std::vector<int> &cost) {\n      std::vector<int> st;\n     \
    \ int count = 0;\n      for (int j = 0; j < n; ++j) {\n        int i = back ?\
    \ n - 1 - j : j;\n        while (!st.empty() && st.back() > a[i]) {\n        \
    \  st.pop_back();\n        }\n        if (st.empty() || st.back() != a[i]) {\n\
    \          st.push_back(a[i]);\n          ++count;\n        }\n        cost[back\
    \ ? i : i + 1] = count;\n      }\n    };\n    scan(false, prefix_);\n    scan(true,\
    \ suffix_);\n  }\n  int strokes(int l, int r) const {\n    if (l < 0 || l > r\
    \ || static_cast<std::size_t>(r) >= prefix_.size()) {\n      throw std::out_of_range(\"\
    bad gap\");\n    }\n    return l == r ? prefix_.back() : prefix_[l] + suffix_[r];\n\
    \  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AdjacentPairDecrementEquality.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentPairDecrementEquality.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentPairDecrementEquality.hpp.html\n\
    #line 11 \"daily/algorithm/AdjacentPairDecrementEquality.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AdjacentDecrementPlan {\n  std::int64_t steps;\n  int level;\n  std::vector<std::int64_t>\
    \ edges;\n};\ninline std::optional<AdjacentDecrementPlan>\nadjacent_pair_decrement_equality(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative level\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return AdjacentDecrementPlan{0, 0, {}};\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::int64_t upper = a[0], alt\
    \ = 0;\n  for (int i = 0; i < n; ++i) {\n    alt = a[i] - alt;\n    if (alt <\
    \ 0) {\n      return std::nullopt;\n    }\n    if (!(i & 1)) {\n      upper =\
    \ std::min(upper, alt);\n    }\n  }\n  if (n % 2 == 0 && alt) {\n    return std::nullopt;\n\
    \  }\n  auto level = n % 2 ? alt : upper;\n  if (level > upper) {\n    return\
    \ std::nullopt;\n  }\n  std::vector<std::int64_t> edges;\n  std::int64_t used\
    \ = 0, x = 0;\n  for (int i = 0; i + 1 < n; ++i) {\n    x = a[i] - level - x;\n\
    \    edges.push_back(x);\n    used += x;\n  }\n  return AdjacentDecrementPlan{used,\
    \ static_cast<int>(level), edges};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeModeSwitchBudget.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeModeSwitchBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeModeSwitchBudget.hpp.html\n\
    #line 11 \"daily/algorithm/ThreeModeSwitchBudget.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::int64_t three_mode_switch_budget(const std::vector<std::array<int,\
    \ 3>> &a, int budget) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (budget\
    \ < 0) {\n    throw std::invalid_argument(\"negative switch budget\");\n  }\n\
    \  if (a.empty()) {\n    return 0;\n  }\n  int k = std::min(budget, static_cast<int>(a.size())\
    \ - 1);\n  using T = std::array<std::int64_t, 3>;\n  std::vector<T> d(k + 1),\
    \ old;\n  for (auto &r : d) {\n    for (int s = 0; s < 3; ++s) {\n      r[s] =\
    \ a[0][s];\n    }\n  }\n  for (std::size_t i = 1; i < a.size(); ++i) {\n    old\
    \ = d;\n    for (int j = 0; j <= k; ++j) {\n      for (int s = 0; s < 3; ++s)\
    \ {\n        auto v = old[j][s];\n        if (j) {\n          v = std::max({v,\
    \ old[j - 1][(s + 1) % 3], old[j - 1][(s + 2) % 3]});\n        }\n        d[j][s]\
    \ = v + a[i][s];\n      }\n    }\n  }\n  return *std::max_element(d[k].begin(),\
    \ d[k].end());\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transforms/range2_05.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <map>\n#include <numeric>\n#include <queue>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    static std::vector<V> words(int n, int b) {\n  std::vector<V> w(1);\n  while (n--)\
    \ {\n    std::vector<V> t;\n    for (auto x : w) {\n      x.push_back(0);\n  \
    \    for (int j = 0; j < b; ++j) {\n        x.back() = j;\n        t.push_back(x);\n\
    \      }\n    }\n    w.swap(t);\n  }\n  return w;\n}\nstatic V ends(int n, int\
    \ mask) {\n  V r;\n  for (int i = 1; i <= n; ++i) {\n    if (i == n || (mask >>\
    \ (i - 1) & 1)) {\n      r.push_back(i);\n    }\n  }\n  return r;\n}\nstatic int\
    \ broadcast(const V &a, const V &e, int k) {\n  int l = 0, total = 0;\n  for (int\
    \ r : e) {\n    if (r - l > k) {\n      return INT_MIN;\n    }\n    total += *std::max_element(a.begin()\
    \ + l, a.begin() + r) * (r - l);\n    l = r;\n  }\n  assert(l == (int)a.size());\n\
    \  return total;\n}\nstatic bool pal(const V &a, const V &e) {\n  V sums;\n  int\
    \ l = 0;\n  for (int r : e) {\n    sums.push_back(std::accumulate(a.begin() +\
    \ l, a.begin() + r, 0));\n    l = r;\n  }\n  return std::equal(sums.begin(), sums.end(),\
    \ sums.rbegin());\n}\nstatic unsigned andcost(const V &a, const V &e) {\n  unsigned\
    \ s = 0;\n  int l = 0;\n  for (int r : e) {\n    unsigned g = ~0u;\n    while\
    \ (l < r) {\n      g &= a[l++];\n    }\n    s += g;\n  }\n  return s;\n}\nstatic\
    \ int popends(V a, std::optional<int> score = {}) {\n  if (a.size() < 2) {\n \
    \   return 0;\n  }\n  int best = 0;\n  for (auto p : {std::pair(0, 1), std::pair(0,\
    \ (int)a.size() - 1),\n                 std::pair((int)a.size() - 2, (int)a.size()\
    \ - 1)}) {\n    auto [i, j] = p;\n    int v = a[i] + a[j];\n    if (!score ||\
    \ v == *score) {\n      V b = a;\n      b.erase(b.begin() + j);\n      b.erase(b.begin()\
    \ + i);\n      best = std::max(best, 1 + popends(b, v));\n    }\n  }\n  return\
    \ best;\n}\nstatic bool mountain(const V &a) {\n  int n = (int)a.size(), i = 0;\n\
    \  while (i + 1 < n && a[i] < a[i + 1]) {\n    ++i;\n  }\n  if (i < 1 || i + 1\
    \ >= n) {\n    return false;\n  }\n  while (i + 1 < n && a[i] > a[i + 1]) {\n\
    \    ++i;\n  }\n  return i == n - 1;\n}\nstatic int hunger(const V &src) {\n \
    \ std::set<V> seen{src};\n  std::vector<V> layer{src};\n  for (int depth = 0;\
    \ !layer.empty(); ++depth) {\n    std::vector<V> next;\n    for (auto a : layer)\
    \ {\n      if (std::all_of(a.begin(), a.end(), [&](int x) { return x == a[0];\
    \ })) {\n        return depth;\n      }\n      for (int i = 1; i < (int)a.size();\
    \ ++i) {\n        if (a[i] && a[i - 1]) {\n          auto b = a;\n          --b[i];\n\
    \          --b[i - 1];\n          if (seen.insert(b).second) {\n            next.push_back(b);\n\
    \          }\n        }\n      }\n    }\n    layer.swap(next);\n  }\n  return\
    \ -1;\n}\nstatic int stamp(int n, int b, int k) {\n  const V blank(n, -1);\n \
    \ std::set<V> seen{blank};\n  std::vector<V> work{blank};\n  int full = 0;\n \
    \ while (!work.empty()) {\n    V a = work.back();\n    work.pop_back();\n    full\
    \ += std::find(a.begin(), a.end(), -1) == a.end();\n    for (int l = 0; l + k\
    \ <= n; ++l) {\n      for (int v = 0; v < b; ++v) {\n        V t = a;\n      \
    \  std::fill(t.begin() + l, t.begin() + l + k, v);\n        if (seen.insert(t).second)\
    \ {\n          work.push_back(t);\n        }\n      }\n    }\n  }\n  return full;\n\
    }\nstatic std::map<V, int> brushes(int n) {\n  const V blank(n, -1);\n  std::map<V,\
    \ int> d{{blank, 0}};\n  std::queue<V> q;\n  q.push(blank);\n  while (!q.empty())\
    \ {\n    V a = q.front();\n    q.pop();\n    for (int l = 0; l < n; ++l) {\n \
    \     for (int c = 0; c < 3; ++c) {\n        auto b = a;\n        for (int r =\
    \ l; r < n && a[r] <= c; ++r) {\n          b[r] = c;\n          if (d.emplace(b,\
    \ d[a] + 1).second) {\n            q.push(b);\n          }\n        }\n      }\n\
    \    }\n  }\n  return d;\n}\nstatic std::map<V, int> dials(int n) {\n  V zero(n);\n\
    \  std::map<V, int> d{{zero, 0}};\n  std::queue<V> q;\n  q.push(zero);\n  while\
    \ (!q.empty()) {\n    V a = q.front();\n    q.pop();\n    for (int i = 0; i <\
    \ n; ++i) {\n      V b = a;\n      for (int j = i; j < n; ++j) {\n        b[j]\
    \ = (b[j] + 1) % 10;\n      }\n      if (d.emplace(b, d[a] + 1).second) {\n  \
    \      q.push(b);\n      }\n      b = a;\n      b[i] = (b[i] + 9) % 10;\n    \
    \  if (d.emplace(b, d[a] + 1).second) {\n        q.push(b);\n      }\n    }\n\
    \  }\n  return d;\n}\nint main() {\n  int tests = 0;\n  std::mt19937 gen(270005);\n\
    \  for (int n = 1; n <= 6; ++n) {\n    auto w = words(n, 3);\n    auto colors\
    \ = brushes(n);\n    for (auto a : w) {\n      int np = INT_MAX;\n      unsigned\
    \ andbest = UINT_MAX;\n      int groups = 0;\n      V h = a;\n      for (int &x\
    \ : h) {\n        ++x;\n      }\n      auto op = adjacent_sum_palindrome_merges(h);\n\
    \      auto zp = zero_and_segment_packing(std::vector<std::uint32_t>(a.begin(),\
    \ a.end()));\n      for (int m = 0; m < 1 << (n - 1); ++m) {\n        auto e =\
    \ ends(n, m);\n        if (pal(h, e)) {\n          np = std::min(np, n - (int)e.size());\n\
    \        }\n        auto score = andcost(a, e);\n        if (score < andbest)\
    \ {\n          andbest = score;\n          groups = 0;\n        }\n        if\
    \ (score == andbest) {\n          groups = std::max(groups, (int)e.size());\n\
    \        }\n      }\n      assert(op.merges == np && pal(h, op.ends) && np ==\
    \ n - (int)op.ends.size());\n      ++tests;\n      assert(zp.minimum == andbest\
    \ && andcost(a, zp.ends) == andbest &&\n             (int)zp.ends.size() == groups);\n\
    \      ++tests;\n      assert(same_cost_end_pair_removal(a) == popends(a));\n\
    \      ++tests;\n      int best = 0;\n      for (int m = 0; m < 1 << n; ++m) {\n\
    \        V v;\n        for (int i = 0; i < n; ++i) {\n          if (m >> i & 1)\
    \ {\n            v.push_back(a[i]);\n          }\n        }\n        if (mountain(v))\
    \ {\n          best = std::max(best, (int)v.size());\n        }\n      }\n   \
    \   auto mt = maximum_strict_mountain_retention(a);\n      assert(bool(mt) ==\
    \ (best != 0));\n      if (mt) {\n        V vals;\n        int prev = -1;\n  \
    \      for (int i : *mt) {\n          assert(i > prev && i < n);\n          prev\
    \ = i;\n          vals.push_back(a[i]);\n        }\n        assert(mountain(vals)\
    \ && (int)mt->size() == best);\n      }\n      ++tests;\n      auto hp = adjacent_pair_decrement_equality(a);\n\
    \      int minops = hunger(a);\n      assert(bool(hp) == (minops != -1));\n  \
    \    if (hp) {\n        assert(hp->steps == minops);\n        V b = a;\n     \
    \   for (int i = 0; i < n - 1; ++i) {\n          assert(hp->edges[i] >= 0);\n\
    \          b[i] -= hp->edges[i];\n          b[i + 1] -= hp->edges[i];\n      \
    \  }\n        assert(hp->level >= 0 &&\n               std::all_of(b.begin(),\
    \ b.end(), [&](int x) { return x == hp->level; }));\n      }\n      ++tests;\n\
    \      OrderedBrushGapIndex gap(a);\n      for (int l = 0; l <= n; ++l) {\n  \
    \      for (int r = l; r <= n; ++r) {\n          V target = a;\n          std::fill(target.begin()\
    \ + l, target.begin() + r, -1);\n          assert(gap.strokes(l, r) == colors.at(target));\n\
    \          ++tests;\n        }\n      }\n      for (int &x : a) {\n        --x;\n\
    \      }\n      for (int k = 1; k <= n; ++k) {\n        auto bp = block_maximum_broadcast(a,\
    \ k);\n        int brute = INT_MIN;\n        for (int m = 0; m < 1 << (n - 1);\
    \ ++m) {\n          brute = std::max(brute, broadcast(a, ends(n, m), k));\n  \
    \      }\n        assert(bp.sum == brute && broadcast(a, bp.ends, k) == brute);\n\
    \        ++tests;\n      }\n    }\n    for (int b = 0; b <= 3; ++b) {\n      for\
    \ (int k = 1; k <= n + 1; ++k) {\n        int count = stamp(n, b, k);\n      \
    \  for (int mod : {1, 9, 1000000007}) {\n          assert(fixed_width_stamp_word_count(n,\
    \ b, k, mod) == count % mod);\n          ++tests;\n        }\n      }\n    }\n\
    \    for (int rep = 0; rep < 90; ++rep) {\n      std::vector<std::array<int, 3>>\
    \ a(n);\n      for (auto &row : a) {\n        for (auto &x : row) {\n        \
    \  x = (int)(gen() % 13) - 6;\n        }\n      }\n      int k = gen() % (n +\
    \ 2), best = INT_MIN;\n      for (auto &mode : w) {\n        int sum = 0, changes\
    \ = 0;\n        for (int i = 0; i < n; ++i) {\n          sum += a[i][mode[i]];\n\
    \          changes += (i && mode[i] != mode[i - 1]);\n        }\n        if (changes\
    \ <= k) {\n          best = std::max(sum, best);\n        }\n      }\n      assert(three_mode_switch_budget(a,\
    \ k) == best);\n      ++tests;\n    }\n  }\n  for (int n = 0; n <= 3; ++n) {\n\
    \    auto d = dials(n);\n    for (auto [delta, best] : d) {\n      V a(n), t(n);\n\
    \      for (int i = 0; i < n; ++i) {\n        a[i] = gen() % 10;\n        t[i]\
    \ = (a[i] + delta[i]) % 10;\n      }\n      auto plan = coupled_suffix_dial_alignment(a,\
    \ t);\n      assert(plan.cost == best);\n      L c = 0;\n      for (int i = 0;\
    \ i < n; ++i) {\n        int q = plan.turns[i];\n        c += std::abs(q);\n \
    \       for (int j = i; j < (q >= 0 ? n : i + 1); ++j) {\n          a[j] = (a[j]\
    \ + q + 10) % 10;\n        }\n      }\n      assert(a == t && c == best);\n  \
    \    ++tests;\n    }\n  }\n  assert(fixed_width_stamp_word_count(0, 0, 2, 7) ==\
    \ 1 && same_cost_end_pair_removal({}) == 0);\n  assert(coupled_suffix_dial_alignment({3,\
    \ 2, 6}, {4, 4, 6}).cost == 4);\n  assert(adjacent_pair_decrement_equality({8,\
    \ 10, 5})->steps == 7);\n  std::cout << tests << \" range edit 05 oracle comparisons\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/BlockMaximumBroadcast.hpp\"\n#include \"daily/algorithm/AdjacentSumPalindromeMerges.hpp\"\
    \n#include \"daily/algorithm/ZeroAndSegmentPacking.hpp\"\n#include \"daily/algorithm/SameCostEndPairRemoval.hpp\"\
    \n#include \"daily/algorithm/MaximumStrictMountainRetention.hpp\"\n#include \"\
    daily/algorithm/CoupledSuffixDialAlignment.hpp\"\n#include \"daily/algorithm/FixedWidthStampWordCount.hpp\"\
    \n#include \"daily/algorithm/OrderedBrushGapIndex.hpp\"\n#include \"daily/algorithm/AdjacentPairDecrementEquality.hpp\"\
    \n#include \"daily/algorithm/ThreeModeSwitchBudget.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <climits>\n#include <iostream>\n#include <map>\n#include\
    \ <numeric>\n#include <queue>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\nstatic std::vector<V>\
    \ words(int n, int b) {\n  std::vector<V> w(1);\n  while (n--) {\n    std::vector<V>\
    \ t;\n    for (auto x : w) {\n      x.push_back(0);\n      for (int j = 0; j <\
    \ b; ++j) {\n        x.back() = j;\n        t.push_back(x);\n      }\n    }\n\
    \    w.swap(t);\n  }\n  return w;\n}\nstatic V ends(int n, int mask) {\n  V r;\n\
    \  for (int i = 1; i <= n; ++i) {\n    if (i == n || (mask >> (i - 1) & 1)) {\n\
    \      r.push_back(i);\n    }\n  }\n  return r;\n}\nstatic int broadcast(const\
    \ V &a, const V &e, int k) {\n  int l = 0, total = 0;\n  for (int r : e) {\n \
    \   if (r - l > k) {\n      return INT_MIN;\n    }\n    total += *std::max_element(a.begin()\
    \ + l, a.begin() + r) * (r - l);\n    l = r;\n  }\n  assert(l == (int)a.size());\n\
    \  return total;\n}\nstatic bool pal(const V &a, const V &e) {\n  V sums;\n  int\
    \ l = 0;\n  for (int r : e) {\n    sums.push_back(std::accumulate(a.begin() +\
    \ l, a.begin() + r, 0));\n    l = r;\n  }\n  return std::equal(sums.begin(), sums.end(),\
    \ sums.rbegin());\n}\nstatic unsigned andcost(const V &a, const V &e) {\n  unsigned\
    \ s = 0;\n  int l = 0;\n  for (int r : e) {\n    unsigned g = ~0u;\n    while\
    \ (l < r) {\n      g &= a[l++];\n    }\n    s += g;\n  }\n  return s;\n}\nstatic\
    \ int popends(V a, std::optional<int> score = {}) {\n  if (a.size() < 2) {\n \
    \   return 0;\n  }\n  int best = 0;\n  for (auto p : {std::pair(0, 1), std::pair(0,\
    \ (int)a.size() - 1),\n                 std::pair((int)a.size() - 2, (int)a.size()\
    \ - 1)}) {\n    auto [i, j] = p;\n    int v = a[i] + a[j];\n    if (!score ||\
    \ v == *score) {\n      V b = a;\n      b.erase(b.begin() + j);\n      b.erase(b.begin()\
    \ + i);\n      best = std::max(best, 1 + popends(b, v));\n    }\n  }\n  return\
    \ best;\n}\nstatic bool mountain(const V &a) {\n  int n = (int)a.size(), i = 0;\n\
    \  while (i + 1 < n && a[i] < a[i + 1]) {\n    ++i;\n  }\n  if (i < 1 || i + 1\
    \ >= n) {\n    return false;\n  }\n  while (i + 1 < n && a[i] > a[i + 1]) {\n\
    \    ++i;\n  }\n  return i == n - 1;\n}\nstatic int hunger(const V &src) {\n \
    \ std::set<V> seen{src};\n  std::vector<V> layer{src};\n  for (int depth = 0;\
    \ !layer.empty(); ++depth) {\n    std::vector<V> next;\n    for (auto a : layer)\
    \ {\n      if (std::all_of(a.begin(), a.end(), [&](int x) { return x == a[0];\
    \ })) {\n        return depth;\n      }\n      for (int i = 1; i < (int)a.size();\
    \ ++i) {\n        if (a[i] && a[i - 1]) {\n          auto b = a;\n          --b[i];\n\
    \          --b[i - 1];\n          if (seen.insert(b).second) {\n            next.push_back(b);\n\
    \          }\n        }\n      }\n    }\n    layer.swap(next);\n  }\n  return\
    \ -1;\n}\nstatic int stamp(int n, int b, int k) {\n  const V blank(n, -1);\n \
    \ std::set<V> seen{blank};\n  std::vector<V> work{blank};\n  int full = 0;\n \
    \ while (!work.empty()) {\n    V a = work.back();\n    work.pop_back();\n    full\
    \ += std::find(a.begin(), a.end(), -1) == a.end();\n    for (int l = 0; l + k\
    \ <= n; ++l) {\n      for (int v = 0; v < b; ++v) {\n        V t = a;\n      \
    \  std::fill(t.begin() + l, t.begin() + l + k, v);\n        if (seen.insert(t).second)\
    \ {\n          work.push_back(t);\n        }\n      }\n    }\n  }\n  return full;\n\
    }\nstatic std::map<V, int> brushes(int n) {\n  const V blank(n, -1);\n  std::map<V,\
    \ int> d{{blank, 0}};\n  std::queue<V> q;\n  q.push(blank);\n  while (!q.empty())\
    \ {\n    V a = q.front();\n    q.pop();\n    for (int l = 0; l < n; ++l) {\n \
    \     for (int c = 0; c < 3; ++c) {\n        auto b = a;\n        for (int r =\
    \ l; r < n && a[r] <= c; ++r) {\n          b[r] = c;\n          if (d.emplace(b,\
    \ d[a] + 1).second) {\n            q.push(b);\n          }\n        }\n      }\n\
    \    }\n  }\n  return d;\n}\nstatic std::map<V, int> dials(int n) {\n  V zero(n);\n\
    \  std::map<V, int> d{{zero, 0}};\n  std::queue<V> q;\n  q.push(zero);\n  while\
    \ (!q.empty()) {\n    V a = q.front();\n    q.pop();\n    for (int i = 0; i <\
    \ n; ++i) {\n      V b = a;\n      for (int j = i; j < n; ++j) {\n        b[j]\
    \ = (b[j] + 1) % 10;\n      }\n      if (d.emplace(b, d[a] + 1).second) {\n  \
    \      q.push(b);\n      }\n      b = a;\n      b[i] = (b[i] + 9) % 10;\n    \
    \  if (d.emplace(b, d[a] + 1).second) {\n        q.push(b);\n      }\n    }\n\
    \  }\n  return d;\n}\nint main() {\n  int tests = 0;\n  std::mt19937 gen(270005);\n\
    \  for (int n = 1; n <= 6; ++n) {\n    auto w = words(n, 3);\n    auto colors\
    \ = brushes(n);\n    for (auto a : w) {\n      int np = INT_MAX;\n      unsigned\
    \ andbest = UINT_MAX;\n      int groups = 0;\n      V h = a;\n      for (int &x\
    \ : h) {\n        ++x;\n      }\n      auto op = adjacent_sum_palindrome_merges(h);\n\
    \      auto zp = zero_and_segment_packing(std::vector<std::uint32_t>(a.begin(),\
    \ a.end()));\n      for (int m = 0; m < 1 << (n - 1); ++m) {\n        auto e =\
    \ ends(n, m);\n        if (pal(h, e)) {\n          np = std::min(np, n - (int)e.size());\n\
    \        }\n        auto score = andcost(a, e);\n        if (score < andbest)\
    \ {\n          andbest = score;\n          groups = 0;\n        }\n        if\
    \ (score == andbest) {\n          groups = std::max(groups, (int)e.size());\n\
    \        }\n      }\n      assert(op.merges == np && pal(h, op.ends) && np ==\
    \ n - (int)op.ends.size());\n      ++tests;\n      assert(zp.minimum == andbest\
    \ && andcost(a, zp.ends) == andbest &&\n             (int)zp.ends.size() == groups);\n\
    \      ++tests;\n      assert(same_cost_end_pair_removal(a) == popends(a));\n\
    \      ++tests;\n      int best = 0;\n      for (int m = 0; m < 1 << n; ++m) {\n\
    \        V v;\n        for (int i = 0; i < n; ++i) {\n          if (m >> i & 1)\
    \ {\n            v.push_back(a[i]);\n          }\n        }\n        if (mountain(v))\
    \ {\n          best = std::max(best, (int)v.size());\n        }\n      }\n   \
    \   auto mt = maximum_strict_mountain_retention(a);\n      assert(bool(mt) ==\
    \ (best != 0));\n      if (mt) {\n        V vals;\n        int prev = -1;\n  \
    \      for (int i : *mt) {\n          assert(i > prev && i < n);\n          prev\
    \ = i;\n          vals.push_back(a[i]);\n        }\n        assert(mountain(vals)\
    \ && (int)mt->size() == best);\n      }\n      ++tests;\n      auto hp = adjacent_pair_decrement_equality(a);\n\
    \      int minops = hunger(a);\n      assert(bool(hp) == (minops != -1));\n  \
    \    if (hp) {\n        assert(hp->steps == minops);\n        V b = a;\n     \
    \   for (int i = 0; i < n - 1; ++i) {\n          assert(hp->edges[i] >= 0);\n\
    \          b[i] -= hp->edges[i];\n          b[i + 1] -= hp->edges[i];\n      \
    \  }\n        assert(hp->level >= 0 &&\n               std::all_of(b.begin(),\
    \ b.end(), [&](int x) { return x == hp->level; }));\n      }\n      ++tests;\n\
    \      OrderedBrushGapIndex gap(a);\n      for (int l = 0; l <= n; ++l) {\n  \
    \      for (int r = l; r <= n; ++r) {\n          V target = a;\n          std::fill(target.begin()\
    \ + l, target.begin() + r, -1);\n          assert(gap.strokes(l, r) == colors.at(target));\n\
    \          ++tests;\n        }\n      }\n      for (int &x : a) {\n        --x;\n\
    \      }\n      for (int k = 1; k <= n; ++k) {\n        auto bp = block_maximum_broadcast(a,\
    \ k);\n        int brute = INT_MIN;\n        for (int m = 0; m < 1 << (n - 1);\
    \ ++m) {\n          brute = std::max(brute, broadcast(a, ends(n, m), k));\n  \
    \      }\n        assert(bp.sum == brute && broadcast(a, bp.ends, k) == brute);\n\
    \        ++tests;\n      }\n    }\n    for (int b = 0; b <= 3; ++b) {\n      for\
    \ (int k = 1; k <= n + 1; ++k) {\n        int count = stamp(n, b, k);\n      \
    \  for (int mod : {1, 9, 1000000007}) {\n          assert(fixed_width_stamp_word_count(n,\
    \ b, k, mod) == count % mod);\n          ++tests;\n        }\n      }\n    }\n\
    \    for (int rep = 0; rep < 90; ++rep) {\n      std::vector<std::array<int, 3>>\
    \ a(n);\n      for (auto &row : a) {\n        for (auto &x : row) {\n        \
    \  x = (int)(gen() % 13) - 6;\n        }\n      }\n      int k = gen() % (n +\
    \ 2), best = INT_MIN;\n      for (auto &mode : w) {\n        int sum = 0, changes\
    \ = 0;\n        for (int i = 0; i < n; ++i) {\n          sum += a[i][mode[i]];\n\
    \          changes += (i && mode[i] != mode[i - 1]);\n        }\n        if (changes\
    \ <= k) {\n          best = std::max(sum, best);\n        }\n      }\n      assert(three_mode_switch_budget(a,\
    \ k) == best);\n      ++tests;\n    }\n  }\n  for (int n = 0; n <= 3; ++n) {\n\
    \    auto d = dials(n);\n    for (auto [delta, best] : d) {\n      V a(n), t(n);\n\
    \      for (int i = 0; i < n; ++i) {\n        a[i] = gen() % 10;\n        t[i]\
    \ = (a[i] + delta[i]) % 10;\n      }\n      auto plan = coupled_suffix_dial_alignment(a,\
    \ t);\n      assert(plan.cost == best);\n      L c = 0;\n      for (int i = 0;\
    \ i < n; ++i) {\n        int q = plan.turns[i];\n        c += std::abs(q);\n \
    \       for (int j = i; j < (q >= 0 ? n : i + 1); ++j) {\n          a[j] = (a[j]\
    \ + q + 10) % 10;\n        }\n      }\n      assert(a == t && c == best);\n  \
    \    ++tests;\n    }\n  }\n  assert(fixed_width_stamp_word_count(0, 0, 2, 7) ==\
    \ 1 && same_cost_end_pair_removal({}) == 0);\n  assert(coupled_suffix_dial_alignment({3,\
    \ 2, 6}, {4, 4, 6}).cost == 4);\n  assert(adjacent_pair_decrement_equality({8,\
    \ 10, 5})->steps == 7);\n  std::cout << tests << \" range edit 05 oracle comparisons\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BlockMaximumBroadcast.hpp
  - daily/algorithm/AdjacentSumPalindromeMerges.hpp
  - daily/algorithm/ZeroAndSegmentPacking.hpp
  - daily/algorithm/SameCostEndPairRemoval.hpp
  - daily/algorithm/MaximumStrictMountainRetention.hpp
  - daily/algorithm/CoupledSuffixDialAlignment.hpp
  - daily/algorithm/FixedWidthStampWordCount.hpp
  - daily/algorithm/OrderedBrushGapIndex.hpp
  - daily/algorithm/AdjacentPairDecrementEquality.hpp
  - daily/algorithm/ThreeModeSwitchBudget.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_05.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_05.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_05.cpp
- /library/tests/sequence_transforms/range2_05.cpp.html
title: tests/sequence_transforms/range2_05.cpp
---
