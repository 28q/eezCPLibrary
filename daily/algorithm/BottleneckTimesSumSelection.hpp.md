---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckTimesSumSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckTimesSumSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/BottleneckTimesSumSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckTimesSumSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct BottleneckSumSelection {\n    std::uint64_t value;\n    std::vector<std::size_t>\
    \ items;\n};\ninline std::optional<BottleneckSumSelection>\nbottleneck_times_sum_selection(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> a, std::size_t k) {\n    using U =\
    \ std::uint64_t;\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    selection size\");\n    if (k > a.size())\n        return std::nullopt;\n    if\
    \ (!k)\n        return BottleneckSumSelection{0, {}};\n    std::vector<std::size_t>\
    \ ix(a.size());\n    std::iota(ix.begin(), ix.end(), std::size_t(0));\n    std::sort(ix.begin(),\
    \ ix.end(), [&](auto i, auto j) { return a[i].first < a[j].first; });\n    std::priority_queue<std::uint32_t>\
    \ h;\n    U sum = 0;\n    std::optional<U> best;\n    std::size_t end = 0;\n \
    \   for (std::size_t i = 0; i < ix.size(); ++i) {\n        auto [x, y] = a[ix[i]];\n\
    \        h.push(y);\n        sum += y;\n        if (h.size() > k) {\n        \
    \    sum -= h.top();\n            h.pop();\n        }\n        if (h.size() ==\
    \ k && (!x || sum <= std::numeric_limits<U>::max() / x)) {\n            U v =\
    \ sum * x;\n            if (!best || v < *best) {\n                best = v;\n\
    \                end = i + 1;\n            }\n        }\n    }\n    if (!best)\n\
    \        throw std::overflow_error(\"bottleneck objective\");\n    ix.resize(end);\n\
    \    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) { return a[i].second\
    \ < a[j].second; });\n    ix.resize(k);\n    return BottleneckSumSelection{*best,\
    \ std::move(ix)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckTimesSumSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckTimesSumSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct BottleneckSumSelection {\n    std::uint64_t value;\n    std::vector<std::size_t>\
    \ items;\n};\ninline std::optional<BottleneckSumSelection>\nbottleneck_times_sum_selection(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> a, std::size_t k) {\n    using U =\
    \ std::uint64_t;\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    selection size\");\n    if (k > a.size())\n        return std::nullopt;\n    if\
    \ (!k)\n        return BottleneckSumSelection{0, {}};\n    std::vector<std::size_t>\
    \ ix(a.size());\n    std::iota(ix.begin(), ix.end(), std::size_t(0));\n    std::sort(ix.begin(),\
    \ ix.end(), [&](auto i, auto j) { return a[i].first < a[j].first; });\n    std::priority_queue<std::uint32_t>\
    \ h;\n    U sum = 0;\n    std::optional<U> best;\n    std::size_t end = 0;\n \
    \   for (std::size_t i = 0; i < ix.size(); ++i) {\n        auto [x, y] = a[ix[i]];\n\
    \        h.push(y);\n        sum += y;\n        if (h.size() > k) {\n        \
    \    sum -= h.top();\n            h.pop();\n        }\n        if (h.size() ==\
    \ k && (!x || sum <= std::numeric_limits<U>::max() / x)) {\n            U v =\
    \ sum * x;\n            if (!best || v < *best) {\n                best = v;\n\
    \                end = i + 1;\n            }\n        }\n    }\n    if (!best)\n\
    \        throw std::overflow_error(\"bottleneck objective\");\n    ix.resize(end);\n\
    \    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) { return a[i].second\
    \ < a[j].second; });\n    ix.resize(k);\n    return BottleneckSumSelection{*best,\
    \ std::move(ix)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BottleneckTimesSumSelection.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BottleneckTimesSumSelection.hpp
layout: document
title: "K \u8981\u7D20\u90E8\u5206\u96C6\u5408\u306B\u304A\u3051\u308B\u7B2C\u4E00\
  \u6210\u5206\u6700\u5927\u5024\u3068\u7B2C\u4E8C\u6210\u5206\u7DCF\u548C\u306E\u7A4D\
  \u306E\u6700\u5C0F\u5316"
---

非負整数の二属性対 $(a_i,b_i)$ から異なる $K$ 個を選ぶ。第一属性の最悪値と第二属性の総量の積を評価する。 最小の積と、その値を実現する選択添字を返す。

## API

`bottleneck_times_sum_selection(items,k)`。32ビット非負の属性、件数100万まで。$K=0$ は値0、$K>N$ は `nullopt`。有限最小値が64ビットを超すと例外。

~~~cpp
#include "daily/algorithm/BottleneckTimesSumSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,5},{4,1},{3,2} }; auto p=bottleneck_times_sum_selection(a,2); assert(p && p->value==12);
}
~~~

## 正当性と計算量

第一属性を昇順に走査し、各接頭辞で第二属性の小さい $K$ 個を最大ヒープに保つ。現在の第一属性を上限とした評価は、その選択の真の評価以上。一方、最適選択の第一属性最大値まで来たとき、接頭辞の小さい $K$ 個の総和は最適解以下である。したがって候補の最小は真の最適値と等しい。

品数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
