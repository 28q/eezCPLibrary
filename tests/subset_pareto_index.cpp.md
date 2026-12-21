---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/SubsetParetoIndex.hpp
    title: "\u7B26\u53F7\u4ED8\u304D 0/1 \u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/subset_pareto_index.cpp\"\n#include <cassert>\n#include\
    \ <cstdint>\n#include <limits>\n#include <random>\n#include <vector>\n#line 2\
    \ \"daily/optimization/SubsetParetoIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/SubsetParetoIndex.hpp.html\n\
    // Meet-in-the-middle signed knapsack with ordered witness ties.\n\n#include <algorithm>\n\
    #include <cstddef>\n#line 8 \"daily/optimization/SubsetParetoIndex.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#line 12 \"daily/optimization/SubsetParetoIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SubsetParetoIndex {\npublic:\n    using Wide\
    \ = __int128_t;\n    struct Item { std::int64_t weight, value; };\n    struct\
    \ Result { Wide used_weight, value; std::uint64_t mask; };\n\n    SubsetParetoIndex(std::span<const\
    \ Item> items, std::size_t budget) {\n        if (items.size() > 64) throw std::invalid_argument(\"\
    SubsetParetoIndex: too many items\");\n        if (budget == 0) throw std::length_error(\"\
    SubsetParetoIndex: zero frontier budget\");\n        const auto mid = items.size()\
    \ / 2;\n        left_ = build(items.first(mid), 0, budget);\n        right_ =\
    \ build(items.subspan(mid), mid, budget);\n    }\n\n    [[nodiscard]] std::optional<Result>\
    \ best(Wide capacity) const {\n        std::optional<Result> ans;\n        std::size_t\
    \ j = right_.size();\n        for (const auto& left : left_) {\n            while\
    \ (j != 0 && left.used_weight + right_[j - 1].used_weight > capacity) --j;\n \
    \           if (j == 0) break;\n            const auto& right = right_[j - 1];\n\
    \            const Result next{left.used_weight + right.used_weight,\n       \
    \                       left.value + right.value, left.mask | right.mask};\n \
    \           if (!ans || preferred(next, *ans)) ans = next;\n        }\n      \
    \  return ans;\n    }\n\nprivate:\n    std::vector<Result> left_, right_;\n\n\
    \    static bool preferred(const Result& x, const Result& y) {\n        return\
    \ x.value > y.value || (x.value == y.value && x.mask < y.mask);\n    }\n\n   \
    \ static std::vector<Result> build(std::span<const Item> items, std::size_t offset,\n\
    \                                     std::size_t budget) {\n        std::vector<Result>\
    \ old(1);\n        for (const auto item : items) {\n            const auto bit\
    \ = std::uint64_t(1) << offset++;\n            std::vector<Result> next;\n   \
    \         // Each stream contributes at most old.size() entries.\n           \
    \ next.reserve(old.size() + std::min(old.size(), budget - old.size()));\n    \
    \        std::size_t i = 0, j = 0;\n            while (i < old.size() || j < old.size())\
    \ {\n                const Wide w = j == old.size() ? 0 : old[j].used_weight +\
    \ item.weight;\n                Result candidate;\n                if (j == old.size()\
    \ || (i < old.size() && old[i].used_weight < w)) {\n                    candidate\
    \ = old[i++];\n                } else {\n                    candidate = {w, old[j].value\
    \ + item.value, old[j].mask | bit};\n                    ++j;\n              \
    \      if (i < old.size() && old[i].used_weight == w) {\n                    \
    \    if (preferred(old[i], candidate)) candidate = old[i];\n                 \
    \       ++i;\n                    }\n                }\n                if (next.empty()\
    \ || preferred(candidate, next.back())) {\n                    if (next.size()\
    \ == budget)\n                        throw std::length_error(\"SubsetParetoIndex:\
    \ frontier budget exceeded\");\n                    next.push_back(candidate);\n\
    \                }\n            }\n            old.swap(next);\n        }\n  \
    \      return old;\n    }\n};\n\n}  // namespace eez::daily\n#line 7 \"tests/subset_pareto_index.cpp\"\
    \n\nusing I = eez::daily::SubsetParetoIndex;\nusing U = std::uint64_t;\nusing\
    \ W = I::Wide;\n\nvoid compare(const std::vector<I::Item>& items, int half_range)\
    \ {\n    const I idx(items, 8192);\n    std::vector<I::Result> brute;\n    for\
    \ (U mask = 0; mask < (U(1) << items.size()); ++mask) {\n        I::Result sum{0,\
    \ 0, mask};\n        for (std::size_t i = 0; i < items.size(); ++i) {\n      \
    \      if ((mask >> i) & 1) {\n                sum.used_weight += items[i].weight;\n\
    \                sum.value += items[i].value;\n            }\n        }\n    \
    \    brute.push_back(sum);\n    }\n    for (int capacity = -half_range; capacity\
    \ <= half_range; ++capacity) {\n        const I::Result* want = nullptr;\n   \
    \     for (const auto& x : brute)\n            if (x.used_weight <= capacity &&\
    \ (!want || x.value > want->value)) want = &x;\n        const auto got = idx.best(capacity);\n\
    \        assert(bool(got) == bool(want));\n        if (want) {\n            assert(got->mask\
    \ == want->mask);\n            assert(got->used_weight == want->used_weight);\n\
    \            assert(got->value == want->value);\n        }\n    }\n}\n\nint main()\
    \ {\n    std::vector<I::Item> items(4);\n    for (int code = 0; code < 6561; ++code)\
    \ {\n        int z = code;\n        for (auto& item : items) {\n            item\
    \ = {z % 3 - 1, z / 3 % 3 - 1};\n            z /= 9;\n        }\n        compare(items,\
    \ 5);\n    }\n    std::mt19937_64 rng(319);\n    for (int round = 0; round < 1200;\
    \ ++round) {\n        items.resize(rng() % 13);\n        for (auto& item : items)\
    \ item = {int(rng() % 51) - 25, int(rng() % 21) - 10};\n        compare(items,\
    \ 10);\n    }\n\n    constexpr auto low = std::numeric_limits<std::int64_t>::min();\n\
    \    constexpr auto high = std::numeric_limits<std::int64_t>::max();\n    constexpr\
    \ W min_capacity = std::numeric_limits<W>::min();\n    constexpr W max_capacity\
    \ = std::numeric_limits<W>::max();\n    items.assign(64, {low, high});\n    const\
    \ I extremes(items, 1);\n    assert(!extremes.best(min_capacity));\n    const\
    \ auto chosen = extremes.best(W(low) * 64);\n    assert(chosen && chosen->value\
    \ == W(high) * 64 && chosen->mask == U(-1));\n    assert(chosen->used_weight ==\
    \ W(low) * 64);\n    assert(extremes.best(max_capacity)->mask == U(-1));\n   \
    \ items.assign(64, {0, 0});\n    items.back() = {-1, 1};\n    assert(I(items,\
    \ 1).best(-1)->mask == (U(1) << 63));\n    assert(!I(std::span<const I::Item>{},\
    \ 1).best(-1));\n    assert(I(std::span<const I::Item>{}, 1).best(0)->mask ==\
    \ 0);\n\n    items.resize(36);\n    for (std::size_t i = 0; i < items.size();\
    \ ++i)\n        items[i] = {1LL << (i % 18), 1LL << (i % 18)};\n    const I full(items,\
    \ 1U << 18);\n    assert(full.best(100000)->mask == 100000);\n    assert(full.best(1U\
    \ << 18)->value == (1U << 18));\n    try {\n        (void)I(items, (1U << 18)\
    \ - 1);\n        assert(false);\n    } catch (const std::length_error&) {}\n \
    \   try {\n        (void)I(items, 0);\n        assert(false);\n    } catch (const\
    \ std::length_error&) {}\n    items.resize(65);\n    try {\n        (void)I(items,\
    \ 1);\n        assert(false);\n    } catch (const std::invalid_argument&) {}\n\
    }\n"
  code: "#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <vector>\n#include \"../daily/optimization/SubsetParetoIndex.hpp\"\n\n\
    using I = eez::daily::SubsetParetoIndex;\nusing U = std::uint64_t;\nusing W =\
    \ I::Wide;\n\nvoid compare(const std::vector<I::Item>& items, int half_range)\
    \ {\n    const I idx(items, 8192);\n    std::vector<I::Result> brute;\n    for\
    \ (U mask = 0; mask < (U(1) << items.size()); ++mask) {\n        I::Result sum{0,\
    \ 0, mask};\n        for (std::size_t i = 0; i < items.size(); ++i) {\n      \
    \      if ((mask >> i) & 1) {\n                sum.used_weight += items[i].weight;\n\
    \                sum.value += items[i].value;\n            }\n        }\n    \
    \    brute.push_back(sum);\n    }\n    for (int capacity = -half_range; capacity\
    \ <= half_range; ++capacity) {\n        const I::Result* want = nullptr;\n   \
    \     for (const auto& x : brute)\n            if (x.used_weight <= capacity &&\
    \ (!want || x.value > want->value)) want = &x;\n        const auto got = idx.best(capacity);\n\
    \        assert(bool(got) == bool(want));\n        if (want) {\n            assert(got->mask\
    \ == want->mask);\n            assert(got->used_weight == want->used_weight);\n\
    \            assert(got->value == want->value);\n        }\n    }\n}\n\nint main()\
    \ {\n    std::vector<I::Item> items(4);\n    for (int code = 0; code < 6561; ++code)\
    \ {\n        int z = code;\n        for (auto& item : items) {\n            item\
    \ = {z % 3 - 1, z / 3 % 3 - 1};\n            z /= 9;\n        }\n        compare(items,\
    \ 5);\n    }\n    std::mt19937_64 rng(319);\n    for (int round = 0; round < 1200;\
    \ ++round) {\n        items.resize(rng() % 13);\n        for (auto& item : items)\
    \ item = {int(rng() % 51) - 25, int(rng() % 21) - 10};\n        compare(items,\
    \ 10);\n    }\n\n    constexpr auto low = std::numeric_limits<std::int64_t>::min();\n\
    \    constexpr auto high = std::numeric_limits<std::int64_t>::max();\n    constexpr\
    \ W min_capacity = std::numeric_limits<W>::min();\n    constexpr W max_capacity\
    \ = std::numeric_limits<W>::max();\n    items.assign(64, {low, high});\n    const\
    \ I extremes(items, 1);\n    assert(!extremes.best(min_capacity));\n    const\
    \ auto chosen = extremes.best(W(low) * 64);\n    assert(chosen && chosen->value\
    \ == W(high) * 64 && chosen->mask == U(-1));\n    assert(chosen->used_weight ==\
    \ W(low) * 64);\n    assert(extremes.best(max_capacity)->mask == U(-1));\n   \
    \ items.assign(64, {0, 0});\n    items.back() = {-1, 1};\n    assert(I(items,\
    \ 1).best(-1)->mask == (U(1) << 63));\n    assert(!I(std::span<const I::Item>{},\
    \ 1).best(-1));\n    assert(I(std::span<const I::Item>{}, 1).best(0)->mask ==\
    \ 0);\n\n    items.resize(36);\n    for (std::size_t i = 0; i < items.size();\
    \ ++i)\n        items[i] = {1LL << (i % 18), 1LL << (i % 18)};\n    const I full(items,\
    \ 1U << 18);\n    assert(full.best(100000)->mask == 100000);\n    assert(full.best(1U\
    \ << 18)->value == (1U << 18));\n    try {\n        (void)I(items, (1U << 18)\
    \ - 1);\n        assert(false);\n    } catch (const std::length_error&) {}\n \
    \   try {\n        (void)I(items, 0);\n        assert(false);\n    } catch (const\
    \ std::length_error&) {}\n    items.resize(65);\n    try {\n        (void)I(items,\
    \ 1);\n        assert(false);\n    } catch (const std::invalid_argument&) {}\n\
    }\n"
  dependsOn:
  - daily/optimization/SubsetParetoIndex.hpp
  isVerificationFile: false
  path: tests/subset_pareto_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/subset_pareto_index.cpp
layout: document
redirect_from:
- /library/tests/subset_pareto_index.cpp
- /library/tests/subset_pareto_index.cpp.html
title: tests/subset_pareto_index.cpp
---
