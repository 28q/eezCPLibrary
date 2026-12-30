---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ArrayCloneEqualization.hpp
    title: "\u5168\u591A\u91CD\u96C6\u5408\u306E\u8907\u88FD\u3068\u8981\u7D20\u4EA4\
      \u63DB\u306B\u3088\u308B\u5168\u5024\u4E00\u81F4"
  - icon: ':warning:'
    path: daily/algorithm/BudgetedClassErasure.hpp
    title: "\u53D6\u308A\u9664\u3051\u308B\u500B\u6570\u306E\u7BC4\u56F2\u3067\u6B8B\
      \u308B\u8272\u6570\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BudgetedOrderStatistic.hpp
    title: "\u5358\u4F4D\u52A0\u7B97\u3067\u6307\u5B9A\u9806\u4F4D\u306E\u5024\u3092\
      \u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CouponDecrementEqualization.hpp
    title: "1\u30FB2\u30FB5 \u306E\u5F15\u304D\u7B97\u3067\u5168\u5024\u3092\u305D\
      \u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DiceSumEdits.hpp
    title: "\u6574\u6570\u5217\u306E\u5024\u7F6E\u63DB\u3067\u4E8C\u591A\u91CD\u96C6\
      \u5408\u306E\u7DCF\u548C\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C11\u5909\
      \u66F4\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FairSingleExchange.hpp
    title: "\u5404\u888B\u304B\u3089 1 \u500B\u305A\u3064\u4EA4\u63DB\u3057\u3066\u7DCF\
      \u548C\u3092\u7B49\u3057\u304F\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LastStoneDiscrepancy.hpp
    title: "\u4E8C\u8981\u7D20\u3092\u5DEE\u306B\u7F6E\u63DB\u3057\u3066\u6700\u7D42\
      \u6B8B\u91CF\u3092\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MinimumLengthStreakPacking.hpp
    title: "\u9577\u3055\u304C K \u4EE5\u4E0A\u306E\u9023\u7D9A\u5024\u5217\u306B\u3059\
      \u3079\u3066\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonochromeOrderFulfillment.hpp
    title: "\u540C\u8272\u306E\u307F\u306E\u5206\u5272\u4E0D\u53EF\u6CE8\u6587\u3092\
      \u5728\u5EAB\u304B\u3089\u6E80\u305F\u3059"
  - icon: ':warning:'
    path: daily/algorithm/ParityDeviationReduction.hpp
    title: "\u5076\u6570\u534A\u6E1B\u30FB\u5947\u6570\u500D\u5316\u3067\u5024\u57DF\
      \u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PortionCutting.hpp
    title: "\u5206\u5272\u53EF\u80FD\u306A\u975E\u8CA0\u91CF\u304B\u3089\u540C\u30B5\
      \u30A4\u30BA K \u500B\u3092\u53D6\u308A\u51FA\u3059\u6700\u5927\u30B5\u30A4\u30BA"
  - icon: ':warning:'
    path: daily/algorithm/SplashDamageRounds.hpp
    title: "\u5168\u8981\u7D20\u6E1B\u7B97\u3068\u4E00\u8981\u7D20\u306E\u8FFD\u52A0\
      \u6E1B\u7B97\u3067\u5168\u5024\u3092\u975E\u6B63\u306B\u3059\u308B\u6700\u5C11\
      \u64CD\u4F5C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SquaredPileReduction.hpp
    title: "\u5358\u4F4D\u6E1B\u7B97\u306E\u4E88\u7B97\u5185\u3067\u4E8C\u4E57\u548C\
      \u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoPilePayment.hpp
    title: "2 \u5C71\u304B\u3089\u7570\u306A\u308B\u984D\u3092\u540C\u6642\u306B\u6D88\
      \u8CBB\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CouponDecrementEqualization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CouponDecrementEqualization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace equalize_with_125_decrements_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace equalize_with_125_decrements_detail\n\
    inline std::uint64_t equalize_with_125_decrements(std::span<const std::uint32_t>\
    \ a) {\n    using namespace equalize_with_125_decrements_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return 0;\n    U m = *std::min_element(a.begin(),\
    \ a.end()), best = std::numeric_limits<U>::max();\n    for (U v = 0; v < 5; ++v)\
    \ {\n        U cur = 0;\n        for (U x : a) {\n            U d = x - m + v;\n\
    \            cur += d / 5 + (d % 5) / 2 + (d % 5) % 2;\n        }\n        best\
    \ = std::min(best, cur);\n    }\n    return best;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ArrayCloneEqualization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrayCloneEqualization.hpp.html\n\
    #line 7 \"daily/algorithm/ArrayCloneEqualization.hpp\"\n#include <map>\n#line\
    \ 10 \"daily/algorithm/ArrayCloneEqualization.hpp\"\n\nnamespace eez::daily {\n\
    namespace clone_and_swap_equalization_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace clone_and_swap_equalization_detail\ninline std::uint64_t clone_and_swap_equalization(std::span<const\
    \ std::uint32_t> a) {\n    using namespace clone_and_swap_equalization_detail;\n\
    \n    check(a.size());\n    if (a.empty())\n        return 0;\n    std::map<std::uint32_t,\
    \ U> f;\n    U top = 0;\n    for (auto x : a)\n        top = std::max(top, ++f[x]);\n\
    \    U moves = a.size() - top;\n    while (top < a.size()) {\n        top *= 2;\n\
    \        ++moves;\n    }\n    return moves;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/SplashDamageRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SplashDamageRounds.hpp.html\n\
    #line 7 \"daily/algorithm/SplashDamageRounds.hpp\"\n#include <optional>\n#line\
    \ 10 \"daily/algorithm/SplashDamageRounds.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ minimum_splash_damage_rounds_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_splash_damage_rounds_detail\ninline std::optional<std::uint64_t>\
    \ minimum_splash_damage_rounds(std::span<const std::uint32_t> hp,\n          \
    \                                                       std::uint32_t base,\n\
    \                                                                 std::uint32_t\
    \ extra) {\n    using namespace minimum_splash_damage_rounds_detail;\n\n    check(hp.size());\n\
    \    U hi = 0;\n    for (U x : hp)\n        hi += x;\n    if (!hi)\n        return\
    \ 0;\n    if (!base && !extra)\n        return std::nullopt;\n    auto ok = [&](U\
    \ rounds) {\n        U needs = 0;\n        for (U x : hp) {\n            if (!x\
    \ || (base && rounds >= (x + base - 1) / base))\n                continue;\n \
    \           if (!extra)\n                return false;\n            U rem = x\
    \ - rounds * base;\n            needs += (rem + extra - 1) / extra;\n        \
    \    if (needs > rounds)\n                return false;\n        }\n        return\
    \ true;\n    };\n    U lo = 0;\n    while (lo + 1 < hi) {\n        U mid = lo\
    \ + (hi - lo) / 2;\n        if (ok(mid))\n            hi = mid;\n        else\n\
    \            lo = mid;\n    }\n    return hi;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ParityDeviationReduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityDeviationReduction.hpp.html\n\
    #line 9 \"daily/algorithm/ParityDeviationReduction.hpp\"\n#include <vector>\n\n\
    namespace eez::daily {\nnamespace minimum_parity_deviation_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_parity_deviation_detail\ninline std::uint64_t minimum_parity_deviation(std::span<const\
    \ std::uint32_t> p) {\n    using namespace minimum_parity_deviation_detail;\n\n\
    \    check(p.size());\n    if (p.empty())\n        return 0;\n    std::vector<U>\
    \ a;\n    U lo = std::numeric_limits<U>::max(), answer = lo;\n    for (U x : p)\
    \ {\n        if (!x)\n            throw std::invalid_argument(\"positive values\
    \ required\");\n        U y = (x % 2) ? 2 * x : x;\n        a.push_back(y);\n\
    \        lo = std::min(lo, y);\n    }\n    std::make_heap(a.begin(), a.end());\n\
    \    for (;;) {\n        U hi = a.front();\n        answer = std::min(answer,\
    \ hi - lo);\n        if (hi % 2)\n            break;\n        std::pop_heap(a.begin(),\
    \ a.end());\n        a.back() = hi / 2;\n        lo = std::min(lo, a.back());\n\
    \        std::push_heap(a.begin(), a.end());\n    }\n    return answer;\n}\n}\
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/TwoPilePayment.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPilePayment.hpp.html\n\
    #line 10 \"daily/algorithm/TwoPilePayment.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ two_pile_payments_detail {\nusing U = std::uint64_t;\ninline void check(std::size_t\
    \ n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n        throw\
    \ std::length_error(\"label or item count exceeds UINT32_MAX\");\n}\n} // namespace\
    \ two_pile_payments_detail\ninline std::optional<std::uint64_t> two_pile_payments(std::span<const\
    \ std::uint32_t> p,\n                                                      std::uint32_t\
    \ a, std::uint32_t b) {\n    using namespace two_pile_payments_detail;\n\n   \
    \ check(p.size());\n    if (p.size() != 2)\n        return std::nullopt;\n   \
    \ U s = U(p[0]) + p[1], v = U(a) + b;\n    if (!v)\n        return s ? std::optional<std::uint64_t>{}\
    \ : std::optional<std::uint64_t>{0};\n    if (s % v)\n        return std::nullopt;\n\
    \    U t = s / v;\n    if (a < b)\n        std::swap(a, b);\n    if (U(p[0]) <\
    \ t * b)\n        return std::nullopt;\n    U extra = U(p[0]) - t * b;\n    if\
    \ (a == b) {\n        if (extra)\n            return std::nullopt;\n    } else\
    \ if (extra % (a - b) || extra / (a - b) > t)\n        return std::nullopt;\n\
    \    return t;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SquaredPileReduction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SquaredPileReduction.hpp.html\n\
    #line 9 \"daily/algorithm/SquaredPileReduction.hpp\"\n\nnamespace eez::daily {\n\
    namespace minimum_squared_piles_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_squared_piles_detail\ninline std::uint64_t minimum_squared_piles(std::span<const\
    \ std::uint32_t> a, std::uint64_t budget) {\n    using namespace minimum_squared_piles_detail;\n\
    \n    check(a.size());\n    if (a.empty())\n        return 0;\n    U hi = *std::max_element(a.begin(),\
    \ a.end()), lo = 0;\n    auto cost = [&](U h) {\n        U s = 0;\n        for\
    \ (U x : a)\n            if (x > h)\n                s += x - h;\n        return\
    \ s;\n    };\n    if (cost(0) <= budget)\n        return 0;\n    while (lo + 1\
    \ < hi) {\n        U m = (lo + hi) / 2;\n        if (cost(m) <= budget)\n    \
    \        hi = m;\n        else\n            lo = m;\n    }\n    U spare = budget\
    \ - cost(hi), ans = 0;\n    for (U x : a) {\n        U y = std::min(x, hi);\n\
    \        if (y == hi && spare) {\n            --spare;\n            --y;\n   \
    \     }\n        U v = y * y;\n        if (v > std::numeric_limits<U>::max() -\
    \ ans)\n            throw std::overflow_error(\"square sum overflow\");\n    \
    \    ans += v;\n    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/PortionCutting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PortionCutting.hpp.html\n\
    #line 9 \"daily/algorithm/PortionCutting.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ maximum_equal_portion_detail {\nusing U = std::uint64_t;\ninline void check(std::size_t\
    \ n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n        throw\
    \ std::length_error(\"label or item count exceeds UINT32_MAX\");\n}\n} // namespace\
    \ maximum_equal_portion_detail\ninline std::uint64_t maximum_equal_portion(std::span<const\
    \ std::uint32_t> a, std::uint64_t k) {\n    using namespace maximum_equal_portion_detail;\n\
    \n    check(a.size());\n    if (!k)\n        throw std::invalid_argument(\"positive\
    \ group count required\");\n    if (a.empty())\n        return 0;\n    U lo =\
    \ 0, hi = U(*std::max_element(a.begin(), a.end())) + 1;\n    while (lo + 1 < hi)\
    \ {\n        U m = (lo + hi) / 2, s = 0;\n        for (auto x : a)\n         \
    \   s += x / m;\n        if (s >= k)\n            lo = m;\n        else\n    \
    \        hi = m;\n    }\n    return lo;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/BudgetedClassErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedClassErasure.hpp.html\n\
    #line 11 \"daily/algorithm/BudgetedClassErasure.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace fewest_remaining_classes_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace fewest_remaining_classes_detail\ninline std::uint64_t fewest_remaining_classes(std::span<const\
    \ std::uint32_t> a,\n                                              std::uint64_t\
    \ budget) {\n    using namespace fewest_remaining_classes_detail;\n\n    check(a.size());\n\
    \    std::map<std::uint32_t, std::size_t> f;\n    for (auto x : a)\n        ++f[x];\n\
    \    U left = f.size();\n    std::vector<std::size_t> sizes;\n    for (auto [x,\
    \ c] : f) {\n        (void)x;\n        sizes.push_back(c);\n    }\n    std::sort(sizes.begin(),\
    \ sizes.end());\n    for (U c : sizes) {\n        if (budget < c)\n          \
    \  break;\n        budget -= c;\n        --left;\n    }\n    return left;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/BudgetedOrderStatistic.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedOrderStatistic.hpp.html\n\
    #line 11 \"daily/algorithm/BudgetedOrderStatistic.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace maximum_incremented_rank_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_incremented_rank_detail\ninline std::optional<std::uint64_t>\n\
    maximum_incremented_rank(std::span<const std::uint32_t> p, std::size_t rank, std::uint32_t\
    \ budget) {\n    using namespace maximum_incremented_rank_detail;\n\n    check(p.size());\n\
    \    if (rank >= p.size())\n        return std::nullopt;\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U h = a[rank],\
    \ left = budget;\n    for (std::size_t j = rank + 1; j < a.size(); ++j) {\n  \
    \      U c = j - rank, g = a[j] - h;\n        if (g > left / c)\n            return\
    \ h + left / c;\n        left -= c * g;\n        h = a[j];\n    }\n    return\
    \ h + left / (a.size() - rank);\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DiceSumEdits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSumEdits.hpp.html\n\
    #line 11 \"daily/algorithm/DiceSumEdits.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ minimum_dice_sum_edits_detail {\nusing U = std::uint64_t;\ninline void check(std::size_t\
    \ n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n        throw\
    \ std::length_error(\"label or item count exceeds UINT32_MAX\");\n}\n} // namespace\
    \ minimum_dice_sum_edits_detail\ninline std::optional<std::uint64_t> minimum_dice_sum_edits(std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \   std::span<const std::uint32_t> q,\n                                      \
    \                     std::uint32_t faces) {\n    using namespace minimum_dice_sum_edits_detail;\n\
    \n    check(p.size());\n    check(q.size());\n    if (!faces)\n        return\
    \ std::nullopt;\n    U a = 0, b = 0;\n    for (auto x : p) {\n        if (!x ||\
    \ x > faces)\n            return std::nullopt;\n        a += x;\n    }\n    for\
    \ (auto x : q) {\n        if (!x || x > faces)\n            return std::nullopt;\n\
    \        b += x;\n    }\n    if (a > b) {\n        std::swap(p, q);\n        std::swap(a,\
    \ b);\n    }\n    if (a == b)\n        return 0;\n    std::vector<std::uint32_t>\
    \ gains;\n    for (auto x : p)\n        gains.push_back(faces - x);\n    for (auto\
    \ x : q)\n        gains.push_back(x - 1);\n    std::sort(gains.rbegin(), gains.rend());\n\
    \    U need = b - a, n = 0;\n    for (U x : gains) {\n        ++n;\n        if\
    \ (x >= need)\n            return n;\n        need -= x;\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FairSingleExchange.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FairSingleExchange.hpp.html\n\
    #line 10 \"daily/algorithm/FairSingleExchange.hpp\"\n\nnamespace eez::daily {\n\
    namespace fair_sum_exchange_count_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace fair_sum_exchange_count_detail\ninline std::uint64_t fair_sum_exchange_count(std::span<const\
    \ std::uint32_t> p,\n                                             std::span<const\
    \ std::uint32_t> q) {\n    using namespace fair_sum_exchange_count_detail;\n\n\
    \    check(p.size());\n    check(q.size());\n    U a = 0, b = 0;\n    for (auto\
    \ x : p)\n        a += x;\n    for (auto x : q)\n        b += x;\n    if (a <\
    \ b) {\n        std::swap(a, b);\n        std::swap(p, q);\n    }\n    U d = a\
    \ - b;\n    if (d % 2)\n        return 0;\n    d /= 2;\n    std::map<U, U> f;\n\
    \    for (U y : q)\n        ++f[y];\n    U answer = 0;\n    for (U x : p)\n  \
    \      if (x >= d) {\n            auto it = f.find(x - d);\n            if (it\
    \ != f.end())\n                answer += it->second;\n        }\n    return answer;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumLengthStreakPacking.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumLengthStreakPacking.hpp.html\n\
    #line 10 \"daily/algorithm/MinimumLengthStreakPacking.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace long_streak_decomposition_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace long_streak_decomposition_detail\ninline bool long_streak_decomposition(std::span<const\
    \ std::uint32_t> a, std::uint32_t k) {\n    using namespace long_streak_decomposition_detail;\n\
    \n    check(a.size());\n    if (!k)\n        return false;\n    std::map<U, U>\
    \ f, end;\n    for (U x : a)\n        ++f[x];\n    while (!f.empty()) {\n    \
    \    U x = f.begin()->first;\n        if (x && end[x - 1]) {\n            --end[x\
    \ - 1];\n            ++end[x];\n            if (!--f.begin()->second)\n      \
    \          f.erase(f.begin());\n            continue;\n        }\n        for\
    \ (U j = 0; j < k; ++j) {\n            auto it = f.find(x + j);\n            if\
    \ (it == f.end())\n                return false;\n            if (!--it->second)\n\
    \                f.erase(it);\n        }\n        ++end[x + k - 1];\n    }\n \
    \   return true;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MonochromeOrderFulfillment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeOrderFulfillment.hpp.html\n\
    #line 10 \"daily/algorithm/MonochromeOrderFulfillment.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace monochrome_orders_possible_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace monochrome_orders_possible_detail\ninline bool monochrome_orders_possible(std::span<const\
    \ std::uint32_t> stock,\n                                       std::span<const\
    \ std::uint32_t> orders) {\n    using namespace monochrome_orders_possible_detail;\n\
    \n    check(stock.size());\n    check(orders.size());\n    std::vector<std::uint32_t>\
    \ q;\n    for (auto x : orders)\n        if (x)\n            q.push_back(x);\n\
    \    if (q.size() > 16)\n        throw std::length_error(\"at most 16 positive\
    \ orders\");\n    if (q.empty())\n        return true;\n    std::vector<std::uint32_t>\
    \ a(stock.begin(), stock.end());\n    std::sort(a.rbegin(), a.rend());\n    if\
    \ (a.size() > q.size())\n        a.resize(q.size());\n    unsigned full = (1u\
    \ << q.size()) - 1;\n    std::vector<U> need(full + 1);\n    for (unsigned m =\
    \ 0; m <= full; ++m)\n        for (unsigned j = 0; j < q.size(); ++j)\n      \
    \      if (m >> j & 1)\n                need[m] += q[j];\n    std::vector<unsigned\
    \ char> ok(full + 1);\n    ok[0] = 1;\n    for (U x : a) {\n        for (unsigned\
    \ m = full; m; --m) {\n            if (ok[m])\n                continue;\n   \
    \         for (unsigned t = m; t; t = (t - 1) & m)\n                if (need[t]\
    \ <= x && ok[m ^ t]) {\n                    ok[m] = 1;\n                    break;\n\
    \                }\n        }\n        if (ok[full])\n            return true;\n\
    \    }\n    return false;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LastStoneDiscrepancy.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastStoneDiscrepancy.hpp.html\n\
    #line 10 \"daily/algorithm/LastStoneDiscrepancy.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace minimum_last_stone_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_last_stone_detail\ninline std::uint64_t minimum_last_stone(std::span<const\
    \ std::uint32_t> p,\n                                        std::size_t half_sum_limit\
    \ = 2000000) {\n    using namespace minimum_last_stone_detail;\n\n    check(p.size());\n\
    \    U s = 0;\n    for (U x : p)\n        s += x;\n    U half = s / 2;\n    if\
    \ (half > half_sum_limit || half >= std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"subset sum table limit\");\n    std::vector<unsigned\
    \ char> have(static_cast<std::size_t>(half) + 1);\n    have[0] = 1;\n    for (U\
    \ x : p)\n        if (x && x <= half)\n            for (U j = half + 1; j-- >\
    \ x;)\n                if (have[j - x])\n                    have[j] = 1;\n  \
    \  while (!have[half])\n        --half;\n    return s - 2 * half;\n}\n} // namespace\
    \ eez::daily\n#line 16 \"tests/sequence_operations_multiset_03.cpp\"\n#include\
    \ <bit>\n#include <cstdlib>\n#include <iostream>\n#line 20 \"tests/sequence_operations_multiset_03.cpp\"\
    \n#include <queue>\n#include <set>\n#line 23 \"tests/sequence_operations_multiset_03.cpp\"\
    \n#include <string>\nusing A = std::vector<std::uint32_t>;\nusing U = std::uint64_t;\n\
    using O = std::optional<U>;\nusing namespace eez::daily;\nstatic unsigned long\
    \ long checks = 0;\nstatic void ck(bool b) {\n    ++checks;\n    if (!b)\n   \
    \     throw std::runtime_error(\"batch3 mismatch \" + std::to_string(checks));\n\
    }\ntemplate <class F> static void words(unsigned n, unsigned top, F f, bool sorted\
    \ = true) {\n    A a;\n    auto rec = [&](auto &&self) -> void {\n        if (a.size()\
    \ == n) {\n            f(a);\n            return;\n        }\n        for (unsigned\
    \ j = sorted && !a.empty() ? a.back() : 0; j <= top; ++j) {\n            a.push_back(j);\n\
    \            self(self);\n            a.pop_back();\n        }\n    };\n    rec(rec);\n\
    }\ntemplate <class F, class G> static unsigned first(A a, F next, G is_goal) {\n\
    \    std::map<A, unsigned> d;\n    d[a] = 0;\n    std::queue<A> q;\n    q.push(a);\n\
    \    while (!q.empty()) {\n        auto s = q.front();\n        q.pop();\n   \
    \     auto depth = d.at(s);\n        if (is_goal(s))\n            return depth;\n\
    \        next(s, [&](A y) {\n            std::sort(y.begin(), y.end());\n    \
    \        if (d.emplace(y, depth + 1).second)\n                q.push(y);\n   \
    \     });\n    }\n    return 1000;\n}\nstatic unsigned clone_oracle(unsigned f,\
    \ unsigned n) {\n    if (!n)\n        return 0;\n    return first(\n        A{f},\n\
    \        [&](const A &s, auto push) {\n            for (unsigned i = 0; i < s.size();\
    \ ++i) {\n                if (s.size() <= n) {\n                    auto b = s;\n\
    \                    b.push_back(s[i]);\n                    push(b);\n      \
    \          }\n                for (unsigned j = 0; j < s.size(); ++j)\n      \
    \              if (i != j && s[i] && s[j] < n) {\n                        auto\
    \ b = s;\n                        --b[i];\n                        ++b[j];\n \
    \                       push(b);\n                    }\n            }\n     \
    \   },\n        [&](const A &s) { return s.back() == n; });\n}\nstatic void elementary()\
    \ {\n    std::map<std::pair<unsigned, unsigned>, unsigned> clones;\n    for (unsigned\
    \ n = 0; n <= 5; ++n)\n        words(n, 4, [&](const A &a) {\n            A coins(25,\
    \ 1000);\n            coins[0] = 0;\n            for (unsigned j = 1; j < coins.size();\
    \ ++j)\n                for (unsigned v : {1u, 2u, 5u})\n                    if\
    \ (v <= j)\n                        coins[j] = std::min(coins[j], 1 + coins[j\
    \ - v]);\n            unsigned best = 1000;\n            for (int goal = -16;\
    \ goal <= int(a.empty() ? 0 : a.front()); ++goal) {\n                unsigned\
    \ cost = 0;\n                for (auto x : a)\n                    cost += coins[unsigned(int(x)\
    \ - goal)];\n                best = std::min(best, cost);\n            }\n   \
    \         ck(equalize_with_125_decrements(a) == best);\n            unsigned cmin\
    \ = 1000;\n            for (unsigned x : a) {\n                auto f = unsigned(std::count(a.begin(),\
    \ a.end(), x));\n                auto t = std::pair{n, f};\n                if\
    \ (!clones.contains(t))\n                    clones[t] = clone_oracle(f, n);\n\
    \                cmin = std::min(cmin, clones[t]);\n            }\n          \
    \  ck(clone_and_swap_equalization(a) == (n ? cmin : 0));\n            if (a.empty()\
    \ || a.front()) {\n                std::set<A> seen{a};\n                std::queue<A>\
    \ q;\n                q.push(a);\n                unsigned dev = 1000;\n     \
    \           while (!q.empty()) {\n                    auto s = q.front();\n  \
    \                  q.pop();\n                    dev = std::min(dev, s.empty()\
    \ ? 0 : s.back() - s.front());\n                    for (unsigned j = 0; j < n;\
    \ ++j) {\n                        auto y = s;\n                        y[j] =\
    \ y[j] % 2 ? 2 * y[j] : y[j] / 2;\n                        std::sort(y.begin(),\
    \ y.end());\n                        if (seen.insert(y).second)\n            \
    \                q.push(y);\n                    }\n                }\n      \
    \          ck(minimum_parity_deviation(a) == dev);\n            }\n          \
    \  for (unsigned base = 0; base < 3; ++base)\n                for (unsigned extra\
    \ = 0; extra < 4; ++extra) {\n                    auto t = first(\n          \
    \              a,\n                        [&](const A &s, auto push) {\n    \
    \                        for (unsigned j = 0; j < n; ++j) {\n                \
    \                auto y = s;\n                                for (unsigned i\
    \ = 0; i < n; ++i) {\n                                    unsigned dam = base\
    \ + (i == j ? extra : 0);\n                                    y[i] = y[i] > dam\
    \ ? y[i] - dam : 0;\n                                }\n                     \
    \           push(y);\n                            }\n                        },\n\
    \                        [](const A &s) { return s.empty() || !s.back(); });\n\
    \                    ck(minimum_splash_damage_rounds(a, base, extra) == (t ==\
    \ 1000 ? O{} : O(t)));\n                }\n            for (unsigned budget =\
    \ 0; budget <= 6; ++budget) {\n                unsigned cheapest = 1000, rank_unused\
    \ = 0;\n                std::vector<std::uint32_t> ranks(n);\n               \
    \ auto reductions = [&](auto &&self, unsigned i, unsigned rem,\n             \
    \                         unsigned sofar) -> void {\n                    if (i\
    \ == n) {\n                        cheapest = std::min(cheapest, sofar);\n   \
    \                     return;\n                    }\n                    for\
    \ (unsigned d = 0; d <= std::min(a[i], rem); ++d) {\n                        unsigned\
    \ v = a[i] - d;\n                        self(self, i + 1, rem - d, sofar + v\
    \ * v);\n                    }\n                };\n                reductions(reductions,\
    \ 0, budget, 0);\n                ck(minimum_squared_piles(a, budget) == cheapest);\n\
    \                A b = a;\n                auto increments = [&](auto &&self,\
    \ unsigned i, unsigned rem) -> void {\n                    if (i == n) {\n   \
    \                     auto tmp = b;\n                        std::sort(tmp.begin(),\
    \ tmp.end());\n                        for (unsigned j = 0; j < n; ++j)\n    \
    \                        ranks[j] = std::max(ranks[j], tmp[j]);\n            \
    \            return;\n                    }\n                    for (unsigned\
    \ d = 0; d <= rem; ++d) {\n                        b[i] = a[i] + d;\n        \
    \                self(self, i + 1, rem - d);\n                    }\n        \
    \        };\n                increments(increments, 0, budget);\n            \
    \    for (unsigned i = 0; i < n; ++i)\n                    ck(maximum_incremented_rank(a,\
    \ i, budget) == ranks[i]);\n                (void)rank_unused;\n             \
    \   unsigned low = n;\n                for (unsigned mask = 0; mask < (1u << n);\
    \ ++mask)\n                    if (unsigned(std::popcount(mask)) <= budget) {\n\
    \                        std::set<unsigned> left;\n                        for\
    \ (unsigned i = 0; i < n; ++i)\n                            if (!(mask >> i &\
    \ 1))\n                                left.insert(a[i]);\n                  \
    \      low = std::min<unsigned>(low, left.size());\n                    }\n  \
    \              ck(fewest_remaining_classes(a, budget) == low);\n            }\n\
    \        });\n    for (unsigned u = 0; u <= 4; ++u)\n        for (unsigned v =\
    \ 0; v <= 4; ++v)\n            for (unsigned a = 0; a <= 12; ++a)\n          \
    \      for (unsigned b = 0; b <= 12; ++b) {\n                    O ans;\n    \
    \                for (unsigned x = 0; x <= 24; ++x)\n                        for\
    \ (unsigned y = 0; y <= 24; ++y)\n                            if (x * u + y *\
    \ v == a && y * u + x * v == b) {\n                                unsigned k\
    \ = x + y;\n                                if (!ans || k < *ans)\n          \
    \                          ans = k;\n                            }\n         \
    \           ck(two_pile_payments(A{a, b}, u, v) == ans);\n                }\n\
    }\nstatic void donate() {\n    for (unsigned n = 0; n <= 3; ++n)\n        words(n,\
    \ 5, [&](const A &a) {\n            for (unsigned k = 1; k <= 8; ++k) {\n    \
    \            unsigned best = 0;\n                for (unsigned size = 1; size\
    \ <= 5; ++size) {\n                    // Choose how many portions to take from\
    \ each bag using repeated legal cuts.\n                    auto can = [&](auto\
    \ &&self, unsigned i, unsigned left) -> bool {\n                        if (!left)\n\
    \                            return true;\n                        if (i == n)\n\
    \                            return false;\n                        for (unsigned\
    \ cut = 0; cut <= a[i] && cut / size <= left; cut += size)\n                 \
    \           if (self(self, i + 1, left - cut / size))\n                      \
    \          return true;\n                        return false;\n             \
    \       };\n                    if (can(can, 0, k))\n                        best\
    \ = size;\n                }\n                ck(maximum_equal_portion(a, k) ==\
    \ best);\n            }\n        });\n    for (unsigned n = 0; n <= 3; ++n)\n\
    \        for (unsigned m = 0; m <= 3; ++m)\n            words(n, 2, [&](A a) {\n\
    \                for (auto &x : a)\n                    ++x;\n               \
    \ words(m, 2, [&](A b) {\n                    for (auto &x : b)\n            \
    \            ++x;\n                    A sa(14, 100), sb(14, 100);\n         \
    \           auto sums = [&](const A &d, A &res) {\n                        auto\
    \ set = [&](auto &&self, unsigned i, unsigned s,\n                           \
    \            unsigned moves) -> void {\n                            if (i == d.size())\
    \ {\n                                res[s] = std::min(res[s], moves);\n     \
    \                           return;\n                            }\n         \
    \                   for (unsigned v = 1; v <= 3; ++v)\n                      \
    \          self(self, i + 1, s + v, moves + (v != d[i]));\n                  \
    \      };\n                        set(set, 0, 0, 0);\n                    };\n\
    \                    sums(a, sa);\n                    sums(b, sb);\n        \
    \            unsigned cost = 1000;\n                    for (unsigned i = 0; i\
    \ < sa.size(); ++i)\n                        if (sa[i] < 100 && sb[i] < 100)\n\
    \                            cost = std::min(cost, sa[i] + sb[i]);\n         \
    \           ck(minimum_dice_sum_edits(a, b, 3) == (cost == 1000 ? O{} : O(cost)));\n\
    \                    unsigned count = 0;\n                    for (unsigned i\
    \ = 0; i < n; ++i)\n                        for (unsigned j = 0; j < m; ++j) {\n\
    \                            auto x = a, y = b;\n                            std::swap(x[i],\
    \ y[j]);\n                            unsigned p = 0, q = 0;\n               \
    \             for (auto t : x)\n                                p += t;\n    \
    \                        for (auto t : y)\n                                q +=\
    \ t;\n                            count += (p == q);\n                       \
    \ }\n                    ck(fair_sum_exchange_count(a, b) == count);\n       \
    \         });\n            });\n}\nstatic void partitions() {\n    for (unsigned\
    \ n = 0; n <= 8; ++n)\n        words(n, 4, [&](const A &a) {\n            for\
    \ (unsigned k = 1; k <= 5; ++k) {\n                std::vector<unsigned char>\
    \ valid(1u << n);\n                valid[0] = 1;\n                for (unsigned\
    \ m = 1; m < valid.size(); ++m)\n                    if (unsigned(std::popcount(m))\
    \ >= k) {\n                        unsigned last = 1000;\n                   \
    \     bool ok = true;\n                        for (unsigned j = 0; j < n; ++j)\n\
    \                            if (m >> j & 1) {\n                             \
    \   if (last != 1000 && last + 1 != a[j])\n                                  \
    \  ok = false;\n                                last = a[j];\n               \
    \             }\n                        if (ok)\n                           \
    \ for (unsigned t = 0; t < valid.size(); ++t)\n                              \
    \  if (!(t & m) && valid[t])\n                                    valid[t | m]\
    \ = 1;\n                    }\n                ck(long_streak_decomposition(a,\
    \ k) == bool(valid.back()));\n            }\n            std::map<A, unsigned>\
    \ memo;\n            auto crash = [&](auto &&self, const A &s) -> unsigned {\n\
    \                if (s.size() < 2)\n                    return s.empty() ? 0 :\
    \ s[0];\n                if (memo.contains(s))\n                    return memo[s];\n\
    \                unsigned best = 100;\n                for (unsigned i = 0; i\
    \ < s.size(); ++i)\n                    for (unsigned j = i + 1; j < s.size();\
    \ ++j) {\n                        A b;\n                        for (unsigned\
    \ h = 0; h < s.size(); ++h)\n                            if (h != i && h != j)\n\
    \                                b.push_back(s[h]);\n                        if\
    \ (s[i] != s[j])\n                            b.push_back(s[j] - s[i]);\n    \
    \                    std::sort(b.begin(), b.end());\n                        best\
    \ = std::min(best, self(self, b));\n                    }\n                return\
    \ memo[s] = best;\n            };\n            ck(minimum_last_stone(a) == crash(crash,\
    \ a));\n        });\n    for (unsigned n = 0; n <= 4; ++n)\n        for (unsigned\
    \ m = 0; m <= 4; ++m)\n            words(n, 4, [&](A a) {\n                words(m,\
    \ 4, [&](const A &b) {\n                    auto assign = [&](auto &&self, unsigned\
    \ i) -> bool {\n                        if (i == b.size())\n                 \
    \           return true;\n                        if (!b[i])\n               \
    \             return self(self, i + 1);\n                        for (auto &c\
    \ : a)\n                            if (c >= b[i]) {\n                       \
    \         c -= b[i];\n                                bool ok = self(self, i +\
    \ 1);\n                                c += b[i];\n                          \
    \      if (ok)\n                                    return true;\n           \
    \                 }\n                        return false;\n                 \
    \   };\n                    ck(monochrome_orders_possible(a, b) == assign(assign,\
    \ 0));\n                });\n            });\n}\nint main() {\n    elementary();\n\
    \    donate();\n    partitions();\n    constexpr auto M = std::numeric_limits<std::uint32_t>::max();\n\
    \    ck(minimum_splash_damage_rounds(A{M, M}, M, M) == 1);\n    ck(two_pile_payments(A{M,\
    \ M}, M, M) == 1);\n    ck(maximum_incremented_rank(A{M}, 0, M) == 2 * U(M));\n\
    \    ck(!minimum_dice_sum_edits(A{4}, A{}, 3));\n    ck(fair_sum_exchange_count(A(3000,\
    \ M), A(3000, M)) == 9000000);\n    ck(!maximum_incremented_rank(A{}, 0, 3));\n\
    \    ck(minimum_squared_piles(A{M, M}, U(M) * 2) == 0);\n    bool over = false;\n\
    \    try {\n        (void)minimum_squared_piles(A{M, M}, 0);\n    } catch (const\
    \ std::overflow_error &) {\n        over = true;\n    }\n    ck(over);\n    bool\
    \ limit = false;\n    try {\n        (void)minimum_last_stone(A{M}, 100);\n  \
    \  } catch (const std::length_error &) {\n        limit = true;\n    }\n    ck(limit);\n\
    \    limit = false;\n    try {\n        (void)monochrome_orders_possible(A{1000},\
    \ A(17, 1));\n    } catch (const std::length_error &) {\n        limit = true;\n\
    \    }\n    ck(limit);\n    std::cout << checks << \" batch-three comparisons\
    \ and boundaries passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/CouponDecrementEqualization.hpp\"\n#include \"\
    daily/algorithm/ArrayCloneEqualization.hpp\"\n#include \"daily/algorithm/SplashDamageRounds.hpp\"\
    \n#include \"daily/algorithm/ParityDeviationReduction.hpp\"\n#include \"daily/algorithm/TwoPilePayment.hpp\"\
    \n#include \"daily/algorithm/SquaredPileReduction.hpp\"\n#include \"daily/algorithm/PortionCutting.hpp\"\
    \n#include \"daily/algorithm/BudgetedClassErasure.hpp\"\n#include \"daily/algorithm/BudgetedOrderStatistic.hpp\"\
    \n#include \"daily/algorithm/DiceSumEdits.hpp\"\n#include \"daily/algorithm/FairSingleExchange.hpp\"\
    \n#include \"daily/algorithm/MinimumLengthStreakPacking.hpp\"\n#include \"daily/algorithm/MonochromeOrderFulfillment.hpp\"\
    \n#include \"daily/algorithm/LastStoneDiscrepancy.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstdlib>\n#include <iostream>\n#include <map>\n#include\
    \ <queue>\n#include <set>\n#include <stdexcept>\n#include <string>\nusing A =\
    \ std::vector<std::uint32_t>;\nusing U = std::uint64_t;\nusing O = std::optional<U>;\n\
    using namespace eez::daily;\nstatic unsigned long long checks = 0;\nstatic void\
    \ ck(bool b) {\n    ++checks;\n    if (!b)\n        throw std::runtime_error(\"\
    batch3 mismatch \" + std::to_string(checks));\n}\ntemplate <class F> static void\
    \ words(unsigned n, unsigned top, F f, bool sorted = true) {\n    A a;\n    auto\
    \ rec = [&](auto &&self) -> void {\n        if (a.size() == n) {\n           \
    \ f(a);\n            return;\n        }\n        for (unsigned j = sorted && !a.empty()\
    \ ? a.back() : 0; j <= top; ++j) {\n            a.push_back(j);\n            self(self);\n\
    \            a.pop_back();\n        }\n    };\n    rec(rec);\n}\ntemplate <class\
    \ F, class G> static unsigned first(A a, F next, G is_goal) {\n    std::map<A,\
    \ unsigned> d;\n    d[a] = 0;\n    std::queue<A> q;\n    q.push(a);\n    while\
    \ (!q.empty()) {\n        auto s = q.front();\n        q.pop();\n        auto\
    \ depth = d.at(s);\n        if (is_goal(s))\n            return depth;\n     \
    \   next(s, [&](A y) {\n            std::sort(y.begin(), y.end());\n         \
    \   if (d.emplace(y, depth + 1).second)\n                q.push(y);\n        });\n\
    \    }\n    return 1000;\n}\nstatic unsigned clone_oracle(unsigned f, unsigned\
    \ n) {\n    if (!n)\n        return 0;\n    return first(\n        A{f},\n   \
    \     [&](const A &s, auto push) {\n            for (unsigned i = 0; i < s.size();\
    \ ++i) {\n                if (s.size() <= n) {\n                    auto b = s;\n\
    \                    b.push_back(s[i]);\n                    push(b);\n      \
    \          }\n                for (unsigned j = 0; j < s.size(); ++j)\n      \
    \              if (i != j && s[i] && s[j] < n) {\n                        auto\
    \ b = s;\n                        --b[i];\n                        ++b[j];\n \
    \                       push(b);\n                    }\n            }\n     \
    \   },\n        [&](const A &s) { return s.back() == n; });\n}\nstatic void elementary()\
    \ {\n    std::map<std::pair<unsigned, unsigned>, unsigned> clones;\n    for (unsigned\
    \ n = 0; n <= 5; ++n)\n        words(n, 4, [&](const A &a) {\n            A coins(25,\
    \ 1000);\n            coins[0] = 0;\n            for (unsigned j = 1; j < coins.size();\
    \ ++j)\n                for (unsigned v : {1u, 2u, 5u})\n                    if\
    \ (v <= j)\n                        coins[j] = std::min(coins[j], 1 + coins[j\
    \ - v]);\n            unsigned best = 1000;\n            for (int goal = -16;\
    \ goal <= int(a.empty() ? 0 : a.front()); ++goal) {\n                unsigned\
    \ cost = 0;\n                for (auto x : a)\n                    cost += coins[unsigned(int(x)\
    \ - goal)];\n                best = std::min(best, cost);\n            }\n   \
    \         ck(equalize_with_125_decrements(a) == best);\n            unsigned cmin\
    \ = 1000;\n            for (unsigned x : a) {\n                auto f = unsigned(std::count(a.begin(),\
    \ a.end(), x));\n                auto t = std::pair{n, f};\n                if\
    \ (!clones.contains(t))\n                    clones[t] = clone_oracle(f, n);\n\
    \                cmin = std::min(cmin, clones[t]);\n            }\n          \
    \  ck(clone_and_swap_equalization(a) == (n ? cmin : 0));\n            if (a.empty()\
    \ || a.front()) {\n                std::set<A> seen{a};\n                std::queue<A>\
    \ q;\n                q.push(a);\n                unsigned dev = 1000;\n     \
    \           while (!q.empty()) {\n                    auto s = q.front();\n  \
    \                  q.pop();\n                    dev = std::min(dev, s.empty()\
    \ ? 0 : s.back() - s.front());\n                    for (unsigned j = 0; j < n;\
    \ ++j) {\n                        auto y = s;\n                        y[j] =\
    \ y[j] % 2 ? 2 * y[j] : y[j] / 2;\n                        std::sort(y.begin(),\
    \ y.end());\n                        if (seen.insert(y).second)\n            \
    \                q.push(y);\n                    }\n                }\n      \
    \          ck(minimum_parity_deviation(a) == dev);\n            }\n          \
    \  for (unsigned base = 0; base < 3; ++base)\n                for (unsigned extra\
    \ = 0; extra < 4; ++extra) {\n                    auto t = first(\n          \
    \              a,\n                        [&](const A &s, auto push) {\n    \
    \                        for (unsigned j = 0; j < n; ++j) {\n                \
    \                auto y = s;\n                                for (unsigned i\
    \ = 0; i < n; ++i) {\n                                    unsigned dam = base\
    \ + (i == j ? extra : 0);\n                                    y[i] = y[i] > dam\
    \ ? y[i] - dam : 0;\n                                }\n                     \
    \           push(y);\n                            }\n                        },\n\
    \                        [](const A &s) { return s.empty() || !s.back(); });\n\
    \                    ck(minimum_splash_damage_rounds(a, base, extra) == (t ==\
    \ 1000 ? O{} : O(t)));\n                }\n            for (unsigned budget =\
    \ 0; budget <= 6; ++budget) {\n                unsigned cheapest = 1000, rank_unused\
    \ = 0;\n                std::vector<std::uint32_t> ranks(n);\n               \
    \ auto reductions = [&](auto &&self, unsigned i, unsigned rem,\n             \
    \                         unsigned sofar) -> void {\n                    if (i\
    \ == n) {\n                        cheapest = std::min(cheapest, sofar);\n   \
    \                     return;\n                    }\n                    for\
    \ (unsigned d = 0; d <= std::min(a[i], rem); ++d) {\n                        unsigned\
    \ v = a[i] - d;\n                        self(self, i + 1, rem - d, sofar + v\
    \ * v);\n                    }\n                };\n                reductions(reductions,\
    \ 0, budget, 0);\n                ck(minimum_squared_piles(a, budget) == cheapest);\n\
    \                A b = a;\n                auto increments = [&](auto &&self,\
    \ unsigned i, unsigned rem) -> void {\n                    if (i == n) {\n   \
    \                     auto tmp = b;\n                        std::sort(tmp.begin(),\
    \ tmp.end());\n                        for (unsigned j = 0; j < n; ++j)\n    \
    \                        ranks[j] = std::max(ranks[j], tmp[j]);\n            \
    \            return;\n                    }\n                    for (unsigned\
    \ d = 0; d <= rem; ++d) {\n                        b[i] = a[i] + d;\n        \
    \                self(self, i + 1, rem - d);\n                    }\n        \
    \        };\n                increments(increments, 0, budget);\n            \
    \    for (unsigned i = 0; i < n; ++i)\n                    ck(maximum_incremented_rank(a,\
    \ i, budget) == ranks[i]);\n                (void)rank_unused;\n             \
    \   unsigned low = n;\n                for (unsigned mask = 0; mask < (1u << n);\
    \ ++mask)\n                    if (unsigned(std::popcount(mask)) <= budget) {\n\
    \                        std::set<unsigned> left;\n                        for\
    \ (unsigned i = 0; i < n; ++i)\n                            if (!(mask >> i &\
    \ 1))\n                                left.insert(a[i]);\n                  \
    \      low = std::min<unsigned>(low, left.size());\n                    }\n  \
    \              ck(fewest_remaining_classes(a, budget) == low);\n            }\n\
    \        });\n    for (unsigned u = 0; u <= 4; ++u)\n        for (unsigned v =\
    \ 0; v <= 4; ++v)\n            for (unsigned a = 0; a <= 12; ++a)\n          \
    \      for (unsigned b = 0; b <= 12; ++b) {\n                    O ans;\n    \
    \                for (unsigned x = 0; x <= 24; ++x)\n                        for\
    \ (unsigned y = 0; y <= 24; ++y)\n                            if (x * u + y *\
    \ v == a && y * u + x * v == b) {\n                                unsigned k\
    \ = x + y;\n                                if (!ans || k < *ans)\n          \
    \                          ans = k;\n                            }\n         \
    \           ck(two_pile_payments(A{a, b}, u, v) == ans);\n                }\n\
    }\nstatic void donate() {\n    for (unsigned n = 0; n <= 3; ++n)\n        words(n,\
    \ 5, [&](const A &a) {\n            for (unsigned k = 1; k <= 8; ++k) {\n    \
    \            unsigned best = 0;\n                for (unsigned size = 1; size\
    \ <= 5; ++size) {\n                    // Choose how many portions to take from\
    \ each bag using repeated legal cuts.\n                    auto can = [&](auto\
    \ &&self, unsigned i, unsigned left) -> bool {\n                        if (!left)\n\
    \                            return true;\n                        if (i == n)\n\
    \                            return false;\n                        for (unsigned\
    \ cut = 0; cut <= a[i] && cut / size <= left; cut += size)\n                 \
    \           if (self(self, i + 1, left - cut / size))\n                      \
    \          return true;\n                        return false;\n             \
    \       };\n                    if (can(can, 0, k))\n                        best\
    \ = size;\n                }\n                ck(maximum_equal_portion(a, k) ==\
    \ best);\n            }\n        });\n    for (unsigned n = 0; n <= 3; ++n)\n\
    \        for (unsigned m = 0; m <= 3; ++m)\n            words(n, 2, [&](A a) {\n\
    \                for (auto &x : a)\n                    ++x;\n               \
    \ words(m, 2, [&](A b) {\n                    for (auto &x : b)\n            \
    \            ++x;\n                    A sa(14, 100), sb(14, 100);\n         \
    \           auto sums = [&](const A &d, A &res) {\n                        auto\
    \ set = [&](auto &&self, unsigned i, unsigned s,\n                           \
    \            unsigned moves) -> void {\n                            if (i == d.size())\
    \ {\n                                res[s] = std::min(res[s], moves);\n     \
    \                           return;\n                            }\n         \
    \                   for (unsigned v = 1; v <= 3; ++v)\n                      \
    \          self(self, i + 1, s + v, moves + (v != d[i]));\n                  \
    \      };\n                        set(set, 0, 0, 0);\n                    };\n\
    \                    sums(a, sa);\n                    sums(b, sb);\n        \
    \            unsigned cost = 1000;\n                    for (unsigned i = 0; i\
    \ < sa.size(); ++i)\n                        if (sa[i] < 100 && sb[i] < 100)\n\
    \                            cost = std::min(cost, sa[i] + sb[i]);\n         \
    \           ck(minimum_dice_sum_edits(a, b, 3) == (cost == 1000 ? O{} : O(cost)));\n\
    \                    unsigned count = 0;\n                    for (unsigned i\
    \ = 0; i < n; ++i)\n                        for (unsigned j = 0; j < m; ++j) {\n\
    \                            auto x = a, y = b;\n                            std::swap(x[i],\
    \ y[j]);\n                            unsigned p = 0, q = 0;\n               \
    \             for (auto t : x)\n                                p += t;\n    \
    \                        for (auto t : y)\n                                q +=\
    \ t;\n                            count += (p == q);\n                       \
    \ }\n                    ck(fair_sum_exchange_count(a, b) == count);\n       \
    \         });\n            });\n}\nstatic void partitions() {\n    for (unsigned\
    \ n = 0; n <= 8; ++n)\n        words(n, 4, [&](const A &a) {\n            for\
    \ (unsigned k = 1; k <= 5; ++k) {\n                std::vector<unsigned char>\
    \ valid(1u << n);\n                valid[0] = 1;\n                for (unsigned\
    \ m = 1; m < valid.size(); ++m)\n                    if (unsigned(std::popcount(m))\
    \ >= k) {\n                        unsigned last = 1000;\n                   \
    \     bool ok = true;\n                        for (unsigned j = 0; j < n; ++j)\n\
    \                            if (m >> j & 1) {\n                             \
    \   if (last != 1000 && last + 1 != a[j])\n                                  \
    \  ok = false;\n                                last = a[j];\n               \
    \             }\n                        if (ok)\n                           \
    \ for (unsigned t = 0; t < valid.size(); ++t)\n                              \
    \  if (!(t & m) && valid[t])\n                                    valid[t | m]\
    \ = 1;\n                    }\n                ck(long_streak_decomposition(a,\
    \ k) == bool(valid.back()));\n            }\n            std::map<A, unsigned>\
    \ memo;\n            auto crash = [&](auto &&self, const A &s) -> unsigned {\n\
    \                if (s.size() < 2)\n                    return s.empty() ? 0 :\
    \ s[0];\n                if (memo.contains(s))\n                    return memo[s];\n\
    \                unsigned best = 100;\n                for (unsigned i = 0; i\
    \ < s.size(); ++i)\n                    for (unsigned j = i + 1; j < s.size();\
    \ ++j) {\n                        A b;\n                        for (unsigned\
    \ h = 0; h < s.size(); ++h)\n                            if (h != i && h != j)\n\
    \                                b.push_back(s[h]);\n                        if\
    \ (s[i] != s[j])\n                            b.push_back(s[j] - s[i]);\n    \
    \                    std::sort(b.begin(), b.end());\n                        best\
    \ = std::min(best, self(self, b));\n                    }\n                return\
    \ memo[s] = best;\n            };\n            ck(minimum_last_stone(a) == crash(crash,\
    \ a));\n        });\n    for (unsigned n = 0; n <= 4; ++n)\n        for (unsigned\
    \ m = 0; m <= 4; ++m)\n            words(n, 4, [&](A a) {\n                words(m,\
    \ 4, [&](const A &b) {\n                    auto assign = [&](auto &&self, unsigned\
    \ i) -> bool {\n                        if (i == b.size())\n                 \
    \           return true;\n                        if (!b[i])\n               \
    \             return self(self, i + 1);\n                        for (auto &c\
    \ : a)\n                            if (c >= b[i]) {\n                       \
    \         c -= b[i];\n                                bool ok = self(self, i +\
    \ 1);\n                                c += b[i];\n                          \
    \      if (ok)\n                                    return true;\n           \
    \                 }\n                        return false;\n                 \
    \   };\n                    ck(monochrome_orders_possible(a, b) == assign(assign,\
    \ 0));\n                });\n            });\n}\nint main() {\n    elementary();\n\
    \    donate();\n    partitions();\n    constexpr auto M = std::numeric_limits<std::uint32_t>::max();\n\
    \    ck(minimum_splash_damage_rounds(A{M, M}, M, M) == 1);\n    ck(two_pile_payments(A{M,\
    \ M}, M, M) == 1);\n    ck(maximum_incremented_rank(A{M}, 0, M) == 2 * U(M));\n\
    \    ck(!minimum_dice_sum_edits(A{4}, A{}, 3));\n    ck(fair_sum_exchange_count(A(3000,\
    \ M), A(3000, M)) == 9000000);\n    ck(!maximum_incremented_rank(A{}, 0, 3));\n\
    \    ck(minimum_squared_piles(A{M, M}, U(M) * 2) == 0);\n    bool over = false;\n\
    \    try {\n        (void)minimum_squared_piles(A{M, M}, 0);\n    } catch (const\
    \ std::overflow_error &) {\n        over = true;\n    }\n    ck(over);\n    bool\
    \ limit = false;\n    try {\n        (void)minimum_last_stone(A{M}, 100);\n  \
    \  } catch (const std::length_error &) {\n        limit = true;\n    }\n    ck(limit);\n\
    \    limit = false;\n    try {\n        (void)monochrome_orders_possible(A{1000},\
    \ A(17, 1));\n    } catch (const std::length_error &) {\n        limit = true;\n\
    \    }\n    ck(limit);\n    std::cout << checks << \" batch-three comparisons\
    \ and boundaries passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CouponDecrementEqualization.hpp
  - daily/algorithm/ArrayCloneEqualization.hpp
  - daily/algorithm/SplashDamageRounds.hpp
  - daily/algorithm/ParityDeviationReduction.hpp
  - daily/algorithm/TwoPilePayment.hpp
  - daily/algorithm/SquaredPileReduction.hpp
  - daily/algorithm/PortionCutting.hpp
  - daily/algorithm/BudgetedClassErasure.hpp
  - daily/algorithm/BudgetedOrderStatistic.hpp
  - daily/algorithm/DiceSumEdits.hpp
  - daily/algorithm/FairSingleExchange.hpp
  - daily/algorithm/MinimumLengthStreakPacking.hpp
  - daily/algorithm/MonochromeOrderFulfillment.hpp
  - daily/algorithm/LastStoneDiscrepancy.hpp
  isVerificationFile: false
  path: tests/sequence_operations_multiset_03.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_operations_multiset_03.cpp
layout: document
redirect_from:
- /library/tests/sequence_operations_multiset_03.cpp
- /library/tests/sequence_operations_multiset_03.cpp.html
title: tests/sequence_operations_multiset_03.cpp
---
