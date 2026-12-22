---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_greedy_optimization.cpp
    title: tests/daily_greedy_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/KSmallestSubsetSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KSmallestSubsetSums.hpp
  bundledCode: "#line 2 \"daily/optimization/KSmallestSubsetSums.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/KSmallestSubsetSums.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Enumerates by multiplicity of\
    \ index subsets. Includes the empty subset.\ninline std::vector<std::int64_t>\
    \ k_smallest_subset_sums(const std::vector<std::int64_t>& a,\n               \
    \                                         std::size_t k) {\n    if (k == 0) return\
    \ {};\n    constexpr auto max = std::uint64_t(std::numeric_limits<std::int64_t>::max());\n\
    \    std::uint64_t neg = 0, pos = 0;\n    std::vector<std::uint64_t> cost;\n \
    \   cost.reserve(a.size());\n    for (auto x : a) {\n        auto mag = x < 0\
    \ ? std::uint64_t(-(x + 1)) + 1 : std::uint64_t(x);\n        auto& total = x <\
    \ 0 ? neg : pos;\n        auto limit = x < 0 ? max + 1 : max;\n        if (mag\
    \ > limit - total) throw std::overflow_error(\"subset sums outside int64\");\n\
    \        total += mag;\n        cost.push_back(mag);\n    }\n    const auto apply\
    \ = [&](std::uint64_t diff) {\n        return diff >= neg ? static_cast<std::int64_t>(diff\
    \ - neg)\n                           : -1 - static_cast<std::int64_t>(neg - diff\
    \ - 1);\n    };\n    std::vector<std::int64_t> out{apply(0)};\n    if (cost.empty()\
    \ || k == 1) return out;\n    std::sort(cost.begin(), cost.end());\n    using\
    \ State = std::pair<std::uint64_t, std::size_t>;\n    std::priority_queue<State,\
    \ std::vector<State>, std::greater<>> queue;\n    queue.emplace(cost[0],0);\n\
    \    while (out.size() < k && !queue.empty()) {\n        auto [d,i] = queue.top();\n\
    \        queue.pop();\n        out.push_back(apply(d));\n        if (i + 1 < cost.size())\
    \ {\n            queue.emplace(d + cost[i + 1], i + 1);\n            queue.emplace(d\
    \ - cost[i] + cost[i + 1], i + 1);\n        }\n    }\n    return out;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KSmallestSubsetSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/KSmallestSubsetSums.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Enumerates by multiplicity of\
    \ index subsets. Includes the empty subset.\ninline std::vector<std::int64_t>\
    \ k_smallest_subset_sums(const std::vector<std::int64_t>& a,\n               \
    \                                         std::size_t k) {\n    if (k == 0) return\
    \ {};\n    constexpr auto max = std::uint64_t(std::numeric_limits<std::int64_t>::max());\n\
    \    std::uint64_t neg = 0, pos = 0;\n    std::vector<std::uint64_t> cost;\n \
    \   cost.reserve(a.size());\n    for (auto x : a) {\n        auto mag = x < 0\
    \ ? std::uint64_t(-(x + 1)) + 1 : std::uint64_t(x);\n        auto& total = x <\
    \ 0 ? neg : pos;\n        auto limit = x < 0 ? max + 1 : max;\n        if (mag\
    \ > limit - total) throw std::overflow_error(\"subset sums outside int64\");\n\
    \        total += mag;\n        cost.push_back(mag);\n    }\n    const auto apply\
    \ = [&](std::uint64_t diff) {\n        return diff >= neg ? static_cast<std::int64_t>(diff\
    \ - neg)\n                           : -1 - static_cast<std::int64_t>(neg - diff\
    \ - 1);\n    };\n    std::vector<std::int64_t> out{apply(0)};\n    if (cost.empty()\
    \ || k == 1) return out;\n    std::sort(cost.begin(), cost.end());\n    using\
    \ State = std::pair<std::uint64_t, std::size_t>;\n    std::priority_queue<State,\
    \ std::vector<State>, std::greater<>> queue;\n    queue.emplace(cost[0],0);\n\
    \    while (out.size() < k && !queue.empty()) {\n        auto [d,i] = queue.top();\n\
    \        queue.pop();\n        out.push_back(apply(d));\n        if (i + 1 < cost.size())\
    \ {\n            queue.emplace(d + cost[i + 1], i + 1);\n            queue.emplace(d\
    \ - cost[i] + cost[i + 1], i + 1);\n        }\n    }\n    return out;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/KSmallestSubsetSums.hpp
  requiredBy:
  - tests/daily_greedy_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/KSmallestSubsetSums.hpp
layout: document
title: "\u90E8\u5206\u96C6\u5408\u548C\u306E\u5C0F\u3055\u3044\u65B9\u304B\u3089K\u500B"
---

符号付き整数列と個数Kに対して、添字の部分集合の和を小さい順にK個求める。

## API

- `k_smallest_subset_sums(a,k)`：入力は `vector<int64_t>`。空集合を含む添字の部分集合を数える。和が同じでも異なる部分集合なら重複して出力する。
- 結果は昇順。部分集合の総数が $K$ 未満なら、存在するすべての和を返す。空入力では $K>0$ なら `[0]`。

## 使用例

2つの値2は別の添字なので、それぞれを −1 と組み合わせた和1が2回現れる。

~~~cpp
#include "daily/optimization/KSmallestSubsetSums.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    using namespace eez::daily;
    const auto r = k_smallest_subset_sums({-1,2,2}, 4);
    assert(r == (std::vector<std::int64_t>{-1,0,1,1}));
}
~~~

## 制約（適用条件）

- すべての部分集合和が符号付き64ビットに収まる必要がある。$K>0$ で収まらないときは `std::overflow_error`。
- 実際の出力数を $H$ として、$N,H\geq2$ で時間 $O(N\log N+H\log H)$、空間 $O(N+H)$。$K=0$ なら定数時間、$K=1$ なら列を1回走査して、負の要素の総和を返す（時間・補助領域ともに $O(N)$）。
  この場合も、正負それぞれの総和を使ってすべての部分集合和が表現可能か検査する。
