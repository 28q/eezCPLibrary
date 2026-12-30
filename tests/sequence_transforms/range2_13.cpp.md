---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ComingOfAgeStoneGifts.hpp
    title: "\u5404 i \u3078\u5168 j<i \u306E\u6B63\u306E\u8981\u7D20\u304B\u30891\u305A\
      \u3064\u79FB\u9001\u3059\u308B\u6700\u7D42\u5217"
  - icon: ':warning:'
    path: daily/algorithm/CyclicHolidayProductivity.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u6700\u8FD1\u508D\u9078\u629E\u70B9\u307E\u3067\
      \u306E\u8DDD\u96E2\u306B\u3088\u308B\u91CD\u307F\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/CyclicMancalaSowing.hpp
    title: "\u6307\u5B9A\u9805\u30920\u306B\u3057\u5143\u306E\u5024\u3092\u53F3\u96A3\
      \u304B\u3089\u5186\u74B0\u9806\u306B\u5358\u4F4D\u52A0\u7B97\u3059\u308B\u5217\
      \u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/DualResourceEnemyPrefix.hpp
    title: "\u4E8C\u7A2E\u306E\u8CC7\u6E90\u6D88\u8CBB\u306E\u3044\u305A\u308C\u304B\
      \u3092\u9078\u3093\u3067\u6E80\u305F\u305B\u308B\u6700\u5927\u63A5\u982D\u8F9E\
      \u9577"
  - icon: ':warning:'
    path: daily/algorithm/ForbiddenBlockSumSplits.hpp
    title: "\u7981\u6B62\u548C\u306E\u533A\u9593\u3092\u4F5C\u3089\u306A\u3044\u5206\
      \u5272\u306E\u901A\u308A\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneUnitDailyInventoryTrades.hpp
    title: "\u4E00\u70B9\u305A\u3064\u8CFC\u5165\u30FB\u58F2\u5374\u3092\u9078\u3076\
      \u53D6\u5F15\u5217\u306E\u6700\u5927\u5229\u76CA\uFF08\u8907\u6570\u4FDD\u6709\
      \u53EF\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/PairEndpointWindowSpectrum.hpp
    title: "\u5404\u7D44\u306E\u3069\u3061\u3089\u304B\u4E00\u7AEF\u3092\u6B8B\u3059\
      \u533A\u9593\u306E\u500B\u6570\u3092\u9577\u3055\u5225\u306B\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TernaryMajorityLeafEdits.hpp
    title: "\u4E09\u3064\u7D44\u591A\u6570\u6C7A\u306E\u6839\u3092\u6307\u5B9A\u5024\
      \u306B\u3059\u308B\u6700\u5C0F\u8CBB\u7528\u306E\u8449\u53CD\u8EE2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CyclicMancalaSowing.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicMancalaSowing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicMancalaSowing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ cyclic_mancala_sowing(const std::vector<int> &a,\n                         \
    \                              const std::vector<int> &moves) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  int n = (int)a.size();\n  std::vector<L> bit(n + 1);\n  auto upd = [&](int\
    \ i, L d) {\n    for (++i; i <= n; i += i & -i) {\n      bit[i] += d;\n    }\n\
    \  };\n  auto get = [&](int i) {\n    L s = 0;\n    for (++i; i; i -= i & -i)\
    \ {\n      s += bit[i];\n    }\n    return s;\n  };\n  auto add = [&](int l, int\
    \ r, L x) {\n    if (l < r) {\n      upd(l, x);\n      upd(r, -x);\n    }\n  };\n\
    \  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative stones\");\n    }\n    add(i, i + 1, a[i]);\n  }\n  for (int x : moves)\
    \ {\n    if (x < 0 || x >= n) {\n      throw std::out_of_range(\"invalid pit\"\
    );\n    }\n    L s = get(x);\n    add(x, x + 1, -s);\n    add(0, n, s / n);\n\
    \    int rest = (int)(s % n), right = std::min(n, x + 1 + rest);\n    add(x +\
    \ 1, right, 1);\n    add(0, rest - (right - x - 1), 1);\n  }\n  std::vector<L>\
    \ ans(n);\n  for (int i = 0; i < n; ++i) {\n    ans[i] = get(i);\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ComingOfAgeStoneGifts.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComingOfAgeStoneGifts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ComingOfAgeStoneGifts.hpp.html\n\
    #line 10 \"daily/algorithm/ComingOfAgeStoneGifts.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::int64_t> coming_of_age_stone_gifts(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::int64_t>\
    \ delta(a.size() + 1), ans;\n  int n = (int)a.size();\n  std::int64_t giving =\
    \ 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative inventory\");\n    }\n    giving += delta[i];\n    auto total = a[i]\
    \ + giving;\n    int t = (int)std::min<std::int64_t>(n - i - 1, total);\n    ++delta[i\
    \ + 1];\n    --delta[i + 1 + t];\n    ans.push_back(total - t);\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TernaryMajorityLeafEdits.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TernaryMajorityLeafEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryMajorityLeafEdits.hpp.html\n\
    #line 5 \"daily/algorithm/TernaryMajorityLeafEdits.hpp\"\n#include <array>\n#line\
    \ 9 \"daily/algorithm/TernaryMajorityLeafEdits.hpp\"\n#include <numeric>\n#line\
    \ 11 \"daily/algorithm/TernaryMajorityLeafEdits.hpp\"\n#include <utility>\n#line\
    \ 13 \"daily/algorithm/TernaryMajorityLeafEdits.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MajorityLeafPlan {\n  std::int64_t cost;\n  std::vector<int> indices;\n\
    };\ninline MajorityLeafPlan ternary_majority_leaf_edits(const std::vector<int>\
    \ &a,\n                                                    const std::vector<int>\
    \ &price, int target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty()\
    \ || a.size() != price.size() || (target != 0 && target != 1)) {\n    throw std::invalid_argument(\"\
    invalid leaves or target\");\n  }\n  struct Node {\n    int val;\n    std::array<std::int64_t,\
    \ 2> cost;\n  };\n  std::vector<std::vector<Node>> layers(1);\n  for (int i =\
    \ 0; i < (int)a.size(); ++i) {\n    if ((a[i] != 0 && a[i] != 1) || price[i] <\
    \ 0) {\n      throw std::invalid_argument(\"invalid bit or cost\");\n    }\n \
    \   layers[0].push_back({a[i], {a[i] ? price[i] : 0, a[i] ? 0 : price[i]}});\n\
    \  }\n  while (layers.back().size() > 1) {\n    const auto &row = layers.back();\n\
    \    if (row.size() % 3) {\n      throw std::invalid_argument(\"length not a power\
    \ of three\");\n    }\n    std::vector<Node> next;\n    for (std::size_t i = 0;\
    \ i < row.size(); i += 3) {\n      Node v{};\n      v.val = (row[i].val + row[i\
    \ + 1].val + row[i + 2].val >= 2);\n      for (int b = 0; b < 2; ++b) {\n    \
    \    auto u = row[i].cost[b], w = row[i + 1].cost[b], z = row[i + 2].cost[b];\n\
    \        v.cost[b] = u + w + z - std::max({u, w, z});\n      }\n      next.push_back(v);\n\
    \    }\n    layers.push_back(std::move(next));\n  }\n  MajorityLeafPlan ans{layers.back()[0].cost[target],\
    \ {}};\n  auto rec = [&](auto &&self, int t, int j) -> void {\n    const auto\
    \ &v = layers[t][j];\n    if (v.val == target) {\n      return;\n    }\n    if\
    \ (!t) {\n      ans.indices.push_back(j);\n      return;\n    }\n    std::array<int,\
    \ 3> ix = {3 * j, 3 * j + 1, 3 * j + 2};\n    std::sort(ix.begin(), ix.end(),\
    \ [&](int x, int y) {\n      return std::pair(layers[t - 1][x].cost[target], x)\
    \ <\n             std::pair(layers[t - 1][y].cost[target], y);\n    });\n    self(self,\
    \ t - 1, ix[0]);\n    self(self, t - 1, ix[1]);\n  };\n  rec(rec, (int)layers.size()\
    \ - 1, 0);\n  return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DualResourceEnemyPrefix.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualResourceEnemyPrefix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DualResourceEnemyPrefix.hpp.html\n\
    #line 10 \"daily/algorithm/DualResourceEnemyPrefix.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DualResourcePrefix {\n  int defeated, health, magic;\n};\ninline DualResourcePrefix\
    \ dual_resource_enemy_prefix(const std::vector<std::pair<int, int>> &a,\n    \
    \                                                 int health, int magic) {\n \
    \ if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (health <\
    \ 0 || magic < 0) {\n    throw std::invalid_argument(\"negative resource\");\n\
    \  }\n  for (auto [x, y] : a) {\n    if (x < 0 || y < 0) {\n      throw std::invalid_argument(\"\
    negative cost\");\n    }\n  }\n  bool swap = health > magic;\n  int b = std::min(health,\
    \ magic), other = std::max(health, magic);\n  if (b > 2000000) {\n    throw std::length_error(\"\
    smaller capacity exceeds supported domain\");\n  }\n  std::vector<int> d(b + 1,\
    \ -1), next(b + 1);\n  d[0] = other;\n  DualResourcePrefix best{0, health, magic};\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    auto [small, big] = a[i];\n\
    \    if (swap) {\n      std::swap(small, big);\n    }\n    std::fill(next.begin(),\
    \ next.end(), -1);\n    for (int j = 0; j <= b; ++j) {\n      if (d[j] >= 0) {\n\
    \        if (small <= b - j) {\n          next[j + small] = std::max(next[j +\
    \ small], d[j]);\n        }\n        if (big <= d[j]) {\n          next[j] = std::max(next[j],\
    \ d[j] - big);\n        }\n      }\n    }\n    int k = 0;\n    while (k <= b &&\
    \ next[k] < 0) {\n      ++k;\n    }\n    if (k > b) {\n      break;\n    }\n \
    \   best = {i + 1, swap ? next[k] : b - k, swap ? b - k : next[k]};\n    d.swap(next);\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CyclicHolidayProductivity.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicHolidayProductivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicHolidayProductivity.hpp.html\n\
    #line 10 \"daily/algorithm/CyclicHolidayProductivity.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CyclicHolidayPlan {\n  std::int64_t production;\n  std::vector<int>\
    \ holidays;\n};\ninline CyclicHolidayPlan cyclic_holiday_productivity(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    throw std::invalid_argument(\"empty week\");\n  }\n  int n = (int)a.size();\n\
    \  std::vector<std::int64_t> gain(n + 1), dp(n + 1);\n  std::vector<int> from(n\
    \ + 1);\n  for (int g = 2; g <= n; ++g) {\n    gain[g] = gain[g - 1] + a[g / 2\
    \ - 1];\n  }\n  for (int i = 1; i <= n; ++i) {\n    dp[i] = dp[i - 1];\n    from[i]\
    \ = i - 1;\n    for (int g = 2; g <= i; ++g) {\n      if (dp[i - g] + gain[g]\
    \ > dp[i]) {\n        dp[i] = dp[i - g] + gain[g];\n        from[i] = i - g;\n\
    \      }\n    }\n  }\n  std::vector<int> h;\n  for (int i = n; i;) {\n    i =\
    \ from[i];\n    h.push_back(i);\n  }\n  std::reverse(h.begin(), h.end());\n  return\
    \ {dp[n], h};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneUnitDailyInventoryTrades.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnitDailyInventoryTrades.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnitDailyInventoryTrades.hpp.html\n\
    #line 7 \"daily/algorithm/OneUnitDailyInventoryTrades.hpp\"\n#include <functional>\n\
    #line 9 \"daily/algorithm/OneUnitDailyInventoryTrades.hpp\"\n#include <queue>\n\
    #line 13 \"daily/algorithm/OneUnitDailyInventoryTrades.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct InventoryTradePlan {\n  std::int64_t profit;\n  std::vector<int> action;\n\
    };\ninline InventoryTradePlan one_unit_daily_inventory_trades(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  std::priority_queue<E, std::vector<E>, std::greater<E>>\
    \ heap;\n  InventoryTradePlan ans{0, std::vector<int>(a.size())};\n  for (int\
    \ i = 0; i < (int)a.size(); ++i) {\n    int p = a[i];\n    if (p < 0) {\n    \
    \  throw std::invalid_argument(\"negative price\");\n    }\n    if (!heap.empty()\
    \ && heap.top().first < p) {\n      auto [q, j] = heap.top();\n      heap.pop();\n\
    \      ans.profit += std::int64_t(p) - q;\n      --ans.action[j];\n      ++ans.action[i];\n\
    \      heap.emplace(p, i);\n    }\n    heap.emplace(p, i);\n  }\n  return ans;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PairEndpointWindowSpectrum.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairEndpointWindowSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairEndpointWindowSpectrum.hpp.html\n\
    #line 10 \"daily/algorithm/PairEndpointWindowSpectrum.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> pair_endpoint_window_spectrum(int m,\n          \
    \                                            const std::vector<std::pair<int,\
    \ int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (m <\
    \ 0) {\n    throw std::invalid_argument(\"negative line length\");\n  }\n  if\
    \ (m > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"\
    line too long\");\n  }\n  std::vector<std::vector<int>> ids(m);\n  for (int i\
    \ = 0; i < (int)a.size(); ++i) {\n    auto [x, y] = a[i];\n    if (x < 0 || x\
    \ >= m || y < 0 || y >= m) {\n      throw std::invalid_argument(\"invalid endpoint\"\
    );\n    }\n    ids[x].push_back(i);\n    ids[y].push_back(i);\n  }\n  std::vector<int>\
    \ out(m + 1);\n  if (a.empty()) {\n    for (int d = 1; d <= m; ++d) {\n      out[d]\
    \ = m - d + 1;\n    }\n    return out;\n  }\n  std::vector<int> hit(a.size()),\
    \ diff(m + 2);\n  int matched = 0, r = 0;\n  for (int l = 0; l < m; ++l) {\n \
    \   while (r < m && matched < (int)a.size()) {\n      for (int id : ids[r++])\
    \ {\n        matched += !hit[id]++;\n      }\n    }\n    if (matched < (int)a.size())\
    \ {\n      break;\n    }\n    ++diff[r - l];\n    --diff[m - l + 1];\n    for\
    \ (int id : ids[l]) {\n      matched -= !--hit[id];\n    }\n  }\n  for (int d\
    \ = 1; d <= m; ++d) {\n    out[d] = out[d - 1] + diff[d];\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ForbiddenBlockSumSplits.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenBlockSumSplits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenBlockSumSplits.hpp.html\n\
    #line 8 \"daily/algorithm/ForbiddenBlockSumSplits.hpp\"\n#include <map>\n#line\
    \ 11 \"daily/algorithm/ForbiddenBlockSumSplits.hpp\"\n\nnamespace eez::daily {\n\
    inline int forbidden_block_sum_splits(const std::vector<int> &a, std::vector<int>\
    \ forbidden,\n                                      int mod) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (mod <= 0) {\n    throw\
    \ std::invalid_argument(\"nonpositive modulus\");\n  }\n  std::sort(forbidden.begin(),\
    \ forbidden.end());\n  forbidden.erase(std::unique(forbidden.begin(), forbidden.end()),\
    \ forbidden.end());\n  std::map<std::int64_t, int> groups{{0, 1 % mod}};\n  std::int64_t\
    \ sum = 0;\n  int all = 1 % mod, ways = all;\n  for (int x : a) {\n    sum +=\
    \ x;\n    ways = all;\n    for (int f : forbidden) {\n      auto it = groups.find(sum\
    \ - f);\n      if (it != groups.end()) {\n        ways -= it->second;\n      \
    \  if (ways < 0) {\n          ways += mod;\n        }\n      }\n    }\n    auto\
    \ &curr = groups[sum];\n    curr = (int)((std::int64_t(curr) + ways) % mod);\n\
    \    all = (int)((std::int64_t(all) + ways) % mod);\n  }\n  return ways;\n}\n\
    } // namespace eez::daily\n#line 9 \"tests/sequence_transforms/range2_13.cpp\"\
    \n#include <set>\n#line 11 \"tests/sequence_transforms/range2_13.cpp\"\n#include\
    \ <cassert>\n#include <climits>\n#include <iostream>\n#line 15 \"tests/sequence_transforms/range2_13.cpp\"\
    \n#include <random>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using L = std::int64_t;\nusing E = std::pair<int, int>;\nstatic int majority(V\
    \ v) {\n  while (v.size() > 1) {\n    V w;\n    for (int i = 0; i < (int)v.size();\
    \ i += 3) {\n      w.push_back(v[i] + v[i + 1] + v[i + 2] >= 2);\n    }\n    v\
    \ = w;\n  }\n  return v[0];\n}\nstatic L holiday(const V &a, unsigned mask) {\n\
    \  int n = (int)a.size();\n  L sum = 0;\n  for (int i = 0; i < n; ++i) {\n   \
    \ int d = n;\n    for (int j = 0; j < n; ++j) {\n      if ((mask >> j) & 1) {\n\
    \        d = std::min({d, std::abs(i - j), n - std::abs(i - j)});\n      }\n \
    \   }\n    if (d) {\n      sum += a[d - 1];\n    }\n  }\n  return sum;\n}\nstatic\
    \ int splits(const V &a, const V &f, int mod) {\n  int n = (int)a.size();\n  if\
    \ (!n) {\n    return 1 % mod;\n  }\n  int count = 0;\n  for (int mask = 0; mask\
    \ < (1 << (n - 1)); ++mask) {\n    bool ok = true;\n    L s = 0;\n    for (int\
    \ j = 0; j < n; ++j) {\n      s += a[j];\n      if (j == n - 1 || (mask >> j &\
    \ 1)) {\n        ok &= std::find(f.begin(), f.end(), s) == f.end();\n        s\
    \ = 0;\n      }\n    }\n    count += ok;\n  }\n  return count % mod;\n}\nint main()\
    \ {\n  int cnt = 0;\n  std::mt19937 g(130781);\n  for (int rep = 0; rep < 620;\
    \ ++rep) {\n    int n = g() % 9;\n    V a(n);\n    for (int &x : a) {\n      x\
    \ = g() % 8;\n    }\n    V moves;\n    std::vector<L> literal(a.begin(), a.end());\n\
    \    for (int t = 0; n && t < 8; ++t) {\n      int i = g() % n;\n      moves.push_back(i);\n\
    \      int s = (int)literal[i];\n      literal[i] = 0;\n      for (int j = 1;\
    \ j <= s; ++j) {\n        ++literal[(i + j) % n];\n      }\n      assert(cyclic_mancala_sowing(a,\
    \ moves) == literal);\n      ++cnt;\n    }\n    std::vector<L> gift(a.begin(),\
    \ a.end());\n    for (int j = 0; j < n; ++j) {\n      for (int i = 0; i < j; ++i)\
    \ {\n        if (gift[i] > 0) {\n          --gift[i];\n          ++gift[j];\n\
    \        }\n      }\n    }\n    assert(coming_of_age_stone_gifts(a) == gift);\n\
    \    ++cnt;\n    int z = rep % 4 == 0 ? 9 : rep % 4 == 1 ? 1 : 3;\n    V bits(z),\
    \ prices(z);\n    for (int j = 0; j < z; ++j) {\n      bits[j] = g() % 2;\n  \
    \    prices[j] = g() % 7;\n    }\n    for (int b = 0; b <= 1; ++b) {\n      L\
    \ best = LLONG_MAX;\n      for (int mask = 0; mask < (1 << z); ++mask) {\n   \
    \     V w = bits;\n        L cost = 0;\n        for (int j = 0; j < z; ++j) {\n\
    \          if (mask >> j & 1) {\n            w[j] ^= 1;\n            cost += prices[j];\n\
    \          }\n        }\n        if (majority(w) == b) {\n          best = std::min(best,\
    \ cost);\n        }\n      }\n      auto plan = ternary_majority_leaf_edits(bits,\
    \ prices, b);\n      V w = bits;\n      L ps = 0;\n      for (int j : plan.indices)\
    \ {\n        assert(j >= 0 && j < z);\n        w[j] ^= 1;\n        ps += prices[j];\n\
    \      }\n      assert(majority(w) == b && ps == best && best == plan.cost);\n\
    \      ++cnt;\n    }\n    std::vector<E> fights(n);\n    for (auto &[h, m] : fights)\
    \ {\n      h = g() % 7;\n      m = g() % 7;\n    }\n    int hp = g() % 15, mp\
    \ = g() % 15, level = 0;\n    std::set<E> states{{hp, mp}};\n    for (auto [h,\
    \ m] : fights) {\n      std::set<E> next;\n      for (auto [x, y] : states) {\n\
    \        if (x >= h) {\n          next.emplace(x - h, y);\n        }\n       \
    \ if (y >= m) {\n          next.emplace(x, y - m);\n        }\n      }\n     \
    \ if (next.empty()) {\n        break;\n      }\n      states.swap(next);\n   \
    \   ++level;\n    }\n    auto win = dual_resource_enemy_prefix(fights, hp, mp);\n\
    \    assert(win.defeated == level && states.count({win.health, win.magic}));\n\
    \    ++cnt;\n    if (n) {\n      V payment(n);\n      for (int &x : payment) {\n\
    \        x = int(g() % 15) - 6;\n      }\n      L best = LLONG_MIN;\n      for\
    \ (unsigned mask = 1; mask < (1u << n); ++mask) {\n        best = std::max(best,\
    \ holiday(payment, mask));\n      }\n      auto p = cyclic_holiday_productivity(payment);\n\
    \      unsigned mask = 0;\n      for (int j : p.holidays) {\n        assert(j\
    \ >= 0 && j < n && !(mask >> j & 1));\n        mask |= 1u << j;\n      }\n   \
    \   assert(mask && holiday(payment, mask) == best && p.production == best);\n\
    \      ++cnt;\n    }\n    L best = 0;\n    auto dfs = [&](auto &&self, int j,\
    \ int inventory, L cash) -> void {\n      if (j == n) {\n        if (!inventory)\
    \ {\n          best = std::max(best, cash);\n        }\n        return;\n    \
    \  }\n      self(self, j + 1, inventory, cash);\n      self(self, j + 1, inventory\
    \ + 1, cash - a[j]);\n      if (inventory) {\n        self(self, j + 1, inventory\
    \ - 1, cash + a[j]);\n      }\n    };\n    dfs(dfs, 0, 0, 0);\n    auto p = one_unit_daily_inventory_trades(a);\n\
    \    L cash = 0;\n    int held = 0;\n    for (int j = 0; j < n; ++j) {\n     \
    \ int x = p.action[j];\n      assert(-1 <= x && x <= 1);\n      held -= x;\n \
    \     assert(held >= 0);\n      cash += L(x) * a[j];\n    }\n    assert(cash ==\
    \ best && best == p.profit && !held);\n    ++cnt;\n    int m = g() % 9;\n    std::vector<E>\
    \ pairs;\n    if (m) {\n      for (int j = 0; j < n; ++j) {\n        pairs.emplace_back(g()\
    \ % m, g() % m);\n      }\n    }\n    V counts(m + 1);\n    for (int l = 0; l\
    \ < m; ++l) {\n      for (int r = l + 1; r <= m; ++r) {\n        bool ok = true;\n\
    \        for (auto [x, y] : pairs) {\n          ok &= (l <= x && x < r) || (l\
    \ <= y && y < r);\n        }\n        counts[r - l] += ok;\n      }\n    }\n \
    \   assert(pair_endpoint_window_spectrum(m, pairs) == counts);\n    ++cnt;\n \
    \   V f(g() % 6);\n    for (int &x : f) {\n      x = int(g() % 7) - 3;\n    }\n\
    \    for (int &x : a) {\n      x = int(g() % 9) - 4;\n    }\n    int mod = std::array<int,\
    \ 4>{1, 6, 998244353, INT_MAX}[rep % 4];\n    assert(forbidden_block_sum_splits(a,\
    \ f, mod) == splits(a, f, mod));\n    ++cnt;\n  }\n  /* ABC340E sample 1 */ assert(\n\
    \      (cyclic_mancala_sowing({1, 2, 3, 4, 5}, {2, 4, 0}) == std::vector<L>{0,\
    \ 4, 2, 7, 2}));\n  ++cnt;\n  /* ABC340E sample 2 */ assert((\n      cyclic_mancala_sowing({1000000000,\
    \ 1000000000, 1000000000}, {0, 1, 0, 1, 0, 1, 0, 1, 0, 1}) ==\n      std::vector<L>{104320141,\
    \ 45436840, 2850243019}));\n  ++cnt;\n  /* ABC340E sample 3 */ assert((cyclic_mancala_sowing({1},\
    \ {0, 0, 0, 0}) == std::vector<L>{1}));\n  ++cnt;\n  /* ABC388D sample 1 */ assert(\n\
    \      (coming_of_age_stone_gifts({5, 0, 9, 3}) == std::vector<L>{2, 0, 10, 5}));\n\
    \  ++cnt;\n  /* ABC388D sample 2 */ assert(\n      (coming_of_age_stone_gifts({4,\
    \ 6, 7, 2, 5}) == std::vector<L>{0, 4, 7, 4, 9}));\n  ++cnt;\n  /* ABC388D sample\
    \ 3 */ assert((coming_of_age_stone_gifts({2, 9, 1, 2, 0, 4, 6, 7, 1, 5}) ==\n\
    \                                 std::vector<L>{0, 2, 0, 0, 0, 4, 7, 10, 4, 10}));\n\
    \  ++cnt;\n  /* ABC391E sample 1 */ assert(\n      (ternary_majority_leaf_edits({0,\
    \ 1, 0, 0, 1, 1, 1, 0, 1}, V(9, 1),\n                                   1 - majority({0,\
    \ 1, 0, 0, 1, 1, 1, 0, 1}))\n           .cost == 1));\n  ++cnt;\n  /* ABC391E\
    \ sample 2 */ assert(\n      (ternary_majority_leaf_edits({0, 0, 0}, V(3, 1),\
    \ 1 - majority({0, 0, 0})).cost == 2));\n  ++cnt;\n  /* ABC410E sample 1 */ assert(\n\
    \      (dual_resource_enemy_prefix({{5, 8}, {5, 6}, {7, 9}, {99, 99}}, 10, 14).defeated\
    \ == 3));\n  ++cnt;\n  /* ABC410E sample 2 */ assert(\n      (dual_resource_enemy_prefix({{3,\
    \ 3}, {3, 3}, {3, 3}}, 3000, 3000).defeated == 3));\n  ++cnt;\n  /* ABC410E sample\
    \ 3 */ assert(\n      (dual_resource_enemy_prefix(\n           {{2, 2}, {2, 3},\
    \ {2, 2}, {1, 2}, {2, 3}, {1, 2}, {3, 3}, {3, 2}, {3, 1}, {3, 2}}, 8, 8)\n   \
    \        .defeated == 9));\n  ++cnt;\n  /* ABC285E sample 1 */ assert(\n     \
    \ (cyclic_holiday_productivity({10, 10, 1, 1, 1, 1, 1}).production == 50));\n\
    \  ++cnt;\n  /* ABC285E sample 2 */ assert(\n      (cyclic_holiday_productivity({200000000,\
    \ 500000000, 1000000000, 800000000, 100000000,\n                             \
    \       80000000, 600000, 900000000, 1, 20})\n           .production == 5100000000));\n\
    \  ++cnt;\n  /* ABC285E sample 3 */ assert(\n      (cyclic_holiday_productivity({38,\
    \    7719,  21238, 2437,  8855,  11797, 8365,\n                              \
    \      32285, 10450, 30612, 5853,  28100, 1142,  281,\n                      \
    \              20537, 15921, 8945,  26285, 2997,  14680})\n           .production\
    \ == 236980));\n  ++cnt;\n  /* ABC250G sample 1 */ assert(\n      (one_unit_daily_inventory_trades({2,\
    \ 5, 4, 3, 7, 1, 8, 6}).profit == 16));\n  ++cnt;\n  /* ABC250G sample 2 */ assert(\n\
    \      (one_unit_daily_inventory_trades({10000, 1000, 100, 10, 1}).profit == 0));\n\
    \  ++cnt;\n  /* ABC250G sample 3 */ assert(\n      (one_unit_daily_inventory_trades({300,\
    \ 1, 4000, 1, 50000, 900000000, 20, 600000, 50000, 300,\n                    \
    \                    50000, 80000000, 900000000, 7000000, 900000000})\n      \
    \     .profit == 2787595378));\n  ++cnt;\n  /* ABC260E sample 1 */ assert(\n \
    \     (pair_endpoint_window_spectrum(5, {{0, 2}, {0, 3}, {1, 4}}) == V{0, 0, 1,\
    \ 3, 2, 1}));\n  ++cnt;\n  /* ABC260E sample 2 */ assert((pair_endpoint_window_spectrum(2,\
    \ {{0, 1}}) == V{0, 2, 1}));\n  ++cnt;\n  /* ABC260E sample 3 */ assert(\n   \
    \   (pair_endpoint_window_spectrum(9, {{0, 4}, {0, 6}, {4, 5}, {4, 7}, {1, 5}})\
    \ ==\n       V{0, 0, 0, 1, 2, 4, 4, 3, 2, 1}));\n  ++cnt;\n  /* ABC370E sample\
    \ 1 */ assert((forbidden_block_sum_splits({1, 2, 3}, {3}, 998244353) == 2));\n\
    \  ++cnt;\n  /* ABC370E sample 2 */ assert((forbidden_block_sum_splits({0, 0,\
    \ 0, 0, 0}, {0}, 998244353) == 0));\n  ++cnt;\n  /* ABC370E sample 3 */ assert(\n\
    \      (forbidden_block_sum_splits({-5, -1, -7, 6, -6, -2, -5, 10, 2, -10}, {5},\
    \ 998244353) == 428));\n  ++cnt;\n  std::cout << cnt << \" range edit 13 oracle\
    \ comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/CyclicMancalaSowing.hpp\"\n#include \"daily/algorithm/ComingOfAgeStoneGifts.hpp\"\
    \n#include \"daily/algorithm/TernaryMajorityLeafEdits.hpp\"\n#include \"daily/algorithm/DualResourceEnemyPrefix.hpp\"\
    \n#include \"daily/algorithm/CyclicHolidayProductivity.hpp\"\n#include \"daily/algorithm/OneUnitDailyInventoryTrades.hpp\"\
    \n#include \"daily/algorithm/PairEndpointWindowSpectrum.hpp\"\n#include \"daily/algorithm/ForbiddenBlockSumSplits.hpp\"\
    \n#include <set>\n#include <array>\n#include <cassert>\n#include <climits>\n#include\
    \ <iostream>\n#include <numeric>\n#include <random>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nusing E = std::pair<int,\
    \ int>;\nstatic int majority(V v) {\n  while (v.size() > 1) {\n    V w;\n    for\
    \ (int i = 0; i < (int)v.size(); i += 3) {\n      w.push_back(v[i] + v[i + 1]\
    \ + v[i + 2] >= 2);\n    }\n    v = w;\n  }\n  return v[0];\n}\nstatic L holiday(const\
    \ V &a, unsigned mask) {\n  int n = (int)a.size();\n  L sum = 0;\n  for (int i\
    \ = 0; i < n; ++i) {\n    int d = n;\n    for (int j = 0; j < n; ++j) {\n    \
    \  if ((mask >> j) & 1) {\n        d = std::min({d, std::abs(i - j), n - std::abs(i\
    \ - j)});\n      }\n    }\n    if (d) {\n      sum += a[d - 1];\n    }\n  }\n\
    \  return sum;\n}\nstatic int splits(const V &a, const V &f, int mod) {\n  int\
    \ n = (int)a.size();\n  if (!n) {\n    return 1 % mod;\n  }\n  int count = 0;\n\
    \  for (int mask = 0; mask < (1 << (n - 1)); ++mask) {\n    bool ok = true;\n\
    \    L s = 0;\n    for (int j = 0; j < n; ++j) {\n      s += a[j];\n      if (j\
    \ == n - 1 || (mask >> j & 1)) {\n        ok &= std::find(f.begin(), f.end(),\
    \ s) == f.end();\n        s = 0;\n      }\n    }\n    count += ok;\n  }\n  return\
    \ count % mod;\n}\nint main() {\n  int cnt = 0;\n  std::mt19937 g(130781);\n \
    \ for (int rep = 0; rep < 620; ++rep) {\n    int n = g() % 9;\n    V a(n);\n \
    \   for (int &x : a) {\n      x = g() % 8;\n    }\n    V moves;\n    std::vector<L>\
    \ literal(a.begin(), a.end());\n    for (int t = 0; n && t < 8; ++t) {\n     \
    \ int i = g() % n;\n      moves.push_back(i);\n      int s = (int)literal[i];\n\
    \      literal[i] = 0;\n      for (int j = 1; j <= s; ++j) {\n        ++literal[(i\
    \ + j) % n];\n      }\n      assert(cyclic_mancala_sowing(a, moves) == literal);\n\
    \      ++cnt;\n    }\n    std::vector<L> gift(a.begin(), a.end());\n    for (int\
    \ j = 0; j < n; ++j) {\n      for (int i = 0; i < j; ++i) {\n        if (gift[i]\
    \ > 0) {\n          --gift[i];\n          ++gift[j];\n        }\n      }\n   \
    \ }\n    assert(coming_of_age_stone_gifts(a) == gift);\n    ++cnt;\n    int z\
    \ = rep % 4 == 0 ? 9 : rep % 4 == 1 ? 1 : 3;\n    V bits(z), prices(z);\n    for\
    \ (int j = 0; j < z; ++j) {\n      bits[j] = g() % 2;\n      prices[j] = g() %\
    \ 7;\n    }\n    for (int b = 0; b <= 1; ++b) {\n      L best = LLONG_MAX;\n \
    \     for (int mask = 0; mask < (1 << z); ++mask) {\n        V w = bits;\n   \
    \     L cost = 0;\n        for (int j = 0; j < z; ++j) {\n          if (mask >>\
    \ j & 1) {\n            w[j] ^= 1;\n            cost += prices[j];\n         \
    \ }\n        }\n        if (majority(w) == b) {\n          best = std::min(best,\
    \ cost);\n        }\n      }\n      auto plan = ternary_majority_leaf_edits(bits,\
    \ prices, b);\n      V w = bits;\n      L ps = 0;\n      for (int j : plan.indices)\
    \ {\n        assert(j >= 0 && j < z);\n        w[j] ^= 1;\n        ps += prices[j];\n\
    \      }\n      assert(majority(w) == b && ps == best && best == plan.cost);\n\
    \      ++cnt;\n    }\n    std::vector<E> fights(n);\n    for (auto &[h, m] : fights)\
    \ {\n      h = g() % 7;\n      m = g() % 7;\n    }\n    int hp = g() % 15, mp\
    \ = g() % 15, level = 0;\n    std::set<E> states{{hp, mp}};\n    for (auto [h,\
    \ m] : fights) {\n      std::set<E> next;\n      for (auto [x, y] : states) {\n\
    \        if (x >= h) {\n          next.emplace(x - h, y);\n        }\n       \
    \ if (y >= m) {\n          next.emplace(x, y - m);\n        }\n      }\n     \
    \ if (next.empty()) {\n        break;\n      }\n      states.swap(next);\n   \
    \   ++level;\n    }\n    auto win = dual_resource_enemy_prefix(fights, hp, mp);\n\
    \    assert(win.defeated == level && states.count({win.health, win.magic}));\n\
    \    ++cnt;\n    if (n) {\n      V payment(n);\n      for (int &x : payment) {\n\
    \        x = int(g() % 15) - 6;\n      }\n      L best = LLONG_MIN;\n      for\
    \ (unsigned mask = 1; mask < (1u << n); ++mask) {\n        best = std::max(best,\
    \ holiday(payment, mask));\n      }\n      auto p = cyclic_holiday_productivity(payment);\n\
    \      unsigned mask = 0;\n      for (int j : p.holidays) {\n        assert(j\
    \ >= 0 && j < n && !(mask >> j & 1));\n        mask |= 1u << j;\n      }\n   \
    \   assert(mask && holiday(payment, mask) == best && p.production == best);\n\
    \      ++cnt;\n    }\n    L best = 0;\n    auto dfs = [&](auto &&self, int j,\
    \ int inventory, L cash) -> void {\n      if (j == n) {\n        if (!inventory)\
    \ {\n          best = std::max(best, cash);\n        }\n        return;\n    \
    \  }\n      self(self, j + 1, inventory, cash);\n      self(self, j + 1, inventory\
    \ + 1, cash - a[j]);\n      if (inventory) {\n        self(self, j + 1, inventory\
    \ - 1, cash + a[j]);\n      }\n    };\n    dfs(dfs, 0, 0, 0);\n    auto p = one_unit_daily_inventory_trades(a);\n\
    \    L cash = 0;\n    int held = 0;\n    for (int j = 0; j < n; ++j) {\n     \
    \ int x = p.action[j];\n      assert(-1 <= x && x <= 1);\n      held -= x;\n \
    \     assert(held >= 0);\n      cash += L(x) * a[j];\n    }\n    assert(cash ==\
    \ best && best == p.profit && !held);\n    ++cnt;\n    int m = g() % 9;\n    std::vector<E>\
    \ pairs;\n    if (m) {\n      for (int j = 0; j < n; ++j) {\n        pairs.emplace_back(g()\
    \ % m, g() % m);\n      }\n    }\n    V counts(m + 1);\n    for (int l = 0; l\
    \ < m; ++l) {\n      for (int r = l + 1; r <= m; ++r) {\n        bool ok = true;\n\
    \        for (auto [x, y] : pairs) {\n          ok &= (l <= x && x < r) || (l\
    \ <= y && y < r);\n        }\n        counts[r - l] += ok;\n      }\n    }\n \
    \   assert(pair_endpoint_window_spectrum(m, pairs) == counts);\n    ++cnt;\n \
    \   V f(g() % 6);\n    for (int &x : f) {\n      x = int(g() % 7) - 3;\n    }\n\
    \    for (int &x : a) {\n      x = int(g() % 9) - 4;\n    }\n    int mod = std::array<int,\
    \ 4>{1, 6, 998244353, INT_MAX}[rep % 4];\n    assert(forbidden_block_sum_splits(a,\
    \ f, mod) == splits(a, f, mod));\n    ++cnt;\n  }\n  /* ABC340E sample 1 */ assert(\n\
    \      (cyclic_mancala_sowing({1, 2, 3, 4, 5}, {2, 4, 0}) == std::vector<L>{0,\
    \ 4, 2, 7, 2}));\n  ++cnt;\n  /* ABC340E sample 2 */ assert((\n      cyclic_mancala_sowing({1000000000,\
    \ 1000000000, 1000000000}, {0, 1, 0, 1, 0, 1, 0, 1, 0, 1}) ==\n      std::vector<L>{104320141,\
    \ 45436840, 2850243019}));\n  ++cnt;\n  /* ABC340E sample 3 */ assert((cyclic_mancala_sowing({1},\
    \ {0, 0, 0, 0}) == std::vector<L>{1}));\n  ++cnt;\n  /* ABC388D sample 1 */ assert(\n\
    \      (coming_of_age_stone_gifts({5, 0, 9, 3}) == std::vector<L>{2, 0, 10, 5}));\n\
    \  ++cnt;\n  /* ABC388D sample 2 */ assert(\n      (coming_of_age_stone_gifts({4,\
    \ 6, 7, 2, 5}) == std::vector<L>{0, 4, 7, 4, 9}));\n  ++cnt;\n  /* ABC388D sample\
    \ 3 */ assert((coming_of_age_stone_gifts({2, 9, 1, 2, 0, 4, 6, 7, 1, 5}) ==\n\
    \                                 std::vector<L>{0, 2, 0, 0, 0, 4, 7, 10, 4, 10}));\n\
    \  ++cnt;\n  /* ABC391E sample 1 */ assert(\n      (ternary_majority_leaf_edits({0,\
    \ 1, 0, 0, 1, 1, 1, 0, 1}, V(9, 1),\n                                   1 - majority({0,\
    \ 1, 0, 0, 1, 1, 1, 0, 1}))\n           .cost == 1));\n  ++cnt;\n  /* ABC391E\
    \ sample 2 */ assert(\n      (ternary_majority_leaf_edits({0, 0, 0}, V(3, 1),\
    \ 1 - majority({0, 0, 0})).cost == 2));\n  ++cnt;\n  /* ABC410E sample 1 */ assert(\n\
    \      (dual_resource_enemy_prefix({{5, 8}, {5, 6}, {7, 9}, {99, 99}}, 10, 14).defeated\
    \ == 3));\n  ++cnt;\n  /* ABC410E sample 2 */ assert(\n      (dual_resource_enemy_prefix({{3,\
    \ 3}, {3, 3}, {3, 3}}, 3000, 3000).defeated == 3));\n  ++cnt;\n  /* ABC410E sample\
    \ 3 */ assert(\n      (dual_resource_enemy_prefix(\n           {{2, 2}, {2, 3},\
    \ {2, 2}, {1, 2}, {2, 3}, {1, 2}, {3, 3}, {3, 2}, {3, 1}, {3, 2}}, 8, 8)\n   \
    \        .defeated == 9));\n  ++cnt;\n  /* ABC285E sample 1 */ assert(\n     \
    \ (cyclic_holiday_productivity({10, 10, 1, 1, 1, 1, 1}).production == 50));\n\
    \  ++cnt;\n  /* ABC285E sample 2 */ assert(\n      (cyclic_holiday_productivity({200000000,\
    \ 500000000, 1000000000, 800000000, 100000000,\n                             \
    \       80000000, 600000, 900000000, 1, 20})\n           .production == 5100000000));\n\
    \  ++cnt;\n  /* ABC285E sample 3 */ assert(\n      (cyclic_holiday_productivity({38,\
    \    7719,  21238, 2437,  8855,  11797, 8365,\n                              \
    \      32285, 10450, 30612, 5853,  28100, 1142,  281,\n                      \
    \              20537, 15921, 8945,  26285, 2997,  14680})\n           .production\
    \ == 236980));\n  ++cnt;\n  /* ABC250G sample 1 */ assert(\n      (one_unit_daily_inventory_trades({2,\
    \ 5, 4, 3, 7, 1, 8, 6}).profit == 16));\n  ++cnt;\n  /* ABC250G sample 2 */ assert(\n\
    \      (one_unit_daily_inventory_trades({10000, 1000, 100, 10, 1}).profit == 0));\n\
    \  ++cnt;\n  /* ABC250G sample 3 */ assert(\n      (one_unit_daily_inventory_trades({300,\
    \ 1, 4000, 1, 50000, 900000000, 20, 600000, 50000, 300,\n                    \
    \                    50000, 80000000, 900000000, 7000000, 900000000})\n      \
    \     .profit == 2787595378));\n  ++cnt;\n  /* ABC260E sample 1 */ assert(\n \
    \     (pair_endpoint_window_spectrum(5, {{0, 2}, {0, 3}, {1, 4}}) == V{0, 0, 1,\
    \ 3, 2, 1}));\n  ++cnt;\n  /* ABC260E sample 2 */ assert((pair_endpoint_window_spectrum(2,\
    \ {{0, 1}}) == V{0, 2, 1}));\n  ++cnt;\n  /* ABC260E sample 3 */ assert(\n   \
    \   (pair_endpoint_window_spectrum(9, {{0, 4}, {0, 6}, {4, 5}, {4, 7}, {1, 5}})\
    \ ==\n       V{0, 0, 0, 1, 2, 4, 4, 3, 2, 1}));\n  ++cnt;\n  /* ABC370E sample\
    \ 1 */ assert((forbidden_block_sum_splits({1, 2, 3}, {3}, 998244353) == 2));\n\
    \  ++cnt;\n  /* ABC370E sample 2 */ assert((forbidden_block_sum_splits({0, 0,\
    \ 0, 0, 0}, {0}, 998244353) == 0));\n  ++cnt;\n  /* ABC370E sample 3 */ assert(\n\
    \      (forbidden_block_sum_splits({-5, -1, -7, 6, -6, -2, -5, 10, 2, -10}, {5},\
    \ 998244353) == 428));\n  ++cnt;\n  std::cout << cnt << \" range edit 13 oracle\
    \ comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CyclicMancalaSowing.hpp
  - daily/algorithm/ComingOfAgeStoneGifts.hpp
  - daily/algorithm/TernaryMajorityLeafEdits.hpp
  - daily/algorithm/DualResourceEnemyPrefix.hpp
  - daily/algorithm/CyclicHolidayProductivity.hpp
  - daily/algorithm/OneUnitDailyInventoryTrades.hpp
  - daily/algorithm/PairEndpointWindowSpectrum.hpp
  - daily/algorithm/ForbiddenBlockSumSplits.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_13.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_13.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_13.cpp
- /library/tests/sequence_transforms/range2_13.cpp.html
title: tests/sequence_transforms/range2_13.cpp
---
