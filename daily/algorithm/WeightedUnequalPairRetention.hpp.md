---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedUnequalPairRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedUnequalPairRetention.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedUnequalPairRetention.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedUnequalPairRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct UnequalRetentionPlan\
    \ {\n    std::uint64_t deleted_cost;\n    std::vector<std::size_t> kept;\n};\n\
    // Keep an even subsequence with distinct values inside every consecutive PAIR.\n\
    inline std::optional<UnequalRetentionPlan>\nweighted_unequal_pair_retention(std::span<const\
    \ int> p, std::span<const std::uint32_t> cost) {\n    if (p.size() != cost.size())\n\
    \        return std::nullopt;\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"retention length\");\n    using U = std::uint64_t;\n\
    \    const int n = int(p.size());\n    std::vector<int> keys(p.begin(), p.end());\n\
    \    std::sort(keys.begin(), keys.end());\n    keys.erase(std::unique(keys.begin(),\
    \ keys.end()), keys.end());\n    std::vector<std::pair<U, int>> open(keys.size(),\
    \ {0, -1});\n    std::set<std::pair<U, int>> sorted;\n    U closed = 0, total\
    \ = 0;\n    int last = -1;\n    std::vector<int> parent(n, -1), link(n, -1);\n\
    \    std::vector<std::pair<int, int>> pairs;\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int c = int(std::lower_bound(keys.begin(), keys.end(), p[i])\
    \ - keys.begin());\n        const U old = closed;\n        const int prev = last;\n\
    \        total += cost[i];\n        auto it = sorted.rbegin();\n        if (it\
    \ != sorted.rend() && it->second == c)\n            ++it;\n        if (it != sorted.rend()\
    \ && it->first + cost[i] > closed) {\n            const int a = open[it->second].second;\n\
    \            closed = it->first + cost[i];\n            last = int(pairs.size());\n\
    \            pairs.emplace_back(a, i);\n            parent[last] = link[a];\n\
    \        }\n        const auto [s, j] = open[c];\n        if (j < 0 || old + cost[i]\
    \ > s) {\n            if (j >= 0) {\n                sorted.erase({s, c});\n \
    \           }\n            open[c] = {old + cost[i], i};\n            link[i]\
    \ = prev;\n            sorted.emplace(open[c].first, c);\n        }\n    }\n \
    \   std::vector<std::size_t> kept;\n    for (int j = last; j >= 0; j = parent[j])\
    \ {\n        kept.push_back(std::size_t(pairs[j].second));\n        kept.push_back(std::size_t(pairs[j].first));\n\
    \    }\n    std::reverse(kept.begin(), kept.end());\n    return UnequalRetentionPlan{total\
    \ - closed, kept};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedUnequalPairRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedUnequalPairRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct UnequalRetentionPlan\
    \ {\n    std::uint64_t deleted_cost;\n    std::vector<std::size_t> kept;\n};\n\
    // Keep an even subsequence with distinct values inside every consecutive PAIR.\n\
    inline std::optional<UnequalRetentionPlan>\nweighted_unequal_pair_retention(std::span<const\
    \ int> p, std::span<const std::uint32_t> cost) {\n    if (p.size() != cost.size())\n\
    \        return std::nullopt;\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"retention length\");\n    using U = std::uint64_t;\n\
    \    const int n = int(p.size());\n    std::vector<int> keys(p.begin(), p.end());\n\
    \    std::sort(keys.begin(), keys.end());\n    keys.erase(std::unique(keys.begin(),\
    \ keys.end()), keys.end());\n    std::vector<std::pair<U, int>> open(keys.size(),\
    \ {0, -1});\n    std::set<std::pair<U, int>> sorted;\n    U closed = 0, total\
    \ = 0;\n    int last = -1;\n    std::vector<int> parent(n, -1), link(n, -1);\n\
    \    std::vector<std::pair<int, int>> pairs;\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int c = int(std::lower_bound(keys.begin(), keys.end(), p[i])\
    \ - keys.begin());\n        const U old = closed;\n        const int prev = last;\n\
    \        total += cost[i];\n        auto it = sorted.rbegin();\n        if (it\
    \ != sorted.rend() && it->second == c)\n            ++it;\n        if (it != sorted.rend()\
    \ && it->first + cost[i] > closed) {\n            const int a = open[it->second].second;\n\
    \            closed = it->first + cost[i];\n            last = int(pairs.size());\n\
    \            pairs.emplace_back(a, i);\n            parent[last] = link[a];\n\
    \        }\n        const auto [s, j] = open[c];\n        if (j < 0 || old + cost[i]\
    \ > s) {\n            if (j >= 0) {\n                sorted.erase({s, c});\n \
    \           }\n            open[c] = {old + cost[i], i};\n            link[i]\
    \ = prev;\n            sorted.emplace(open[c].first, c);\n        }\n    }\n \
    \   std::vector<std::size_t> kept;\n    for (int j = last; j >= 0; j = parent[j])\
    \ {\n        kept.push_back(std::size_t(pairs[j].second));\n        kept.push_back(std::size_t(pairs[j].first));\n\
    \    }\n    std::reverse(kept.begin(), kept.end());\n    return UnequalRetentionPlan{total\
    \ - closed, kept};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedUnequalPairRetention.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedUnequalPairRetention.hpp
layout: document
title: "\u96A3\u63A5\u4E8C\u500B\u305A\u3064\u304C\u7570\u306A\u308B\u5217\u3078\u6700\
  \u5C0F\u8CBB\u7528\u3067\u9593\u5F15\u304F"
---

位置別の削除単価をもつ列から、長さが偶数で各組 (0,1),(2,3),… の値が異なる部分列を残す。 最小削除費用と残す元添字列。

## API

`eez::daily::weighted_unequal_pair_retention(p,cost)`

同じ値でも組をまたぐ場合は可。空列も有効。長さ不一致は std::nullopt。N≤INT_MAX。

**計算量：** 相異値数 $U$ として $O(N\log N)$ 時間、$O(N+U)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedUnequalPairRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,2};
    std::vector<std::uint32_t> c{5,1,4};
    auto a=weighted_unequal_pair_retention(p,c);
    assert(a && a->deleted_cost==1);
}
~~~

## 成立する理由

削除費用の最小化は残した重みの最大化に等しい。完成した全ペアの最適値と、最後のペアの一つ目だけを置いた状態をその値別に持つ。次に x を二つ目に使うなら、開いた状態のうち x 以外で最大の重みを選ぶ。辞書の最大または二番目だけを調べ、前駆対で最終列を復元できる。
