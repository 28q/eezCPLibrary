---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_21.cpp
    title: tests/multiset_expansion_21.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_21_samples.cpp
    title: tests/multiset_expansion_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumDivisibilityAntichainMembers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumDivisibilityAntichainMembers.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumDivisibilityAntichainMembers.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumDivisibilityAntichainMembers.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<bool> maximum_divisibility_antichain_members(unsigned\
    \ m,\n                                                                std::span<const\
    \ std::uint32_t> a) {\n    if (!m || m > 1000000)\n        throw std::out_of_range(\"\
    1 <= M <= 1e6\");\n    int end = int(2 * m);\n    std::vector<std::uint32_t> mask(end\
    \ + 1);\n    for (auto x : a) {\n        if (!x || x > static_cast<unsigned>(end))\n\
    \            throw std::out_of_range(\"member\");\n        unsigned e = std::countr_zero(x),\
    \ u = x >> e, b = 1u << e;\n        if (mask[u] & b)\n            throw std::invalid_argument(\"\
    distinct values\");\n        mask[u] |= b;\n    }\n    std::vector<bool> out(a.size());\n\
    \    std::vector<int> lo(end + 1), hi(end + 1, 30);\n    for (int u = end - 1;\
    \ u >= 1; u -= 2) {\n        int floor = 0;\n        for (int v = 3 * u; v <=\
    \ end; v += 2 * u)\n            floor = std::max(floor, lo[v] + 1);\n        auto\
    \ allowed = mask[u] >> floor;\n        if (!allowed)\n            return out;\n\
    \        lo[u] = floor + std::countr_zero(allowed);\n    }\n    for (int u = 1;\
    \ u < end; u += 2) {\n        if (hi[u] < 0)\n            return out;\n      \
    \  auto allowed = mask[u] & ((1u << (hi[u] + 1)) - 1);\n        if (!allowed)\n\
    \            return out;\n        hi[u] = int(std::bit_width(allowed)) - 1;\n\
    \        for (int v = 3 * u; v <= end; v += 2 * u)\n            hi[v] = std::min(hi[v],\
    \ hi[u] - 1);\n    }\n    for (std::size_t i = 0; i < a.size(); ++i) {\n     \
    \   int e = std::countr_zero(a[i]);\n        auto u = a[i] >> e;\n        out[i]\
    \ = lo[u] <= e && e <= hi[u];\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumDivisibilityAntichainMembers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumDivisibilityAntichainMembers.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<bool> maximum_divisibility_antichain_members(unsigned\
    \ m,\n                                                                std::span<const\
    \ std::uint32_t> a) {\n    if (!m || m > 1000000)\n        throw std::out_of_range(\"\
    1 <= M <= 1e6\");\n    int end = int(2 * m);\n    std::vector<std::uint32_t> mask(end\
    \ + 1);\n    for (auto x : a) {\n        if (!x || x > static_cast<unsigned>(end))\n\
    \            throw std::out_of_range(\"member\");\n        unsigned e = std::countr_zero(x),\
    \ u = x >> e, b = 1u << e;\n        if (mask[u] & b)\n            throw std::invalid_argument(\"\
    distinct values\");\n        mask[u] |= b;\n    }\n    std::vector<bool> out(a.size());\n\
    \    std::vector<int> lo(end + 1), hi(end + 1, 30);\n    for (int u = end - 1;\
    \ u >= 1; u -= 2) {\n        int floor = 0;\n        for (int v = 3 * u; v <=\
    \ end; v += 2 * u)\n            floor = std::max(floor, lo[v] + 1);\n        auto\
    \ allowed = mask[u] >> floor;\n        if (!allowed)\n            return out;\n\
    \        lo[u] = floor + std::countr_zero(allowed);\n    }\n    for (int u = 1;\
    \ u < end; u += 2) {\n        if (hi[u] < 0)\n            return out;\n      \
    \  auto allowed = mask[u] & ((1u << (hi[u] + 1)) - 1);\n        if (!allowed)\n\
    \            return out;\n        hi[u] = int(std::bit_width(allowed)) - 1;\n\
    \        for (int v = 3 * u; v <= end; v += 2 * u)\n            hi[v] = std::min(hi[v],\
    \ hi[u] - 1);\n    }\n    for (std::size_t i = 0; i < a.size(); ++i) {\n     \
    \   int e = std::countr_zero(a[i]);\n        auto u = a[i] >> e;\n        out[i]\
    \ = lo[u] <= e && e <= hi[u];\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumDivisibilityAntichainMembers.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumDivisibilityAntichainMembers.hpp
layout: document
title: "1\u304B\u30892M\u306E\u5019\u88DC\u96C6\u5408\u304B\u3089M\u500B\u306E\u975E\
  \u6574\u9664\u96C6\u5408\u306B\u53C2\u52A0\u3067\u304D\u308B\u5404\u8981\u7D20\u3092\
  \u5224\u5B9A\u3059\u308B"
---

区間 $[1,2M]$ 内の異なる候補整数が与えられる。どの二要素も一方が他方の倍数でない $M$ 個の集合を、候補から選ぶ。 各元要素について、その要素を含むそのような集合が存在するかを返す。

## API

`maximum_divisibility_antichain_members(m,values)`。$1\le M\le 10^6$。候補は重複不可。集合全体が実現不能なら全件false。

~~~cpp
#include "daily/algorithm/MaximumDivisibilityAntichainMembers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,2,3,4,5}; assert((maximum_divisibility_antichain_members(3,a)==std::vector<bool>{false,true,true,true,true}));
}
~~~

## 正当性と計算量

各整数を奇数 $u$ と $2^e$ の積にすると、各 $u$ の鎖から高々一個で、ちょうど $M$ 個には各鎖から一個ずつ必要。異なる奇数 $u\mid v$ 間では指数に $e_u>e_v$ が必要十分。奇数の降順に子より大きい最小可能指数を、昇順に親より小さい最大可能指数を求める。ある鎖に上下限内の候補指数を固定するには、その全ての真の祖先に最大解、残りに最小解を使えばすべての不等式が成り立つ。

候補数 $N$ に対し時間 $O(N+M\log M)$、空間 $O(N+M)$。
