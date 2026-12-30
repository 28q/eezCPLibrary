---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AppendRepeatPointIndex.hpp
    title: "\u672B\u5C3E\u8FFD\u52A0\u3068\u5217\u5168\u4F53\u306E\u53CD\u5FA9\u3092\
      \u5C55\u958B\u305B\u305A\u6307\u5B9A\u8981\u7D20\u3092\u5F15\u304F"
  - icon: ':warning:'
    path: daily/algorithm/GcdChainSingleErasure.hpp
    title: "\u4E00\u70B9\u4EE5\u4E0B\u3092\u6D88\u3057\u3066\u96A3\u63A5 GCD \u5217\
      \u3092\u975E\u6E1B\u5C11\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LastVisitDiscountedRewards.hpp
    title: "\u524D\u56DE\u9078\u629E\u6642\u523B\u3068\u306E\u5DEE\u3092\u6E1B\u70B9\
      \u3068\u3059\u308B\u9AD8\u3005 K \u70B9\u9078\u629E\u306E\u6700\u5927\u91CD\u307F\
      \u548C"
  - icon: ':warning:'
    path: daily/algorithm/LengthCodedSubsequenceBlocks.hpp
    title: "\u9577\u3055 k \u3092\u5148\u982D\u306B\u6301\u3064\u30D6\u30ED\u30C3\u30AF\
      \u3078\u306E\u6700\u5C0F\u524A\u9664\u6570\u3068\u90E8\u5206\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/LimitedBlueStrokePenalty.hpp
    title: "\u4E8C\u5024\u5217\u3078\u306E\u533A\u9593\u4EE3\u51651\u3092\u9AD8\u3005\
      \ K \u56DE\u884C\u3046\u6700\u5927\u4E0D\u4E00\u81F4\u91CD\u307F\u306E\u6700\
      \u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MaximumMinimumMexPartition.hpp
    title: "\u5168\u30D6\u30ED\u30C3\u30AF\u306E MEX \u306E\u6700\u5C0F\u5024\u3092\
      \u6700\u5927\u306B\u3059\u308B\u5206\u5272"
  - icon: ':warning:'
    path: daily/algorithm/PrescribedMaximumSubarrayFill.hpp
    title: "\u81EA\u7531\u306A\u70B9\u3092\u57CB\u3081\u3066\u975E\u7A7A\u533A\u9593\
      \u548C\u306E\u6700\u5927\u3092\u6307\u5B9A\u5024\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ProductCollapseMaximumSum.hpp
    title: "\u4E00\u3064\u306E\u533A\u9593\u3092\u7A4D\u306B\u5727\u7E2E\u3057\u5217\
      \u5168\u4F53\u306E\u548C\u3092\u6700\u5927\u306B\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/LengthCodedSubsequenceBlocks.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthCodedSubsequenceBlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCodedSubsequenceBlocks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ length_coded_best(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> dp(n + 1), stride(n);\n  for (int i = n;\
    \ i-- > 0;) {\n    dp[i] = dp[i + 1];\n    if (a[i] > 0 && a[i] <= n - i - 1)\
    \ {\n      int k = a[i] + 1;\n      if (k + dp[i + k] >= dp[i]) {\n        dp[i]\
    \ = k + dp[i + k];\n        stride[i] = k;\n      }\n    }\n  }\n  std::vector<int>\
    \ ix;\n  for (int i = 0; i < n;) {\n    if (!stride[i]) {\n      ++i;\n      continue;\n\
    \    }\n    int end = i + stride[i];\n    while (i < end) {\n      ix.push_back(i++);\n\
    \    }\n  }\n  return ix;\n}\ninline int length_coded_count(const std::vector<int>\
    \ &a, int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  int\
    \ n = (int)a.size(), b = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] > 0\
    \ && a[i] <= n - 1 - i) {\n      b = std::max(b, a[i]);\n    }\n  }\n  std::vector<int>\
    \ dp(b + 1);\n  dp[0] = 1 % mod;\n  for (int i = n; i-- > 0;) {\n    int head\
    \ = dp[0];\n    if (a[i] > 0 && a[i] <= std::min(b, n - i - 1)) {\n      head\
    \ = (int)((std::int64_t(head) + dp[a[i]]) % mod);\n    }\n    for (int k = std::min(b,\
    \ n - i); k > 0; --k) {\n      dp[k] = (int)((std::int64_t(dp[k]) + dp[k - 1])\
    \ % mod);\n    }\n    dp[0] = head;\n  }\n  return dp[0] ? dp[0] - 1 : mod - 1;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AppendRepeatPointIndex.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppendRepeatPointIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AppendRepeatPointIndex.hpp.html\n\
    #line 10 \"daily/algorithm/AppendRepeatPointIndex.hpp\"\n\nnamespace eez::daily\
    \ {\nclass AppendRepeatPointIndex {\n  using U = std::uint64_t;\n  struct Slice\
    \ {\n    U end, period;\n    int value;\n  };\n  std::vector<Slice> steps_;\n\
    \  static constexpr U limit = std::numeric_limits<U>::max();\n\npublic:\n  U size()\
    \ const { return steps_.empty() ? 0 : steps_.back().end; }\n  void append(int\
    \ x) {\n    U n = size();\n    if (n < limit) {\n      steps_.push_back({n + 1,\
    \ 0, x});\n    }\n  }\n  void repeat(U extra) {\n    U n = size();\n    if (!n\
    \ || !extra || n == limit) {\n      return;\n    }\n    U r = extra > (limit -\
    \ n) / n ? limit : n + n * extra;\n    steps_.push_back({r, n, 0});\n  }\n  int\
    \ at(U i) const {\n    if (i >= size()) {\n      throw std::out_of_range(\"index\
    \ outside representable prefix\");\n    }\n    for (;;) {\n      auto it = std::upper_bound(steps_.begin(),\
    \ steps_.end(), i,\n                                 [](U k, const Slice &x) {\
    \ return k < x.end; });\n      if (!it->period) {\n        return it->value;\n\
    \      }\n      i %= it->period;\n    }\n  }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/LimitedBlueStrokePenalty.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedBlueStrokePenalty.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedBlueStrokePenalty.hpp.html\n\
    #line 9 \"daily/algorithm/LimitedBlueStrokePenalty.hpp\"\n#include <utility>\n\
    #line 11 \"daily/algorithm/LimitedBlueStrokePenalty.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BlueStrokePlan {\n  int penalty;\n  std::vector<std::pair<int, int>>\
    \ strokes;\n};\ninline BlueStrokePlan limited_blue_stroke_penalty(const std::vector<int>\
    \ &a,\n                                                  const std::vector<int>\
    \ &penalty, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != penalty.size() || k < 0) {\n    throw std::invalid_argument(\"invalid costs\
    \ or stroke count\");\n  }\n  int high = 0;\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    if ((a[i] != 0 && a[i] != 1) || penalty[i] < 0) {\n      throw std::invalid_argument(\"\
    invalid color or penalty\");\n    }\n    high = std::max(high, penalty[i]);\n\
    \  }\n  auto scan = [&](int t, std::vector<std::pair<int, int>> *out) {\n    int\
    \ count = 0, l = -1, r = -1;\n    for (int i = 0; i <= (int)a.size(); ++i) {\n\
    \      if (i == (int)a.size() || (!a[i] && penalty[i] > t)) {\n        if (l >=\
    \ 0) {\n          ++count;\n          if (out) {\n            out->emplace_back(l,\
    \ r + 1);\n          }\n          l = -1;\n        }\n      } else if (a[i] &&\
    \ penalty[i] > t) {\n        if (l < 0) {\n          l = i;\n        }\n     \
    \   r = i;\n      }\n    }\n    return count;\n  };\n  int low = 0;\n  while (low\
    \ < high) {\n    int mid = low + (high - low) / 2;\n    if (scan(mid, nullptr)\
    \ <= k) {\n      high = mid;\n    } else {\n      low = mid + 1;\n    }\n  }\n\
    \  BlueStrokePlan z{low, {}};\n  scan(low, &z.strokes);\n  return z;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/PrescribedMaximumSubarrayFill.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedMaximumSubarrayFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMaximumSubarrayFill.hpp.html\n\
    #line 8 \"daily/algorithm/PrescribedMaximumSubarrayFill.hpp\"\n#include <optional>\n\
    #line 11 \"daily/algorithm/PrescribedMaximumSubarrayFill.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::int64_t>>\nprescribed_maximum_subarray_fill(const\
    \ std::vector<std::optional<int>> &a, std::int64_t target) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  if (target < -1000000000000000000LL || target > 1000000000000000000LL) {\n\
    \    throw std::invalid_argument(\"target exceeds supported domain\");\n  }\n\
    \  if (a.empty()) {\n    return std::nullopt;\n  }\n  int n = (int)a.size(), free\
    \ = -1;\n  L plus = 0, carry = 0, top = std::numeric_limits<L>::min();\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (!a[i]) {\n      free = i;\n      carry =\
    \ 0;\n      continue;\n    }\n    plus += std::max(0, *a[i]);\n    carry = std::max<L>(0,\
    \ carry) + *a[i];\n    top = std::max(top, carry);\n  }\n  if (top > target ||\
    \ (free < 0 && top != target)) {\n    return std::nullopt;\n  }\n  L barrier =\
    \ -(plus + (target < 0 ? -target : target) + 1);\n  std::vector<L> v;\n  for (auto\
    \ x : a) {\n    v.push_back(x ? L(*x) : barrier);\n  }\n  if (top < target) {\n\
    \    L s = 0, l = 0, r = 0;\n    for (int i = free - 1; i >= 0 && a[i]; --i) {\n\
    \      s += *a[i];\n      l = std::max(l, s);\n    }\n    s = 0;\n    for (int\
    \ i = free + 1; i < n && a[i]; ++i) {\n      s += *a[i];\n      r = std::max(r,\
    \ s);\n    }\n    v[free] = target - l - r;\n  }\n  return v;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/MaximumMinimumMexPartition.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumMinimumMexPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMinimumMexPartition.hpp.html\n\
    #line 10 \"daily/algorithm/MaximumMinimumMexPartition.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MinimumMexPlan {\n  int mex;\n  std::vector<int> ends;\n};\ninline\
    \ std::optional<MinimumMexPlan> maximum_minimum_mex_partition(const std::vector<int>\
    \ &a,\n                                                                   int\
    \ k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"nonpositive segment count\");\n  }\n\
    \  int n = (int)a.size();\n  if (k > n) {\n    return std::nullopt;\n  }\n  auto\
    \ blocks = [&](int x, std::vector<int> *record) {\n    std::vector<int> seen(x,\
    \ -1);\n    int s = 0, distinct = 0;\n    for (int i = 0; i < n; ++i) {\n    \
    \  int v = a[i];\n      if (v >= 0 && v < x && seen[v] != s) {\n        seen[v]\
    \ = s;\n        ++distinct;\n      }\n      if (distinct == x) {\n        if (record\
    \ && s < k - 1) {\n          record->push_back(i + 1);\n        }\n        ++s;\n\
    \        distinct = 0;\n        if (s == k) {\n          break;\n        }\n \
    \     }\n    }\n    return s;\n  };\n  int l = 0, r = n / k + 1;\n  while (r -\
    \ l > 1) {\n    int mid = l + (r - l) / 2;\n    if (blocks(mid, nullptr) >= k)\
    \ {\n      l = mid;\n    } else {\n      r = mid;\n    }\n  }\n  MinimumMexPlan\
    \ ans{l, {}};\n  blocks(l, &ans.ends);\n  ans.ends.push_back(n);\n  return ans;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GcdChainSingleErasure.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GcdChainSingleErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GcdChainSingleErasure.hpp.html\n\
    #line 7 \"daily/algorithm/GcdChainSingleErasure.hpp\"\n#include <numeric>\n#line\
    \ 11 \"daily/algorithm/GcdChainSingleErasure.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<int> gcd_chain_single_erasure(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ value\");\n    }\n  }\n  int n = (int)a.size(), last = 0, first = -1;\n  for\
    \ (int i = 0; i + 1 < n; ++i) {\n    int h = std::gcd(a[i], a[i + 1]);\n    if\
    \ (last > h) {\n      first = i - 1;\n      break;\n    }\n    last = h;\n  }\n\
    \  if (first < 0) {\n    return -1;\n  }\n  for (int d = first; d <= first + 2;\
    \ ++d) {\n    int prior = -1, g = 0;\n    bool ok = true;\n    for (int i = 0;\
    \ i < n; ++i) {\n      if (i != d) {\n        if (prior >= 0) {\n          int\
    \ h = std::gcd(a[prior], a[i]);\n          if (g > h) {\n            ok = false;\n\
    \            break;\n          }\n          g = h;\n        }\n        prior =\
    \ i;\n      }\n    }\n    if (ok) {\n      return d;\n    }\n  }\n  return std::nullopt;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LastVisitDiscountedRewards.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastVisitDiscountedRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastVisitDiscountedRewards.hpp.html\n\
    #line 7 \"daily/algorithm/LastVisitDiscountedRewards.hpp\"\n#include <functional>\n\
    #line 9 \"daily/algorithm/LastVisitDiscountedRewards.hpp\"\n#include <queue>\n\
    #line 13 \"daily/algorithm/LastVisitDiscountedRewards.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DiscountedVisitPlan {\n  std::int64_t score;\n  std::vector<int> days;\n\
    };\ninline DiscountedVisitPlan last_visit_discounted_rewards(const std::vector<int>\
    \ &a, int k, int d) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0 || d < 0) {\n    throw std::invalid_argument(\"negative cap or rate\");\n\
    \  }\n  using E = std::pair<int, int>;\n  using Q = std::priority_queue<E, std::vector<E>,\
    \ std::greater<E>>;\n  Q q;\n  std::int64_t sum = 0, best = 0;\n  int end = 0;\n\
    \  auto push = [&](int i) {\n    if (a[i] <= 0) {\n      return;\n    }\n    q.emplace(a[i],\
    \ i);\n    sum += a[i];\n    if ((int)q.size() > k) {\n      sum -= q.top().first;\n\
    \      q.pop();\n    }\n  };\n  for (int i = 0; i < (int)a.size(); ++i) {\n  \
    \  push(i);\n    auto s = sum - std::int64_t(d) * (i + 1);\n    if (s > best)\
    \ {\n      best = s;\n      end = i + 1;\n    }\n  }\n  q = Q();\n  sum = 0;\n\
    \  for (int i = 0; i < end; ++i) {\n    push(i);\n  }\n  std::vector<int> ix;\n\
    \  while (!q.empty()) {\n    ix.push_back(q.top().second);\n    q.pop();\n  }\n\
    \  std::sort(ix.begin(), ix.end());\n  return {best, ix};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ProductCollapseMaximumSum.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductCollapseMaximumSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProductCollapseMaximumSum.hpp.html\n\
    #line 11 \"daily/algorithm/ProductCollapseMaximumSum.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ProductCollapsePlan {\n  int left, right;\n  std::optional<std::int64_t>\
    \ sum;\n};\ninline std::optional<ProductCollapsePlan> product_collapse_maximum_sum(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  if (!n) {\n    return std::nullopt;\n\
    \  }\n  std::vector<L> ps(n + 1);\n  std::vector<int> ix;\n  for (int i = 0; i\
    \ < n; ++i) {\n    if (a[i] <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ value\");\n    }\n    ps[i + 1] = ps[i] + a[i];\n    if (a[i] > 1) {\n     \
    \ ix.push_back(i);\n    }\n  }\n  if (ix.empty()) {\n    return ProductCollapsePlan{0,\
    \ 1, ps[n]};\n  }\n  L p = 1, cut = 2 * ps[n];\n  bool big = false;\n  for (int\
    \ i : ix) {\n    if (p > cut / a[i]) {\n      big = true;\n      break;\n    }\n\
    \    p *= a[i];\n  }\n  if (big) {\n    int l = ix.front(), r = ix.back() + 1;\n\
    \    L outside = ps[n] - (ps[r] - ps[l]);\n    L lim = std::numeric_limits<L>::max()\
    \ - outside;\n    p = 1;\n    for (int i : ix) {\n      if (p > lim / a[i]) {\n\
    \        return ProductCollapsePlan{l, r, std::nullopt};\n      }\n      p *=\
    \ a[i];\n    }\n    return ProductCollapsePlan{l, r, outside + p};\n  }\n  ProductCollapsePlan\
    \ z{0, 1, ps[n]};\n  for (int x = 0; x < (int)ix.size(); ++x) {\n    L pr = 1;\n\
    \    for (int y = x; y < (int)ix.size(); ++y) {\n      int i = ix[x], j = ix[y];\n\
    \      pr *= a[j];\n      L s = ps[n] - (ps[j + 1] - ps[i]) + pr;\n      if (s\
    \ > *z.sum) {\n        z = {i, j + 1, s};\n      }\n    }\n  }\n  return z;\n\
    }\n} // namespace eez::daily\n#line 9 \"tests/sequence_transforms/range2_17.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #line 14 \"tests/sequence_transforms/range2_17.cpp\"\n#include <random>\n#include\
    \ <map>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    static bool valid(const V &a) {\n  for (int i = 0; i < (int)a.size();) {\n   \
    \ if (a[i] <= 0 || a[i] > (int)a.size() - i - 1) {\n      return false;\n    }\n\
    \    i += a[i] + 1;\n  }\n  return true;\n}\ntemplate <class T> static L maxsum(const\
    \ std::vector<T> &a) {\n  L best = LLONG_MIN;\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    L s = 0;\n    for (int j = i; j < (int)a.size(); ++j) {\n      s\
    \ += a[j];\n      best = std::max(best, s);\n    }\n  }\n  return best;\n}\nstatic\
    \ bool canfill(const std::vector<std::optional<int>> &v, int k, int i, V &w) {\n\
    \  if (i == (int)v.size()) {\n    return maxsum(w) == k;\n  }\n  if (v[i]) {\n\
    \    w[i] = *v[i];\n    return canfill(v, k, i + 1, w);\n  }\n  for (int x = -16;\
    \ x <= 8; ++x) {\n    w[i] = x;\n    if (canfill(v, k, i + 1, w)) {\n      return\
    \ true;\n    }\n  }\n  return false;\n}\nstatic int mex(const V &a, int l, int\
    \ r) {\n  int q = 0;\n  for (;; ++q) {\n    if (std::find(a.begin() + l, a.begin()\
    \ + r, q) == a.begin() + r) {\n      return q;\n    }\n  }\n}\nint main() {\n\
    \  std::mt19937 g(1703117);\n  int cnt = 0;\n  for (int rep = 0; rep < 450; ++rep)\
    \ {\n    int n = g() % 9;\n    V a(n);\n    for (int &x : a) {\n      x = int(g()\
    \ % 9) - 3;\n    }\n    int longest = 0, ways = 0;\n    for (int mask = 0; mask\
    \ < (1 << n); ++mask) {\n      V w;\n      for (int i = 0; i < n; ++i) {\n   \
    \     if (mask >> i & 1) {\n          w.push_back(a[i]);\n        }\n      }\n\
    \      if (valid(w)) {\n        longest = std::max(longest, (int)w.size());\n\
    \        ways += mask != 0;\n      }\n    }\n    auto ix = length_coded_best(a);\n\
    \    V w;\n    for (int x : ix) {\n      w.push_back(a[x]);\n    }\n    int mod\
    \ = 1 + g() % 17;\n    assert(valid(w) && (int)w.size() == longest && std::is_sorted(ix.begin(),\
    \ ix.end()) &&\n           length_coded_count(a, mod) == ways % mod);\n    ++cnt;\n\
    \    AppendRepeatPointIndex aidx;\n    V expanded;\n    for (int t = 0; t < 9;\
    \ ++t) {\n      if (expanded.size() > 150 || g() % 2) {\n        int x = int(g()\
    \ % 7) - 3;\n        aidx.append(x);\n        expanded.push_back(x);\n      }\
    \ else {\n        int ex = g() % 4;\n        aidx.repeat(ex);\n        auto copy\
    \ = expanded;\n        for (int k = 0; k < ex; ++k) {\n          expanded.insert(expanded.end(),\
    \ copy.begin(), copy.end());\n        }\n      }\n      assert(aidx.size() ==\
    \ expanded.size());\n      for (int j = 0; j < (int)expanded.size(); ++j) {\n\
    \        assert(aidx.at(j) == expanded[j]);\n      }\n      ++cnt;\n    }\n  \
    \  V target(n), price(n);\n    for (int j = 0; j < n; ++j) {\n      target[j]\
    \ = g() % 2;\n      price[j] = g() % 12;\n    }\n    int k = g() % 6, best = INT_MAX;\n\
    \    for (int mask = 0; mask < (1 << n); ++mask) {\n      int runs = 0, mx = 0;\n\
    \      for (int j = 0; j < n; ++j) {\n        int b = mask >> j & 1;\n       \
    \ if (b && (!j || !(mask >> (j - 1) & 1))) {\n          ++runs;\n        }\n \
    \       if (b != target[j]) {\n          mx = std::max(mx, price[j]);\n      \
    \  }\n      }\n      if (runs <= k) {\n        best = std::min(best, mx);\n  \
    \    }\n    }\n    auto blue = limited_blue_stroke_penalty(target, price, k);\n\
    \    assert(blue.penalty == best && (int)blue.strokes.size() <= k);\n    V painted(n);\n\
    \    for (auto [l, r] : blue.strokes) {\n      assert(l >= 0 && l < r && r <=\
    \ n);\n      std::fill(painted.begin() + l, painted.begin() + r, 1);\n    }\n\
    \    for (int j = 0; j < n; ++j) {\n      assert(painted[j] == target[j] || price[j]\
    \ <= best);\n    }\n    ++cnt;\n    int sn = g() % 5;\n    std::vector<std::optional<int>>\
    \ free(sn);\n    int freecnt = 0;\n    for (auto &x : free) {\n      if (g() %\
    \ 3 || freecnt == 2) {\n        x = int(g() % 5) - 2;\n      } else {\n      \
    \  ++freecnt;\n      }\n    }\n    V literal(sn);\n    for (int goal = -3; goal\
    \ <= 4; ++goal) {\n      auto filled = prescribed_maximum_subarray_fill(free,\
    \ goal);\n      assert(bool(filled) == canfill(free, goal, 0, literal));\n   \
    \   if (filled) {\n        for (int j = 0; j < sn; ++j) {\n          assert(!free[j]\
    \ || (*filled)[j] == *free[j]);\n        }\n        assert(maxsum(*filled) ==\
    \ goal);\n      }\n      ++cnt;\n    }\n    for (int d = 1; d <= n + 1; ++d) {\n\
    \      int result = -1;\n      if (n) {\n        for (int mask = 0; mask < (1\
    \ << (n - 1)); ++mask) {\n          if (std::popcount((unsigned)mask) != d - 1)\
    \ {\n            continue;\n          }\n          int score = n + 1, l = 0;\n\
    \          for (int i = 0; i < n; ++i) {\n            if (i == n - 1 || (mask\
    \ >> i & 1)) {\n              score = std::min(score, mex(a, l, i + 1));\n   \
    \           l = i + 1;\n            }\n          }\n          result = std::max(result,\
    \ score);\n        }\n      }\n      auto mp = maximum_minimum_mex_partition(a,\
    \ d);\n      assert(bool(mp) == (result >= 0));\n      if (mp) {\n        int\
    \ l = 0, mx = n + 1;\n        assert((int)mp->ends.size() == d);\n        for\
    \ (int r : mp->ends) {\n          assert(l < r && r <= n);\n          mx = std::min(mx,\
    \ mex(a, l, r));\n          l = r;\n        }\n        assert(l == n && mp->mex\
    \ == result && mx == result);\n      }\n      ++cnt;\n    }\n    V pos(n);\n \
    \   for (auto &x : pos) {\n      x = 1 + g() % 11;\n    }\n    auto chain = gcd_chain_single_erasure(pos);\n\
    \    auto sorted = [&](int d) {\n      V keep;\n      for (int i = 0; i < n; ++i)\
    \ {\n        if (i != d) {\n          keep.push_back(pos[i]);\n        }\n   \
    \   }\n      V gc;\n      for (int i = 1; i < (int)keep.size(); ++i) {\n     \
    \   gc.push_back(std::gcd(keep[i - 1], keep[i]));\n      }\n      return std::is_sorted(gc.begin(),\
    \ gc.end());\n    };\n    bool possible = false;\n    for (int d = -1; d < n;\
    \ ++d) {\n      possible |= sorted(d);\n    }\n    assert(bool(chain) == possible);\n\
    \    if (chain) {\n      assert(*chain >= -1 && *chain < n && sorted(*chain));\n\
    \    }\n    ++cnt;\n    int cap = g() % 8, decay = g() % 6;\n    L high = 0;\n\
    \    for (int mask = 0; mask < (1 << n); ++mask) {\n      if (std::popcount((unsigned)mask)\
    \ <= cap) {\n        int day = 0;\n        L score = 0;\n        for (int i =\
    \ 0; i < n; ++i) {\n          if (mask >> i & 1) {\n            score += a[i]\
    \ - decay * (i + 1 - day);\n            day = i + 1;\n          }\n        }\n\
    \        high = std::max(high, score);\n      }\n    }\n    auto plan = last_visit_discounted_rewards(a,\
    \ cap, decay);\n    int last = 0;\n    L score = 0;\n    for (int i : plan.days)\
    \ {\n      assert(last <= i && i < n);\n      score += a[i] - decay * (i + 1 -\
    \ last);\n      last = i + 1;\n    }\n    assert(plan.score == high && score ==\
    \ high && (int)plan.days.size() <= cap);\n    ++cnt;\n    L maximum = LLONG_MIN;\n\
    \    auto pc = product_collapse_maximum_sum(pos);\n    L sum = std::accumulate(pos.begin(),\
    \ pos.end(), L(0));\n    for (int i = 0; i < n; ++i) {\n      L p = 1, inside\
    \ = 0;\n      for (int j = i; j < n; ++j) {\n        p *= pos[j];\n        inside\
    \ += pos[j];\n        maximum = std::max(maximum, sum - inside + p);\n      }\n\
    \    }\n    assert(bool(pc) == (n > 0));\n    if (pc) {\n      L v = sum, pr =\
    \ 1;\n      for (int i = pc->left; i < pc->right; ++i) {\n        pr *= pos[i];\n\
    \        v -= pos[i];\n      }\n      assert(v + pr == maximum && pc->sum == maximum);\n\
    \    }\n    ++cnt;\n  }\n  AppendRepeatPointIndex ix;\n  ix.append(2);\n  ix.append(9);\n\
    \  ix.repeat(UINT64_MAX);\n  ix.append(-1);\n  assert(ix.size() == UINT64_MAX\
    \ && ix.at(UINT64_MAX - 1) == 2);\n  auto pc = product_collapse_maximum_sum(V(90,\
    \ 2));\n  assert(pc && pc->left == 0 && pc->right == 90 && !pc->sum);\n  assert(gcd_chain_single_erasure({12,\
    \ 12, 3, 3, 2, 2}) == std::nullopt);\n  cnt += 3;\n  std::cout << cnt << \" range\
    \ edit 17 oracle comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/LengthCodedSubsequenceBlocks.hpp\"\n#include \"\
    daily/algorithm/AppendRepeatPointIndex.hpp\"\n#include \"daily/algorithm/LimitedBlueStrokePenalty.hpp\"\
    \n#include \"daily/algorithm/PrescribedMaximumSubarrayFill.hpp\"\n#include \"\
    daily/algorithm/MaximumMinimumMexPartition.hpp\"\n#include \"daily/algorithm/GcdChainSingleErasure.hpp\"\
    \n#include \"daily/algorithm/LastVisitDiscountedRewards.hpp\"\n#include \"daily/algorithm/ProductCollapseMaximumSum.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\n#include <map>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nstatic bool valid(const\
    \ V &a) {\n  for (int i = 0; i < (int)a.size();) {\n    if (a[i] <= 0 || a[i]\
    \ > (int)a.size() - i - 1) {\n      return false;\n    }\n    i += a[i] + 1;\n\
    \  }\n  return true;\n}\ntemplate <class T> static L maxsum(const std::vector<T>\
    \ &a) {\n  L best = LLONG_MIN;\n  for (int i = 0; i < (int)a.size(); ++i) {\n\
    \    L s = 0;\n    for (int j = i; j < (int)a.size(); ++j) {\n      s += a[j];\n\
    \      best = std::max(best, s);\n    }\n  }\n  return best;\n}\nstatic bool canfill(const\
    \ std::vector<std::optional<int>> &v, int k, int i, V &w) {\n  if (i == (int)v.size())\
    \ {\n    return maxsum(w) == k;\n  }\n  if (v[i]) {\n    w[i] = *v[i];\n    return\
    \ canfill(v, k, i + 1, w);\n  }\n  for (int x = -16; x <= 8; ++x) {\n    w[i]\
    \ = x;\n    if (canfill(v, k, i + 1, w)) {\n      return true;\n    }\n  }\n \
    \ return false;\n}\nstatic int mex(const V &a, int l, int r) {\n  int q = 0;\n\
    \  for (;; ++q) {\n    if (std::find(a.begin() + l, a.begin() + r, q) == a.begin()\
    \ + r) {\n      return q;\n    }\n  }\n}\nint main() {\n  std::mt19937 g(1703117);\n\
    \  int cnt = 0;\n  for (int rep = 0; rep < 450; ++rep) {\n    int n = g() % 9;\n\
    \    V a(n);\n    for (int &x : a) {\n      x = int(g() % 9) - 3;\n    }\n   \
    \ int longest = 0, ways = 0;\n    for (int mask = 0; mask < (1 << n); ++mask)\
    \ {\n      V w;\n      for (int i = 0; i < n; ++i) {\n        if (mask >> i &\
    \ 1) {\n          w.push_back(a[i]);\n        }\n      }\n      if (valid(w))\
    \ {\n        longest = std::max(longest, (int)w.size());\n        ways += mask\
    \ != 0;\n      }\n    }\n    auto ix = length_coded_best(a);\n    V w;\n    for\
    \ (int x : ix) {\n      w.push_back(a[x]);\n    }\n    int mod = 1 + g() % 17;\n\
    \    assert(valid(w) && (int)w.size() == longest && std::is_sorted(ix.begin(),\
    \ ix.end()) &&\n           length_coded_count(a, mod) == ways % mod);\n    ++cnt;\n\
    \    AppendRepeatPointIndex aidx;\n    V expanded;\n    for (int t = 0; t < 9;\
    \ ++t) {\n      if (expanded.size() > 150 || g() % 2) {\n        int x = int(g()\
    \ % 7) - 3;\n        aidx.append(x);\n        expanded.push_back(x);\n      }\
    \ else {\n        int ex = g() % 4;\n        aidx.repeat(ex);\n        auto copy\
    \ = expanded;\n        for (int k = 0; k < ex; ++k) {\n          expanded.insert(expanded.end(),\
    \ copy.begin(), copy.end());\n        }\n      }\n      assert(aidx.size() ==\
    \ expanded.size());\n      for (int j = 0; j < (int)expanded.size(); ++j) {\n\
    \        assert(aidx.at(j) == expanded[j]);\n      }\n      ++cnt;\n    }\n  \
    \  V target(n), price(n);\n    for (int j = 0; j < n; ++j) {\n      target[j]\
    \ = g() % 2;\n      price[j] = g() % 12;\n    }\n    int k = g() % 6, best = INT_MAX;\n\
    \    for (int mask = 0; mask < (1 << n); ++mask) {\n      int runs = 0, mx = 0;\n\
    \      for (int j = 0; j < n; ++j) {\n        int b = mask >> j & 1;\n       \
    \ if (b && (!j || !(mask >> (j - 1) & 1))) {\n          ++runs;\n        }\n \
    \       if (b != target[j]) {\n          mx = std::max(mx, price[j]);\n      \
    \  }\n      }\n      if (runs <= k) {\n        best = std::min(best, mx);\n  \
    \    }\n    }\n    auto blue = limited_blue_stroke_penalty(target, price, k);\n\
    \    assert(blue.penalty == best && (int)blue.strokes.size() <= k);\n    V painted(n);\n\
    \    for (auto [l, r] : blue.strokes) {\n      assert(l >= 0 && l < r && r <=\
    \ n);\n      std::fill(painted.begin() + l, painted.begin() + r, 1);\n    }\n\
    \    for (int j = 0; j < n; ++j) {\n      assert(painted[j] == target[j] || price[j]\
    \ <= best);\n    }\n    ++cnt;\n    int sn = g() % 5;\n    std::vector<std::optional<int>>\
    \ free(sn);\n    int freecnt = 0;\n    for (auto &x : free) {\n      if (g() %\
    \ 3 || freecnt == 2) {\n        x = int(g() % 5) - 2;\n      } else {\n      \
    \  ++freecnt;\n      }\n    }\n    V literal(sn);\n    for (int goal = -3; goal\
    \ <= 4; ++goal) {\n      auto filled = prescribed_maximum_subarray_fill(free,\
    \ goal);\n      assert(bool(filled) == canfill(free, goal, 0, literal));\n   \
    \   if (filled) {\n        for (int j = 0; j < sn; ++j) {\n          assert(!free[j]\
    \ || (*filled)[j] == *free[j]);\n        }\n        assert(maxsum(*filled) ==\
    \ goal);\n      }\n      ++cnt;\n    }\n    for (int d = 1; d <= n + 1; ++d) {\n\
    \      int result = -1;\n      if (n) {\n        for (int mask = 0; mask < (1\
    \ << (n - 1)); ++mask) {\n          if (std::popcount((unsigned)mask) != d - 1)\
    \ {\n            continue;\n          }\n          int score = n + 1, l = 0;\n\
    \          for (int i = 0; i < n; ++i) {\n            if (i == n - 1 || (mask\
    \ >> i & 1)) {\n              score = std::min(score, mex(a, l, i + 1));\n   \
    \           l = i + 1;\n            }\n          }\n          result = std::max(result,\
    \ score);\n        }\n      }\n      auto mp = maximum_minimum_mex_partition(a,\
    \ d);\n      assert(bool(mp) == (result >= 0));\n      if (mp) {\n        int\
    \ l = 0, mx = n + 1;\n        assert((int)mp->ends.size() == d);\n        for\
    \ (int r : mp->ends) {\n          assert(l < r && r <= n);\n          mx = std::min(mx,\
    \ mex(a, l, r));\n          l = r;\n        }\n        assert(l == n && mp->mex\
    \ == result && mx == result);\n      }\n      ++cnt;\n    }\n    V pos(n);\n \
    \   for (auto &x : pos) {\n      x = 1 + g() % 11;\n    }\n    auto chain = gcd_chain_single_erasure(pos);\n\
    \    auto sorted = [&](int d) {\n      V keep;\n      for (int i = 0; i < n; ++i)\
    \ {\n        if (i != d) {\n          keep.push_back(pos[i]);\n        }\n   \
    \   }\n      V gc;\n      for (int i = 1; i < (int)keep.size(); ++i) {\n     \
    \   gc.push_back(std::gcd(keep[i - 1], keep[i]));\n      }\n      return std::is_sorted(gc.begin(),\
    \ gc.end());\n    };\n    bool possible = false;\n    for (int d = -1; d < n;\
    \ ++d) {\n      possible |= sorted(d);\n    }\n    assert(bool(chain) == possible);\n\
    \    if (chain) {\n      assert(*chain >= -1 && *chain < n && sorted(*chain));\n\
    \    }\n    ++cnt;\n    int cap = g() % 8, decay = g() % 6;\n    L high = 0;\n\
    \    for (int mask = 0; mask < (1 << n); ++mask) {\n      if (std::popcount((unsigned)mask)\
    \ <= cap) {\n        int day = 0;\n        L score = 0;\n        for (int i =\
    \ 0; i < n; ++i) {\n          if (mask >> i & 1) {\n            score += a[i]\
    \ - decay * (i + 1 - day);\n            day = i + 1;\n          }\n        }\n\
    \        high = std::max(high, score);\n      }\n    }\n    auto plan = last_visit_discounted_rewards(a,\
    \ cap, decay);\n    int last = 0;\n    L score = 0;\n    for (int i : plan.days)\
    \ {\n      assert(last <= i && i < n);\n      score += a[i] - decay * (i + 1 -\
    \ last);\n      last = i + 1;\n    }\n    assert(plan.score == high && score ==\
    \ high && (int)plan.days.size() <= cap);\n    ++cnt;\n    L maximum = LLONG_MIN;\n\
    \    auto pc = product_collapse_maximum_sum(pos);\n    L sum = std::accumulate(pos.begin(),\
    \ pos.end(), L(0));\n    for (int i = 0; i < n; ++i) {\n      L p = 1, inside\
    \ = 0;\n      for (int j = i; j < n; ++j) {\n        p *= pos[j];\n        inside\
    \ += pos[j];\n        maximum = std::max(maximum, sum - inside + p);\n      }\n\
    \    }\n    assert(bool(pc) == (n > 0));\n    if (pc) {\n      L v = sum, pr =\
    \ 1;\n      for (int i = pc->left; i < pc->right; ++i) {\n        pr *= pos[i];\n\
    \        v -= pos[i];\n      }\n      assert(v + pr == maximum && pc->sum == maximum);\n\
    \    }\n    ++cnt;\n  }\n  AppendRepeatPointIndex ix;\n  ix.append(2);\n  ix.append(9);\n\
    \  ix.repeat(UINT64_MAX);\n  ix.append(-1);\n  assert(ix.size() == UINT64_MAX\
    \ && ix.at(UINT64_MAX - 1) == 2);\n  auto pc = product_collapse_maximum_sum(V(90,\
    \ 2));\n  assert(pc && pc->left == 0 && pc->right == 90 && !pc->sum);\n  assert(gcd_chain_single_erasure({12,\
    \ 12, 3, 3, 2, 2}) == std::nullopt);\n  cnt += 3;\n  std::cout << cnt << \" range\
    \ edit 17 oracle comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/LengthCodedSubsequenceBlocks.hpp
  - daily/algorithm/AppendRepeatPointIndex.hpp
  - daily/algorithm/LimitedBlueStrokePenalty.hpp
  - daily/algorithm/PrescribedMaximumSubarrayFill.hpp
  - daily/algorithm/MaximumMinimumMexPartition.hpp
  - daily/algorithm/GcdChainSingleErasure.hpp
  - daily/algorithm/LastVisitDiscountedRewards.hpp
  - daily/algorithm/ProductCollapseMaximumSum.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_17.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_17.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_17.cpp
- /library/tests/sequence_transforms/range2_17.cpp.html
title: tests/sequence_transforms/range2_17.cpp
---
