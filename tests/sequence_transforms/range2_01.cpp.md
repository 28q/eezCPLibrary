---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentExtremumObservations.hpp
    title: "\u96A3\u63A5\u5BFE\u306E\u6700\u5C0F\u5024\u30FB\u6700\u5927\u5024\u304C\
      \u6DF7\u5728\u3059\u308B\u89B3\u6E2C\u304B\u3089\u5217\u3092\u69CB\u6210\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/BudgetNeighborCopyMinimum.hpp
    title: "\u96A3\u306E\u5024\u3092\u30B3\u30D4\u30FC\u3059\u308B\u4E88\u7B97\u5185\
      \u3067\u5217\u306E\u7DCF\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CyclicPurchaseRotations.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u5DE1\u56DE\u30B7\u30D5\u30C8\u8CBB\u7528\u3068\
      \u4F4D\u7F6E\u5225\u53D6\u5F97\u8CBB\u7528\u306E\u7DCF\u548C\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/CyclicWindowSumPreimage.hpp
    title: "\u5186\u74B0\u306E\u5404\u7A93\u306E\u548C\u3068\u4E0A\u4E0B\u9650\u304B\
      \u3089\u5143\u5217\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EraseValueMaxSubarray.hpp
    title: "\u540C\u3058\u5024\u3092\u4E00\u6589\u306B\u6D88\u3057\u305F\u3042\u3068\
      \u306E\u975E\u7A7A\u533A\u9593\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneEditBalancedCuts.hpp
    title: "\u4E00\u70B9\u3092\u6307\u5B9A\u5024\u306B\u5909\u3048\u3066\u7B49\u548C\
      \u306E\u5206\u5272\u70B9\u3092\u6700\u591A\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneTimeDoublingGcdWindow.hpp
    title: "\u5404\u70B9\u4E00\u5EA6\u306E\u500D\u5316\u3067\u533A\u9593\u306E\u9577\
      \u3055\xD7GCD\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedLipschitzReplacements.hpp
    title: "\u70B9\u7F6E\u63DB\u306E\u8CBB\u7528\u3092\u6700\u5C0F\u306B\u3057\u3066\
      \u96A3\u63A5\u5DEE\u3092\u5236\u9650\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CyclicWindowSumPreimage.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicWindowSumPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicWindowSumPreimage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Bounds are closed. sums[i] observes k entries beginning\
    \ at i (wrapping).\ninline std::optional<std::vector<int>>\ncyclic_window_sum_preimage(const\
    \ std::vector<std::int64_t> &sums, int k,\n                           const std::vector<int>\
    \ &lower, const std::vector<int> &upper) {\n  if (sums.size() != lower.size()\
    \ || sums.size() != upper.size()) {\n    throw std::invalid_argument(\"window\
    \ bound size mismatch\");\n  }\n  if (sums.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"window array too long\");\n  }\n  const\
    \ int n = static_cast<int>(sums.size());\n  if (k < 1 || k > n) {\n    throw std::invalid_argument(\"\
    expected 1 <= k <= n\");\n  }\n  for (int i = 0; i < n; ++i) {\n    if (lower[i]\
    \ > upper[i]) {\n      return std::nullopt;\n    }\n    if (sums[i] < std::int64_t(k)\
    \ * std::numeric_limits<int>::min() ||\n        sums[i] > std::int64_t(k) * std::numeric_limits<int>::max())\
    \ {\n      return std::nullopt;\n    }\n  }\n  const int g = std::gcd(n, k);\n\
    \  std::vector<std::int64_t> offset(n), lo(g), hi(g);\n  for (int r = 0; r < g;\
    \ ++r) {\n    lo[r] = lower[r];\n    hi[r] = upper[r];\n    for (int i = r;;)\
    \ {\n      const int j = (i + k) % n;\n      const std::int64_t diff = sums[(i\
    \ + 1) % n] - sums[i];\n      // Feasible offsets are differences of two int values.\n\
    \      constexpr std::int64_t span =\n          std::int64_t(std::numeric_limits<int>::max())\
    \ - std::numeric_limits<int>::min();\n      if (diff < -span || diff > span) {\n\
    \        return std::nullopt;\n      }\n      const std::int64_t v = offset[i]\
    \ + diff;\n      if (j == r) {\n        if (v != 0) {\n          return std::nullopt;\n\
    \        }\n        break;\n      }\n      if (v < -span || v > span) {\n    \
    \    return std::nullopt;\n      }\n      offset[j] = v;\n      lo[r] = std::max(lo[r],\
    \ lower[j] - v);\n      hi[r] = std::min(hi[r], upper[j] - v);\n      if (lo[r]\
    \ > hi[r]) {\n        return std::nullopt;\n      }\n      i = j;\n    }\n  }\n\
    \  std::int64_t first = 0;\n  for (int i = 0; i < k; ++i) {\n    first += offset[i]\
    \ + lo[i % g];\n  }\n  std::int64_t extra = sums[0] - first;\n  if (extra < 0\
    \ || extra % (k / g) != 0) {\n    return std::nullopt;\n  }\n  extra /= k / g;\n\
    \  for (int r = 0; r < g; ++r) {\n    const auto take = std::min(extra, hi[r]\
    \ - lo[r]);\n    lo[r] += take;\n    extra -= take;\n  }\n  if (extra) {\n   \
    \ return std::nullopt;\n  }\n  std::vector<int> x(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    x[i] = static_cast<int>(lo[i % g] + offset[i]);\n  }\n  return x;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AdjacentExtremumObservations.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentExtremumObservations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentExtremumObservations.hpp.html\n\
    #line 5 \"daily/algorithm/AdjacentExtremumObservations.hpp\"\n#include <array>\n\
    #line 11 \"daily/algorithm/AdjacentExtremumObservations.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AdjacentExtremumObservation {\n  int value;\n  bool maximum;\n};\n\
    // A true maximum flag means max(x[i],x[i+1]); false means min.\ninline std::optional<std::vector<int>>\n\
    adjacent_extremum_preimage(const std::vector<AdjacentExtremumObservation> &obs,\
    \ std::vector<int> lo,\n                           std::vector<int> hi) {\n  if\
    \ (lo.size() != hi.size() || obs.size() != (lo.empty() ? 0 : lo.size() - 1)) {\n\
    \    throw std::invalid_argument(\"extremum size mismatch\");\n  }\n  if (lo.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many observations\");\n  }\n  const int n = static_cast<int>(lo.size());\n\
    \  for (int i = 0; i + 1 < n; ++i) {\n    for (int j = i; j <= i + 1; ++j) {\n\
    \      if (obs[i].maximum) {\n        hi[j] = std::min(hi[j], obs[i].value);\n\
    \      } else {\n        lo[j] = std::max(lo[j], obs[i].value);\n      }\n   \
    \ }\n  }\n  for (int i = 0; i < n; ++i) {\n    if (lo[i] > hi[i]) {\n      return\
    \ std::nullopt;\n    }\n  }\n  if (n <= 1) {\n    return lo;\n  }\n  // d=0 attains\
    \ this observation at i; d=1 at i+1.\n  std::vector<std::array<int, 2>> parent(obs.size(),\
    \ {-1, -1});\n  for (int i = 0; i + 1 < n; ++i) {\n    for (int d = 0; d < 2;\
    \ ++d) {\n      const int v = obs[i].value;\n      if (lo[i + d] > v || hi[i +\
    \ d] < v) {\n        continue;\n      }\n      if (i == 0) {\n        parent[i][d]\
    \ = 2;\n        continue;\n      }\n      for (int prev = 0; prev < 2; ++prev)\
    \ {\n        if (parent[i - 1][prev] != -1 && !(prev == 1 && d == 0 && obs[i -\
    \ 1].value != v)) {\n          parent[i][d] = prev;\n          break;\n      \
    \  }\n      }\n    }\n  }\n  int d = parent.back()[0] != -1 ? 0 : 1;\n  if (parent.back()[d]\
    \ == -1) {\n    return std::nullopt;\n  }\n  for (int i = n - 2; i >= 0; --i)\
    \ {\n    lo[i + d] = obs[i].value;\n    d = parent[i][d];\n  }\n  return lo;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WeightedLipschitzReplacements.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedLipschitzReplacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedLipschitzReplacements.hpp.html\n\
    #line 9 \"daily/algorithm/WeightedLipschitzReplacements.hpp\"\n#include <utility>\n\
    #line 11 \"daily/algorithm/WeightedLipschitzReplacements.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedLipschitzRepair {\n  std::int64_t cost;\n  std::vector<int>\
    \ values;\n};\n// Replacing a point with any integer costs price[i] once.\ninline\
    \ WeightedLipschitzRepair weighted_lipschitz_replacements(const std::vector<int>\
    \ &a,\n                                                               const std::vector<int>\
    \ &price,\n                                                               int\
    \ slope) {\n  if (a.size() != price.size() || slope < 0) {\n    throw std::invalid_argument(\"\
    invalid Lipschitz input\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many points\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (!n) {\n    return {0, {}};\n  }\n  struct\
    \ Point {\n    std::int64_t x, y;\n    int i;\n  };\n  std::vector<Point> p;\n\
    \  std::vector<std::int64_t> ys;\n  std::int64_t total = 0;\n  for (int i = 0;\
    \ i < n; ++i) {\n    if (price[i] < 0) {\n      throw std::invalid_argument(\"\
    negative price\");\n    }\n    const auto t = std::int64_t(i) * slope;\n    p.push_back({t\
    \ + a[i], t - a[i], i});\n    ys.push_back(t - a[i]);\n    total += price[i];\n\
    \  }\n  // At slope zero, only equal original values can coexist; avoid comparing\n\
    \  // -a in int and use original order to break coincident coordinates.\n  std::sort(p.begin(),\
    \ p.end(), [](const auto &u, const auto &v) {\n    if (u.x != v.x) {\n      return\
    \ u.x < v.x;\n    }\n    if (u.y != v.y) {\n      return u.y < v.y;\n    }\n \
    \   return u.i < v.i;\n  });\n  std::sort(ys.begin(), ys.end());\n  ys.erase(std::unique(ys.begin(),\
    \ ys.end()), ys.end());\n  using Best = std::pair<std::int64_t, int>;\n  std::vector<Best>\
    \ bit(ys.size() + 1, {0, -1});\n  std::vector<int> pred(n, -1);\n  Best winner{0,\
    \ -1};\n  for (const auto &q : p) {\n    int t = static_cast<int>(std::lower_bound(ys.begin(),\
    \ ys.end(), q.y) - ys.begin()) + 1;\n    Best prev{0, -1};\n    for (int j = t;\
    \ j > 0; j -= j & -j) {\n      prev = std::max(prev, bit[j]);\n    }\n    pred[q.i]\
    \ = prev.second;\n    Best now{prev.first + price[q.i], q.i};\n    winner = std::max(winner,\
    \ now);\n    for (int j = t; j < static_cast<int>(bit.size()); j += j & -j) {\n\
    \      bit[j] = std::max(bit[j], now);\n    }\n  }\n  std::vector<int> keep;\n\
    \  for (int i = winner.second; i >= 0; i = pred[i]) {\n    keep.push_back(i);\n\
    \  }\n  std::reverse(keep.begin(), keep.end());\n  std::vector<int> out(n, a[keep.front()]);\n\
    \  for (std::size_t h = 1; h < keep.size(); ++h) {\n    const int l = keep[h -\
    \ 1], r = keep[h];\n    for (int i = l + 1; i <= r; ++i) {\n      const auto last\
    \ = std::int64_t(out[i - 1]);\n      out[i] = static_cast<int>(std::clamp<std::int64_t>(a[r],\
    \ last - slope, last + slope));\n    }\n  }\n  std::fill(out.begin() + keep.back(),\
    \ out.end(), a[keep.back()]);\n  return {total - winner.first, std::move(out)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BudgetNeighborCopyMinimum.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetNeighborCopyMinimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetNeighborCopyMinimum.hpp.html\n\
    #line 10 \"daily/algorithm/BudgetNeighborCopyMinimum.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::int64_t budget_neighbor_copy_minimum(const std::vector<int> &a,\
    \ int k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"negative copy budget\"\
    );\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many points\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (!n) {\n    return 0;\n  }\n  if (k >=\
    \ n - 1) {\n    return std::int64_t(n) * (*std::min_element(a.begin(), a.end()));\n\
    \  }\n  // Row i stores the cheapest prefix [0,i) at each available budget.\n\
    \  const int ring = k + 2;\n  std::vector<std::vector<std::int64_t>> dp(ring,\
    \ std::vector<std::int64_t>(k + 1));\n  for (int i = 1; i <= n; ++i) {\n    auto\
    \ &row = dp[i % ring];\n    std::fill(row.begin(), row.end(), std::numeric_limits<std::int64_t>::max());\n\
    \    int mn = a[i - 1];\n    for (int used = 0; used <= k && used < i; ++used)\
    \ {\n      mn = std::min(mn, a[i - 1 - used]);\n      const auto amount = std::int64_t(used\
    \ + 1) * mn;\n      const auto &before = dp[(i - 1 - used) % ring];\n      for\
    \ (int b = used; b <= k; ++b) {\n        row[b] = std::min(row[b], before[b -\
    \ used] + amount);\n      }\n    }\n  }\n  return dp[n % ring][k];\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/EraseValueMaxSubarray.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EraseValueMaxSubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EraseValueMaxSubarray.hpp.html\n\
    #line 8 \"daily/algorithm/EraseValueMaxSubarray.hpp\"\n#include <map>\n#line 12\
    \ \"daily/algorithm/EraseValueMaxSubarray.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ EraseValueSubarrayResult {\n  std::int64_t sum;\n  std::optional<int> erased;\n\
    };\n// The remaining sequence and the scored subarray must both be nonempty.\n\
    inline std::optional<EraseValueSubarrayResult> erase_value_max_subarray(const\
    \ std::vector<int> &a) {\n  if (a.empty()) {\n    return std::nullopt;\n  }\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"too many values\");\n  }\n  struct Node {\n\
    \    bool present = false;\n    std::int64_t sum = 0, pref = 0, suff = 0, best\
    \ = 0;\n  };\n  const auto join = [](Node x, Node y) {\n    if (!x.present) {\n\
    \      return y;\n    }\n    if (!y.present) {\n      return x;\n    }\n    return\
    \ Node{true, x.sum + y.sum, std::max(x.pref, x.sum + y.pref),\n              \
    \  std::max(y.suff, y.sum + x.suff), std::max({x.best, y.best, x.suff + y.pref})};\n\
    \  };\n  const auto leaf = [](int x) { return Node{true, x, x, x, x}; };\n  std::size_t\
    \ base = 1;\n  while (base < a.size()) {\n    base *= 2;\n  }\n  std::vector<Node>\
    \ tr(base * 2);\n  std::map<int, std::vector<std::size_t>> pos;\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    tr[base + i] = leaf(a[i]);\n    if (a[i] <\
    \ 0) {\n      pos[a[i]].push_back(i);\n    }\n  }\n  for (std::size_t i = base\
    \ - 1; i > 0; --i) {\n    tr[i] = join(tr[2 * i], tr[2 * i + 1]);\n  }\n  const\
    \ auto set = [&](std::size_t i, Node v) {\n    i += base;\n    tr[i] = v;\n  \
    \  while (i > 1) {\n      i /= 2;\n      tr[i] = join(tr[2 * i], tr[2 * i + 1]);\n\
    \    }\n  };\n  EraseValueSubarrayResult ans{tr[1].best, std::nullopt};\n  for\
    \ (const auto &[value, indices] : pos) {\n    for (auto i : indices) {\n     \
    \ set(i, {});\n    }\n    if (tr[1].present && tr[1].best > ans.sum) {\n     \
    \ ans = {tr[1].best, value};\n    }\n    for (auto i : indices) {\n      set(i,\
    \ leaf(value));\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/OneEditBalancedCuts.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneEditBalancedCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneEditBalancedCuts.hpp.html\n\
    #line 13 \"daily/algorithm/OneEditBalancedCuts.hpp\"\n\nnamespace eez::daily {\n\
    struct OneEditBalancedCutsResult {\n  int cuts;\n  std::optional<int> position;\n\
    };\n// Counts nontrivial cuts of the full array into two parts of equal sum.\n\
    inline OneEditBalancedCutsResult one_edit_balanced_cuts(const std::vector<int>\
    \ &a,\n                                                        int replacement)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  const auto total = std::accumulate(a.begin(),\
    \ a.end(), std::int64_t{0});\n  std::vector<std::int64_t> balance;\n  std::map<std::int64_t,\
    \ int> left, right;\n  std::int64_t pref = 0;\n  for (int i = 0; i + 1 < n; ++i)\
    \ {\n    pref += a[i];\n    balance.push_back(pref - (total - pref));\n    ++right[balance.back()];\n\
    \  }\n  const auto count = [](const auto &m, std::int64_t x) {\n    auto it =\
    \ m.find(x);\n    return it == m.end() ? 0 : it->second;\n  };\n  OneEditBalancedCutsResult\
    \ ans{count(right, 0), std::nullopt};\n  for (int i = 0; i < n; ++i) {\n    const\
    \ auto d = std::int64_t(replacement) - a[i];\n    const int v = count(left, d)\
    \ + count(right, -d);\n    if (v > ans.cuts) {\n      ans = {v, i};\n    }\n \
    \   if (i + 1 < n) {\n      ++left[balance[i]];\n      --right[balance[i]];\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneTimeDoublingGcdWindow.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeDoublingGcdWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeDoublingGcdWindow.hpp.html\n\
    #line 6 \"daily/algorithm/OneTimeDoublingGcdWindow.hpp\"\n#include <bit>\n#line\
    \ 14 \"daily/algorithm/OneTimeDoublingGcdWindow.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DoubledGcdWindow {\n  std::int64_t score;\n  int left, right;\n  bool\
    \ doubled;\n};\n// If doubled, double exactly the entries with minimum power of\
    \ two on [left,right).\ninline DoubledGcdWindow one_time_doubling_gcd_window(const\
    \ std::vector<int> &a, int k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"\
    negative doubling budget\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  std::vector<std::pair<int,\
    \ int>> old, cur;\n  std::array<std::vector<int>, std::numeric_limits<unsigned>::digits>\
    \ seen;\n  DoubledGcdWindow best{0, 0, 0, false};\n  for (int r = 0; r < static_cast<int>(a.size());\
    \ ++r) {\n    if (a[r] <= 0) {\n      throw std::invalid_argument(\"positive values\
    \ required\");\n    }\n    seen[std::countr_zero(static_cast<unsigned>(a[r]))].push_back(r);\n\
    \    cur.clear();\n    const auto append = [&](int g, int earliest) {\n      if\
    \ (cur.empty() || cur.back().first != g) {\n        cur.emplace_back(g, earliest);\n\
    \      }\n    };\n    for (auto [g, l] : old) {\n      append(std::gcd(g, a[r]),\
    \ l);\n    }\n    append(a[r], r);\n    for (std::size_t j = 0; j < cur.size();\
    \ ++j) {\n      auto [g, l] = cur[j];\n      const int stop = j + 1 == cur.size()\
    \ ? r + 1 : cur[j + 1].second;\n      auto score = std::int64_t(g) * (r - l +\
    \ 1);\n      if (score > best.score) {\n        best = {score, l, r + 1, false};\n\
    \      }\n      const auto &v = seen[std::countr_zero(static_cast<unsigned>(g))];\n\
    \      if (v.size() > static_cast<std::size_t>(k)) {\n        l = std::max(l,\
    \ 1 + v[v.size() - 1 - static_cast<std::size_t>(k)]);\n      }\n      if (l >=\
    \ stop) {\n        continue;\n      }\n      score = std::int64_t(2) * g * (r\
    \ - l + 1);\n      if (score > best.score) {\n        best = {score, l, r + 1,\
    \ true};\n      }\n    }\n    cur.swap(old);\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/CyclicPurchaseRotations.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicPurchaseRotations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPurchaseRotations.hpp.html\n\
    #line 10 \"daily/algorithm/CyclicPurchaseRotations.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CyclicPurchaseResult {\n  std::int64_t cost;\n  int rotations;\n};\n\
    // After t rotations, price of type i is price[(i-t) mod n].\ninline CyclicPurchaseResult\
    \ cyclic_purchase_rotations(const std::vector<int> &price, int fee) {\n  if (fee\
    \ < 0 || std::any_of(price.begin(), price.end(), [](int x) { return x < 0; }))\
    \ {\n    throw std::invalid_argument(\"prices and rotation fee must be nonnegative\"\
    );\n  }\n  if (price.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many prices\");\n  }\n  const int\
    \ n = static_cast<int>(price.size());\n  if (!n) {\n    return {0, 0};\n  }\n\
    \  std::vector<int> lowest(price);\n  CyclicPurchaseResult ans{std::numeric_limits<std::int64_t>::max(),\
    \ 0};\n  for (int t = 0; t < n; ++t) {\n    std::int64_t cost = std::int64_t(t)\
    \ * fee;\n    for (int i = 0; i < n; ++i) {\n      lowest[i] = std::min(lowest[i],\
    \ price[(n + i - t) % n]);\n      cost += lowest[i];\n    }\n    if (cost < ans.cost)\
    \ {\n      ans = {cost, t};\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n\
    #line 9 \"tests/sequence_transforms/range2_01.cpp\"\n#include <cassert>\n#include\
    \ <climits>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using LV = std::vector<L>;\nstatic LV windows(const V &a, int k) {\n  int n =\
    \ int(a.size());\n  LV s(n);\n  for (int i = 0; i < n; ++i) {\n    for (int j\
    \ = 0; j < k; ++j) {\n      s[i] += a[(i + j) % n];\n    }\n  }\n  return s;\n\
    }\nstatic std::vector<V> words(int n, int alph, int off) {\n  std::vector<V> w(1);\n\
    \  for (int i = 0; i < n; ++i) {\n    std::vector<V> q;\n    for (auto x : w)\
    \ {\n      x.push_back(0);\n      for (int v = 0; v < alph; ++v) {\n        x.back()\
    \ = off + v;\n        q.push_back(x);\n      }\n    }\n    w = std::move(q);\n\
    \  }\n  return w;\n}\nstatic bool bounds(const V &a, const V &l, const V &h) {\n\
    \  for (std::size_t i = 0; i < a.size(); ++i) {\n    if (a[i] < l[i] || a[i] >\
    \ h[i]) {\n      return false;\n    }\n  }\n  return true;\n}\nstatic bool observed(const\
    \ V &a, const std::vector<AdjacentExtremumObservation> &o) {\n  for (std::size_t\
    \ i = 0; i < o.size(); ++i) {\n    if ((o[i].maximum ? std::max(a[i], a[i + 1])\
    \ : std::min(a[i], a[i + 1])) != o[i].value) {\n      return false;\n    }\n \
    \ }\n  return true;\n}\nstatic bool lip(const V &a, int b) {\n  for (std::size_t\
    \ i = 1; i < a.size(); ++i) {\n    if (std::llabs(L(a[i]) - a[i - 1]) > b) {\n\
    \      return false;\n    }\n  }\n  return true;\n}\nstatic L edits(const V &a,\
    \ const V &x, const V &p) {\n  L c = 0;\n  for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n    if (a[i] != x[i]) {\n      c += p[i];\n    }\n  }\n  return c;\n\
    }\nstatic L copied(V a, int k) {\n  std::set<V> layer{a};\n  L v = std::accumulate(a.begin(),\
    \ a.end(), L(0));\n  for (int r = 0; r < k; ++r) {\n    std::set<V> b;\n    for\
    \ (auto x : layer) {\n      for (int i = 0; i < int(x.size()); ++i) {\n      \
    \  for (int j : {i - 1, i + 1}) {\n          if (j >= 0 && j < int(x.size()))\
    \ {\n            V y = x;\n            y[i] = x[j];\n            v = std::min(v,\
    \ std::accumulate(y.begin(), y.end(), L(0)));\n            b.insert(y);\n    \
    \      }\n        }\n      }\n    }\n    layer.swap(b);\n  }\n  return v;\n}\n\
    static L sub(const V &a) {\n  L v = LLONG_MIN;\n  for (std::size_t i = 0; i <\
    \ a.size(); ++i) {\n    L s = 0;\n    for (std::size_t j = i; j < a.size(); ++j)\
    \ {\n      v = std::max(v, s += a[j]);\n    }\n  }\n  return v;\n}\nstatic int\
    \ cuts(const V &a) {\n  int c = 0;\n  for (std::size_t i = 1; i < a.size(); ++i)\
    \ {\n    c += std::accumulate(a.begin(), a.begin() + i, L(0)) ==\n         std::accumulate(a.begin()\
    \ + i, a.end(), L(0));\n  }\n  return c;\n}\nstatic L gcdscore(const V &a, int\
    \ k) {\n  L v = 0;\n  const int n = int(a.size());\n  for (int m = 0; m < (1 <<\
    \ n); ++m) {\n    if (std::popcount(unsigned(m)) <= k) {\n      for (int i = 0;\
    \ i < n; ++i) {\n        L g = 0;\n        for (int j = i; j < n; ++j) {\n   \
    \       g = std::gcd(g, L(a[j]) * ((m >> j & 1) + 1));\n          v = std::max(v,\
    \ g * (j - i + 1));\n        }\n      }\n    }\n  }\n  return v;\n}\n// Exact\
    \ state shortest path: (seller rotation, collected-type mask), no bounded-horizon\
    \ formula.\nstatic L buy(const V &p, int fee) {\n  int n = int(p.size());\n  if\
    \ (!n) {\n    return 0;\n  }\n  int all = 1 << n, sz = n * all;\n  LV d(sz, LLONG_MAX);\n\
    \  V used(sz);\n  d[0] = 0;\n  for (int it = 0; it < sz; ++it) {\n    int s =\
    \ -1;\n    for (int i = 0; i < sz; ++i) {\n      if (!used[i] && d[i] != LLONG_MAX\
    \ && (s < 0 || d[i] < d[s])) {\n        s = i;\n      }\n    }\n    if (s < 0)\
    \ {\n      break;\n    }\n    used[s] = 1;\n    int t = s / all, m = s % all;\n\
    \    if (m == all - 1) {\n      return d[s];\n    }\n    auto relax = [&](int\
    \ j, L w) { d[j] = std::min(d[j], d[s] + w); };\n    relax((t + 1) % n * all +\
    \ m, fee);\n    for (int i = 0; i < n; ++i) {\n      relax(t * all + (m | (1 <<\
    \ ((i + t) % n))), p[i]);\n    }\n  }\n  std::abort();\n}\nint main() {\n  std::mt19937\
    \ rnd(19690027);\n  long long checks = 0;\n  for (int n = 1; n <= 6; ++n) {\n\
    \    auto w = words(n, 3, -1);\n    for (int t = 0; t < 320; ++t) {\n      int\
    \ k = int(rnd() % n) + 1;\n      V lo(n, -1), hi(n, 1);\n      for (int i = 0;\
    \ i < n; ++i) {\n        lo[i] += rnd() % 2;\n        hi[i] -= rnd() % 2;\n  \
    \    }\n      auto s = windows(w[rnd() % w.size()], k);\n      if (t & 1) {\n\
    \        s[rnd() % n] += 1;\n      }\n      auto got = cyclic_window_sum_preimage(s,\
    \ k, lo, hi);\n      bool yes = false;\n      for (auto &x : w) {\n        if\
    \ (bounds(x, lo, hi) && windows(x, k) == s) {\n          yes = true;\n       \
    \   break;\n        }\n      }\n      assert(bool(got) == yes);\n      if (got)\
    \ {\n        assert(bounds(*got, lo, hi) && windows(*got, k) == s);\n      }\n\
    \      ++checks;\n      std::vector<AdjacentExtremumObservation> o;\n      auto\
    \ y = w[rnd() % w.size()];\n      for (int i = 0; i + 1 < n; ++i) {\n        bool\
    \ mx = rnd() % 2;\n        o.push_back({mx ? std::max(y[i], y[i + 1]) : std::min(y[i],\
    \ y[i + 1]), mx});\n      }\n      if (n > 1 && (t & 1)) {\n        ++o[rnd()\
    \ % (n - 1)].value;\n      }\n      auto z = adjacent_extremum_preimage(o, lo,\
    \ hi);\n      yes = false;\n      for (auto &x : w) {\n        if (bounds(x, lo,\
    \ hi) && observed(x, o)) {\n          yes = true;\n          break;\n        }\n\
    \      }\n      assert(bool(z) == yes);\n      if (z) {\n        assert(bounds(*z,\
    \ lo, hi) && observed(*z, o));\n      }\n      ++checks;\n      int b = rnd()\
    \ % 3;\n      V price(n);\n      for (int &v : price) {\n        v = rnd() % 4;\n\
    \      }\n      auto lr = weighted_lipschitz_replacements(y, price, b);\n    \
    \  L best = LLONG_MAX;\n      for (auto &x : w) {\n        if (lip(x, b)) {\n\
    \          best = std::min(best, edits(y, x, price));\n        }\n      }\n  \
    \    assert(lr.cost == best && lip(lr.values, b) && edits(y, lr.values, price)\
    \ == best);\n      ++checks;\n    }\n    for (auto &a : w) {\n      auto e = erase_value_max_subarray(a);\n\
    \      L v = sub(a);\n      for (int x : a) {\n        V b = a;\n        b.erase(std::remove(b.begin(),\
    \ b.end(), x), b.end());\n        v = std::max(v, sub(b));\n      }\n      assert(e\
    \ && e->sum == v);\n      V b = a;\n      if (e->erased) {\n        b.erase(std::remove(b.begin(),\
    \ b.end(), *e->erased), b.end());\n      }\n      assert(sub(b) == v);\n     \
    \ ++checks;\n      for (int x = -2; x <= 2; ++x) {\n        auto r = one_edit_balanced_cuts(a,\
    \ x);\n        int m = cuts(a);\n        for (int i = 0; i < n; ++i) {\n     \
    \     V b = a;\n          b[i] = x;\n          m = std::max(m, cuts(b));\n   \
    \     }\n        V f = a;\n        if (r.position) {\n          f[*r.position]\
    \ = x;\n        }\n        assert(r.cuts == m && cuts(f) == m);\n        ++checks;\n\
    \      }\n      if (n <= 5) {\n        for (int k = 0; k <= std::min(n, 3); ++k)\
    \ {\n          assert(budget_neighbor_copy_minimum(a, k) == copied(a, k));\n \
    \         ++checks;\n        }\n      }\n    }\n    for (int t = 0; t < 130; ++t)\
    \ {\n      V p(n);\n      for (int &v : p) {\n        v = 1 + rnd() % 16;\n  \
    \    }\n      int k = rnd() % (n + 1);\n      auto x = one_time_doubling_gcd_window(p,\
    \ k);\n      assert(x.score == gcdscore(p, k));\n      int s = 40;\n      for\
    \ (int i = x.left; i < x.right; ++i) {\n        s = std::min(s, std::countr_zero(unsigned(p[i])));\n\
    \      }\n      int edits = 0;\n      L g = 0;\n      for (int i = x.left; i <\
    \ x.right; ++i) {\n        bool twice = x.doubled && std::countr_zero(unsigned(p[i]))\
    \ == s;\n        edits += twice;\n        g = std::gcd(g, L(p[i]) * (1 + twice));\n\
    \      }\n      assert(edits <= k && g * (x.right - x.left) == x.score);\n   \
    \   ++checks;\n      if (n <= 5) {\n        int fee = rnd() % 7;\n        auto\
    \ z = cyclic_purchase_rotations(p, fee);\n        assert(z.cost == buy(p, fee));\n\
    \        ++checks;\n      }\n    }\n  }\n  assert(cyclic_window_sum_preimage({L(INT_MAX)\
    \ * 3, L(INT_MAX) * 3, L(INT_MAX) * 3}, 3,\n                                 \
    \   V(3, INT_MAX), V(3, INT_MAX)) == V(3, INT_MAX));\n  assert(!cyclic_window_sum_preimage({LLONG_MAX,\
    \ LLONG_MIN}, 1, {INT_MIN, INT_MIN},\n                                     {INT_MAX,\
    \ INT_MAX}));\n  assert(weighted_lipschitz_replacements({INT_MIN, INT_MAX}, {INT_MAX,\
    \ INT_MAX}, INT_MAX).cost ==\n         INT_MAX);\n  assert(erase_value_max_subarray({INT_MIN})->sum\
    \ == INT_MIN && !erase_value_max_subarray({}));\n  assert(one_time_doubling_gcd_window({INT_MAX,\
    \ INT_MAX}, 2).score == 4LL * INT_MAX);\n  assert(cyclic_purchase_rotations({},\
    \ 0).cost == 0);\n  // Official public examples, evaluated by the same public\
    \ library functions.\n  assert(budget_neighbor_copy_minimum({3, 1, 2}, 1) == 4\
    \ &&\n         budget_neighbor_copy_minimum({5}, 3) == 5);\n  assert(budget_neighbor_copy_minimum({2,\
    \ 2, 1, 3}, 2) == 5 &&\n         budget_neighbor_copy_minimum({4, 1, 2, 2, 4,\
    \ 3}, 3) == 10);\n  assert(erase_value_max_subarray({-3, 2, -2, -1, 3, -2, 3})->sum\
    \ == 7 &&\n         erase_value_max_subarray({1, 2, 3, 4})->sum == 10);\n  assert(one_edit_balanced_cuts({2,\
    \ -1, 2}, 3).cuts == 1 &&\n         one_edit_balanced_cuts({0, 0, 0}, 1).cuts\
    \ == 2);\n  assert(\n      one_edit_balanced_cuts({22, 4, -25, -20, -15, 15, -16,\
    \ 7, 19, -10, 0, -13, -14}, -33).cuts ==\n      4);\n  assert(one_time_doubling_gcd_window({2,\
    \ 4}, 1).score == 8 &&\n         one_time_doubling_gcd_window({3, 5, 7}, 2).score\
    \ == 14 &&\n         one_time_doubling_gcd_window({5, 5, 5}, 1).score == 15);\n\
    \  assert(cyclic_purchase_rotations({20, 1, 15}, 5).cost == 13 &&\n         cyclic_purchase_rotations({1,\
    \ 2, 3}, 4).cost == 6);\n  std::cout << checks << \" oracle comparisons; 14 official\
    \ examples passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/CyclicWindowSumPreimage.hpp\"\n#include \"daily/algorithm/AdjacentExtremumObservations.hpp\"\
    \n#include \"daily/algorithm/WeightedLipschitzReplacements.hpp\"\n#include \"\
    daily/algorithm/BudgetNeighborCopyMinimum.hpp\"\n#include \"daily/algorithm/EraseValueMaxSubarray.hpp\"\
    \n#include \"daily/algorithm/OneEditBalancedCuts.hpp\"\n#include \"daily/algorithm/OneTimeDoublingGcdWindow.hpp\"\
    \n#include \"daily/algorithm/CyclicPurchaseRotations.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ L = std::int64_t;\nusing LV = std::vector<L>;\nstatic LV windows(const V &a,\
    \ int k) {\n  int n = int(a.size());\n  LV s(n);\n  for (int i = 0; i < n; ++i)\
    \ {\n    for (int j = 0; j < k; ++j) {\n      s[i] += a[(i + j) % n];\n    }\n\
    \  }\n  return s;\n}\nstatic std::vector<V> words(int n, int alph, int off) {\n\
    \  std::vector<V> w(1);\n  for (int i = 0; i < n; ++i) {\n    std::vector<V> q;\n\
    \    for (auto x : w) {\n      x.push_back(0);\n      for (int v = 0; v < alph;\
    \ ++v) {\n        x.back() = off + v;\n        q.push_back(x);\n      }\n    }\n\
    \    w = std::move(q);\n  }\n  return w;\n}\nstatic bool bounds(const V &a, const\
    \ V &l, const V &h) {\n  for (std::size_t i = 0; i < a.size(); ++i) {\n    if\
    \ (a[i] < l[i] || a[i] > h[i]) {\n      return false;\n    }\n  }\n  return true;\n\
    }\nstatic bool observed(const V &a, const std::vector<AdjacentExtremumObservation>\
    \ &o) {\n  for (std::size_t i = 0; i < o.size(); ++i) {\n    if ((o[i].maximum\
    \ ? std::max(a[i], a[i + 1]) : std::min(a[i], a[i + 1])) != o[i].value) {\n  \
    \    return false;\n    }\n  }\n  return true;\n}\nstatic bool lip(const V &a,\
    \ int b) {\n  for (std::size_t i = 1; i < a.size(); ++i) {\n    if (std::llabs(L(a[i])\
    \ - a[i - 1]) > b) {\n      return false;\n    }\n  }\n  return true;\n}\nstatic\
    \ L edits(const V &a, const V &x, const V &p) {\n  L c = 0;\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    if (a[i] != x[i]) {\n      c += p[i];\n   \
    \ }\n  }\n  return c;\n}\nstatic L copied(V a, int k) {\n  std::set<V> layer{a};\n\
    \  L v = std::accumulate(a.begin(), a.end(), L(0));\n  for (int r = 0; r < k;\
    \ ++r) {\n    std::set<V> b;\n    for (auto x : layer) {\n      for (int i = 0;\
    \ i < int(x.size()); ++i) {\n        for (int j : {i - 1, i + 1}) {\n        \
    \  if (j >= 0 && j < int(x.size())) {\n            V y = x;\n            y[i]\
    \ = x[j];\n            v = std::min(v, std::accumulate(y.begin(), y.end(), L(0)));\n\
    \            b.insert(y);\n          }\n        }\n      }\n    }\n    layer.swap(b);\n\
    \  }\n  return v;\n}\nstatic L sub(const V &a) {\n  L v = LLONG_MIN;\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    L s = 0;\n    for (std::size_t j = i; j < a.size();\
    \ ++j) {\n      v = std::max(v, s += a[j]);\n    }\n  }\n  return v;\n}\nstatic\
    \ int cuts(const V &a) {\n  int c = 0;\n  for (std::size_t i = 1; i < a.size();\
    \ ++i) {\n    c += std::accumulate(a.begin(), a.begin() + i, L(0)) ==\n      \
    \   std::accumulate(a.begin() + i, a.end(), L(0));\n  }\n  return c;\n}\nstatic\
    \ L gcdscore(const V &a, int k) {\n  L v = 0;\n  const int n = int(a.size());\n\
    \  for (int m = 0; m < (1 << n); ++m) {\n    if (std::popcount(unsigned(m)) <=\
    \ k) {\n      for (int i = 0; i < n; ++i) {\n        L g = 0;\n        for (int\
    \ j = i; j < n; ++j) {\n          g = std::gcd(g, L(a[j]) * ((m >> j & 1) + 1));\n\
    \          v = std::max(v, g * (j - i + 1));\n        }\n      }\n    }\n  }\n\
    \  return v;\n}\n// Exact state shortest path: (seller rotation, collected-type\
    \ mask), no bounded-horizon formula.\nstatic L buy(const V &p, int fee) {\n  int\
    \ n = int(p.size());\n  if (!n) {\n    return 0;\n  }\n  int all = 1 << n, sz\
    \ = n * all;\n  LV d(sz, LLONG_MAX);\n  V used(sz);\n  d[0] = 0;\n  for (int it\
    \ = 0; it < sz; ++it) {\n    int s = -1;\n    for (int i = 0; i < sz; ++i) {\n\
    \      if (!used[i] && d[i] != LLONG_MAX && (s < 0 || d[i] < d[s])) {\n      \
    \  s = i;\n      }\n    }\n    if (s < 0) {\n      break;\n    }\n    used[s]\
    \ = 1;\n    int t = s / all, m = s % all;\n    if (m == all - 1) {\n      return\
    \ d[s];\n    }\n    auto relax = [&](int j, L w) { d[j] = std::min(d[j], d[s]\
    \ + w); };\n    relax((t + 1) % n * all + m, fee);\n    for (int i = 0; i < n;\
    \ ++i) {\n      relax(t * all + (m | (1 << ((i + t) % n))), p[i]);\n    }\n  }\n\
    \  std::abort();\n}\nint main() {\n  std::mt19937 rnd(19690027);\n  long long\
    \ checks = 0;\n  for (int n = 1; n <= 6; ++n) {\n    auto w = words(n, 3, -1);\n\
    \    for (int t = 0; t < 320; ++t) {\n      int k = int(rnd() % n) + 1;\n    \
    \  V lo(n, -1), hi(n, 1);\n      for (int i = 0; i < n; ++i) {\n        lo[i]\
    \ += rnd() % 2;\n        hi[i] -= rnd() % 2;\n      }\n      auto s = windows(w[rnd()\
    \ % w.size()], k);\n      if (t & 1) {\n        s[rnd() % n] += 1;\n      }\n\
    \      auto got = cyclic_window_sum_preimage(s, k, lo, hi);\n      bool yes =\
    \ false;\n      for (auto &x : w) {\n        if (bounds(x, lo, hi) && windows(x,\
    \ k) == s) {\n          yes = true;\n          break;\n        }\n      }\n  \
    \    assert(bool(got) == yes);\n      if (got) {\n        assert(bounds(*got,\
    \ lo, hi) && windows(*got, k) == s);\n      }\n      ++checks;\n      std::vector<AdjacentExtremumObservation>\
    \ o;\n      auto y = w[rnd() % w.size()];\n      for (int i = 0; i + 1 < n; ++i)\
    \ {\n        bool mx = rnd() % 2;\n        o.push_back({mx ? std::max(y[i], y[i\
    \ + 1]) : std::min(y[i], y[i + 1]), mx});\n      }\n      if (n > 1 && (t & 1))\
    \ {\n        ++o[rnd() % (n - 1)].value;\n      }\n      auto z = adjacent_extremum_preimage(o,\
    \ lo, hi);\n      yes = false;\n      for (auto &x : w) {\n        if (bounds(x,\
    \ lo, hi) && observed(x, o)) {\n          yes = true;\n          break;\n    \
    \    }\n      }\n      assert(bool(z) == yes);\n      if (z) {\n        assert(bounds(*z,\
    \ lo, hi) && observed(*z, o));\n      }\n      ++checks;\n      int b = rnd()\
    \ % 3;\n      V price(n);\n      for (int &v : price) {\n        v = rnd() % 4;\n\
    \      }\n      auto lr = weighted_lipschitz_replacements(y, price, b);\n    \
    \  L best = LLONG_MAX;\n      for (auto &x : w) {\n        if (lip(x, b)) {\n\
    \          best = std::min(best, edits(y, x, price));\n        }\n      }\n  \
    \    assert(lr.cost == best && lip(lr.values, b) && edits(y, lr.values, price)\
    \ == best);\n      ++checks;\n    }\n    for (auto &a : w) {\n      auto e = erase_value_max_subarray(a);\n\
    \      L v = sub(a);\n      for (int x : a) {\n        V b = a;\n        b.erase(std::remove(b.begin(),\
    \ b.end(), x), b.end());\n        v = std::max(v, sub(b));\n      }\n      assert(e\
    \ && e->sum == v);\n      V b = a;\n      if (e->erased) {\n        b.erase(std::remove(b.begin(),\
    \ b.end(), *e->erased), b.end());\n      }\n      assert(sub(b) == v);\n     \
    \ ++checks;\n      for (int x = -2; x <= 2; ++x) {\n        auto r = one_edit_balanced_cuts(a,\
    \ x);\n        int m = cuts(a);\n        for (int i = 0; i < n; ++i) {\n     \
    \     V b = a;\n          b[i] = x;\n          m = std::max(m, cuts(b));\n   \
    \     }\n        V f = a;\n        if (r.position) {\n          f[*r.position]\
    \ = x;\n        }\n        assert(r.cuts == m && cuts(f) == m);\n        ++checks;\n\
    \      }\n      if (n <= 5) {\n        for (int k = 0; k <= std::min(n, 3); ++k)\
    \ {\n          assert(budget_neighbor_copy_minimum(a, k) == copied(a, k));\n \
    \         ++checks;\n        }\n      }\n    }\n    for (int t = 0; t < 130; ++t)\
    \ {\n      V p(n);\n      for (int &v : p) {\n        v = 1 + rnd() % 16;\n  \
    \    }\n      int k = rnd() % (n + 1);\n      auto x = one_time_doubling_gcd_window(p,\
    \ k);\n      assert(x.score == gcdscore(p, k));\n      int s = 40;\n      for\
    \ (int i = x.left; i < x.right; ++i) {\n        s = std::min(s, std::countr_zero(unsigned(p[i])));\n\
    \      }\n      int edits = 0;\n      L g = 0;\n      for (int i = x.left; i <\
    \ x.right; ++i) {\n        bool twice = x.doubled && std::countr_zero(unsigned(p[i]))\
    \ == s;\n        edits += twice;\n        g = std::gcd(g, L(p[i]) * (1 + twice));\n\
    \      }\n      assert(edits <= k && g * (x.right - x.left) == x.score);\n   \
    \   ++checks;\n      if (n <= 5) {\n        int fee = rnd() % 7;\n        auto\
    \ z = cyclic_purchase_rotations(p, fee);\n        assert(z.cost == buy(p, fee));\n\
    \        ++checks;\n      }\n    }\n  }\n  assert(cyclic_window_sum_preimage({L(INT_MAX)\
    \ * 3, L(INT_MAX) * 3, L(INT_MAX) * 3}, 3,\n                                 \
    \   V(3, INT_MAX), V(3, INT_MAX)) == V(3, INT_MAX));\n  assert(!cyclic_window_sum_preimage({LLONG_MAX,\
    \ LLONG_MIN}, 1, {INT_MIN, INT_MIN},\n                                     {INT_MAX,\
    \ INT_MAX}));\n  assert(weighted_lipschitz_replacements({INT_MIN, INT_MAX}, {INT_MAX,\
    \ INT_MAX}, INT_MAX).cost ==\n         INT_MAX);\n  assert(erase_value_max_subarray({INT_MIN})->sum\
    \ == INT_MIN && !erase_value_max_subarray({}));\n  assert(one_time_doubling_gcd_window({INT_MAX,\
    \ INT_MAX}, 2).score == 4LL * INT_MAX);\n  assert(cyclic_purchase_rotations({},\
    \ 0).cost == 0);\n  // Official public examples, evaluated by the same public\
    \ library functions.\n  assert(budget_neighbor_copy_minimum({3, 1, 2}, 1) == 4\
    \ &&\n         budget_neighbor_copy_minimum({5}, 3) == 5);\n  assert(budget_neighbor_copy_minimum({2,\
    \ 2, 1, 3}, 2) == 5 &&\n         budget_neighbor_copy_minimum({4, 1, 2, 2, 4,\
    \ 3}, 3) == 10);\n  assert(erase_value_max_subarray({-3, 2, -2, -1, 3, -2, 3})->sum\
    \ == 7 &&\n         erase_value_max_subarray({1, 2, 3, 4})->sum == 10);\n  assert(one_edit_balanced_cuts({2,\
    \ -1, 2}, 3).cuts == 1 &&\n         one_edit_balanced_cuts({0, 0, 0}, 1).cuts\
    \ == 2);\n  assert(\n      one_edit_balanced_cuts({22, 4, -25, -20, -15, 15, -16,\
    \ 7, 19, -10, 0, -13, -14}, -33).cuts ==\n      4);\n  assert(one_time_doubling_gcd_window({2,\
    \ 4}, 1).score == 8 &&\n         one_time_doubling_gcd_window({3, 5, 7}, 2).score\
    \ == 14 &&\n         one_time_doubling_gcd_window({5, 5, 5}, 1).score == 15);\n\
    \  assert(cyclic_purchase_rotations({20, 1, 15}, 5).cost == 13 &&\n         cyclic_purchase_rotations({1,\
    \ 2, 3}, 4).cost == 6);\n  std::cout << checks << \" oracle comparisons; 14 official\
    \ examples passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CyclicWindowSumPreimage.hpp
  - daily/algorithm/AdjacentExtremumObservations.hpp
  - daily/algorithm/WeightedLipschitzReplacements.hpp
  - daily/algorithm/BudgetNeighborCopyMinimum.hpp
  - daily/algorithm/EraseValueMaxSubarray.hpp
  - daily/algorithm/OneEditBalancedCuts.hpp
  - daily/algorithm/OneTimeDoublingGcdWindow.hpp
  - daily/algorithm/CyclicPurchaseRotations.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_01.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_01.cpp
- /library/tests/sequence_transforms/range2_01.cpp.html
title: tests/sequence_transforms/range2_01.cpp
---
