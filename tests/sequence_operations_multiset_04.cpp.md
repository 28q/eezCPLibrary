---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BudgetedBagSwaps.hpp
    title: "2 \u888B\u3092\u6700\u5927 K \u56DE\u4EA4\u63DB\u3057\u3066\u7247\u65B9\
      \u306E\u7DCF\u548C\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ContinuousBagReplacement.hpp
    title: "\u5024\u306E\u66F8\u304D\u63DB\u3048\u3067\u9023\u7D9A\u3059\u308B N \u7A2E\
      \u985E\u3092\u4E00\u3064\u305A\u3064\u96C6\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DisjointNestedPairs.hpp
    title: "\u500D\u7387\u6761\u4EF6\u3092\u6E80\u305F\u3059\u4E8C\u8981\u7D20\u306E\
      \u6700\u5927\u30DA\u30A2\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DistinctGroupSpread.hpp
    title: "\u7B49\u30B5\u30A4\u30BA\u304B\u3064\u540C\u5024\u3092\u542B\u307E\u306A\
      \u3044\u5206\u5272\u306E\u7FA4\u5E45\u7DCF\u548C\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/DivisibleCoinInventory.hpp
    title: "\u6574\u9664\u9396\u306E\u984D\u9762\u3092\u6301\u3064\u6709\u9650\u591A\
      \u91CD\u96C6\u5408\u3067\u6307\u5B9A\u548C\u3092\u4F5C\u308B\u6700\u5C11\u9078\
      \u629E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/EnergyTokenTrading.hpp
    title: "\u672A\u4F7F\u7528\u8981\u7D20\u306E\u8CBB\u7528\u6D88\u8CBB\u30FB\u4FA1\
      \u5024\u56DE\u53CE\u3068\u3057\u3066\u306E\u9078\u629E\u3067\u5F97\u70B9\u3092\
      \u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/EqualSumParcelGroups.hpp
    title: "\u6307\u5B9A K \u500B\u306E\u7B49\u548C\u90E8\u5206\u96C6\u5408\u3078\u306E\
      \u5206\u5272\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/NeighborhoodEarning.hpp
    title: "\u9078\u3093\u3060\u5024\u306E\u8FD1\u508D\u3092\u5168\u524A\u9664\u3059\
      \u308B\u591A\u91CD\u96C6\u5408\u306E\u6700\u5927\u5F97\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/NonemptyParityGrouping.hpp
    title: "\u975E\u7A7A\u30B0\u30EB\u30FC\u30D7\u306E\u548C\u306E\u5076\u5947\u3092\
      \u6307\u5B9A\u3057\u3066\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PairDifferenceBottleneck.hpp
    title: "\u72EC\u7ACB\u306A K \u7D44\u3067\u5DEE\u306E\u6700\u5927\u5024\u3092\u6700\
      \u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ResiduePairClearing.hpp
    title: "\u5270\u4F59\u306E\u548C\u304C\u6307\u5B9A\u5024\u3068\u306A\u308B\u30DA\
      \u30A2\u3067\u5168\u6D88\u53BB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeColorProductPairs.hpp
    title: "\u7570\u306A\u308B 2 \u8272\u3092\u30DA\u30A2\u306B\u3057\u3066\u7A4D\u306E\
      \u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdBulkPurchase.hpp
    title: "\u7D2F\u8A08\u9078\u629E\u6570\u95BE\u5024\u3067\u5358\u4FA1\u304C\u4E0B\
      \u304C\u308B\u5168\u8981\u7D20\u9078\u629E\u306E\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/TwinSupportHeight.hpp
    title: "\u6574\u6570\u5217\u3092\u4E8C\u3064\u306E\u7B49\u548C\u90E8\u5206\u96C6\
      \u5408\u306B\u5206\u3051\u308B\u6700\u5927\u5171\u901A\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ResiduePairClearing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ResiduePairClearing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace residue_pair_clearable_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace residue_pair_clearable_detail\ninline bool residue_pair_clearable(std::span<const\
    \ std::uint32_t> a, std::uint32_t m,\n                                   std::uint32_t\
    \ t) {\n    using namespace residue_pair_clearable_detail;\n\n    check(a.size());\n\
    \    if (!m || t >= m || a.size() % 2)\n        return false;\n    std::map<U,\
    \ U> f;\n    for (auto x : a)\n        ++f[x % m];\n    for (auto [r, c] : f)\
    \ {\n        U s = (U(t) + m - r) % m;\n        if (r == s) {\n            if\
    \ (c % 2)\n                return false;\n        } else {\n            auto jt\
    \ = f.find(s);\n            if (jt == f.end() || c != jt->second)\n          \
    \      return false;\n        }\n    }\n    return true;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/PairDifferenceBottleneck.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairDifferenceBottleneck.hpp.html\n\
    #line 7 \"daily/algorithm/PairDifferenceBottleneck.hpp\"\n#include <optional>\n\
    #line 10 \"daily/algorithm/PairDifferenceBottleneck.hpp\"\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_pair_difference_cap_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_pair_difference_cap_detail\ninline std::optional<std::uint64_t>\
    \ minimum_pair_difference_cap(std::span<const std::uint32_t> p,\n            \
    \                                                    std::uint32_t k) {\n    using\
    \ namespace minimum_pair_difference_cap_detail;\n\n    check(p.size());\n    if\
    \ (k > p.size() / 2)\n        return std::nullopt;\n    if (!k)\n        return\
    \ 0;\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    U lo = 0, hi = a.back() - a.front();\n    while (lo < hi) {\n\
    \        U m = (lo + hi) / 2, n = 0;\n        for (std::size_t i = 1; i < a.size();)\n\
    \            if (a[i] - a[i - 1] <= m) {\n                ++n;\n             \
    \   i += 2;\n            } else\n                ++i;\n        if (n >= k)\n \
    \           hi = m;\n        else\n            lo = m + 1;\n    }\n    return\
    \ lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DisjointNestedPairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointNestedPairs.hpp.html\n\
    #line 10 \"daily/algorithm/DisjointNestedPairs.hpp\"\n\nnamespace eez::daily {\n\
    namespace maximum_nested_pairs_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_nested_pairs_detail\ninline std::uint64_t maximum_nested_pairs(std::span<const\
    \ std::uint32_t> p, std::uint32_t r) {\n    using namespace maximum_nested_pairs_detail;\n\
    \n    check(p.size());\n    if (!r)\n        throw std::invalid_argument(\"positive\
    \ ratio required\");\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t i = 0;\n    for (std::size_t\
    \ j = (a.size() + 1) / 2; j < a.size() && i < a.size() / 2; ++j)\n        if (U(r)\
    \ * a[i] <= a[j])\n            ++i;\n    return i;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ThresholdBulkPurchase.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdBulkPurchase.hpp.html\n\
    #line 10 \"daily/algorithm/ThresholdBulkPurchase.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace minimum_threshold_purchase_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_threshold_purchase_cost_detail\ninline std::uint64_t\
    \ minimum_threshold_purchase_cost(std::span<const std::uint32_t> q,\n        \
    \                                             std::span<const std::uint32_t> b)\
    \ {\n    using namespace minimum_threshold_purchase_cost_detail;\n\n    check(q.size());\n\
    \    check(b.size());\n    if (q.size() != b.size())\n        throw std::invalid_argument(\"\
    length mismatch\");\n    std::vector<std::pair<U, U>> a;\n    U total = 0;\n \
    \   for (std::size_t i = 0; i < q.size(); ++i)\n        if (q[i]) {\n        \
    \    a.emplace_back(b[i], q[i]);\n            total += q[i];\n        }\n    std::sort(a.begin(),\
    \ a.end());\n    std::size_t l = 0, r = a.size();\n    U got = 0, extra = 0;\n\
    \    while (l < r) {\n        if (got >= a[l].first) {\n            got += a[l++].second;\n\
    \            continue;\n        }\n        U take = std::min(a[l].first - got,\
    \ a[r - 1].second);\n        got += take;\n        extra += take;\n        a[r\
    \ - 1].second -= take;\n        if (!a[r - 1].second)\n            --r;\n    }\n\
    \    if (extra > std::numeric_limits<U>::max() - total)\n        throw std::overflow_error(\"\
    cost overflow\");\n    return total + extra;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/EnergyTokenTrading.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EnergyTokenTrading.hpp.html\n\
    #line 10 \"daily/algorithm/EnergyTokenTrading.hpp\"\n\nnamespace eez::daily {\n\
    namespace maximum_token_score_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_token_score_detail\ninline std::uint64_t maximum_token_score(std::span<const\
    \ std::uint32_t> p, std::uint64_t energy) {\n    using namespace maximum_token_score_detail;\n\
    \n    check(p.size());\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t l = 0, r = a.size();\n  \
    \  U score = 0, best = 0;\n    while (l < r) {\n        if (energy >= a[l]) {\n\
    \            energy -= a[l++];\n            ++score;\n            best = std::max(best,\
    \ score);\n        } else if (score) {\n            --score;\n            energy\
    \ += a[--r];\n        } else\n            break;\n    }\n    return best;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/NeighborhoodEarning.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborhoodEarning.hpp.html\n\
    #line 11 \"daily/algorithm/NeighborhoodEarning.hpp\"\n\nnamespace eez::daily {\n\
    namespace maximum_neighborhood_earnings_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_neighborhood_earnings_detail\ninline std::uint64_t maximum_neighborhood_earnings(std::span<const\
    \ std::uint32_t> a,\n                                                   std::uint32_t\
    \ radius) {\n    using namespace maximum_neighborhood_earnings_detail;\n\n   \
    \ check(a.size());\n    std::map<U, U> f;\n    for (U x : a)\n        f[x] +=\
    \ x;\n    std::vector<U> key, best{0};\n    std::size_t j = 0;\n    for (auto\
    \ [x, w] : f) {\n        while (j < key.size() && x - key[j] > radius)\n     \
    \       ++j;\n        best.push_back(std::max(best.back(), best[j] + w));\n  \
    \      key.push_back(x);\n    }\n    return best.back();\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/BudgetedBagSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBagSwaps.hpp.html\n\
    #line 10 \"daily/algorithm/BudgetedBagSwaps.hpp\"\n\nnamespace eez::daily {\n\
    namespace maximum_sum_after_cross_swaps_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_sum_after_cross_swaps_detail\ninline std::uint64_t maximum_sum_after_cross_swaps(std::span<const\
    \ std::uint32_t> p,\n                                                   std::span<const\
    \ std::uint32_t> q,\n                                                   std::uint32_t\
    \ k) {\n    using namespace maximum_sum_after_cross_swaps_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    std::vector<std::uint32_t> a(p.begin(), p.end()), b(q.begin(),\
    \ q.end());\n    std::sort(a.begin(), a.end());\n    std::sort(b.rbegin(), b.rend());\n\
    \    U ans = 0;\n    for (auto x : a)\n        ans += x;\n    for (std::size_t\
    \ i = 0; i < std::min(a.size(), b.size()) && i < k && a[i] < b[i]; ++i)\n    \
    \    ans += b[i] - a[i];\n    return ans;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/NonemptyParityGrouping.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptyParityGrouping.hpp.html\n\
    #line 9 \"daily/algorithm/NonemptyParityGrouping.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace prescribed_parity_groups_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace prescribed_parity_groups_detail\ninline bool prescribed_parity_groups(std::span<const\
    \ std::uint32_t> a, std::uint32_t odd_groups,\n                              \
    \       std::uint32_t even_groups) {\n    using namespace prescribed_parity_groups_detail;\n\
    \n    check(a.size());\n    if (!odd_groups && !even_groups)\n        return a.empty();\n\
    \    U odds = 0;\n    for (auto x : a)\n        odds += x % 2;\n    if (odds <\
    \ odd_groups || (odds - odd_groups) % 2)\n        return false;\n    return even_groups\
    \ <= a.size() - odds + (odds - odd_groups) / 2;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ContinuousBagReplacement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ContinuousBagReplacement.hpp.html\n\
    #line 10 \"daily/algorithm/ContinuousBagReplacement.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace minimum_contiguous_value_replacements_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_contiguous_value_replacements_detail\ninline std::uint64_t\
    \ minimum_contiguous_value_replacements(std::span<const std::uint32_t> p) {\n\
    \    using namespace minimum_contiguous_value_replacements_detail;\n\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    a.erase(std::unique(a.begin(), a.end()), a.end());\n    std::size_t\
    \ i = 0, best = 0;\n    for (std::size_t j = 0; j < a.size(); ++j) {\n       \
    \ while (U(a[j]) - a[i] >= p.size())\n            ++i;\n        best = std::max(best,\
    \ j - i + 1);\n    }\n    return p.size() - best;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/EqualSumParcelGroups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualSumParcelGroups.hpp.html\n\
    #line 10 \"daily/algorithm/EqualSumParcelGroups.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace equal_sum_parcel_groups_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace equal_sum_parcel_groups_detail\ninline bool equal_sum_parcel_groups(std::span<const\
    \ std::uint32_t> a, std::uint32_t k) {\n    using namespace equal_sum_parcel_groups_detail;\n\
    \n    check(a.size());\n    if (a.size() > 22)\n        throw std::length_error(\"\
    at most 22 items\");\n    if (!k)\n        return a.empty();\n    if (k > a.size())\n\
    \        return false;\n    U s = 0;\n    for (auto x : a)\n        s += x;\n\
    \    if (s % k)\n        return false;\n    U t = s / k;\n    if (!t)\n      \
    \  return true;\n    const unsigned full = (1u << a.size()) - 1;\n    const U\
    \ bad = std::numeric_limits<U>::max();\n    std::vector<U> rem(full + 1, bad);\n\
    \    rem[0] = 0;\n    for (unsigned m = 0; m < full; ++m)\n        if (rem[m]\
    \ != bad)\n            for (unsigned j = 0; j < a.size(); ++j)\n             \
    \   if (!(m >> j & 1) && rem[m] + a[j] <= t) {\n                    U x = rem[m]\
    \ + a[j];\n                    rem[m | 1u << j] = (x == t ? 0 : x);\n        \
    \        }\n    return rem[full] != bad;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/DistinctGroupSpread.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctGroupSpread.hpp.html\n\
    #line 11 \"daily/algorithm/DistinctGroupSpread.hpp\"\n\nnamespace eez::daily {\n\
    namespace minimum_distinct_group_spread_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_distinct_group_spread_detail\ninline std::optional<std::uint64_t>\
    \ minimum_distinct_group_spread(std::span<const std::uint32_t> a,\n          \
    \                                                        std::uint32_t k) {\n\
    \    using namespace minimum_distinct_group_spread_detail;\n\n    check(a.size());\n\
    \    if (a.size() > 16)\n        throw std::length_error(\"at most 16 items\"\
    );\n    if (!k)\n        return a.empty() ? std::optional<std::uint64_t>{0} :\
    \ std::optional<std::uint64_t>{};\n    if (k > a.size() || a.size() % k)\n   \
    \     return std::nullopt;\n    unsigned n = a.size(), full = (1u << n) - 1;\n\
    \    U bad = std::numeric_limits<U>::max();\n    std::vector<U> w(full + 1, bad),\
    \ dp(full + 1, bad);\n    dp[0] = 0;\n    for (unsigned m = 1; m <= full; ++m)\
    \ {\n        U lo = bad, hi = 0;\n        unsigned cnt = 0;\n        bool unique\
    \ = true;\n        for (unsigned i = 0; i < n; ++i)\n            if (m >> i &\
    \ 1) {\n                ++cnt;\n                lo = std::min<U>(lo, a[i]);\n\
    \                hi = std::max<U>(hi, a[i]);\n                for (unsigned j\
    \ = 0; j < i; ++j)\n                    if ((m >> j & 1) && a[i] == a[j])\n  \
    \                      unique = false;\n            }\n        if (unique && cnt\
    \ == n / k)\n            w[m] = hi - lo;\n    }\n    for (unsigned mask = 0; mask\
    \ < full; ++mask)\n        if (dp[mask] != bad) {\n            unsigned rest =\
    \ full ^ mask, pivot = rest & -rest;\n            for (unsigned t = rest; t; t\
    \ = (t - 1) & rest)\n                if ((t & pivot) && w[t] != bad)\n       \
    \             dp[mask | t] = std::min(dp[mask | t], dp[mask] + w[t]);\n      \
    \  }\n    if (dp[full] == bad)\n        return std::nullopt;\n    return dp[full];\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwinSupportHeight.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwinSupportHeight.hpp.html\n\
    #line 10 \"daily/algorithm/TwinSupportHeight.hpp\"\n\nnamespace eez::daily {\n\
    namespace maximum_equal_support_height_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_equal_support_height_detail\ninline std::uint64_t maximum_equal_support_height(std::span<const\
    \ std::uint32_t> a,\n                                                  std::size_t\
    \ total_limit = 2000000) {\n    using namespace maximum_equal_support_height_detail;\n\
    \n    check(a.size());\n    U total = 0;\n    for (auto x : a)\n        total\
    \ += x;\n    if (total > total_limit || total >= std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"support table limit\");\n    U bad = std::numeric_limits<U>::max();\n\
    \    std::vector<U> dp(static_cast<std::size_t>(total) + 1, bad);\n    dp[0] =\
    \ 0;\n    U used = 0;\n    for (U x : a) {\n        auto nd = dp;\n        for\
    \ (U d = 0; d <= used; ++d)\n            if (dp[d] != bad) {\n               \
    \ auto upd = [&](U e, U v) {\n                    if (nd[e] == bad || nd[e] <\
    \ v)\n                        nd[e] = v;\n                };\n               \
    \ upd(d + x, dp[d]);\n                upd(d > x ? d - x : x - d, dp[d] + std::min(d,\
    \ x));\n            }\n        dp.swap(nd);\n        used += x;\n    }\n    return\
    \ dp[0];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeColorProductPairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorProductPairs.hpp.html\n\
    #line 10 \"daily/algorithm/ThreeColorProductPairs.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace maximum_three_color_pair_score_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_three_color_pair_score_detail\ninline std::uint64_t\
    \ maximum_three_color_pair_score(std::span<const std::uint32_t> red,\n       \
    \                                             std::span<const std::uint32_t> green,\n\
    \                                                    std::span<const std::uint32_t>\
    \ blue,\n                                                    std::size_t cell_limit\
    \ = 8000000) {\n    using namespace maximum_three_color_pair_score_detail;\n\n\
    \    check(red.size());\n    check(green.size());\n    check(blue.size());\n \
    \   std::size_t cells = 1;\n    for (auto s : {red.size(), green.size(), blue.size()})\
    \ {\n        if (s == std::numeric_limits<std::size_t>::max() || cells > cell_limit\
    \ / (s + 1))\n            throw std::length_error(\"three-color DP limit\");\n\
    \        cells *= s + 1;\n    }\n    std::vector<std::uint32_t> r(red.begin(),\
    \ red.end()), g(green.begin(), green.end()),\n        b(blue.begin(), blue.end());\n\
    \    std::sort(r.rbegin(), r.rend());\n    std::sort(g.rbegin(), g.rend());\n\
    \    std::sort(b.rbegin(), b.rend());\n    std::vector<U> dp(cells);\n    auto\
    \ at = [&](std::size_t i, std::size_t j, std::size_t k) -> U & {\n        return\
    \ dp[(i * (g.size() + 1) + j) * (b.size() + 1) + k];\n    };\n    auto gain =\
    \ [](U v, U x, U y) {\n        U w = x * y;\n        if (v > std::numeric_limits<U>::max()\
    \ - w)\n            throw std::overflow_error(\"pair-product score overflow\"\
    );\n        return v + w;\n    };\n    for (std::size_t i = r.size() + 1; i--\
    \ > 0;)\n        for (std::size_t j = g.size() + 1; j-- > 0;)\n            for\
    \ (std::size_t k = b.size() + 1; k-- > 0;) {\n                U &v = at(i, j,\
    \ k);\n                if (i < r.size() && j < g.size())\n                   \
    \ v = std::max(v, gain(at(i + 1, j + 1, k), r[i], g[j]));\n                if\
    \ (i < r.size() && k < b.size())\n                    v = std::max(v, gain(at(i\
    \ + 1, j, k + 1), r[i], b[k]));\n                if (j < g.size() && k < b.size())\n\
    \                    v = std::max(v, gain(at(i, j + 1, k + 1), g[j], b[k]));\n\
    \            }\n    return dp[0];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DivisibleCoinInventory.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleCoinInventory.hpp.html\n\
    #line 11 \"daily/algorithm/DivisibleCoinInventory.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace divisible_inventory_payment_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace divisible_inventory_payment_detail\ninline std::optional<std::vector<std::uint32_t>>\n\
    divisible_inventory_payment(std::span<const std::uint32_t> d, std::span<const\
    \ std::uint32_t> stock,\n                            std::uint64_t target) {\n\
    \    using namespace divisible_inventory_payment_detail;\n\n    check(d.size());\n\
    \    check(stock.size());\n    if (d.size() != stock.size())\n        throw std::invalid_argument(\"\
    length mismatch\");\n    for (std::size_t i = 0; i < d.size(); ++i)\n        if\
    \ (!d[i] || (i && (d[i] <= d[i - 1] || d[i] % d[i - 1])))\n            throw std::invalid_argument(\"\
    denominations must form a divisibility chain\");\n    std::vector<std::uint32_t>\
    \ use(d.size());\n    for (std::size_t i = d.size(); i-- > 0;) {\n        U take\
    \ = std::min<U>(stock[i], target / d[i]);\n        use[i] = static_cast<std::uint32_t>(take);\n\
    \        target -= take * d[i];\n    }\n    if (target)\n        return std::nullopt;\n\
    \    return use;\n}\n} // namespace eez::daily\n#line 15 \"tests/sequence_operations_multiset_04.cpp\"\
    \n#include <bit>\n#include <iostream>\n#include <set>\n#include <string>\nusing\
    \ A = std::vector<std::uint32_t>;\nusing U = std::uint64_t;\nusing O = std::optional<U>;\n\
    using namespace eez::daily;\nstatic unsigned long long comparisons = 0;\nstatic\
    \ void ck(bool b) {\n    ++comparisons;\n    if (!b)\n        throw std::runtime_error(\"\
    batch4 mismatch \" + std::to_string(comparisons));\n}\ntemplate <class F> static\
    \ void words(unsigned n, unsigned high, F f, bool ordered = true) {\n    A a;\n\
    \    auto rec = [&](auto &&self) -> void {\n        if (a.size() == n) {\n   \
    \         f(a);\n            return;\n        }\n        for (unsigned j = ordered\
    \ && !a.empty() ? a.back() : 0; j <= high; ++j) {\n            a.push_back(j);\n\
    \            self(self);\n            a.pop_back();\n        }\n    };\n    rec(rec);\n\
    }\ntemplate <class F> static unsigned pairs(const A &a, F legal) {\n    std::vector<unsigned>\
    \ d(1u << a.size());\n    for (unsigned m = 1; m < d.size(); ++m) {\n        unsigned\
    \ i = std::countr_zero(m), u = m ^ (1u << i);\n        d[m] = d[u];\n        for\
    \ (unsigned j = i + 1; j < a.size(); ++j)\n            if ((u >> j & 1) && legal(a[i],\
    \ a[j]))\n                d[m] = std::max(d[m], 1 + d[u ^ (1u << j)]);\n    }\n\
    \    return d.back();\n}\nstatic void matching() {\n    for (unsigned n = 0; n\
    \ <= 7; ++n)\n        words(n, 4, [&](const A &a) {\n            for (unsigned\
    \ mod = 1; mod <= 4; ++mod)\n                for (unsigned t = 0; t < mod; ++t)\n\
    \                    ck(residue_pair_clearable(a, mod, t) ==\n               \
    \        (2 * pairs(a, [&](auto x, auto y) { return (x + y) % mod == t; }) ==\
    \ n));\n            for (unsigned k = 0; k <= n / 2 + 1; ++k) {\n            \
    \    O ans;\n                for (unsigned h = 0; h <= 4; ++h)\n             \
    \       if (pairs(a, [&](auto x, auto y) { return y - x <= h; }) >= k) {\n   \
    \                     ans = h;\n                        break;\n             \
    \       }\n                ck(minimum_pair_difference_cap(a, k) == ans);\n   \
    \         }\n            for (unsigned r = 1; r <= 4; ++r)\n                ck(maximum_nested_pairs(a,\
    \ r) ==\n                   pairs(a, [&](auto x, auto y) { return r * x <= y;\
    \ }));\n            for (unsigned radius = 0; radius <= 4; ++radius) {\n     \
    \           std::vector<unsigned> dp(1u << n);\n                for (unsigned\
    \ m = 1; m < dp.size(); ++m)\n                    for (unsigned i = 0; i < n;\
    \ ++i)\n                        if (m >> i & 1) {\n                          \
    \  unsigned rem = m ^ (1u << i);\n                            for (unsigned j\
    \ = 0; j < n; ++j)\n                                if (a[j] != a[i] &&\n    \
    \                                unsigned(std::abs(int(a[j]) - int(a[i]))) <=\
    \ radius)\n                                    rem &= ~(1u << j);\n          \
    \                  dp[m] = std::max(dp[m], a[i] + dp[rem]);\n                \
    \        }\n                ck(maximum_neighborhood_earnings(a, radius) == dp.back());\n\
    \            }\n            unsigned best = n;\n            for (unsigned start\
    \ = 0; start <= 5; ++start) {\n                std::set<unsigned> keep;\n    \
    \            for (auto v : a)\n                    if (v >= start && v < start\
    \ + n)\n                        keep.insert(v);\n                best = std::min<unsigned>(best,\
    \ n - keep.size());\n            }\n            ck(minimum_contiguous_value_replacements(a)\
    \ == best);\n        });\n}\nstatic void shopping() {\n    for (unsigned n = 0;\
    \ n <= 3; ++n)\n        words(\n            n, 3,\n            [&](const A &qty)\
    \ {\n                words(\n                    n, 5,\n                    [&](const\
    \ A &threshold) {\n                        std::map<A, unsigned> memo;\n     \
    \                   auto buy = [&](auto &&self, A v) -> unsigned {\n         \
    \                   if (memo.contains(v))\n                                return\
    \ memo[v];\n                            unsigned bought = 0;\n               \
    \             for (auto x : v)\n                                bought += x;\n\
    \                            unsigned best = 1000;\n                         \
    \   for (unsigned i = 0; i < v.size(); ++i)\n                                if\
    \ (v[i] < qty[i]) {\n                                    auto next = v;\n    \
    \                                ++next[i];\n                                \
    \    best = std::min(best, (bought >= threshold[i] ? 1u : 2u) +\n            \
    \                                                  self(self, next));\n      \
    \                          }\n                            return memo[v] = (best\
    \ == 1000 ? 0 : best);\n                        };\n                        ck(minimum_threshold_purchase_cost(qty,\
    \ threshold) == buy(buy, A(n)));\n                    },\n                   \
    \ false);\n            },\n            false);\n    for (unsigned n = 0; n <=\
    \ 7; ++n)\n        words(n, 4, [&](const A &a) {\n            for (unsigned start\
    \ = 0; start <= 6; ++start) {\n                std::vector<std::vector<int>> dp(1u\
    \ << n, std::vector<int>(n + 1, -1));\n                dp[0][0] = int(start);\n\
    \                unsigned ans = 0;\n                for (unsigned m = 0; m < dp.size();\
    \ ++m)\n                    for (unsigned s = 0; s <= n; ++s)\n              \
    \          if (dp[m][s] >= 0) {\n                            ans = std::max(ans,\
    \ s);\n                            for (unsigned i = 0; i < n; ++i)\n        \
    \                        if (!(m >> i & 1)) {\n                              \
    \      auto &nxt = dp[m | 1u << i];\n                                    if (dp[m][s]\
    \ >= int(a[i]))\n                                        nxt[s + 1] = std::max(nxt[s\
    \ + 1], dp[m][s] - int(a[i]));\n                                    if (s)\n \
    \                                       nxt[s - 1] = std::max(nxt[s - 1], dp[m][s]\
    \ + int(a[i]));\n                                }\n                        }\n\
    \                ck(maximum_token_score(a, start) == ans);\n            }\n  \
    \      });\n    for (unsigned n = 0; n <= 4; ++n)\n        for (unsigned m = 0;\
    \ m <= 4; ++m)\n            words(n, 3, [&](const A &a) {\n                words(m,\
    \ 3, [&](const A &b) {\n                    unsigned s = 0;\n                \
    \    for (auto v : a)\n                        s += v;\n                    A\
    \ best(6, s);\n                    for (unsigned x = 0; x < (1u << n); ++x)\n\
    \                        for (unsigned y = 0; y < (1u << m); ++y)\n          \
    \                  if (std::popcount(x) == std::popcount(y)) {\n             \
    \                   unsigned current = s;\n                                for\
    \ (unsigned i = 0; i < n; ++i)\n                                    if (x >> i\
    \ & 1)\n                                        current -= a[i];\n           \
    \                     for (unsigned j = 0; j < m; ++j)\n                     \
    \               if (y >> j & 1)\n                                        current\
    \ += b[j];\n                                for (unsigned k = std::popcount(x);\
    \ k < best.size(); ++k)\n                                    best[k] = std::max(best[k],\
    \ current);\n                            }\n                    for (unsigned\
    \ k = 0; k < best.size(); ++k)\n                        ck(maximum_sum_after_cross_swaps(a,\
    \ b, k) == best[k]);\n                });\n            });\n}\nstatic void partitions()\
    \ {\n    for (unsigned n = 0; n <= 7; ++n)\n        words(n, 4, [&](const A &a)\
    \ {\n            std::vector<A> gr;\n            std::set<std::pair<unsigned,\
    \ unsigned>> parity;\n            std::set<unsigned> equal;\n            std::map<unsigned,\
    \ unsigned> incompat;\n            auto visit = [&](auto &&self, unsigned i) ->\
    \ void {\n                if (i < n) {\n                    for (unsigned j =\
    \ 0; j < gr.size(); ++j) {\n                        gr[j].push_back(a[i]);\n \
    \                       self(self, i + 1);\n                        gr[j].pop_back();\n\
    \                    }\n                    gr.push_back(A{a[i]});\n         \
    \           self(self, i + 1);\n                    gr.pop_back();\n         \
    \           return;\n                }\n                unsigned o = 0, e = 0,\
    \ spread = 0;\n                bool same = true, unique = true;\n            \
    \    unsigned prev = 0, j = 0;\n                for (const auto &b : gr) {\n \
    \                   unsigned s = 0;\n                    for (auto x : b)\n  \
    \                      s += x;\n                    if (j && prev != s)\n    \
    \                    same = false;\n                    prev = s;\n          \
    \          ++j;\n                    if (s % 2)\n                        ++o;\n\
    \                    else\n                        ++e;\n                    spread\
    \ += b.back() - b.front();\n                    unique &= b.size() == gr.front().size()\
    \ &&\n                              std::adjacent_find(b.begin(), b.end()) ==\
    \ b.end();\n                }\n                parity.emplace(o, e);\n       \
    \         unsigned k = gr.size();\n                if (same)\n               \
    \     equal.insert(k);\n                if (unique && (!incompat.contains(k) ||\
    \ incompat[k] > spread))\n                    incompat[k] = spread;\n        \
    \    };\n            visit(visit, 0);\n            for (unsigned k = 0; k <= n\
    \ + 1; ++k) {\n                ck(equal_sum_parcel_groups(a, k) == equal.contains(k));\n\
    \                ck(minimum_distinct_group_spread(a, k) ==\n                 \
    \  (incompat.contains(k) ? O(incompat[k]) : O{}));\n                for (unsigned\
    \ o = 0; o <= k; ++o)\n                    ck(prescribed_parity_groups(a, o, k\
    \ - o) ==\n                       parity.contains(std::pair{o, k - o}));\n   \
    \         }\n            unsigned h = 0;\n            auto assign = [&](auto &&self,\
    \ unsigned i, unsigned l, unsigned r) -> void {\n                if (i == n) {\n\
    \                    if (l == r)\n                        h = std::max(h, l);\n\
    \                    return;\n                }\n                self(self, i\
    \ + 1, l, r);\n                self(self, i + 1, l + a[i], r);\n             \
    \   self(self, i + 1, l, r + a[i]);\n            };\n            assign(assign,\
    \ 0, 0, 0);\n            ck(maximum_equal_support_height(a) == h);\n        });\n\
    }\nstatic void color() {\n    for (unsigned r = 0; r <= 2; ++r)\n        for (unsigned\
    \ g = 0; g <= 2; ++g)\n            for (unsigned b = 0; b <= 2; ++b)\n       \
    \         words(r, 3, [&](const A &x) {\n                    words(g, 3, [&](const\
    \ A &y) {\n                        words(b, 3, [&](const A &z) {\n           \
    \                 A types, values;\n                            for (unsigned\
    \ group = 0; group < 3; ++group)\n                                for (auto v\
    \ : group == 0 ? x : group == 1 ? y : z) {\n                                 \
    \   types.push_back(group);\n                                    values.push_back(v);\n\
    \                                }\n                            std::vector<unsigned>\
    \ dp(1u << values.size());\n                            for (unsigned m = 1; m\
    \ < dp.size(); ++m)\n                                for (unsigned i = 0; i <\
    \ values.size(); ++i)\n                                    if (m >> i & 1)\n \
    \                                       for (unsigned j = i + 1; j < values.size();\
    \ ++j)\n                                            if ((m >> j & 1) && types[i]\
    \ != types[j])\n                                                dp[m] = std::max(dp[m],\n\
    \                                                                 values[i] *\
    \ values[j] +\n                                                              \
    \       dp[m ^ (1u << i) ^ (1u << j)]);\n                            ck(maximum_three_color_pair_score(x,\
    \ y, z) == dp.back());\n                        });\n                    });\n\
    \                });\n}\nstatic void cash() {\n    for (auto d : std::vector<A>{A{},\
    \ A{2}, A{1, 2, 8, 16}, A{3, 9, 18}})\n        words(\n            d.size(), 3,\n\
    \            [&](const A &stock) {\n                A dp(120, 1000);\n       \
    \         auto choose = [&](auto &&self, unsigned i, unsigned s, unsigned c) ->\
    \ void {\n                    if (i == d.size()) {\n                        if\
    \ (s < dp.size())\n                            dp[s] = std::min(dp[s], c);\n \
    \                       return;\n                    }\n                    for\
    \ (unsigned k = 0; k <= stock[i]; ++k)\n                        self(self, i +\
    \ 1, s + k * d[i], c + k);\n                };\n                choose(choose,\
    \ 0, 0, 0);\n                for (unsigned t = 0; t < dp.size(); ++t) {\n    \
    \                auto w = divisible_inventory_payment(d, stock, t);\n        \
    \            ck(bool(w) == (dp[t] != 1000));\n                    if (!w)\n  \
    \                      continue;\n                    unsigned cnt = 0, sum =\
    \ 0;\n                    for (unsigned i = 0; i < w->size(); ++i) {\n       \
    \                 ck((*w)[i] <= stock[i]);\n                        cnt += (*w)[i];\n\
    \                        sum += (*w)[i] * d[i];\n                    }\n     \
    \               ck(sum == t && cnt == dp[t]);\n                }\n           \
    \ },\n            false);\n}\nint main() {\n    matching();\n    shopping();\n\
    \    partitions();\n    color();\n    cash();\n    constexpr auto M = std::numeric_limits<std::uint32_t>::max();\n\
    \    ck(minimum_threshold_purchase_cost(A{M, M}, A{M, M}) == 3 * U(M));\n    ck(maximum_token_score(A{M,\
    \ M}, std::numeric_limits<U>::max()) == 2);\n    ck(minimum_pair_difference_cap(A{0,\
    \ M}, 1) == M);\n    ck(maximum_nested_pairs(A{1, M}, M) == 1);\n    ck(maximum_three_color_pair_score(A{M},\
    \ A{M}, A{}) == U(M) * M);\n    bool over = false;\n    try {\n        (void)maximum_three_color_pair_score(A{M,\
    \ M}, A{M, M}, A{});\n    } catch (const std::overflow_error &) {\n        over\
    \ = true;\n    }\n    ck(over);\n    bool limited = false;\n    try {\n      \
    \  (void)maximum_equal_support_height(A{1000}, 10);\n    } catch (const std::length_error\
    \ &) {\n        limited = true;\n    }\n    ck(limited);\n    bool bad = false;\n\
    \    try {\n        (void)divisible_inventory_payment(A{3, 4}, A{1, 1}, 0);\n\
    \    } catch (const std::invalid_argument &) {\n        bad = true;\n    }\n \
    \   ck(bad);\n    ck(!residue_pair_clearable(A{}, 0, 0));\n    ck(!residue_pair_clearable(A{},\
    \ 2, 2));\n    std::cout << comparisons << \" batch-four comparisons and boundaries\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/ResiduePairClearing.hpp\"\n#include \"daily/algorithm/PairDifferenceBottleneck.hpp\"\
    \n#include \"daily/algorithm/DisjointNestedPairs.hpp\"\n#include \"daily/algorithm/ThresholdBulkPurchase.hpp\"\
    \n#include \"daily/algorithm/EnergyTokenTrading.hpp\"\n#include \"daily/algorithm/NeighborhoodEarning.hpp\"\
    \n#include \"daily/algorithm/BudgetedBagSwaps.hpp\"\n#include \"daily/algorithm/NonemptyParityGrouping.hpp\"\
    \n#include \"daily/algorithm/ContinuousBagReplacement.hpp\"\n#include \"daily/algorithm/EqualSumParcelGroups.hpp\"\
    \n#include \"daily/algorithm/DistinctGroupSpread.hpp\"\n#include \"daily/algorithm/TwinSupportHeight.hpp\"\
    \n#include \"daily/algorithm/ThreeColorProductPairs.hpp\"\n#include \"daily/algorithm/DivisibleCoinInventory.hpp\"\
    \n#include <bit>\n#include <iostream>\n#include <set>\n#include <string>\nusing\
    \ A = std::vector<std::uint32_t>;\nusing U = std::uint64_t;\nusing O = std::optional<U>;\n\
    using namespace eez::daily;\nstatic unsigned long long comparisons = 0;\nstatic\
    \ void ck(bool b) {\n    ++comparisons;\n    if (!b)\n        throw std::runtime_error(\"\
    batch4 mismatch \" + std::to_string(comparisons));\n}\ntemplate <class F> static\
    \ void words(unsigned n, unsigned high, F f, bool ordered = true) {\n    A a;\n\
    \    auto rec = [&](auto &&self) -> void {\n        if (a.size() == n) {\n   \
    \         f(a);\n            return;\n        }\n        for (unsigned j = ordered\
    \ && !a.empty() ? a.back() : 0; j <= high; ++j) {\n            a.push_back(j);\n\
    \            self(self);\n            a.pop_back();\n        }\n    };\n    rec(rec);\n\
    }\ntemplate <class F> static unsigned pairs(const A &a, F legal) {\n    std::vector<unsigned>\
    \ d(1u << a.size());\n    for (unsigned m = 1; m < d.size(); ++m) {\n        unsigned\
    \ i = std::countr_zero(m), u = m ^ (1u << i);\n        d[m] = d[u];\n        for\
    \ (unsigned j = i + 1; j < a.size(); ++j)\n            if ((u >> j & 1) && legal(a[i],\
    \ a[j]))\n                d[m] = std::max(d[m], 1 + d[u ^ (1u << j)]);\n    }\n\
    \    return d.back();\n}\nstatic void matching() {\n    for (unsigned n = 0; n\
    \ <= 7; ++n)\n        words(n, 4, [&](const A &a) {\n            for (unsigned\
    \ mod = 1; mod <= 4; ++mod)\n                for (unsigned t = 0; t < mod; ++t)\n\
    \                    ck(residue_pair_clearable(a, mod, t) ==\n               \
    \        (2 * pairs(a, [&](auto x, auto y) { return (x + y) % mod == t; }) ==\
    \ n));\n            for (unsigned k = 0; k <= n / 2 + 1; ++k) {\n            \
    \    O ans;\n                for (unsigned h = 0; h <= 4; ++h)\n             \
    \       if (pairs(a, [&](auto x, auto y) { return y - x <= h; }) >= k) {\n   \
    \                     ans = h;\n                        break;\n             \
    \       }\n                ck(minimum_pair_difference_cap(a, k) == ans);\n   \
    \         }\n            for (unsigned r = 1; r <= 4; ++r)\n                ck(maximum_nested_pairs(a,\
    \ r) ==\n                   pairs(a, [&](auto x, auto y) { return r * x <= y;\
    \ }));\n            for (unsigned radius = 0; radius <= 4; ++radius) {\n     \
    \           std::vector<unsigned> dp(1u << n);\n                for (unsigned\
    \ m = 1; m < dp.size(); ++m)\n                    for (unsigned i = 0; i < n;\
    \ ++i)\n                        if (m >> i & 1) {\n                          \
    \  unsigned rem = m ^ (1u << i);\n                            for (unsigned j\
    \ = 0; j < n; ++j)\n                                if (a[j] != a[i] &&\n    \
    \                                unsigned(std::abs(int(a[j]) - int(a[i]))) <=\
    \ radius)\n                                    rem &= ~(1u << j);\n          \
    \                  dp[m] = std::max(dp[m], a[i] + dp[rem]);\n                \
    \        }\n                ck(maximum_neighborhood_earnings(a, radius) == dp.back());\n\
    \            }\n            unsigned best = n;\n            for (unsigned start\
    \ = 0; start <= 5; ++start) {\n                std::set<unsigned> keep;\n    \
    \            for (auto v : a)\n                    if (v >= start && v < start\
    \ + n)\n                        keep.insert(v);\n                best = std::min<unsigned>(best,\
    \ n - keep.size());\n            }\n            ck(minimum_contiguous_value_replacements(a)\
    \ == best);\n        });\n}\nstatic void shopping() {\n    for (unsigned n = 0;\
    \ n <= 3; ++n)\n        words(\n            n, 3,\n            [&](const A &qty)\
    \ {\n                words(\n                    n, 5,\n                    [&](const\
    \ A &threshold) {\n                        std::map<A, unsigned> memo;\n     \
    \                   auto buy = [&](auto &&self, A v) -> unsigned {\n         \
    \                   if (memo.contains(v))\n                                return\
    \ memo[v];\n                            unsigned bought = 0;\n               \
    \             for (auto x : v)\n                                bought += x;\n\
    \                            unsigned best = 1000;\n                         \
    \   for (unsigned i = 0; i < v.size(); ++i)\n                                if\
    \ (v[i] < qty[i]) {\n                                    auto next = v;\n    \
    \                                ++next[i];\n                                \
    \    best = std::min(best, (bought >= threshold[i] ? 1u : 2u) +\n            \
    \                                                  self(self, next));\n      \
    \                          }\n                            return memo[v] = (best\
    \ == 1000 ? 0 : best);\n                        };\n                        ck(minimum_threshold_purchase_cost(qty,\
    \ threshold) == buy(buy, A(n)));\n                    },\n                   \
    \ false);\n            },\n            false);\n    for (unsigned n = 0; n <=\
    \ 7; ++n)\n        words(n, 4, [&](const A &a) {\n            for (unsigned start\
    \ = 0; start <= 6; ++start) {\n                std::vector<std::vector<int>> dp(1u\
    \ << n, std::vector<int>(n + 1, -1));\n                dp[0][0] = int(start);\n\
    \                unsigned ans = 0;\n                for (unsigned m = 0; m < dp.size();\
    \ ++m)\n                    for (unsigned s = 0; s <= n; ++s)\n              \
    \          if (dp[m][s] >= 0) {\n                            ans = std::max(ans,\
    \ s);\n                            for (unsigned i = 0; i < n; ++i)\n        \
    \                        if (!(m >> i & 1)) {\n                              \
    \      auto &nxt = dp[m | 1u << i];\n                                    if (dp[m][s]\
    \ >= int(a[i]))\n                                        nxt[s + 1] = std::max(nxt[s\
    \ + 1], dp[m][s] - int(a[i]));\n                                    if (s)\n \
    \                                       nxt[s - 1] = std::max(nxt[s - 1], dp[m][s]\
    \ + int(a[i]));\n                                }\n                        }\n\
    \                ck(maximum_token_score(a, start) == ans);\n            }\n  \
    \      });\n    for (unsigned n = 0; n <= 4; ++n)\n        for (unsigned m = 0;\
    \ m <= 4; ++m)\n            words(n, 3, [&](const A &a) {\n                words(m,\
    \ 3, [&](const A &b) {\n                    unsigned s = 0;\n                \
    \    for (auto v : a)\n                        s += v;\n                    A\
    \ best(6, s);\n                    for (unsigned x = 0; x < (1u << n); ++x)\n\
    \                        for (unsigned y = 0; y < (1u << m); ++y)\n          \
    \                  if (std::popcount(x) == std::popcount(y)) {\n             \
    \                   unsigned current = s;\n                                for\
    \ (unsigned i = 0; i < n; ++i)\n                                    if (x >> i\
    \ & 1)\n                                        current -= a[i];\n           \
    \                     for (unsigned j = 0; j < m; ++j)\n                     \
    \               if (y >> j & 1)\n                                        current\
    \ += b[j];\n                                for (unsigned k = std::popcount(x);\
    \ k < best.size(); ++k)\n                                    best[k] = std::max(best[k],\
    \ current);\n                            }\n                    for (unsigned\
    \ k = 0; k < best.size(); ++k)\n                        ck(maximum_sum_after_cross_swaps(a,\
    \ b, k) == best[k]);\n                });\n            });\n}\nstatic void partitions()\
    \ {\n    for (unsigned n = 0; n <= 7; ++n)\n        words(n, 4, [&](const A &a)\
    \ {\n            std::vector<A> gr;\n            std::set<std::pair<unsigned,\
    \ unsigned>> parity;\n            std::set<unsigned> equal;\n            std::map<unsigned,\
    \ unsigned> incompat;\n            auto visit = [&](auto &&self, unsigned i) ->\
    \ void {\n                if (i < n) {\n                    for (unsigned j =\
    \ 0; j < gr.size(); ++j) {\n                        gr[j].push_back(a[i]);\n \
    \                       self(self, i + 1);\n                        gr[j].pop_back();\n\
    \                    }\n                    gr.push_back(A{a[i]});\n         \
    \           self(self, i + 1);\n                    gr.pop_back();\n         \
    \           return;\n                }\n                unsigned o = 0, e = 0,\
    \ spread = 0;\n                bool same = true, unique = true;\n            \
    \    unsigned prev = 0, j = 0;\n                for (const auto &b : gr) {\n \
    \                   unsigned s = 0;\n                    for (auto x : b)\n  \
    \                      s += x;\n                    if (j && prev != s)\n    \
    \                    same = false;\n                    prev = s;\n          \
    \          ++j;\n                    if (s % 2)\n                        ++o;\n\
    \                    else\n                        ++e;\n                    spread\
    \ += b.back() - b.front();\n                    unique &= b.size() == gr.front().size()\
    \ &&\n                              std::adjacent_find(b.begin(), b.end()) ==\
    \ b.end();\n                }\n                parity.emplace(o, e);\n       \
    \         unsigned k = gr.size();\n                if (same)\n               \
    \     equal.insert(k);\n                if (unique && (!incompat.contains(k) ||\
    \ incompat[k] > spread))\n                    incompat[k] = spread;\n        \
    \    };\n            visit(visit, 0);\n            for (unsigned k = 0; k <= n\
    \ + 1; ++k) {\n                ck(equal_sum_parcel_groups(a, k) == equal.contains(k));\n\
    \                ck(minimum_distinct_group_spread(a, k) ==\n                 \
    \  (incompat.contains(k) ? O(incompat[k]) : O{}));\n                for (unsigned\
    \ o = 0; o <= k; ++o)\n                    ck(prescribed_parity_groups(a, o, k\
    \ - o) ==\n                       parity.contains(std::pair{o, k - o}));\n   \
    \         }\n            unsigned h = 0;\n            auto assign = [&](auto &&self,\
    \ unsigned i, unsigned l, unsigned r) -> void {\n                if (i == n) {\n\
    \                    if (l == r)\n                        h = std::max(h, l);\n\
    \                    return;\n                }\n                self(self, i\
    \ + 1, l, r);\n                self(self, i + 1, l + a[i], r);\n             \
    \   self(self, i + 1, l, r + a[i]);\n            };\n            assign(assign,\
    \ 0, 0, 0);\n            ck(maximum_equal_support_height(a) == h);\n        });\n\
    }\nstatic void color() {\n    for (unsigned r = 0; r <= 2; ++r)\n        for (unsigned\
    \ g = 0; g <= 2; ++g)\n            for (unsigned b = 0; b <= 2; ++b)\n       \
    \         words(r, 3, [&](const A &x) {\n                    words(g, 3, [&](const\
    \ A &y) {\n                        words(b, 3, [&](const A &z) {\n           \
    \                 A types, values;\n                            for (unsigned\
    \ group = 0; group < 3; ++group)\n                                for (auto v\
    \ : group == 0 ? x : group == 1 ? y : z) {\n                                 \
    \   types.push_back(group);\n                                    values.push_back(v);\n\
    \                                }\n                            std::vector<unsigned>\
    \ dp(1u << values.size());\n                            for (unsigned m = 1; m\
    \ < dp.size(); ++m)\n                                for (unsigned i = 0; i <\
    \ values.size(); ++i)\n                                    if (m >> i & 1)\n \
    \                                       for (unsigned j = i + 1; j < values.size();\
    \ ++j)\n                                            if ((m >> j & 1) && types[i]\
    \ != types[j])\n                                                dp[m] = std::max(dp[m],\n\
    \                                                                 values[i] *\
    \ values[j] +\n                                                              \
    \       dp[m ^ (1u << i) ^ (1u << j)]);\n                            ck(maximum_three_color_pair_score(x,\
    \ y, z) == dp.back());\n                        });\n                    });\n\
    \                });\n}\nstatic void cash() {\n    for (auto d : std::vector<A>{A{},\
    \ A{2}, A{1, 2, 8, 16}, A{3, 9, 18}})\n        words(\n            d.size(), 3,\n\
    \            [&](const A &stock) {\n                A dp(120, 1000);\n       \
    \         auto choose = [&](auto &&self, unsigned i, unsigned s, unsigned c) ->\
    \ void {\n                    if (i == d.size()) {\n                        if\
    \ (s < dp.size())\n                            dp[s] = std::min(dp[s], c);\n \
    \                       return;\n                    }\n                    for\
    \ (unsigned k = 0; k <= stock[i]; ++k)\n                        self(self, i +\
    \ 1, s + k * d[i], c + k);\n                };\n                choose(choose,\
    \ 0, 0, 0);\n                for (unsigned t = 0; t < dp.size(); ++t) {\n    \
    \                auto w = divisible_inventory_payment(d, stock, t);\n        \
    \            ck(bool(w) == (dp[t] != 1000));\n                    if (!w)\n  \
    \                      continue;\n                    unsigned cnt = 0, sum =\
    \ 0;\n                    for (unsigned i = 0; i < w->size(); ++i) {\n       \
    \                 ck((*w)[i] <= stock[i]);\n                        cnt += (*w)[i];\n\
    \                        sum += (*w)[i] * d[i];\n                    }\n     \
    \               ck(sum == t && cnt == dp[t]);\n                }\n           \
    \ },\n            false);\n}\nint main() {\n    matching();\n    shopping();\n\
    \    partitions();\n    color();\n    cash();\n    constexpr auto M = std::numeric_limits<std::uint32_t>::max();\n\
    \    ck(minimum_threshold_purchase_cost(A{M, M}, A{M, M}) == 3 * U(M));\n    ck(maximum_token_score(A{M,\
    \ M}, std::numeric_limits<U>::max()) == 2);\n    ck(minimum_pair_difference_cap(A{0,\
    \ M}, 1) == M);\n    ck(maximum_nested_pairs(A{1, M}, M) == 1);\n    ck(maximum_three_color_pair_score(A{M},\
    \ A{M}, A{}) == U(M) * M);\n    bool over = false;\n    try {\n        (void)maximum_three_color_pair_score(A{M,\
    \ M}, A{M, M}, A{});\n    } catch (const std::overflow_error &) {\n        over\
    \ = true;\n    }\n    ck(over);\n    bool limited = false;\n    try {\n      \
    \  (void)maximum_equal_support_height(A{1000}, 10);\n    } catch (const std::length_error\
    \ &) {\n        limited = true;\n    }\n    ck(limited);\n    bool bad = false;\n\
    \    try {\n        (void)divisible_inventory_payment(A{3, 4}, A{1, 1}, 0);\n\
    \    } catch (const std::invalid_argument &) {\n        bad = true;\n    }\n \
    \   ck(bad);\n    ck(!residue_pair_clearable(A{}, 0, 0));\n    ck(!residue_pair_clearable(A{},\
    \ 2, 2));\n    std::cout << comparisons << \" batch-four comparisons and boundaries\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ResiduePairClearing.hpp
  - daily/algorithm/PairDifferenceBottleneck.hpp
  - daily/algorithm/DisjointNestedPairs.hpp
  - daily/algorithm/ThresholdBulkPurchase.hpp
  - daily/algorithm/EnergyTokenTrading.hpp
  - daily/algorithm/NeighborhoodEarning.hpp
  - daily/algorithm/BudgetedBagSwaps.hpp
  - daily/algorithm/NonemptyParityGrouping.hpp
  - daily/algorithm/ContinuousBagReplacement.hpp
  - daily/algorithm/EqualSumParcelGroups.hpp
  - daily/algorithm/DistinctGroupSpread.hpp
  - daily/algorithm/TwinSupportHeight.hpp
  - daily/algorithm/ThreeColorProductPairs.hpp
  - daily/algorithm/DivisibleCoinInventory.hpp
  isVerificationFile: false
  path: tests/sequence_operations_multiset_04.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_operations_multiset_04.cpp
layout: document
redirect_from:
- /library/tests/sequence_operations_multiset_04.cpp
- /library/tests/sequence_operations_multiset_04.cpp.html
title: tests/sequence_operations_multiset_04.cpp
---
