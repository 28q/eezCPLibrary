---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FiveClassBaggagePacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveClassBaggagePacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/FiveClassBaggagePacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FiveClassBaggagePacking.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline bool five_class_baggage_packing(std::array<std::uint64_t,\
    \ 5> items,\n                                       std::array<std::uint64_t,\
    \ 5> carriers) {\n    using U = std::uint64_t;\n    std::array<U, 6> a{}, b{};\n\
    \    U weight = 0, capacity = 0;\n    for (unsigned j = 1; j <= 5; ++j) {\n  \
    \      a[j] = items[j - 1];\n        b[j] = carriers[j - 1];\n        if (a[j]\
    \ > 10000000000000000ULL || b[j] > 10000000000000000ULL)\n            throw std::out_of_range(\"\
    inventory\");\n        weight += j * a[j];\n        capacity += j * b[j];\n  \
    \  }\n    if (weight > capacity)\n        return false;\n    auto place = [&](unsigned\
    \ x, unsigned c) {\n        U t = std::min(a[x], b[c]);\n        a[x] -= t;\n\
    \        b[c] -= t;\n        b[c - x] += t;\n    };\n    place(5, 5);\n    if\
    \ (a[5])\n        return false;\n    place(4, 4);\n    place(4, 5);\n    if (a[4])\n\
    \        return false;\n    place(3, 3);\n    place(3, 5);\n    place(3, 4);\n\
    \    if (a[3])\n        return false;\n    U slots = 0;\n    for (unsigned j =\
    \ 2; j <= 5; ++j)\n        slots += (j / 2) * b[j];\n    return a[2] <= slots;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveClassBaggagePacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FiveClassBaggagePacking.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline bool five_class_baggage_packing(std::array<std::uint64_t,\
    \ 5> items,\n                                       std::array<std::uint64_t,\
    \ 5> carriers) {\n    using U = std::uint64_t;\n    std::array<U, 6> a{}, b{};\n\
    \    U weight = 0, capacity = 0;\n    for (unsigned j = 1; j <= 5; ++j) {\n  \
    \      a[j] = items[j - 1];\n        b[j] = carriers[j - 1];\n        if (a[j]\
    \ > 10000000000000000ULL || b[j] > 10000000000000000ULL)\n            throw std::out_of_range(\"\
    inventory\");\n        weight += j * a[j];\n        capacity += j * b[j];\n  \
    \  }\n    if (weight > capacity)\n        return false;\n    auto place = [&](unsigned\
    \ x, unsigned c) {\n        U t = std::min(a[x], b[c]);\n        a[x] -= t;\n\
    \        b[c] -= t;\n        b[c - x] += t;\n    };\n    place(5, 5);\n    if\
    \ (a[5])\n        return false;\n    place(4, 4);\n    place(4, 5);\n    if (a[4])\n\
    \        return false;\n    place(3, 3);\n    place(3, 5);\n    place(3, 4);\n\
    \    if (a[3])\n        return false;\n    U slots = 0;\n    for (unsigned j =\
    \ 2; j <= 5; ++j)\n        slots += (j / 2) * b[j];\n    return a[2] <= slots;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FiveClassBaggagePacking.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FiveClassBaggagePacking.hpp
layout: document
title: "1\u301C5\u306E\u91CD\u3055\u5225\u500B\u6570\u3092\u3001\u5BB9\u91CF1\u301C\
  5\u306E\u6301\u3061\u4E3B\u3078\u5168\u3066\u914D\u308C\u308B\u304B\u5224\u5B9A\u3059\
  \u308B"
---

重量1から5の荷物が各何個あり、容量1から5の運搬者が各何人いるかが与えられる。一人には容量以下の荷物を何個でも渡せる。 個数を展開せず、全荷物を割り振れるかを判定する。

## API

`five_class_baggage_packing(items,carriers)`。配列添字0が重量（容量）1、各個数 $10^{16}$ 以下。

~~~cpp
#include "daily/algorithm/FiveClassBaggagePacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(five_class_baggage_packing({0,1,1,0,0},{0,0,0,0,1}));
}
~~~

## 正当性と計算量

5は容量5にしか置けない。4はまず4、残りを5に置く方が、後で使える大きい空きを失わない。3は3を優先し、次は5を4より先に使うと、3を置いたあと2の空きも残せる。使える3が不足しない限り、これらの交換で2の置ける枠と残容量は減らない。あとは各残容量を2で割り切り捨てた個数の和で2を確認し、1は残り総容量だけで判定できる。

時間・空間 $O(1)$。
