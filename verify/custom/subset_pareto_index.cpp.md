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
  bundledCode: "#line 1 \"verify/custom/subset_pareto_index.cpp\"\n#include <algorithm>\n\
    #include <iostream>\n#include <string>\n#include <vector>\n#line 2 \"daily/optimization/SubsetParetoIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/SubsetParetoIndex.hpp.html\n\
    // Meet-in-the-middle signed knapsack with ordered witness ties.\n\n#line 6 \"\
    daily/optimization/SubsetParetoIndex.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#line 12 \"daily/optimization/SubsetParetoIndex.hpp\"\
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
    \      return old;\n    }\n};\n\n}  // namespace eez::daily\n#line 6 \"verify/custom/subset_pareto_index.cpp\"\
    \n\nusing Index = eez::daily::SubsetParetoIndex;\n\nstd::string decimal(Index::Wide\
    \ x) {\n    std::string s;\n    const bool negative = x < 0;\n    if (negative)\
    \ x = -x; // A sum of at most 64 signed 64-bit item values.\n    do {\n      \
    \  s += char('0' + x % 10);\n        x /= 10;\n    } while (x);\n    if (negative)\
    \ s += '-';\n    std::reverse(s.begin(), s.end());\n    return s;\n}\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n;\n    std::int64_t capacity;\n    if (!(std::cin >> n >> capacity) || n >\
    \ 40) return 1;\n    std::vector<Index::Item> items(n);\n    for (auto& x : items)\n\
    \        if (!(std::cin >> x.value >> x.weight)) return 1;\n    const auto best\
    \ = Index(items, 1U << 20).best(capacity);\n    std::cout << (best ? decimal(best->value)\
    \ : \"NONE\") << '\\n';\n}\n"
  code: "#include <algorithm>\n#include <iostream>\n#include <string>\n#include <vector>\n\
    #include \"../../daily/optimization/SubsetParetoIndex.hpp\"\n\nusing Index = eez::daily::SubsetParetoIndex;\n\
    \nstd::string decimal(Index::Wide x) {\n    std::string s;\n    const bool negative\
    \ = x < 0;\n    if (negative) x = -x; // A sum of at most 64 signed 64-bit item\
    \ values.\n    do {\n        s += char('0' + x % 10);\n        x /= 10;\n    }\
    \ while (x);\n    if (negative) s += '-';\n    std::reverse(s.begin(), s.end());\n\
    \    return s;\n}\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    std::size_t n;\n    std::int64_t capacity;\n   \
    \ if (!(std::cin >> n >> capacity) || n > 40) return 1;\n    std::vector<Index::Item>\
    \ items(n);\n    for (auto& x : items)\n        if (!(std::cin >> x.value >> x.weight))\
    \ return 1;\n    const auto best = Index(items, 1U << 20).best(capacity);\n  \
    \  std::cout << (best ? decimal(best->value) : \"NONE\") << '\\n';\n}\n"
  dependsOn:
  - daily/optimization/SubsetParetoIndex.hpp
  isVerificationFile: false
  path: verify/custom/subset_pareto_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/subset_pareto_index.cpp
layout: document
redirect_from:
- /library/verify/custom/subset_pareto_index.cpp
- /library/verify/custom/subset_pareto_index.cpp.html
title: verify/custom/subset_pareto_index.cpp
---
