---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NearestDivisibilityChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestDivisibilityChain.hpp
  bundledCode: "#line 2 \"daily/algorithm/NearestDivisibilityChain.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestDivisibilityChain.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct DivisibilityChainPlan {\n    unsigned changes;\n    std::array<unsigned,\
    \ 3> values;\n};\ninline DivisibilityChainPlan nearest_divisibility_chain(unsigned\
    \ a, unsigned b, unsigned c) {\n    if (!a || !b || !c || std::max({a, b, c})\
    \ > 100000)\n        throw std::out_of_range(\"positive values <=100000\");\n\
    \    unsigned u = a + b - 2;\n    DivisibilityChainPlan z{u, {1, 1, c}};\n   \
    \ auto gap = [](unsigned x, unsigned y) { return x > y ? x - y : y - x; };\n \
    \   for (unsigned x = 1; x <= a + u; ++x)\n        for (unsigned y = x; y <= b\
    \ + u; y += x) {\n            auto k = std::max(1U, c / y);\n            for (auto\
    \ h : {k, k + 1}) {\n                unsigned v = h * y, cost = gap(x, a) + gap(y,\
    \ b) + gap(v, c);\n                if (cost < z.changes)\n                   \
    \ z = {cost, {x, y, v}};\n            }\n        }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestDivisibilityChain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NearestDivisibilityChain.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct DivisibilityChainPlan {\n    unsigned changes;\n    std::array<unsigned,\
    \ 3> values;\n};\ninline DivisibilityChainPlan nearest_divisibility_chain(unsigned\
    \ a, unsigned b, unsigned c) {\n    if (!a || !b || !c || std::max({a, b, c})\
    \ > 100000)\n        throw std::out_of_range(\"positive values <=100000\");\n\
    \    unsigned u = a + b - 2;\n    DivisibilityChainPlan z{u, {1, 1, c}};\n   \
    \ auto gap = [](unsigned x, unsigned y) { return x > y ? x - y : y - x; };\n \
    \   for (unsigned x = 1; x <= a + u; ++x)\n        for (unsigned y = x; y <= b\
    \ + u; y += x) {\n            auto k = std::max(1U, c / y);\n            for (auto\
    \ h : {k, k + 1}) {\n                unsigned v = h * y, cost = gap(x, a) + gap(y,\
    \ b) + gap(v, c);\n                if (cost < z.changes)\n                   \
    \ z = {cost, {x, y, v}};\n            }\n        }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NearestDivisibilityChain.hpp
  requiredBy:
  - tests/multiset_expansion_24.cpp
  - tests/multiset_expansion_24_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NearestDivisibilityChain.hpp
layout: document
title: "\u4E09\u3064\u306E\u6B63\u6574\u6570\u3092\u6700\u5C11\u306E\u5358\u4F4D\u5909\
  \u66F4\u3067\u6574\u9664\u306E\u9396\u306B\u76F4\u3059"
---

三つの正整数を独立に1ずつ増減し、正のまま第一数が第二数を割り、第二数が第三数を割るようにする。 最小変更回数と変更後の一つの三つ組を返す。

## API

`nearest_divisibility_chain(a,b,c)`。各入力は正で10万以下。大小順の制約は入力に課さない。

~~~cpp
#include "daily/algorithm/NearestDivisibilityChain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=nearest_divisibility_chain(1,2,3); assert(p.changes==1 && p.values[1]%p.values[0]==0);
}
~~~

## 正当性と計算量

$(1,1,c)$ が実現例なので、その費用を初期上界 $U$ とする。最適解の第一数は $a+U$、第二数は $b+U$ 以下。第一数を列挙し、その正倍数だけを第二数として走査する。第三数は第二数の正倍数のうち元の値に最も近い二候補を調べればよい。

入力上限を $M$ として時間 $O(M\log M)$、空間 $O(1)$。
