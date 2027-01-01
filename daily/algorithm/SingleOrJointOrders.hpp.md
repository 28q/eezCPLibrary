---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_06_samples.cpp
    title: tests/multiset_expansion_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleOrJointOrders.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleOrJointOrders.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleOrJointOrders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleOrJointOrders.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct JointOrderPlan{std::uint64_t\
    \ cost;std::uint32_t a,b,pairs;};\ninline JointOrderPlan single_or_joint_orders(std::uint32_t\
    \ a,std::uint32_t b,std::uint32_t price_a,std::uint32_t price_b,std::uint32_t\
    \ price_pair){\n    using U=std::uint64_t;constexpr U max=std::numeric_limits<U>::max();std::optional<JointOrderPlan>\
    \ best;\n    for(auto x:std::array<std::uint32_t,3>{0,std::min(a,b),std::max(a,b)}){\n\
    \        auto na=a-std::min(x,a),nb=b-std::min(x,b);U cost=U(price_pair)*x,ca=U(na)*price_a,cb=U(nb)*price_b;\n\
    \        if(ca>max-cost || cb>max-cost-ca)continue;\n        cost+=ca+cb;if(!best||cost<best->cost)best=JointOrderPlan{cost,na,nb,x};\n\
    \    }\n    if(!best)throw std::overflow_error(\"joint order cost\");\n    return\
    \ *best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleOrJointOrders.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleOrJointOrders.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct JointOrderPlan{std::uint64_t\
    \ cost;std::uint32_t a,b,pairs;};\ninline JointOrderPlan single_or_joint_orders(std::uint32_t\
    \ a,std::uint32_t b,std::uint32_t price_a,std::uint32_t price_b,std::uint32_t\
    \ price_pair){\n    using U=std::uint64_t;constexpr U max=std::numeric_limits<U>::max();std::optional<JointOrderPlan>\
    \ best;\n    for(auto x:std::array<std::uint32_t,3>{0,std::min(a,b),std::max(a,b)}){\n\
    \        auto na=a-std::min(x,a),nb=b-std::min(x,b);U cost=U(price_pair)*x,ca=U(na)*price_a,cb=U(nb)*price_b;\n\
    \        if(ca>max-cost || cb>max-cost-ca)continue;\n        cost+=ca+cb;if(!best||cost<best->cost)best=JointOrderPlan{cost,na,nb,x};\n\
    \    }\n    if(!best)throw std::overflow_error(\"joint order cost\");\n    return\
    \ *best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleOrJointOrders.hpp
  requiredBy:
  - tests/multiset_expansion_06.cpp
  - tests/multiset_expansion_06_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleOrJointOrders.hpp
layout: document
title: "\u5358\u54C1\u3068\u4E8C\u54C1\u30BB\u30C3\u30C8\u3067\u5FC5\u8981\u500B\u6570\
  \u3092\u6700\u5C0F\u8CBB\u7528\u3067\u8CB7\u3046"
---

商品 A・B にそれぞれ必要個数と単価がある。A と B が 1 個ずつ入ったセットも定価で何個でも購入できる。余った品を捨ててもよい。 両商品の必要数を満たす最小費用と、単品・セットの購入数を求める。

## API

`single_or_joint_orders(a,b,price_a,price_b,price_pair)`。各値は非負32ビット、結果の `a,b,pairs` は購入個数、`cost` は64ビット。最小額が表現不能なら `overflow_error`。ABC095C の AB ピザ 2 枚を 1 セットとみなす。

~~~cpp
#include "daily/algorithm/SingleOrJointOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_or_joint_orders(3,2,1500,2000,3200); assert(p.cost==7900 && p.pairs==2);
}
~~~

## 正当性と計算量

セット数 $x$ が決まれば必要な単品は $\max(0,A-x),\max(0,B-x)$。費用は $0,\min(A,B),\max(A,B)$ を境に一次式であり、そのいずれかで最小になる。非負価格なのでこれ以上セットを買う必要はない。

時間・追加空間とも $O(1)$。
