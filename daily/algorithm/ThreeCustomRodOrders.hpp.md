---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCustomRodOrders.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCustomRodOrders.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeCustomRodOrders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCustomRodOrders.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CustomRodOrders{std::uint64_t cost;std::vector<unsigned>\
    \ assignment;};\ninline std::optional<CustomRodOrders> three_custom_rod_orders(std::span<const\
    \ std::uint32_t> rods,std::array<std::uint32_t,3> targets,std::uint16_t join=10,std::uint16_t\
    \ unit=1){\n    if(rods.size()>12)throw std::length_error(\"at most twelve rods\"\
    );\n    if(rods.size()<3)return std::nullopt;\n    std::array<std::uint64_t,3>\
    \ sum{};std::array<unsigned,3> count{};unsigned chosen=0;CustomRodOrders best{std::numeric_limits<std::uint64_t>::max(),{}};\n\
    \    auto enumerate=[&](auto&& self,std::size_t i,unsigned code)->void{if(i==rods.size()){std::uint64_t\
    \ cost=0;for(unsigned g=0;g<3;++g){if(!count[g])return;auto t=std::uint64_t(targets[g]);cost+=std::uint64_t(join)*(count[g]-1)+std::uint64_t(unit)*(sum[g]>t?sum[g]-t:t-sum[g]);}\n\
    \            if(cost<best.cost){best.cost=cost;chosen=code;}\n            return;}self(self,i+1,code);for(unsigned\
    \ g=0;g<3;++g){++count[g];sum[g]+=rods[i];self(self,i+1,code|((g+1)<<(2*i)));sum[g]-=rods[i];--count[g];}};\n\
    \    enumerate(enumerate,0,0);for(std::size_t i=0;i<rods.size();++i)best.assignment.push_back((chosen>>(2*i))&3);return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCustomRodOrders.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCustomRodOrders.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CustomRodOrders{std::uint64_t cost;std::vector<unsigned>\
    \ assignment;};\ninline std::optional<CustomRodOrders> three_custom_rod_orders(std::span<const\
    \ std::uint32_t> rods,std::array<std::uint32_t,3> targets,std::uint16_t join=10,std::uint16_t\
    \ unit=1){\n    if(rods.size()>12)throw std::length_error(\"at most twelve rods\"\
    );\n    if(rods.size()<3)return std::nullopt;\n    std::array<std::uint64_t,3>\
    \ sum{};std::array<unsigned,3> count{};unsigned chosen=0;CustomRodOrders best{std::numeric_limits<std::uint64_t>::max(),{}};\n\
    \    auto enumerate=[&](auto&& self,std::size_t i,unsigned code)->void{if(i==rods.size()){std::uint64_t\
    \ cost=0;for(unsigned g=0;g<3;++g){if(!count[g])return;auto t=std::uint64_t(targets[g]);cost+=std::uint64_t(join)*(count[g]-1)+std::uint64_t(unit)*(sum[g]>t?sum[g]-t:t-sum[g]);}\n\
    \            if(cost<best.cost){best.cost=cost;chosen=code;}\n            return;}self(self,i+1,code);for(unsigned\
    \ g=0;g<3;++g){++count[g];sum[g]+=rods[i];self(self,i+1,code|((g+1)<<(2*i)));sum[g]-=rods[i];--count[g];}};\n\
    \    enumerate(enumerate,0,0);for(std::size_t i=0;i<rods.size();++i)best.assignment.push_back((chosen>>(2*i))&3);return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeCustomRodOrders.hpp
  requiredBy:
  - tests/multiset_expansion_15_samples.cpp
  - tests/multiset_expansion_15.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeCustomRodOrders.hpp
layout: document
title: "\u68D2\u3092\u3064\u306A\u304E\u9577\u3055\u3092\u8ABF\u7BC0\u3057\u3001\u6307\
  \u5B9A\u3055\u308C\u305F\u4E09\u672C\u3092\u6700\u5C0F\u8CBB\u7528\u3067\u4F5C\u308B"
---

各材料棒は三注文のいずれかに一度使うか捨てられる。一注文に複数本を接合するたび定額費用がかかり、合計長は単位費用で伸縮できる。各注文に材料が少なくとも一本必要。 最少費用と材料別の割り当てを返す。

## API

`three_custom_rod_orders(rods,targets,join=10,unit=1)`、全長32ビット非負、材料高々12本、費用係数は16ビット。割当は0=未使用、1..3=注文。3本未満なら `nullopt`。

~~~cpp
#include "daily/algorithm/ThreeCustomRodOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{10,5,8,2}; auto p=three_custom_rod_orders(a,{10,7,8},1); assert(p && p->cost==1);
}
~~~

## 正当性と計算量

一本ずつ四通りの用途を全列挙する。各グループの本数を $t$、長さ合計を $s$、目標を $L$ とすると、接合は必ず $t-1$ 回、伸縮は最低 $|s-L|$ 回でよい。接合後に一括で調節すればこの下限を達成する。

材料数 $N$ に対して時間 $O(4^N)$、空間 $O(N)$。
