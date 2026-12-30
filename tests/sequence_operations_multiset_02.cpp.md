---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AbsorbableStartingPiles.hpp
    title: "\u4ED6\u306E\u5168\u8981\u7D20\u3092\u5438\u53CE\u3067\u304D\u308B\u521D\
      \u671F\u8981\u7D20\u306E\u6DFB\u5B57\u5217\u6319"
  - icon: ':warning:'
    path: daily/algorithm/BoostValueMultiplicity.hpp
    title: "\u52A0\u7B97\u306E\u4E88\u7B97\u5185\u3067\u4E00\u3064\u306E\u5024\u306E\
      \u983B\u5EA6\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BudgetedValueSpread.hpp
    title: "\u5358\u4F4D\u5897\u6E1B\u3067\u6700\u5927\u3068\u6700\u5C0F\u306E\u5DEE\
      \u3092\u7E2E\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DisjointMexAllocation.hpp
    title: "\u8907\u6570\u306E\u888B\u306B\u5206\u914D\u3057\u3066 MEX \u306E\u7DCF\
      \u548C\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DyadicBillBreaking.hpp
    title: "\u4E8C\u51AA\u984D\u9762\u3092\u534A\u5206\u306B\u4E21\u66FF\u3057\u3066\
      \u6307\u5B9A\u984D\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DyadicSumPairs.hpp
    title: "\u548C\u304C 2 \u306E\u51AA\u306B\u306A\u308B\u6B63\u6574\u6570\u30DA\u30A2\
      \u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncrementDistinctLabels.hpp
    title: "\u5024\u3092\u5897\u3084\u3057\u3066\u3059\u3079\u3066\u7570\u306A\u308B\
      \u6574\u6570\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncrementMexProfile.hpp
    title: "\u5358\u4F4D\u52A0\u7B97\u3067\u5404 MEX \u306B\u3059\u308B\u6700\u5C0F\
      \u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MinimumSkillTeamPacking.hpp
    title: "\u30B0\u30EB\u30FC\u30D7\u30B5\u30A4\u30BA\u3068\u6700\u5C0F\u5024\u306E\
      \u7A4D\u304C\u95BE\u5024\u4EE5\u4E0A\u3068\u306A\u308B\u30B0\u30EB\u30FC\u30D7\
      \u6570\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/OneTrimStickRectangles.hpp
    title: "\u5404\u68D2\u3092 1 \u4EE5\u5185\u3060\u3051\u524A\u3063\u3066\u9577\u65B9\
      \u5F62\u9762\u7A4D\u306E\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubsetPaymentPatches.hpp
    title: "\u90E8\u5206\u96C6\u5408\u3067\u5168\u984D\u3092\u652F\u6255\u3048\u308B\
      \u3088\u3046\u786C\u8CA8\u3092\u8FFD\u52A0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SuitMeldDecomposition.hpp
    title: "\u6574\u6570\u591A\u91CD\u96C6\u5408\u306E\u9023\u7D9A\u4E09\u5024\u30FB\
      \u540C\u5024\u4E09\u500B\u30FB\u540C\u5024\u4E8C\u500B\u3078\u306E\u5206\u5272\
      \u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/TwoSeatPacking.hpp
    title: "\u5404\u7D44\u30B5\u30A4\u30BA2\u4EE5\u4E0B\u30FB\u548C\u306E\u4E0A\u9650\
      \u4ED8\u304D\u306E\u6700\u5C11\u7D44\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/sequence_operations_multiset_02.cpp\"\n// Independent\
    \ small-state enumerations; no reference solution calls another chooser API.\n\
    #line 2 \"daily/algorithm/IncrementDistinctLabels.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementDistinctLabels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace distinct_label_increment_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace distinct_label_increment_cost_detail\n\ninline std::uint64_t\
    \ distinct_label_increment_cost(std::span<const std::uint32_t> p) {\n    using\
    \ namespace distinct_label_increment_cost_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U next = 0,\
    \ cost = 0;\n    for (U x : a) {\n        U y = std::max(x, next);\n        cost\
    \ += y - x;\n        next = y + 1;\n    }\n    return cost;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/BoostValueMultiplicity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoostValueMultiplicity.hpp.html\n\
    #line 10 \"daily/algorithm/BoostValueMultiplicity.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace largest_increment_multiplicity_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace largest_increment_multiplicity_detail\n\ninline std::uint64_t\
    \ largest_increment_multiplicity(std::span<const std::uint32_t> p,\n         \
    \                                           std::uint64_t budget) {\n    using\
    \ namespace largest_increment_multiplicity_detail;\n    check(p.size());\n   \
    \ std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    U acc = 0, best = 0;\n    std::size_t left = 0;\n    for (std::size_t\
    \ j = 0; j < a.size(); ++j) {\n        acc += a[j];\n        while (U(a[j]) *\
    \ (j - left + 1) - acc > budget)\n            acc -= a[left++];\n        best\
    \ = std::max<U>(best, j - left + 1);\n    }\n    return best;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/BudgetedValueSpread.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedValueSpread.hpp.html\n\
    #line 10 \"daily/algorithm/BudgetedValueSpread.hpp\"\n\nnamespace eez::daily {\n\
    namespace minimum_unit_edit_spread_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_unit_edit_spread_detail\n\ninline std::uint64_t minimum_unit_edit_spread(std::span<const\
    \ std::uint32_t> p,\n                                              std::uint64_t\
    \ budget) {\n    using namespace minimum_unit_edit_spread_detail;\n    check(p.size());\n\
    \    if (p.empty())\n        return 0;\n    std::vector<std::uint32_t> a(p.begin(),\
    \ p.end());\n    std::sort(a.begin(), a.end());\n    std::size_t i = 0, j = a.size()\
    \ - 1;\n    while (i < j) {\n        U w = a[j] - a[i];\n        if (!w)\n   \
    \         return 0;\n        if (i + 1 <= a.size() - j) {\n            U c = i\
    \ + 1, g = a[i + 1] - a[i];\n            if (g > budget / c)\n               \
    \ return w - budget / c;\n            budget -= g * c;\n            ++i;\n   \
    \     } else {\n            U c = a.size() - j, g = a[j] - a[j - 1];\n       \
    \     if (g > budget / c)\n                return w - budget / c;\n          \
    \  budget -= g * c;\n            --j;\n        }\n    }\n    return 0;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/IncrementMexProfile.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementMexProfile.hpp.html\n\
    #line 7 \"daily/algorithm/IncrementMexProfile.hpp\"\n#include <optional>\n#line\
    \ 11 \"daily/algorithm/IncrementMexProfile.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ increment_mex_costs_detail {\nusing U = std::uint64_t;\ninline void check(std::size_t\
    \ n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n        throw\
    \ std::length_error(\"label or item count exceeds UINT32_MAX\");\n}\n} // namespace\
    \ increment_mex_costs_detail\n\ninline std::vector<std::optional<std::uint64_t>>\n\
    increment_mex_costs(std::span<const std::uint32_t> p) {\n    using namespace increment_mex_costs_detail;\n\
    \    check(p.size());\n    auto n = p.size();\n    if (n == std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"MEX output too large\");\n    std::vector<std::uint32_t>\
    \ f(n + 1);\n    for (auto x : p)\n        if (x <= n)\n            ++f[x];\n\
    \    std::vector<std::optional<std::uint64_t>> ans(n + 1);\n    std::vector<std::size_t>\
    \ extra;\n    U cost = 0;\n    for (std::size_t k = 0; k <= n; ++k) {\n      \
    \  ans[k] = cost + f[k];\n        if (k == n)\n            break;\n        if\
    \ (f[k]) {\n            for (std::uint32_t t = 1; t < f[k]; ++t)\n           \
    \     extra.push_back(k);\n        } else {\n            if (extra.empty())\n\
    \                break;\n            cost += k - extra.back();\n            extra.pop_back();\n\
    \        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SubsetPaymentPatches.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetPaymentPatches.hpp.html\n\
    #line 10 \"daily/algorithm/SubsetPaymentPatches.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace minimum_payment_patches_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_payment_patches_detail\n\ninline std::vector<std::uint64_t>\
    \ minimum_payment_patches(std::span<const std::uint32_t> p,\n                \
    \                                          std::uint64_t target) {\n    using\
    \ namespace minimum_payment_patches_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U reach = 0;\n\
    \    std::size_t j = 0;\n    std::vector<U> add;\n    while (reach < target) {\n\
    \        U x = reach + 1;\n        if (j < a.size() && a[j] <= x)\n          \
    \  x = a[j++];\n        else\n            add.push_back(x);\n        reach +=\
    \ std::min(x, target - reach);\n    }\n    return add;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/DyadicBillBreaking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBillBreaking.hpp.html\n\
    #line 10 \"daily/algorithm/DyadicBillBreaking.hpp\"\n\nnamespace eez::daily {\n\
    namespace minimum_dyadic_bill_splits_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_dyadic_bill_splits_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_dyadic_bill_splits(std::span<const std::uint32_t> a,\n             \
    \                                                  std::uint64_t target) {\n \
    \   using namespace minimum_dyadic_bill_splits_detail;\n    check(a.size());\n\
    \    U f[65] = {}, ans = 0;\n    for (auto x : a) {\n        if (!x || (x & (x\
    \ - 1)))\n            return std::nullopt;\n        unsigned i = 0;\n        while\
    \ ((x >> i) != 1u)\n            ++i;\n        ++f[i];\n    }\n    for (unsigned\
    \ i = 0; i < 64; ++i) {\n        if ((target >> i) & 1u) {\n            unsigned\
    \ j = i;\n            while (j < 64 && !f[j])\n                ++j;\n        \
    \    if (j == 64)\n                return std::nullopt;\n            while (j\
    \ > i) {\n                --f[j];\n                --j;\n                f[j]\
    \ += 2;\n                ++ans;\n            }\n            --f[i];\n        }\n\
    \        f[i + 1] += f[i] / 2;\n    }\n    return ans;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/AbsorbableStartingPiles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbableStartingPiles.hpp.html\n\
    #line 10 \"daily/algorithm/AbsorbableStartingPiles.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace absorb_all_start_indices_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace absorb_all_start_indices_detail\n\ninline std::vector<std::size_t>\
    \ absorb_all_start_indices(std::span<const std::uint32_t> p) {\n    using namespace\
    \ absorb_all_start_indices_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U sum = 0, barrier\
    \ = 0;\n    for (auto x : a) {\n        if (sum < x)\n            barrier = x;\n\
    \        sum += x;\n    }\n    std::vector<std::size_t> ans;\n    for (std::size_t\
    \ i = 0; i < p.size(); ++i)\n        if (p[i] >= barrier)\n            ans.push_back(i);\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DyadicSumPairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSumPairs.hpp.html\n\
    #line 7 \"daily/algorithm/DyadicSumPairs.hpp\"\n#include <iterator>\n#include\
    \ <map>\n#line 11 \"daily/algorithm/DyadicSumPairs.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace maximum_dyadic_sum_pairs_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_dyadic_sum_pairs_detail\n\ninline std::uint64_t maximum_dyadic_sum_pairs(std::span<const\
    \ std::uint32_t> p) {\n    using namespace maximum_dyadic_sum_pairs_detail;\n\
    \    check(p.size());\n    std::map<U, U> f;\n    for (U x : p) {\n        if\
    \ (!x)\n            throw std::invalid_argument(\"zero is not a positive item\"\
    );\n        ++f[x];\n    }\n    U pairs = 0;\n    while (!f.empty()) {\n     \
    \   auto it = std::prev(f.end());\n        const auto [x, c] = *it;\n        f.erase(it);\n\
    \        U s = 1;\n        while (s <= x)\n            s *= 2;\n        U y =\
    \ s - x;\n        if (y == x)\n            pairs += c / 2;\n        else {\n \
    \           auto jt = f.find(y);\n            if (jt != f.end()) {\n         \
    \       U b = std::min(c, jt->second);\n                pairs += b;\n        \
    \        jt->second -= b;\n                if (!jt->second)\n                \
    \    f.erase(jt);\n            }\n        }\n    }\n    return pairs;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/TwoSeatPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSeatPacking.hpp.html\n\
    #line 11 \"daily/algorithm/TwoSeatPacking.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ minimum_two_seat_containers_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_two_seat_containers_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_two_seat_containers(std::span<const std::uint32_t> p,\n            \
    \                                                    std::uint64_t cap) {\n  \
    \  using namespace minimum_two_seat_containers_detail;\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    if (!a.empty() && a.back() > cap)\n        return std::nullopt;\n\
    \    U num = 0;\n    std::size_t l = 0, r = a.size();\n    while (l < r) {\n \
    \       --r;\n        ++num;\n        if (l < r && U(a[l]) + a[r] <= cap)\n  \
    \          ++l;\n    }\n    return num;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/SuitMeldDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SuitMeldDecomposition.hpp.html\n\
    #line 9 \"daily/algorithm/SuitMeldDecomposition.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace suit_melds_possible_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace suit_melds_possible_detail\n\ninline bool suit_melds_possible(std::span<const\
    \ std::uint32_t> a, bool pair = false) {\n    using namespace suit_melds_possible_detail;\n\
    \    check(a.size());\n    auto solve = [&](std::size_t head) {\n        U x =\
    \ 0, y = 0;\n        for (std::size_t i = 0; i < a.size(); ++i) {\n          \
    \  U c = a[i] - (i == head ? 2u : 0u);\n            if (c < x + y)\n         \
    \       return false;\n            U z = (c - x - y) % 3;\n            x = y;\n\
    \            y = z;\n        }\n        return x == 0 && y == 0;\n    };\n   \
    \ if (!pair)\n        return solve(a.size());\n    for (std::size_t i = 0; i <\
    \ a.size(); ++i)\n        if (a[i] >= 2 && solve(i))\n            return true;\n\
    \    return false;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DisjointMexAllocation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointMexAllocation.hpp.html\n\
    #line 10 \"daily/algorithm/DisjointMexAllocation.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace maximum_group_mex_sum_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_group_mex_sum_detail\n\ninline std::uint64_t maximum_group_mex_sum(std::span<const\
    \ std::uint32_t> p, std::uint32_t k) {\n    using namespace maximum_group_mex_sum_detail;\n\
    \    check(p.size());\n    std::vector<std::uint32_t> f(p.size());\n    for (auto\
    \ x : p)\n        if (x < p.size())\n            ++f[x];\n    U ans = 0, on =\
    \ k;\n    for (auto c : f) {\n        on = std::min<U>(on, c);\n        ans +=\
    \ on;\n        if (!on)\n            break;\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/MinimumSkillTeamPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSkillTeamPacking.hpp.html\n\
    #line 10 \"daily/algorithm/MinimumSkillTeamPacking.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace maximum_strong_teams_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_strong_teams_detail\n\ninline std::uint64_t maximum_strong_teams(std::span<const\
    \ std::uint32_t> p,\n                                          std::uint64_t threshold)\
    \ {\n    using namespace maximum_strong_teams_detail;\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.rbegin(),\
    \ a.rend());\n    U len = 0, teams = 0;\n    for (U x : a) {\n        ++len;\n\
    \        if (x * len >= threshold) {\n            ++teams;\n            len =\
    \ 0;\n        }\n    }\n    return teams;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/OneTrimStickRectangles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTrimStickRectangles.hpp.html\n\
    #line 10 \"daily/algorithm/OneTrimStickRectangles.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace maximum_trimmed_rectangle_area_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_trimmed_rectangle_area_detail\n\ninline std::uint64_t\
    \ maximum_trimmed_rectangle_area(std::span<const std::uint32_t> p) {\n    using\
    \ namespace maximum_trimmed_rectangle_area_detail;\n    check(p.size());\n   \
    \ std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.rbegin(),\
    \ a.rend());\n    U prev = 0, total = 0;\n    for (std::size_t i = 1; i < a.size();)\
    \ {\n        if (a[i - 1] - a[i] > 1) {\n            ++i;\n            continue;\n\
    \        }\n        U side = a[i];\n        if (!side)\n            break;\n \
    \       if (prev) {\n            U v = prev * side;\n            if (v > std::numeric_limits<U>::max()\
    \ - total)\n                throw std::overflow_error(\"rectangle area sum overflow\"\
    );\n            total += v;\n            prev = 0;\n        } else\n         \
    \   prev = side;\n        i += 2;\n    }\n    return total;\n}\n} // namespace\
    \ eez::daily\n#line 15 \"tests/sequence_operations_multiset_02.cpp\"\n#include\
    \ <bit>\n#include <iostream>\n#include <queue>\n#include <set>\n#include <string>\n\
    using A = std::vector<std::uint32_t>;\nusing U = std::uint64_t;\nusing O = std::optional<U>;\n\
    using namespace eez::daily;\nstatic unsigned long long checks = 0;\nstatic void\
    \ ck(bool b) {\n    ++checks;\n    if (!b)\n        throw std::runtime_error(\"\
    oracle disagreement at case \" + std::to_string(checks));\n}\ntemplate <class\
    \ F> static void words(unsigned n, unsigned top, F f, bool sorted = true) {\n\
    \    A a;\n    auto rec = [&](auto &&self) -> void {\n        if (a.size() ==\
    \ n) {\n            f(a);\n            return;\n        }\n        for (unsigned\
    \ j = sorted && !a.empty() ? a.back() : 0; j <= top; ++j) {\n            a.push_back(j);\n\
    \            self(self);\n            a.pop_back();\n        }\n    };\n    rec(rec);\n\
    }\nstatic unsigned mex(const A &a) {\n    unsigned x = 0;\n    while (std::find(a.begin(),\
    \ a.end(), x) != a.end())\n        ++x;\n    return x;\n}\nstatic void edit()\
    \ {\n    for (unsigned n = 0; n <= 5; ++n)\n        words(n, 4, [&](const A &a)\
    \ {\n            unsigned best = 100;\n            std::vector<O> choices(n +\
    \ 1);\n            unsigned lim = std::max(5u, n + 1);\n            // Enumerate\
    \ all sorted final multisets and compare every attainable in-order cost.\n   \
    \         // For monotone increments, infeasible assignments are discarded; edits\
    \ use both\n            // directions.\n            A maxf(7), width(7, n ? 100\
    \ : 0);\n            words(n, lim + 1, [&](A b) {\n                unsigned ec\
    \ = 0, ic = 0;\n                bool ok = true;\n                for (unsigned\
    \ i = 0; i < n; ++i) {\n                    int delta = int(b[i]) - int(a[i]);\n\
    \                    ec += unsigned(std::abs(delta));\n                    if\
    \ (delta < 0)\n                        ok = false;\n                    else\n\
    \                        ic += unsigned(delta);\n                }\n         \
    \       if (ec <= 6 && n)\n                    for (unsigned k = ec; k <= 6; ++k)\n\
    \                        width[k] = std::min(width[k], b.back() - b.front());\n\
    \                if (!ok)\n                    return;\n                auto t\
    \ = mex(b);\n                if (!choices[t] || *choices[t] > ic)\n          \
    \          choices[t] = ic;\n                if (std::adjacent_find(b.begin(),\
    \ b.end()) == b.end())\n                    best = std::min(best, ic);\n     \
    \           if (ic <= 6) {\n                    unsigned top = 0;\n          \
    \          for (auto x : b)\n                        top = std::max<unsigned>(top,\
    \ std::count(b.begin(), b.end(), x));\n                    for (unsigned k = ic;\
    \ k <= 6; ++k)\n                        maxf[k] = std::max(maxf[k], top);\n  \
    \              }\n            });\n            // For values concentrated near\
    \ the upper limit, the distinct target can reach 4+n-1.\n            if (n) {\n\
    \                best = 100;\n                std::set<unsigned> used;\n     \
    \           auto pick = [&](auto &&self, unsigned i, unsigned cost) -> void {\n\
    \                    if (cost >= best)\n                        return;\n    \
    \                if (i == n) {\n                        best = cost;\n       \
    \                 return;\n                    }\n                    for (unsigned\
    \ x = a[i]; x <= 4 + n; ++x)\n                        if (!used.contains(x)) {\n\
    \                            used.insert(x);\n                            self(self,\
    \ i + 1, cost + x - a[i]);\n                            used.erase(x);\n     \
    \                   }\n                };\n                pick(pick, 0, 0);\n\
    \            }\n            ck(distinct_label_increment_cost(a) == best);\n  \
    \          ck(increment_mex_costs(a) == choices);\n            for (unsigned k\
    \ = 0; k <= 6; ++k) {\n                ck(minimum_unit_edit_spread(a, k) == width[k]);\n\
    \                ck(largest_increment_multiplicity(a, k) == maxf[k]);\n      \
    \      }\n        });\n}\nstatic void coins() {\n    for (unsigned n = 0; n <=\
    \ 4; ++n)\n        words(n, 6, [&](const A &a) {\n            for (unsigned target\
    \ = 0; target <= 9; ++target) {\n                unsigned mask = 1, full = (1u\
    \ << (target + 1)) - 1;\n                for (auto v : a)\n                  \
    \  mask = (mask | (mask << v)) & full;\n                std::queue<unsigned> todo;\n\
    \                std::map<unsigned, unsigned> dist;\n                dist[mask]\
    \ = 0;\n                todo.push(mask);\n                while (!dist.contains(full))\
    \ {\n                    auto u = todo.front();\n                    todo.pop();\n\
    \                    for (unsigned x = 1; x <= target; ++x) {\n              \
    \          auto z = (u | (u << x)) & full;\n                        if (!dist.contains(z))\
    \ {\n                            dist[z] = dist[u] + 1;\n                    \
    \        todo.push(z);\n                        }\n                    }\n   \
    \             }\n                auto out = minimum_payment_patches(a, target);\n\
    \                ck(out.size() == dist[full]);\n                for (auto x :\
    \ out) {\n                    ck(x <= target);\n                    mask = (mask\
    \ | (mask << x)) & full;\n                }\n                ck(mask == full);\n\
    \            }\n        });\n    for (unsigned n = 0; n <= 4; ++n)\n        words(n,\
    \ 3, [&](A power) {\n            for (auto &x : power)\n                x = 1u\
    \ << x;\n            std::queue<A> todo;\n            std::map<A, unsigned> dist;\n\
    \            todo.push(power);\n            dist[power] = 0;\n            std::vector<O>\
    \ answers(35);\n            while (!todo.empty()) {\n                auto a =\
    \ todo.front();\n                todo.pop();\n                auto d = dist[a];\n\
    \                std::uint64_t sums = 1;\n                for (auto v : a)\n \
    \                   sums |= sums << v;\n                for (unsigned t = 0; t\
    \ < answers.size(); ++t)\n                    if ((sums >> t & 1) && !answers[t])\n\
    \                        answers[t] = d;\n                for (unsigned i = 0;\
    \ i < a.size(); ++i)\n                    if (a[i] >= 2) {\n                 \
    \       auto b = a;\n                        b[i] /= 2;\n                    \
    \    b.push_back(b[i]);\n                        std::sort(b.begin(), b.end());\n\
    \                        if (!dist.contains(b)) {\n                          \
    \  dist[b] = d + 1;\n                            todo.push(b);\n             \
    \           }\n                    }\n            }\n            for (unsigned\
    \ t = 0; t < answers.size(); ++t)\n                ck(minimum_dyadic_bill_splits(power,\
    \ t) == answers[t]);\n        });\n}\nstatic void packing() {\n    for (unsigned\
    \ n = 0; n <= 7; ++n)\n        words(n, 4, [&](const A &a) {\n            const\
    \ unsigned all = (1u << n) - 1;\n            // Subset DP for all possible participants\
    \ in an absorption order.\n            std::vector<unsigned> sums(all + 1), mins(all\
    \ + 1), cnt(all + 1);\n            for (unsigned mask = 1; mask <= all; ++mask)\
    \ {\n                unsigned x = std::countr_zero(mask), prev = mask & (mask\
    \ - 1);\n                sums[mask] = sums[prev] + a[x];\n                mins[mask]\
    \ = prev ? std::min(mins[prev], a[x]) : a[x];\n                cnt[mask] = cnt[prev]\
    \ + 1;\n            }\n            std::vector<std::size_t> idx;\n           \
    \ for (unsigned i = 0; i < n; ++i) {\n                std::vector<bool> ok(all\
    \ + 1);\n                ok[1u << i] = true;\n                for (unsigned m\
    \ = 0; m <= all; ++m)\n                    if (ok[m])\n                      \
    \  for (unsigned j = 0; j < n; ++j)\n                            if (!(m >> j\
    \ & 1) && a[j] <= sums[m])\n                                ok[m | (1u << j)]\
    \ = true;\n                if (ok[all])\n                    idx.push_back(i);\n\
    \            }\n            ck(absorb_all_start_indices(a) == idx);\n        \
    \    for (unsigned c = 0; c <= 8; ++c) {\n                std::vector<unsigned>\
    \ minbox(all + 1, 99), team(all + 1);\n                minbox[0] = 0;\n      \
    \          for (unsigned m = 1; m <= all; ++m)\n                    for (unsigned\
    \ s = m; s; s = (s - 1) & m) {\n                        if (cnt[s] <= 2 && sums[s]\
    \ <= c)\n                            minbox[m] = std::min(minbox[m], minbox[m\
    \ ^ s] + 1);\n                        team[m] = std::max(team[m], team[m ^ s]\
    \ + (mins[s] * cnt[s] >= c));\n                    }\n                ck(minimum_two_seat_containers(a,\
    \ c) == (minbox[all] == 99 ? O{} : O(minbox[all])));\n                ck(maximum_strong_teams(a,\
    \ c) == team[all]);\n            }\n            if (n && a.front() == 0)\n   \
    \             return;\n            std::vector<unsigned> pair(all + 1);\n    \
    \        for (unsigned m = 1; m <= all; ++m)\n                for (unsigned s\
    \ = m; s; s = (s - 1) & m) {\n                    if (cnt[s] == 2 && std::has_single_bit(sums[s]))\n\
    \                        pair[m] = std::max(pair[m], 1 + pair[m ^ s]);\n     \
    \               pair[m] = std::max(pair[m], pair[m ^ s]);\n                }\n\
    \            ck(maximum_dyadic_sum_pairs(a) == pair[all]);\n        });\n}\nstatic\
    \ void meld() {\n    words(\n        5, 4,\n        [&](A a) {\n            auto\
    \ possible = [&](auto &&self, A &b, bool head) -> bool {\n                if (std::all_of(b.begin(),\
    \ b.end(), [](auto x) { return !x; }))\n                    return !head;\n  \
    \              for (unsigned i = 0; i < b.size(); ++i) {\n                   \
    \ for (unsigned t = 2; t <= 3; ++t)\n                        if (b[i] >= t &&\
    \ (t == 3 || head)) {\n                            b[i] -= t;\n              \
    \              bool ok = self(self, b, t == 3 && head);\n                    \
    \        b[i] += t;\n                            if (ok)\n                   \
    \             return true;\n                        }\n                    if\
    \ (i + 2 < b.size() && b[i] && b[i + 1] && b[i + 2]) {\n                     \
    \   --b[i];\n                        --b[i + 1];\n                        --b[i\
    \ + 2];\n                        bool ok = self(self, b, head);\n            \
    \            ++b[i];\n                        ++b[i + 1];\n                  \
    \      ++b[i + 2];\n                        if (ok)\n                        \
    \    return true;\n                    }\n                }\n                return\
    \ false;\n            };\n            ck(suit_melds_possible(a) == possible(possible,\
    \ a, false));\n            ck(suit_melds_possible(a, true) == possible(possible,\
    \ a, true));\n        },\n        false);\n    for (unsigned n = 0; n <= 6; ++n)\n\
    \        words(n, 3, [&](const A &a) {\n            for (unsigned k = 1; k <=\
    \ 3; ++k) {\n                unsigned best = 0;\n                std::vector<A>\
    \ boxes(k);\n                auto put = [&](auto &&self, unsigned i) -> void {\n\
    \                    if (i == n) {\n                        unsigned s = 0;\n\
    \                        for (auto &b : boxes)\n                            s\
    \ += mex(b);\n                        best = std::max(best, s);\n            \
    \            return;\n                    }\n                    for (auto &b\
    \ : boxes) {\n                        b.push_back(a[i]);\n                   \
    \     self(self, i + 1);\n                        b.pop_back();\n            \
    \        }\n                };\n                put(put, 0);\n               \
    \ ck(maximum_group_mex_sum(a, k) == best);\n            }\n        });\n}\nstatic\
    \ void sticks() {\n    for (unsigned n = 0; n <= 9; ++n)\n        words(n, 5,\
    \ [&](const A &a) {\n            unsigned all = (1u << n) - 1;\n            std::vector<unsigned>\
    \ possible(all + 1), best(all + 1);\n            for (unsigned m = 0; m <= all;\
    \ ++m)\n                if (std::popcount(m) == 4) {\n                    A t;\n\
    \                    for (unsigned i = 0; i < n; ++i)\n                      \
    \  if (m >> i & 1)\n                            t.push_back(a[i]);\n         \
    \           // Try every subset to shorten; a legal rectangle has equal adjacent\
    \ pairs after\n                    // sorting.\n                    for (unsigned\
    \ trim = 0; trim < 16; ++trim) {\n                        auto u = t;\n      \
    \                  for (unsigned i = 0; i < 4; ++i)\n                        \
    \    if ((trim >> i & 1) && u[i])\n                                --u[i];\n \
    \                       std::sort(u.begin(), u.end());\n                     \
    \   if (u[0] == u[1] && u[2] == u[3])\n                            possible[m]\
    \ = std::max(possible[m], u[0] * u[2]);\n                    }\n             \
    \   }\n            for (unsigned m = 1; m <= all; ++m)\n                for (unsigned\
    \ s = m; s; s = (s - 1) & m)\n                    if (possible[s])\n         \
    \               best[m] = std::max(best[m], possible[s] + best[m ^ s]);\n    \
    \        ck(maximum_trimmed_rectangle_area(a) == best[all]);\n        });\n}\n\
    int main() {\n    edit();\n    coins();\n    packing();\n    meld();\n    sticks();\n\
    \    constexpr auto M = std::numeric_limits<std::uint32_t>::max();\n    ck(!minimum_dyadic_bill_splits(A{0},\
    \ 0));\n    ck(!minimum_dyadic_bill_splits(A{3}, 1));\n    ck(minimum_dyadic_bill_splits(A{1u\
    \ << 31}, 1) == 31);\n    auto p = minimum_payment_patches(A{}, std::numeric_limits<U>::max());\n\
    \    ck(p.size() == 64 && p.back() == (U{1} << 63));\n    ck(distinct_label_increment_cost(A{M,\
    \ M, M}) == 3);\n    ck(minimum_unit_edit_spread(A{0, M}, 1) == M - 1);\n    ck(maximum_dyadic_sum_pairs(A{1,\
    \ M}) == 1);\n    ck(absorb_all_start_indices(A{M, 0, 0}) == std::vector<std::size_t>{0});\n\
    \    bool overflow = false;\n    try {\n        (void)maximum_trimmed_rectangle_area(A(8,\
    \ M));\n    } catch (const std::overflow_error &) {\n        overflow = true;\n\
    \    }\n    ck(overflow);\n    ck(maximum_trimmed_rectangle_area(A(4, M)) == U(M)\
    \ * M);\n    ck(increment_mex_costs(A(200000, 0)).size() == 200001);\n    bool\
    \ invalid = false;\n    try {\n        (void)maximum_dyadic_sum_pairs(A{0});\n\
    \    } catch (const std::invalid_argument &) {\n        invalid = true;\n    }\n\
    \    ck(invalid);\n    std::cout << checks << \" batch-two comparisons and boundaries\
    \ passed\\n\";\n}\n"
  code: "// Independent small-state enumerations; no reference solution calls another\
    \ chooser API.\n#include \"../daily/algorithm/IncrementDistinctLabels.hpp\"\n\
    #include \"../daily/algorithm/BoostValueMultiplicity.hpp\"\n#include \"../daily/algorithm/BudgetedValueSpread.hpp\"\
    \n#include \"../daily/algorithm/IncrementMexProfile.hpp\"\n#include \"../daily/algorithm/SubsetPaymentPatches.hpp\"\
    \n#include \"../daily/algorithm/DyadicBillBreaking.hpp\"\n#include \"../daily/algorithm/AbsorbableStartingPiles.hpp\"\
    \n#include \"../daily/algorithm/DyadicSumPairs.hpp\"\n#include \"../daily/algorithm/TwoSeatPacking.hpp\"\
    \n#include \"../daily/algorithm/SuitMeldDecomposition.hpp\"\n#include \"../daily/algorithm/DisjointMexAllocation.hpp\"\
    \n#include \"../daily/algorithm/MinimumSkillTeamPacking.hpp\"\n#include \"../daily/algorithm/OneTrimStickRectangles.hpp\"\
    \n#include <bit>\n#include <iostream>\n#include <queue>\n#include <set>\n#include\
    \ <string>\nusing A = std::vector<std::uint32_t>;\nusing U = std::uint64_t;\n\
    using O = std::optional<U>;\nusing namespace eez::daily;\nstatic unsigned long\
    \ long checks = 0;\nstatic void ck(bool b) {\n    ++checks;\n    if (!b)\n   \
    \     throw std::runtime_error(\"oracle disagreement at case \" + std::to_string(checks));\n\
    }\ntemplate <class F> static void words(unsigned n, unsigned top, F f, bool sorted\
    \ = true) {\n    A a;\n    auto rec = [&](auto &&self) -> void {\n        if (a.size()\
    \ == n) {\n            f(a);\n            return;\n        }\n        for (unsigned\
    \ j = sorted && !a.empty() ? a.back() : 0; j <= top; ++j) {\n            a.push_back(j);\n\
    \            self(self);\n            a.pop_back();\n        }\n    };\n    rec(rec);\n\
    }\nstatic unsigned mex(const A &a) {\n    unsigned x = 0;\n    while (std::find(a.begin(),\
    \ a.end(), x) != a.end())\n        ++x;\n    return x;\n}\nstatic void edit()\
    \ {\n    for (unsigned n = 0; n <= 5; ++n)\n        words(n, 4, [&](const A &a)\
    \ {\n            unsigned best = 100;\n            std::vector<O> choices(n +\
    \ 1);\n            unsigned lim = std::max(5u, n + 1);\n            // Enumerate\
    \ all sorted final multisets and compare every attainable in-order cost.\n   \
    \         // For monotone increments, infeasible assignments are discarded; edits\
    \ use both\n            // directions.\n            A maxf(7), width(7, n ? 100\
    \ : 0);\n            words(n, lim + 1, [&](A b) {\n                unsigned ec\
    \ = 0, ic = 0;\n                bool ok = true;\n                for (unsigned\
    \ i = 0; i < n; ++i) {\n                    int delta = int(b[i]) - int(a[i]);\n\
    \                    ec += unsigned(std::abs(delta));\n                    if\
    \ (delta < 0)\n                        ok = false;\n                    else\n\
    \                        ic += unsigned(delta);\n                }\n         \
    \       if (ec <= 6 && n)\n                    for (unsigned k = ec; k <= 6; ++k)\n\
    \                        width[k] = std::min(width[k], b.back() - b.front());\n\
    \                if (!ok)\n                    return;\n                auto t\
    \ = mex(b);\n                if (!choices[t] || *choices[t] > ic)\n          \
    \          choices[t] = ic;\n                if (std::adjacent_find(b.begin(),\
    \ b.end()) == b.end())\n                    best = std::min(best, ic);\n     \
    \           if (ic <= 6) {\n                    unsigned top = 0;\n          \
    \          for (auto x : b)\n                        top = std::max<unsigned>(top,\
    \ std::count(b.begin(), b.end(), x));\n                    for (unsigned k = ic;\
    \ k <= 6; ++k)\n                        maxf[k] = std::max(maxf[k], top);\n  \
    \              }\n            });\n            // For values concentrated near\
    \ the upper limit, the distinct target can reach 4+n-1.\n            if (n) {\n\
    \                best = 100;\n                std::set<unsigned> used;\n     \
    \           auto pick = [&](auto &&self, unsigned i, unsigned cost) -> void {\n\
    \                    if (cost >= best)\n                        return;\n    \
    \                if (i == n) {\n                        best = cost;\n       \
    \                 return;\n                    }\n                    for (unsigned\
    \ x = a[i]; x <= 4 + n; ++x)\n                        if (!used.contains(x)) {\n\
    \                            used.insert(x);\n                            self(self,\
    \ i + 1, cost + x - a[i]);\n                            used.erase(x);\n     \
    \                   }\n                };\n                pick(pick, 0, 0);\n\
    \            }\n            ck(distinct_label_increment_cost(a) == best);\n  \
    \          ck(increment_mex_costs(a) == choices);\n            for (unsigned k\
    \ = 0; k <= 6; ++k) {\n                ck(minimum_unit_edit_spread(a, k) == width[k]);\n\
    \                ck(largest_increment_multiplicity(a, k) == maxf[k]);\n      \
    \      }\n        });\n}\nstatic void coins() {\n    for (unsigned n = 0; n <=\
    \ 4; ++n)\n        words(n, 6, [&](const A &a) {\n            for (unsigned target\
    \ = 0; target <= 9; ++target) {\n                unsigned mask = 1, full = (1u\
    \ << (target + 1)) - 1;\n                for (auto v : a)\n                  \
    \  mask = (mask | (mask << v)) & full;\n                std::queue<unsigned> todo;\n\
    \                std::map<unsigned, unsigned> dist;\n                dist[mask]\
    \ = 0;\n                todo.push(mask);\n                while (!dist.contains(full))\
    \ {\n                    auto u = todo.front();\n                    todo.pop();\n\
    \                    for (unsigned x = 1; x <= target; ++x) {\n              \
    \          auto z = (u | (u << x)) & full;\n                        if (!dist.contains(z))\
    \ {\n                            dist[z] = dist[u] + 1;\n                    \
    \        todo.push(z);\n                        }\n                    }\n   \
    \             }\n                auto out = minimum_payment_patches(a, target);\n\
    \                ck(out.size() == dist[full]);\n                for (auto x :\
    \ out) {\n                    ck(x <= target);\n                    mask = (mask\
    \ | (mask << x)) & full;\n                }\n                ck(mask == full);\n\
    \            }\n        });\n    for (unsigned n = 0; n <= 4; ++n)\n        words(n,\
    \ 3, [&](A power) {\n            for (auto &x : power)\n                x = 1u\
    \ << x;\n            std::queue<A> todo;\n            std::map<A, unsigned> dist;\n\
    \            todo.push(power);\n            dist[power] = 0;\n            std::vector<O>\
    \ answers(35);\n            while (!todo.empty()) {\n                auto a =\
    \ todo.front();\n                todo.pop();\n                auto d = dist[a];\n\
    \                std::uint64_t sums = 1;\n                for (auto v : a)\n \
    \                   sums |= sums << v;\n                for (unsigned t = 0; t\
    \ < answers.size(); ++t)\n                    if ((sums >> t & 1) && !answers[t])\n\
    \                        answers[t] = d;\n                for (unsigned i = 0;\
    \ i < a.size(); ++i)\n                    if (a[i] >= 2) {\n                 \
    \       auto b = a;\n                        b[i] /= 2;\n                    \
    \    b.push_back(b[i]);\n                        std::sort(b.begin(), b.end());\n\
    \                        if (!dist.contains(b)) {\n                          \
    \  dist[b] = d + 1;\n                            todo.push(b);\n             \
    \           }\n                    }\n            }\n            for (unsigned\
    \ t = 0; t < answers.size(); ++t)\n                ck(minimum_dyadic_bill_splits(power,\
    \ t) == answers[t]);\n        });\n}\nstatic void packing() {\n    for (unsigned\
    \ n = 0; n <= 7; ++n)\n        words(n, 4, [&](const A &a) {\n            const\
    \ unsigned all = (1u << n) - 1;\n            // Subset DP for all possible participants\
    \ in an absorption order.\n            std::vector<unsigned> sums(all + 1), mins(all\
    \ + 1), cnt(all + 1);\n            for (unsigned mask = 1; mask <= all; ++mask)\
    \ {\n                unsigned x = std::countr_zero(mask), prev = mask & (mask\
    \ - 1);\n                sums[mask] = sums[prev] + a[x];\n                mins[mask]\
    \ = prev ? std::min(mins[prev], a[x]) : a[x];\n                cnt[mask] = cnt[prev]\
    \ + 1;\n            }\n            std::vector<std::size_t> idx;\n           \
    \ for (unsigned i = 0; i < n; ++i) {\n                std::vector<bool> ok(all\
    \ + 1);\n                ok[1u << i] = true;\n                for (unsigned m\
    \ = 0; m <= all; ++m)\n                    if (ok[m])\n                      \
    \  for (unsigned j = 0; j < n; ++j)\n                            if (!(m >> j\
    \ & 1) && a[j] <= sums[m])\n                                ok[m | (1u << j)]\
    \ = true;\n                if (ok[all])\n                    idx.push_back(i);\n\
    \            }\n            ck(absorb_all_start_indices(a) == idx);\n        \
    \    for (unsigned c = 0; c <= 8; ++c) {\n                std::vector<unsigned>\
    \ minbox(all + 1, 99), team(all + 1);\n                minbox[0] = 0;\n      \
    \          for (unsigned m = 1; m <= all; ++m)\n                    for (unsigned\
    \ s = m; s; s = (s - 1) & m) {\n                        if (cnt[s] <= 2 && sums[s]\
    \ <= c)\n                            minbox[m] = std::min(minbox[m], minbox[m\
    \ ^ s] + 1);\n                        team[m] = std::max(team[m], team[m ^ s]\
    \ + (mins[s] * cnt[s] >= c));\n                    }\n                ck(minimum_two_seat_containers(a,\
    \ c) == (minbox[all] == 99 ? O{} : O(minbox[all])));\n                ck(maximum_strong_teams(a,\
    \ c) == team[all]);\n            }\n            if (n && a.front() == 0)\n   \
    \             return;\n            std::vector<unsigned> pair(all + 1);\n    \
    \        for (unsigned m = 1; m <= all; ++m)\n                for (unsigned s\
    \ = m; s; s = (s - 1) & m) {\n                    if (cnt[s] == 2 && std::has_single_bit(sums[s]))\n\
    \                        pair[m] = std::max(pair[m], 1 + pair[m ^ s]);\n     \
    \               pair[m] = std::max(pair[m], pair[m ^ s]);\n                }\n\
    \            ck(maximum_dyadic_sum_pairs(a) == pair[all]);\n        });\n}\nstatic\
    \ void meld() {\n    words(\n        5, 4,\n        [&](A a) {\n            auto\
    \ possible = [&](auto &&self, A &b, bool head) -> bool {\n                if (std::all_of(b.begin(),\
    \ b.end(), [](auto x) { return !x; }))\n                    return !head;\n  \
    \              for (unsigned i = 0; i < b.size(); ++i) {\n                   \
    \ for (unsigned t = 2; t <= 3; ++t)\n                        if (b[i] >= t &&\
    \ (t == 3 || head)) {\n                            b[i] -= t;\n              \
    \              bool ok = self(self, b, t == 3 && head);\n                    \
    \        b[i] += t;\n                            if (ok)\n                   \
    \             return true;\n                        }\n                    if\
    \ (i + 2 < b.size() && b[i] && b[i + 1] && b[i + 2]) {\n                     \
    \   --b[i];\n                        --b[i + 1];\n                        --b[i\
    \ + 2];\n                        bool ok = self(self, b, head);\n            \
    \            ++b[i];\n                        ++b[i + 1];\n                  \
    \      ++b[i + 2];\n                        if (ok)\n                        \
    \    return true;\n                    }\n                }\n                return\
    \ false;\n            };\n            ck(suit_melds_possible(a) == possible(possible,\
    \ a, false));\n            ck(suit_melds_possible(a, true) == possible(possible,\
    \ a, true));\n        },\n        false);\n    for (unsigned n = 0; n <= 6; ++n)\n\
    \        words(n, 3, [&](const A &a) {\n            for (unsigned k = 1; k <=\
    \ 3; ++k) {\n                unsigned best = 0;\n                std::vector<A>\
    \ boxes(k);\n                auto put = [&](auto &&self, unsigned i) -> void {\n\
    \                    if (i == n) {\n                        unsigned s = 0;\n\
    \                        for (auto &b : boxes)\n                            s\
    \ += mex(b);\n                        best = std::max(best, s);\n            \
    \            return;\n                    }\n                    for (auto &b\
    \ : boxes) {\n                        b.push_back(a[i]);\n                   \
    \     self(self, i + 1);\n                        b.pop_back();\n            \
    \        }\n                };\n                put(put, 0);\n               \
    \ ck(maximum_group_mex_sum(a, k) == best);\n            }\n        });\n}\nstatic\
    \ void sticks() {\n    for (unsigned n = 0; n <= 9; ++n)\n        words(n, 5,\
    \ [&](const A &a) {\n            unsigned all = (1u << n) - 1;\n            std::vector<unsigned>\
    \ possible(all + 1), best(all + 1);\n            for (unsigned m = 0; m <= all;\
    \ ++m)\n                if (std::popcount(m) == 4) {\n                    A t;\n\
    \                    for (unsigned i = 0; i < n; ++i)\n                      \
    \  if (m >> i & 1)\n                            t.push_back(a[i]);\n         \
    \           // Try every subset to shorten; a legal rectangle has equal adjacent\
    \ pairs after\n                    // sorting.\n                    for (unsigned\
    \ trim = 0; trim < 16; ++trim) {\n                        auto u = t;\n      \
    \                  for (unsigned i = 0; i < 4; ++i)\n                        \
    \    if ((trim >> i & 1) && u[i])\n                                --u[i];\n \
    \                       std::sort(u.begin(), u.end());\n                     \
    \   if (u[0] == u[1] && u[2] == u[3])\n                            possible[m]\
    \ = std::max(possible[m], u[0] * u[2]);\n                    }\n             \
    \   }\n            for (unsigned m = 1; m <= all; ++m)\n                for (unsigned\
    \ s = m; s; s = (s - 1) & m)\n                    if (possible[s])\n         \
    \               best[m] = std::max(best[m], possible[s] + best[m ^ s]);\n    \
    \        ck(maximum_trimmed_rectangle_area(a) == best[all]);\n        });\n}\n\
    int main() {\n    edit();\n    coins();\n    packing();\n    meld();\n    sticks();\n\
    \    constexpr auto M = std::numeric_limits<std::uint32_t>::max();\n    ck(!minimum_dyadic_bill_splits(A{0},\
    \ 0));\n    ck(!minimum_dyadic_bill_splits(A{3}, 1));\n    ck(minimum_dyadic_bill_splits(A{1u\
    \ << 31}, 1) == 31);\n    auto p = minimum_payment_patches(A{}, std::numeric_limits<U>::max());\n\
    \    ck(p.size() == 64 && p.back() == (U{1} << 63));\n    ck(distinct_label_increment_cost(A{M,\
    \ M, M}) == 3);\n    ck(minimum_unit_edit_spread(A{0, M}, 1) == M - 1);\n    ck(maximum_dyadic_sum_pairs(A{1,\
    \ M}) == 1);\n    ck(absorb_all_start_indices(A{M, 0, 0}) == std::vector<std::size_t>{0});\n\
    \    bool overflow = false;\n    try {\n        (void)maximum_trimmed_rectangle_area(A(8,\
    \ M));\n    } catch (const std::overflow_error &) {\n        overflow = true;\n\
    \    }\n    ck(overflow);\n    ck(maximum_trimmed_rectangle_area(A(4, M)) == U(M)\
    \ * M);\n    ck(increment_mex_costs(A(200000, 0)).size() == 200001);\n    bool\
    \ invalid = false;\n    try {\n        (void)maximum_dyadic_sum_pairs(A{0});\n\
    \    } catch (const std::invalid_argument &) {\n        invalid = true;\n    }\n\
    \    ck(invalid);\n    std::cout << checks << \" batch-two comparisons and boundaries\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/IncrementDistinctLabels.hpp
  - daily/algorithm/BoostValueMultiplicity.hpp
  - daily/algorithm/BudgetedValueSpread.hpp
  - daily/algorithm/IncrementMexProfile.hpp
  - daily/algorithm/SubsetPaymentPatches.hpp
  - daily/algorithm/DyadicBillBreaking.hpp
  - daily/algorithm/AbsorbableStartingPiles.hpp
  - daily/algorithm/DyadicSumPairs.hpp
  - daily/algorithm/TwoSeatPacking.hpp
  - daily/algorithm/SuitMeldDecomposition.hpp
  - daily/algorithm/DisjointMexAllocation.hpp
  - daily/algorithm/MinimumSkillTeamPacking.hpp
  - daily/algorithm/OneTrimStickRectangles.hpp
  isVerificationFile: false
  path: tests/sequence_operations_multiset_02.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_operations_multiset_02.cpp
layout: document
redirect_from:
- /library/tests/sequence_operations_multiset_02.cpp
- /library/tests/sequence_operations_multiset_02.cpp.html
title: tests/sequence_operations_multiset_02.cpp
---
