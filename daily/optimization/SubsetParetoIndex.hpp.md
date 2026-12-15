---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/subset_pareto_index.cpp
    title: tests/subset_pareto_index.cpp
  - icon: ':warning:'
    path: verify/custom/subset_pareto_index.cpp
    title: verify/custom/subset_pareto_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/SubsetParetoIndex.hpp\"\n// Meet-in-the-middle\
    \ signed knapsack with ordered witness ties.\n\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SubsetParetoIndex\
    \ {\npublic:\n    using Wide = __int128_t;\n    struct Item { std::int64_t weight,\
    \ value; };\n    struct Result { Wide used_weight, value; std::uint64_t mask;\
    \ };\n\n    SubsetParetoIndex(std::span<const Item> items, std::size_t budget)\
    \ {\n        if (items.size() > 64) throw std::invalid_argument(\"SubsetParetoIndex:\
    \ too many items\");\n        if (budget == 0) throw std::length_error(\"SubsetParetoIndex:\
    \ zero frontier budget\");\n        const auto mid = items.size() / 2;\n     \
    \   left_ = build(items.first(mid), 0, budget);\n        right_ = build(items.subspan(mid),\
    \ mid, budget);\n    }\n\n    [[nodiscard]] std::optional<Result> best(Wide capacity)\
    \ const {\n        std::optional<Result> ans;\n        std::size_t j = right_.size();\n\
    \        for (const auto& left : left_) {\n            while (j != 0 && left.used_weight\
    \ + right_[j - 1].used_weight > capacity) --j;\n            if (j == 0) break;\n\
    \            const auto& right = right_[j - 1];\n            const Result next{left.used_weight\
    \ + right.used_weight,\n                              left.value + right.value,\
    \ left.mask | right.mask};\n            if (!ans || preferred(next, *ans)) ans\
    \ = next;\n        }\n        return ans;\n    }\n\nprivate:\n    std::vector<Result>\
    \ left_, right_;\n\n    static bool preferred(const Result& x, const Result& y)\
    \ {\n        return x.value > y.value || (x.value == y.value && x.mask < y.mask);\n\
    \    }\n\n    static std::vector<Result> build(std::span<const Item> items, std::size_t\
    \ offset,\n                                     std::size_t budget) {\n      \
    \  std::vector<Result> old(1);\n        for (const auto item : items) {\n    \
    \        const auto bit = std::uint64_t(1) << offset++;\n            std::vector<Result>\
    \ next;\n            // Each stream contributes at most old.size() entries.\n\
    \            next.reserve(old.size() + std::min(old.size(), budget - old.size()));\n\
    \            std::size_t i = 0, j = 0;\n            while (i < old.size() || j\
    \ < old.size()) {\n                const Wide w = j == old.size() ? 0 : old[j].used_weight\
    \ + item.weight;\n                Result candidate;\n                if (j ==\
    \ old.size() || (i < old.size() && old[i].used_weight < w)) {\n              \
    \      candidate = old[i++];\n                } else {\n                    candidate\
    \ = {w, old[j].value + item.value, old[j].mask | bit};\n                    ++j;\n\
    \                    if (i < old.size() && old[i].used_weight == w) {\n      \
    \                  if (preferred(old[i], candidate)) candidate = old[i];\n   \
    \                     ++i;\n                    }\n                }\n       \
    \         if (next.empty() || preferred(candidate, next.back())) {\n         \
    \           if (next.size() == budget)\n                        throw std::length_error(\"\
    SubsetParetoIndex: frontier budget exceeded\");\n                    next.push_back(candidate);\n\
    \                }\n            }\n            old.swap(next);\n        }\n  \
    \      return old;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once\n// Meet-in-the-middle signed knapsack with ordered witness\
    \ ties.\n\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass SubsetParetoIndex {\npublic:\n    using Wide = __int128_t;\n\
    \    struct Item { std::int64_t weight, value; };\n    struct Result { Wide used_weight,\
    \ value; std::uint64_t mask; };\n\n    SubsetParetoIndex(std::span<const Item>\
    \ items, std::size_t budget) {\n        if (items.size() > 64) throw std::invalid_argument(\"\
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
    \      return old;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/SubsetParetoIndex.hpp
  requiredBy:
  - tests/subset_pareto_index.cpp
  - verify/custom/subset_pareto_index.cpp
  timestamp: '2026-12-16 03:09:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/SubsetParetoIndex.hpp
layout: document
redirect_from:
- /library/daily/optimization/SubsetParetoIndex.hpp
- /library/daily/optimization/SubsetParetoIndex.hpp.html
title: daily/optimization/SubsetParetoIndex.hpp
---
