---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BalancedBlockingCost.hpp
    title: "\u6D88\u53BB\u8CBB\u3068\u6B8B\u5B58\u5404\u9023\u7D9A\u533A\u9593\u548C\
      \u306E\u5927\u304D\u3044\u65B9\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FirstOpenStackBank.hpp
    title: "\u5DE6\u306E\u7A7A\u304D\u3078\u7A4D\u307F\u53F3\u306E\u975E\u7A7A\u304B\
      \u3089\u4E0B\u308D\u3059\u30B9\u30BF\u30C3\u30AF\u5217\u3092\u7BA1\u7406"
  - icon: ':warning:'
    path: daily/algorithm/FrontThreePairErasure.hpp
    title: "\u5148\u982D\u4E09\u70B9\u306E\u3046\u3061\u4E8C\u70B9\u305A\u3064\u6D88\
      \u3057\u652F\u6255\u3046\u6700\u5927\u5024\u306E\u5408\u8A08\u3092\u6700\u5C0F\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/LeafMaximumMergeProduct.hpp
    title: "\u8449\u306E\u9806\u756A\u3092\u4FDD\u3063\u3066\u5B50\u5B6B\u6700\u5927\
      \u5024\u306E\u7A4D\u306B\u3088\u308B\u6728\u306E\u5408\u8A08\u3092\u6700\u5C0F\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/LexicographicPrefixPurchase.hpp
    title: "\u63A5\u982D\u8F9E\u3092\u4E88\u7B97\u5185\u3067\u8CB7\u3063\u3066\u5F97\
      \u308B\u52A0\u7B97\u5217\u3092\u8F9E\u66F8\u9806\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedBookShelfHeight.hpp
    title: "\u9806\u5E8F\u3092\u4FDD\u3063\u3066\u672C\u68DA\u306B\u8A70\u3081\u308B\
      \u7DCF\u6BB5\u9AD8\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleMealIntervalSchedule.hpp
    title: "\u5404\u6765\u8A2A\u533A\u9593\u3092\u4E00\u56DE\u307E\u3067\u7D66\u990C\
      \u3057\u5408\u8A08\u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StrictlySortedMultiples.hpp
    title: "\u4F4D\u7F6E\u56FA\u6709\u306E\u4E00\u6B69\u5E45\u3067\u5897\u6E1B\u3057\
      \u3066\u72ED\u7FA9\u5897\u52A0\u5217\u3092\u6700\u5C11\u624B\u3067\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/XorMembershipFlipIndex.hpp
    title: "\u533A\u9593\u53CD\u8EE2\u3059\u308B\u6240\u5C5E\u30DE\u30B9\u30AF\u3054\
      \u3068\u306B\u5404\u7D44\u306EXOR\u3092\u7B54\u3048\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/LexicographicPrefixPurchase.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicPrefixPurchase.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicPrefixPurchase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ lexicographic_prefix_purchase(const std::vector<int> &a,\n                 \
    \                                               std::uint64_t budget) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> last;\n  for (int i = n - 1; i >= 0; --i) {\n    if (a[i]\
    \ <= 0) {\n      throw std::invalid_argument(\"positive prices required\");\n\
    \    }\n    if (last.empty() || a[i] < a[last.back()]) {\n      last.push_back(i);\n\
    \    }\n  }\n  std::reverse(last.begin(), last.end());\n  std::vector<std::uint64_t>\
    \ out(n);\n  int l = 0, prev = 0;\n  std::uint64_t count = std::numeric_limits<std::uint64_t>::max();\n\
    \  for (int r : last) {\n    auto delta = static_cast<unsigned>(a[r] - prev);\n\
    \    count = std::min(count, budget / delta);\n    budget -= count * delta;\n\
    \    std::fill(out.begin() + l, out.begin() + r + 1, count);\n    l = r + 1;\n\
    \    prev = a[r];\n  }\n  return out;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/StrictlySortedMultiples.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictlySortedMultiples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlySortedMultiples.hpp.html\n\
    #line 10 \"daily/algorithm/StrictlySortedMultiples.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SortedMultiplePlan {\n  std::int64_t steps;\n  std::vector<std::int64_t>\
    \ multiplier;\n};\ninline SortedMultiplePlan strictly_sorted_multiples(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ step\");\n    }\n  }\n  int n = static_cast<int>(a.size());\n  if (!n) {\n \
    \   return {0, {}};\n  }\n  auto lim = std::numeric_limits<std::int64_t>::max();\n\
    \  SortedMultiplePlan best{lim, {}};\n  bool found = false;\n  for (int p = 0;\
    \ p < n; ++p) {\n    std::vector<std::int64_t> m(n);\n    std::int64_t s = 0;\n\
    \    bool ok = true;\n    for (int direction : {-1, 1}) {\n      std::int64_t\
    \ prev = 0;\n      for (int j = p + direction; j >= 0 && j < n; j += direction)\
    \ {\n        auto t = prev / a[j] + 1;\n        if (t > lim - s || (found && s\
    \ + t >= best.steps)) {\n          ok = false;\n          break;\n        }\n\
    \        s += t;\n        m[j] = t * direction;\n        prev = t * a[j];\n  \
    \    }\n      if (!ok) {\n        break;\n      }\n    }\n    if (ok && (!found\
    \ || s < best.steps)) {\n      found = true;\n      best = {s, std::move(m)};\n\
    \    }\n  }\n  if (!found) {\n    throw std::overflow_error(\"minimum cost exceeds\
    \ int64\");\n  }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleMealIntervalSchedule.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMealIntervalSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMealIntervalSchedule.hpp.html\n\
    #line 10 \"daily/algorithm/SingleMealIntervalSchedule.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MealVisit {\n  int left, right, reward;\n};\nstruct SingleMealPlan\
    \ {\n  std::int64_t reward;\n  std::vector<int> days;\n};\ninline SingleMealPlan\
    \ single_meal_interval_schedule(int days, const std::vector<MealVisit> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (days < 0)\
    \ {\n    throw std::invalid_argument(\"negative days\");\n  }\n  if (days > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"too many days\");\n  }\n  std::vector<std::int64_t>\
    \ money(days + 1), d(days + 1);\n  std::vector<int> ends(days);\n  for (auto [l,\
    \ r, v] : a) {\n    if (l < 0 || r > days || l >= r || v < 0) {\n      throw std::invalid_argument(\"\
    invalid visit\");\n    }\n    money[l] += v;\n    money[r] -= v;\n    ends[l]\
    \ = std::max(ends[l], r);\n  }\n  for (int i = 0; i < days; ++i) {\n    if (i)\
    \ {\n      money[i] += money[i - 1];\n      ends[i] = std::max(ends[i], ends[i\
    \ - 1]);\n    }\n    ends[i] = std::max(ends[i], i + 1);\n  }\n  std::vector<bool>\
    \ take(days);\n  for (int i = days - 1; i >= 0; --i) {\n    auto yes = money[i]\
    \ + d[ends[i]];\n    take[i] = yes > d[i + 1];\n    d[i] = std::max(yes, d[i +\
    \ 1]);\n  }\n  SingleMealPlan out{d[0], {}};\n  for (int i = 0; i < days;) {\n\
    \    if (take[i]) {\n      out.days.push_back(i);\n      i = ends[i];\n    } else\
    \ {\n      ++i;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/BalancedBlockingCost.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedBlockingCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBlockingCost.hpp.html\n\
    #line 7 \"daily/algorithm/BalancedBlockingCost.hpp\"\n#include <deque>\n#line\
    \ 10 \"daily/algorithm/BalancedBlockingCost.hpp\"\n#include <utility>\n#line 12\
    \ \"daily/algorithm/BalancedBlockingCost.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ BlockingCostPlan {\n  std::int64_t limit;\n  std::vector<int> removed;\n};\n\
    inline BlockingCostPlan balanced_blocking_cost(const std::vector<int> &a,\n  \
    \                                             const std::vector<int> &fee) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != fee.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::vector<std::int64_t> prefix(n\
    \ + 1);\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0 || fee[i] < 0) {\n\
    \      throw std::invalid_argument(\"negative weight or fee\");\n    }\n    prefix[i\
    \ + 1] = prefix[i] + a[i];\n  }\n  auto solve = [&](std::int64_t x, std::vector<int>\
    \ *parent) {\n    std::deque<std::pair<int, std::int64_t>> q{{-1, 0}};\n    std::int64_t\
    \ cost = 0;\n    for (int i = 0; i <= n; ++i) {\n      while (prefix[i] - prefix[q.front().first\
    \ + 1] > x) {\n        q.pop_front();\n      }\n      if (parent) {\n        (*parent)[i]\
    \ = q.front().first;\n      }\n      cost = q.front().second + (i < n ? fee[i]\
    \ : 0);\n      while (!q.empty() && q.back().second >= cost) {\n        q.pop_back();\n\
    \      }\n      q.emplace_back(i, cost);\n    }\n    return cost <= x;\n  };\n\
    \  std::int64_t lo = 0, hi = prefix.back();\n  while (lo < hi) {\n    auto mid\
    \ = lo + (hi - lo) / 2;\n    if (solve(mid, nullptr)) {\n      hi = mid;\n   \
    \ } else {\n      lo = mid + 1;\n    }\n  }\n  std::vector<int> par(n + 1);\n\
    \  solve(lo, &par);\n  std::vector<int> out;\n  for (int p = par[n]; p >= 0; p\
    \ = par[p]) {\n    out.push_back(p);\n  }\n  std::reverse(out.begin(), out.end());\n\
    \  return {lo, out};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/XorMembershipFlipIndex.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/XorMembershipFlipIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/XorMembershipFlipIndex.hpp.html\n\
    #line 5 \"daily/algorithm/XorMembershipFlipIndex.hpp\"\n#include <array>\n#line\
    \ 11 \"daily/algorithm/XorMembershipFlipIndex.hpp\"\n\nnamespace eez::daily {\n\
    class XorMembershipFlipIndex {\n  std::vector<std::uint32_t> pref_;\n  std::array<std::uint32_t,\
    \ 2> totals_{};\n\npublic:\n  XorMembershipFlipIndex(const std::vector<std::uint32_t>\
    \ &a, const std::vector<bool> &bits) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (a.size() != bits.size()) {\n      throw std::invalid_argument(\"different lengths\"\
    );\n    }\n    pref_.resize(a.size() + 1);\n    for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n      pref_[i + 1] = pref_[i] ^ a[i];\n      totals_[bits[i]] ^= a[i];\n\
    \    }\n  }\n  void flip(int l, int r) {\n    if (l < 0 || l > r || static_cast<std::size_t>(r)\
    \ >= pref_.size()) {\n      throw std::out_of_range(\"invalid interval\");\n \
    \   }\n    auto v = pref_[l] ^ pref_[r];\n    totals_[0] ^= v;\n    totals_[1]\
    \ ^= v;\n  }\n  std::uint32_t value(bool group) const { return totals_[group];\
    \ }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FrontThreePairErasure.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FrontThreePairErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FrontThreePairErasure.hpp.html\n\
    #line 10 \"daily/algorithm/FrontThreePairErasure.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::int64_t front_three_pair_erasure(const std::vector<int> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  if (!n) {\n    return 0;\n  }\n  int base = 1 + (n - 1) / 2 * 2;\n  std::vector<std::int64_t>\
    \ dp(n), next(n);\n  for (int j = 0; j < base; ++j) {\n    dp[j] = base < n ?\
    \ std::max(a[j], a[base]) : a[j];\n  }\n  for (int i = base - 2; i >= 1; i -=\
    \ 2) {\n    for (int j = 0; j < i; ++j) {\n      next[j] = std::min({dp[j] + std::max(a[i],\
    \ a[i + 1]), dp[i] + std::max(a[j], a[i + 1]),\n                          dp[i\
    \ + 1] + std::max(a[j], a[i])});\n    }\n    dp.swap(next);\n  }\n  return dp[0];\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedBookShelfHeight.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBookShelfHeight.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBookShelfHeight.hpp.html\n\
    #line 8 \"daily/algorithm/OrderedBookShelfHeight.hpp\"\n#include <optional>\n\
    #line 12 \"daily/algorithm/OrderedBookShelfHeight.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BookShelfPlan {\n  std::int64_t height;\n  std::vector<int> ends;\n\
    };\ninline std::optional<BookShelfPlan>\nordered_book_shelf_height(const std::vector<std::pair<int,\
    \ int>> &a, int width) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (width\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive shelf width\");\n  }\n\
    \  bool can = true;\n  for (auto [w, h] : a) {\n    if (w <= 0 || h < 0) {\n \
    \     throw std::invalid_argument(\"invalid book\");\n    }\n    can &= w <= width;\n\
    \  }\n  if (!can) {\n    return std::nullopt;\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> par(n + 1);\n  std::vector<std::int64_t> dp(n + 1);\n  for\
    \ (int r = 1; r <= n; ++r) {\n    dp[r] = std::numeric_limits<std::int64_t>::max();\n\
    \    int h = 0;\n    std::int64_t w = 0;\n    for (int l = r - 1; l >= 0; --l)\
    \ {\n      w += a[l].first;\n      if (w > width) {\n        break;\n      }\n\
    \      h = std::max(h, a[l].second);\n      auto v = dp[l] + h;\n      if (v <\
    \ dp[r]) {\n        dp[r] = v;\n        par[r] = l;\n      }\n    }\n  }\n  std::vector<int>\
    \ out;\n  for (int r = n; r; r = par[r]) {\n    out.push_back(r);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  return BookShelfPlan{dp[n], out};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/LeafMaximumMergeProduct.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafMaximumMergeProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeafMaximumMergeProduct.hpp.html\n\
    #line 10 \"daily/algorithm/LeafMaximumMergeProduct.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::int64_t leaf_maximum_merge_product(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"positive leaf\
    \ values required\");\n    }\n  }\n  std::vector<std::int64_t> st{std::numeric_limits<std::int64_t>::max()};\n\
    \  std::int64_t sum = 0;\n  auto pay = [&](std::int64_t value) {\n    if (value\
    \ > std::numeric_limits<std::int64_t>::max() - sum) {\n      throw std::overflow_error(\"\
    minimum cost too large\");\n    }\n    sum += value;\n  };\n  for (int x : a)\
    \ {\n    while (st.back() <= x) {\n      auto v = st.back();\n      st.pop_back();\n\
    \      pay(v * std::min<std::int64_t>(st.back(), x));\n    }\n    st.push_back(x);\n\
    \  }\n  while (st.size() > 2) {\n    auto v = st.back();\n    st.pop_back();\n\
    \    pay(v * st.back());\n  }\n  return sum;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/FirstOpenStackBank.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstOpenStackBank.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstOpenStackBank.hpp.html\n\
    #line 7 \"daily/algorithm/FirstOpenStackBank.hpp\"\n#include <set>\n#line 10 \"\
    daily/algorithm/FirstOpenStackBank.hpp\"\n\nnamespace eez::daily {\nclass FirstOpenStackBank\
    \ {\n  int capacity_;\n  std::vector<std::vector<int>> stacks_;\n  std::set<int>\
    \ available_;\n\npublic:\n  explicit FirstOpenStackBank(int capacity) : capacity_(capacity)\
    \ {\n    if (capacity <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ capacity\");\n    }\n  }\n  void push(int value) {\n    int i;\n    if (available_.empty())\
    \ {\n      if (stacks_.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n        throw std::length_error(\"too many stacks\");\n      }\n  \
    \    i = static_cast<int>(stacks_.size());\n      stacks_.emplace_back();\n  \
    \    available_.insert(i);\n    } else {\n      i = *available_.begin();\n   \
    \ }\n    stacks_[i].push_back(value);\n    if (static_cast<int>(stacks_[i].size())\
    \ == capacity_) {\n      available_.erase(i);\n    }\n  }\n  std::optional<int>\
    \ pop_at(int i) {\n    if (i < 0 || static_cast<std::size_t>(i) >= stacks_.size()\
    \ || stacks_[i].empty()) {\n      return std::nullopt;\n    }\n    int v = stacks_[i].back();\n\
    \    stacks_[i].pop_back();\n    available_.insert(i);\n    while (!stacks_.empty()\
    \ && stacks_.back().empty()) {\n      available_.erase(static_cast<int>(stacks_.size())\
    \ - 1);\n      stacks_.pop_back();\n    }\n    return v;\n  }\n  std::optional<int>\
    \ pop() {\n    if (stacks_.empty()) {\n      return std::nullopt;\n    }\n   \
    \ return pop_at(static_cast<int>(stacks_.size()) - 1);\n  }\n};\n} // namespace\
    \ eez::daily\n#line 10 \"tests/sequence_transforms/range2_09.cpp\"\n#include <cassert>\n\
    #include <climits>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <random>\n#line 17 \"tests/sequence_transforms/range2_09.cpp\"\nusing\
    \ namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using U = std::uint32_t;\nusing II = std::pair<int, int>;\nstatic V purchase(const\
    \ V &c, int k) {\n  V v(c.size()), best = v;\n  auto dfs = [&](auto &&self, int\
    \ j, int left) -> void {\n    if (j == (int)c.size()) {\n      best = std::max(best,\
    \ v);\n      return;\n    }\n    for (int t = 0; t <= left / c[j]; ++t) {\n  \
    \    for (int i = 0; i <= j; ++i) {\n        v[i] += t;\n      }\n      self(self,\
    \ j + 1, left - t * c[j]);\n      for (int i = 0; i <= j; ++i) {\n        v[i]\
    \ -= t;\n      }\n    }\n  };\n  dfs(dfs, 0, k);\n  return best;\n}\nstatic int\
    \ sorted_m(const V &a, int lim) {\n  int best = lim;\n  auto f = [&](auto &&self,\
    \ int i, int prev, int spent) -> void {\n    if (i == (int)a.size()) {\n     \
    \ best = std::min(best, spent);\n      return;\n    }\n    for (int q = -(best\
    \ - spent); q <= best - spent; ++q) {\n      if (q * a[i] > prev) {\n        self(self,\
    \ i + 1, q * a[i], spent + std::abs(q));\n      }\n    }\n  };\n  f(f, 0, INT_MIN,\
    \ 0);\n  return best;\n}\nstatic int feed(int n, const std::vector<MealVisit>\
    \ &v, int mask) {\n  (void)n;\n  int score = 0;\n  for (auto [l, r, w] : v) {\n\
    \    int taken = 0;\n    for (int i = l; i < r; ++i) {\n      taken += mask >>\
    \ i & 1;\n    }\n    if (taken > 1) {\n      return -1;\n    }\n    if (taken)\
    \ {\n      score += w;\n    }\n  }\n  return score;\n}\nstatic int block(const\
    \ V &a, const V &p, int m) {\n  int cost = 0, s = 0, mx = 0;\n  for (int i = 0;\
    \ i < (int)a.size(); ++i) {\n    if (m >> i & 1) {\n      cost += p[i];\n    \
    \  s = 0;\n    } else {\n      mx = std::max(mx, s += a[i]);\n    }\n  }\n  return\
    \ std::max(cost, mx);\n}\nstatic int frontthree(V a) {\n  if (a.empty()) {\n \
    \   return 0;\n  }\n  if (a.size() <= 2) {\n    return *std::max_element(a.begin(),\
    \ a.end());\n  }\n  int b = INT_MAX;\n  for (int keep = 0; keep < 3; ++keep) {\n\
    \    V x{a[keep]};\n    x.insert(x.end(), a.begin() + 3, a.end());\n    b = std::min(b,\
    \ frontthree(x) + std::max(a[(keep + 1) % 3], a[(keep + 2) % 3]));\n  }\n  return\
    \ b;\n}\nstatic std::optional<int> shelf(const std::vector<II> &a, const V &ends,\
    \ int width) {\n  int l = 0, cost = 0;\n  for (int r : ends) {\n    int w = 0,\
    \ h = 0;\n    assert(r > l && r <= (int)a.size());\n    for (int i = l; i < r;\
    \ ++i) {\n      w += a[i].first;\n      h = std::max(h, a[i].second);\n    }\n\
    \    if (w > width) {\n      return std::nullopt;\n    }\n    cost += h;\n   \
    \ l = r;\n  }\n  assert(l == (int)a.size());\n  return cost;\n}\nstatic int minproduct(const\
    \ V &a, int l, int r) {\n  if (r - l <= 1) {\n    return 0;\n  }\n  int best =\
    \ INT_MAX;\n  for (int k = l + 1; k < r; ++k) {\n    int x = *std::max_element(a.begin()\
    \ + l, a.begin() + k),\n        y = *std::max_element(a.begin() + k, a.begin()\
    \ + r);\n    best = std::min(best, x * y + minproduct(a, l, k) + minproduct(a,\
    \ k, r));\n  }\n  return best;\n}\nint main() {\n  int tests = 0;\n  std::mt19937\
    \ g(270009);\n  for (int n = 0; n <= 7; ++n) {\n    for (int z = 0; z < 160; ++z)\
    \ {\n      V a(n), w(n), c(n), cheap(n);\n      std::vector<U> val(n);\n     \
    \ std::vector<bool> grp(n);\n      std::vector<II> books;\n      std::vector<MealVisit>\
    \ visits;\n      for (int i = 0; i < n; ++i) {\n        w[i] = (int)(g() % 6);\n\
    \        c[i] = g() % 8;\n        cheap[i] = 1 + g() % 6;\n        a[i] = (int)(g()\
    \ % 7) - 3;\n        val[i] = g();\n        grp[i] = g() & 1;\n        books.emplace_back(1\
    \ + g() % 5, g() % 6);\n        int l = g() % n, r = l + 1 + g() % (n - l);\n\
    \        visits.push_back({l, r, (int)(g() % 10)});\n      }\n      int budget\
    \ = g() % 11;\n      auto px = lexicographic_prefix_purchase(cheap, budget);\n\
    \      auto brute = purchase(cheap, budget);\n      assert(V(px.begin(), px.end())\
    \ == brute);\n      ++tests;\n      auto sm = strictly_sorted_multiples(cheap);\n\
    \      L cost = 0, prev = LLONG_MIN;\n      for (int i = 0; i < n; ++i) {\n  \
    \      L x = sm.multiplier[i] * cheap[i];\n        assert(prev < x);\n       \
    \ prev = x;\n        cost += std::llabs(sm.multiplier[i]);\n      }\n      assert(cost\
    \ == sm.steps);\n      if (n <= 5) {\n        assert(sorted_m(cheap, 30) == cost);\n\
    \      }\n      ++tests;\n      int best = -1, fee = INT_MAX;\n      for (int\
    \ m = 0; m < 1 << n; ++m) {\n        best = std::max(best, feed(n, visits, m));\n\
    \        fee = std::min(fee, block(w, c, m));\n      }\n      auto meal = single_meal_interval_schedule(n,\
    \ visits);\n      int mask = 0;\n      for (int i : meal.days) {\n        mask\
    \ |= 1 << i;\n      }\n      assert(meal.reward == best && feed(n, visits, mask)\
    \ == best);\n      ++tests;\n      auto bg = balanced_blocking_cost(w, c);\n \
    \     mask = 0;\n      for (int i : bg.removed) {\n        mask |= 1 << i;\n \
    \     }\n      assert(bg.limit == fee && block(w, c, mask) == fee);\n      ++tests;\n\
    \      XorMembershipFlipIndex groups(val, grp);\n      for (int t = 0; t < 13;\
    \ ++t) {\n        int l = g() % (n + 1), r = g() % (n + 1);\n        if (l > r)\
    \ {\n          std::swap(l, r);\n        }\n        groups.flip(l, r);\n     \
    \   for (int j = l; j < r; ++j) {\n          grp[j] = !grp[j];\n        }\n  \
    \      U sums[2]{};\n        for (int i = 0; i < n; ++i) {\n          sums[grp[i]]\
    \ ^= val[i];\n        }\n        assert(groups.value(0) == sums[0] && groups.value(1)\
    \ == sums[1]);\n        ++tests;\n      }\n      assert(front_three_pair_erasure(a)\
    \ == frontthree(a));\n      ++tests;\n      int width = 1 + g() % 8, cheapest\
    \ = INT_MAX;\n      for (int m = 0; m < 1 << n; ++m) {\n        V ends;\n    \
    \    for (int i = 0; i < n; ++i) {\n          if (i + 1 == n || (m >> i & 1))\
    \ {\n            ends.push_back(i + 1);\n          }\n        }\n        auto\
    \ v = shelf(books, ends, width);\n        if (v) {\n          cheapest = std::min(cheapest,\
    \ *v);\n        }\n      }\n      auto bs = ordered_book_shelf_height(books, width);\n\
    \      assert(bool(bs) == (cheapest != INT_MAX));\n      if (bs) {\n        assert(bs->height\
    \ == cheapest && shelf(books, bs->ends, width) == cheapest);\n      }\n      ++tests;\n\
    \      assert(leaf_maximum_merge_product(cheap) == minproduct(cheap, 0, n));\n\
    \      ++tests;\n    }\n  }\n  for (int t = 0; t < 100; ++t) {\n    int cap =\
    \ 1 + g() % 5;\n    FirstOpenStackBank dp(cap);\n    std::vector<V> stacks;\n\
    \    for (int j = 0; j < 100; ++j) {\n      int kind = g() % 4;\n      if (kind\
    \ < 2) {\n        int x = (int)(g() % 17) - 8, slot = 0;\n        while (slot\
    \ < (int)stacks.size() && (int)stacks[slot].size() == cap) {\n          ++slot;\n\
    \        }\n        if (slot == (int)stacks.size()) {\n          stacks.emplace_back();\n\
    \        }\n        stacks[slot].push_back(x);\n        dp.push(x);\n      } else\
    \ {\n        int pos = (kind == 3 ? (int)(g() % (stacks.size() + 3)) - 1 : (int)stacks.size()\
    \ - 1);\n        if (kind == 2) {\n          while (pos >= 0 && stacks[pos].empty())\
    \ {\n            --pos;\n          }\n        }\n        auto got = kind == 2\
    \ ? dp.pop() : dp.pop_at(pos);\n        if (pos < 0 || pos >= (int)stacks.size()\
    \ || stacks[pos].empty()) {\n          assert(!got);\n        } else {\n     \
    \     assert(got && *got == stacks[pos].back());\n          stacks[pos].pop_back();\n\
    \        }\n      }\n      ++tests;\n    }\n  }\n  assert(lexicographic_prefix_purchase({1},\
    \ UINT64_MAX) ==\n         std::vector<std::uint64_t>({UINT64_MAX}));\n  assert(leaf_maximum_merge_product({INT_MAX,\
    \ INT_MAX}) == L(INT_MAX) * INT_MAX);\n  bool overflow = false;\n  try {\n   \
    \ (void)leaf_maximum_merge_product(V(4, INT_MAX));\n  } catch (const std::overflow_error\
    \ &) {\n    overflow = true;\n  }\n  assert(overflow);\n  std::cout << tests <<\
    \ \" range edit 09 comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/LexicographicPrefixPurchase.hpp\"\n#include \"\
    daily/algorithm/StrictlySortedMultiples.hpp\"\n#include \"daily/algorithm/SingleMealIntervalSchedule.hpp\"\
    \n#include \"daily/algorithm/BalancedBlockingCost.hpp\"\n#include \"daily/algorithm/XorMembershipFlipIndex.hpp\"\
    \n#include \"daily/algorithm/FrontThreePairErasure.hpp\"\n#include \"daily/algorithm/OrderedBookShelfHeight.hpp\"\
    \n#include \"daily/algorithm/LeafMaximumMergeProduct.hpp\"\n#include \"daily/algorithm/FirstOpenStackBank.hpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <map>\n\
    #include <numeric>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nusing U = std::uint32_t;\n\
    using II = std::pair<int, int>;\nstatic V purchase(const V &c, int k) {\n  V v(c.size()),\
    \ best = v;\n  auto dfs = [&](auto &&self, int j, int left) -> void {\n    if\
    \ (j == (int)c.size()) {\n      best = std::max(best, v);\n      return;\n   \
    \ }\n    for (int t = 0; t <= left / c[j]; ++t) {\n      for (int i = 0; i <=\
    \ j; ++i) {\n        v[i] += t;\n      }\n      self(self, j + 1, left - t * c[j]);\n\
    \      for (int i = 0; i <= j; ++i) {\n        v[i] -= t;\n      }\n    }\n  };\n\
    \  dfs(dfs, 0, k);\n  return best;\n}\nstatic int sorted_m(const V &a, int lim)\
    \ {\n  int best = lim;\n  auto f = [&](auto &&self, int i, int prev, int spent)\
    \ -> void {\n    if (i == (int)a.size()) {\n      best = std::min(best, spent);\n\
    \      return;\n    }\n    for (int q = -(best - spent); q <= best - spent; ++q)\
    \ {\n      if (q * a[i] > prev) {\n        self(self, i + 1, q * a[i], spent +\
    \ std::abs(q));\n      }\n    }\n  };\n  f(f, 0, INT_MIN, 0);\n  return best;\n\
    }\nstatic int feed(int n, const std::vector<MealVisit> &v, int mask) {\n  (void)n;\n\
    \  int score = 0;\n  for (auto [l, r, w] : v) {\n    int taken = 0;\n    for (int\
    \ i = l; i < r; ++i) {\n      taken += mask >> i & 1;\n    }\n    if (taken >\
    \ 1) {\n      return -1;\n    }\n    if (taken) {\n      score += w;\n    }\n\
    \  }\n  return score;\n}\nstatic int block(const V &a, const V &p, int m) {\n\
    \  int cost = 0, s = 0, mx = 0;\n  for (int i = 0; i < (int)a.size(); ++i) {\n\
    \    if (m >> i & 1) {\n      cost += p[i];\n      s = 0;\n    } else {\n    \
    \  mx = std::max(mx, s += a[i]);\n    }\n  }\n  return std::max(cost, mx);\n}\n\
    static int frontthree(V a) {\n  if (a.empty()) {\n    return 0;\n  }\n  if (a.size()\
    \ <= 2) {\n    return *std::max_element(a.begin(), a.end());\n  }\n  int b = INT_MAX;\n\
    \  for (int keep = 0; keep < 3; ++keep) {\n    V x{a[keep]};\n    x.insert(x.end(),\
    \ a.begin() + 3, a.end());\n    b = std::min(b, frontthree(x) + std::max(a[(keep\
    \ + 1) % 3], a[(keep + 2) % 3]));\n  }\n  return b;\n}\nstatic std::optional<int>\
    \ shelf(const std::vector<II> &a, const V &ends, int width) {\n  int l = 0, cost\
    \ = 0;\n  for (int r : ends) {\n    int w = 0, h = 0;\n    assert(r > l && r <=\
    \ (int)a.size());\n    for (int i = l; i < r; ++i) {\n      w += a[i].first;\n\
    \      h = std::max(h, a[i].second);\n    }\n    if (w > width) {\n      return\
    \ std::nullopt;\n    }\n    cost += h;\n    l = r;\n  }\n  assert(l == (int)a.size());\n\
    \  return cost;\n}\nstatic int minproduct(const V &a, int l, int r) {\n  if (r\
    \ - l <= 1) {\n    return 0;\n  }\n  int best = INT_MAX;\n  for (int k = l + 1;\
    \ k < r; ++k) {\n    int x = *std::max_element(a.begin() + l, a.begin() + k),\n\
    \        y = *std::max_element(a.begin() + k, a.begin() + r);\n    best = std::min(best,\
    \ x * y + minproduct(a, l, k) + minproduct(a, k, r));\n  }\n  return best;\n}\n\
    int main() {\n  int tests = 0;\n  std::mt19937 g(270009);\n  for (int n = 0; n\
    \ <= 7; ++n) {\n    for (int z = 0; z < 160; ++z) {\n      V a(n), w(n), c(n),\
    \ cheap(n);\n      std::vector<U> val(n);\n      std::vector<bool> grp(n);\n \
    \     std::vector<II> books;\n      std::vector<MealVisit> visits;\n      for\
    \ (int i = 0; i < n; ++i) {\n        w[i] = (int)(g() % 6);\n        c[i] = g()\
    \ % 8;\n        cheap[i] = 1 + g() % 6;\n        a[i] = (int)(g() % 7) - 3;\n\
    \        val[i] = g();\n        grp[i] = g() & 1;\n        books.emplace_back(1\
    \ + g() % 5, g() % 6);\n        int l = g() % n, r = l + 1 + g() % (n - l);\n\
    \        visits.push_back({l, r, (int)(g() % 10)});\n      }\n      int budget\
    \ = g() % 11;\n      auto px = lexicographic_prefix_purchase(cheap, budget);\n\
    \      auto brute = purchase(cheap, budget);\n      assert(V(px.begin(), px.end())\
    \ == brute);\n      ++tests;\n      auto sm = strictly_sorted_multiples(cheap);\n\
    \      L cost = 0, prev = LLONG_MIN;\n      for (int i = 0; i < n; ++i) {\n  \
    \      L x = sm.multiplier[i] * cheap[i];\n        assert(prev < x);\n       \
    \ prev = x;\n        cost += std::llabs(sm.multiplier[i]);\n      }\n      assert(cost\
    \ == sm.steps);\n      if (n <= 5) {\n        assert(sorted_m(cheap, 30) == cost);\n\
    \      }\n      ++tests;\n      int best = -1, fee = INT_MAX;\n      for (int\
    \ m = 0; m < 1 << n; ++m) {\n        best = std::max(best, feed(n, visits, m));\n\
    \        fee = std::min(fee, block(w, c, m));\n      }\n      auto meal = single_meal_interval_schedule(n,\
    \ visits);\n      int mask = 0;\n      for (int i : meal.days) {\n        mask\
    \ |= 1 << i;\n      }\n      assert(meal.reward == best && feed(n, visits, mask)\
    \ == best);\n      ++tests;\n      auto bg = balanced_blocking_cost(w, c);\n \
    \     mask = 0;\n      for (int i : bg.removed) {\n        mask |= 1 << i;\n \
    \     }\n      assert(bg.limit == fee && block(w, c, mask) == fee);\n      ++tests;\n\
    \      XorMembershipFlipIndex groups(val, grp);\n      for (int t = 0; t < 13;\
    \ ++t) {\n        int l = g() % (n + 1), r = g() % (n + 1);\n        if (l > r)\
    \ {\n          std::swap(l, r);\n        }\n        groups.flip(l, r);\n     \
    \   for (int j = l; j < r; ++j) {\n          grp[j] = !grp[j];\n        }\n  \
    \      U sums[2]{};\n        for (int i = 0; i < n; ++i) {\n          sums[grp[i]]\
    \ ^= val[i];\n        }\n        assert(groups.value(0) == sums[0] && groups.value(1)\
    \ == sums[1]);\n        ++tests;\n      }\n      assert(front_three_pair_erasure(a)\
    \ == frontthree(a));\n      ++tests;\n      int width = 1 + g() % 8, cheapest\
    \ = INT_MAX;\n      for (int m = 0; m < 1 << n; ++m) {\n        V ends;\n    \
    \    for (int i = 0; i < n; ++i) {\n          if (i + 1 == n || (m >> i & 1))\
    \ {\n            ends.push_back(i + 1);\n          }\n        }\n        auto\
    \ v = shelf(books, ends, width);\n        if (v) {\n          cheapest = std::min(cheapest,\
    \ *v);\n        }\n      }\n      auto bs = ordered_book_shelf_height(books, width);\n\
    \      assert(bool(bs) == (cheapest != INT_MAX));\n      if (bs) {\n        assert(bs->height\
    \ == cheapest && shelf(books, bs->ends, width) == cheapest);\n      }\n      ++tests;\n\
    \      assert(leaf_maximum_merge_product(cheap) == minproduct(cheap, 0, n));\n\
    \      ++tests;\n    }\n  }\n  for (int t = 0; t < 100; ++t) {\n    int cap =\
    \ 1 + g() % 5;\n    FirstOpenStackBank dp(cap);\n    std::vector<V> stacks;\n\
    \    for (int j = 0; j < 100; ++j) {\n      int kind = g() % 4;\n      if (kind\
    \ < 2) {\n        int x = (int)(g() % 17) - 8, slot = 0;\n        while (slot\
    \ < (int)stacks.size() && (int)stacks[slot].size() == cap) {\n          ++slot;\n\
    \        }\n        if (slot == (int)stacks.size()) {\n          stacks.emplace_back();\n\
    \        }\n        stacks[slot].push_back(x);\n        dp.push(x);\n      } else\
    \ {\n        int pos = (kind == 3 ? (int)(g() % (stacks.size() + 3)) - 1 : (int)stacks.size()\
    \ - 1);\n        if (kind == 2) {\n          while (pos >= 0 && stacks[pos].empty())\
    \ {\n            --pos;\n          }\n        }\n        auto got = kind == 2\
    \ ? dp.pop() : dp.pop_at(pos);\n        if (pos < 0 || pos >= (int)stacks.size()\
    \ || stacks[pos].empty()) {\n          assert(!got);\n        } else {\n     \
    \     assert(got && *got == stacks[pos].back());\n          stacks[pos].pop_back();\n\
    \        }\n      }\n      ++tests;\n    }\n  }\n  assert(lexicographic_prefix_purchase({1},\
    \ UINT64_MAX) ==\n         std::vector<std::uint64_t>({UINT64_MAX}));\n  assert(leaf_maximum_merge_product({INT_MAX,\
    \ INT_MAX}) == L(INT_MAX) * INT_MAX);\n  bool overflow = false;\n  try {\n   \
    \ (void)leaf_maximum_merge_product(V(4, INT_MAX));\n  } catch (const std::overflow_error\
    \ &) {\n    overflow = true;\n  }\n  assert(overflow);\n  std::cout << tests <<\
    \ \" range edit 09 comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/LexicographicPrefixPurchase.hpp
  - daily/algorithm/StrictlySortedMultiples.hpp
  - daily/algorithm/SingleMealIntervalSchedule.hpp
  - daily/algorithm/BalancedBlockingCost.hpp
  - daily/algorithm/XorMembershipFlipIndex.hpp
  - daily/algorithm/FrontThreePairErasure.hpp
  - daily/algorithm/OrderedBookShelfHeight.hpp
  - daily/algorithm/LeafMaximumMergeProduct.hpp
  - daily/algorithm/FirstOpenStackBank.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_09.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_09.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_09.cpp
- /library/tests/sequence_transforms/range2_09.cpp.html
title: tests/sequence_transforms/range2_09.cpp
---
