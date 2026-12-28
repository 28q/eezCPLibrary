---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SpareChopstickTripleCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpareChopstickTripleCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/SpareChopstickTripleCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SpareChopstickTripleCost.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> spare_chopstick_triple_cost(std::span<const\
    \ std::uint32_t> lengths,\n                                                  \
    \              unsigned sets) {\n    using U = std::uint64_t;\n    if (lengths.size()\
    \ > 5000)\n        throw std::length_error(\"chopsticks\");\n    std::vector<std::uint32_t>\
    \ a(lengths.begin(), lengths.end());\n    for (auto x : a)\n        if (x > 1000000)\n\
    \            throw std::out_of_range(\"length\");\n    if (sets > a.size() / 3)\n\
    \        return std::nullopt;\n    std::sort(a.begin(), a.end(), std::greater<>());\n\
    \    auto inf = std::numeric_limits<U>::max();\n    std::vector<U> old(sets +\
    \ 1, inf), d(sets + 1, inf);\n    d[0] = old[0] = 0;\n    for (unsigned i = 1;\
    \ i <= a.size(); ++i) {\n        auto next = d;\n        for (unsigned j = 1;\
    \ j <= sets && 3 * j <= i; ++j)\n            if (old[j - 1] != inf) {\n      \
    \          U gap = a[i - 2] - a[i - 1];\n                next[j] = std::min(next[j],\
    \ old[j - 1] + gap * gap);\n            }\n        old.swap(d);\n        d.swap(next);\n\
    \    }\n    return d[sets];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpareChopstickTripleCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SpareChopstickTripleCost.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> spare_chopstick_triple_cost(std::span<const\
    \ std::uint32_t> lengths,\n                                                  \
    \              unsigned sets) {\n    using U = std::uint64_t;\n    if (lengths.size()\
    \ > 5000)\n        throw std::length_error(\"chopsticks\");\n    std::vector<std::uint32_t>\
    \ a(lengths.begin(), lengths.end());\n    for (auto x : a)\n        if (x > 1000000)\n\
    \            throw std::out_of_range(\"length\");\n    if (sets > a.size() / 3)\n\
    \        return std::nullopt;\n    std::sort(a.begin(), a.end(), std::greater<>());\n\
    \    auto inf = std::numeric_limits<U>::max();\n    std::vector<U> old(sets +\
    \ 1, inf), d(sets + 1, inf);\n    d[0] = old[0] = 0;\n    for (unsigned i = 1;\
    \ i <= a.size(); ++i) {\n        auto next = d;\n        for (unsigned j = 1;\
    \ j <= sets && 3 * j <= i; ++j)\n            if (old[j - 1] != inf) {\n      \
    \          U gap = a[i - 2] - a[i - 1];\n                next[j] = std::min(next[j],\
    \ old[j - 1] + gap * gap);\n            }\n        old.swap(d);\n        d.swap(next);\n\
    \    }\n    return d[sets];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SpareChopstickTripleCost.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SpareChopstickTripleCost.hpp
layout: document
title: "\u77ED\u3044\u4E8C\u672C\u306E\u9577\u3055\u5DEE\u306E\u4E8C\u4E57\u3092\u8CBB\
  \u7528\u3068\u3057\u3001\u4E88\u5099\u3092\u542B\u3080\u4E09\u672C\u7D44\u306E\u7DCF\
  \u8CBB\u7528\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

棒の長さが与えられる。異なる三本 $a\le b\le c$ を一組にし、費用を $(a-b)^2$ とする。棒を重複させず指定組数を作る。 余る棒は自由として、合計費用の最小値を返す。三本組が不足する場合は解なし。

## API

`spare_chopstick_triple_cost(lengths,sets)`。長さは非負100万以下、本数5000以下。

~~~cpp
#include "daily/algorithm/SpareChopstickTripleCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,3,6,8};assert(spare_chopstick_triple_cost(a,1)==4);
}
~~~

## 正当性と計算量

最短の使用棒はすぐ隣の長さと組にできる。隣が未使用なら交換し、別の短い対に属するなら二対の四本を短い順の隣接二対とする方が二乗差の和が増えない。予備棒は長い順に対応し直せる。長い順の接頭辞で対数をDPし、直前の二本で新しい対を閉じる際に先行する予備を一つ確保できる条件が処理本数 $i\ge3j$。

本数 $N$、必要組数 $K$ に対し時間 $O(N\log N+NK)$、空間 $O(N+K)$。
