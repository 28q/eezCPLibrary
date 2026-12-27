---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BaseDoubleToppingCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BaseDoubleToppingCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/BaseDoubleToppingCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BaseDoubleToppingCost.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DessertSelection{std::uint64_t cost;std::size_t\
    \ base;std::vector<std::uint8_t> copies;};\ninline std::optional<DessertSelection>\
    \ base_double_topping_cost(std::span<const std::uint32_t> bases,std::span<const\
    \ std::uint32_t> extras,std::uint64_t target){\n    using U=std::uint64_t;if(extras.size()>22)throw\
    \ std::length_error(\"at most 22 toppings\");if(bases.empty())return std::nullopt;\n\
    \    auto enumerate=[&](std::size_t l,std::size_t h){std::vector<std::pair<U,std::uint32_t>>\
    \ s{{0,0}};std::uint32_t stride=1;for(auto i=l;i<h;++i){auto n=s.size();s.reserve(n*3);for(std::size_t\
    \ j=0;j<n;++j){auto [v,c]=s[j];s.emplace_back(v+extras[i],c+stride);s.emplace_back(v+2*U(extras[i]),c+2*stride);}stride*=3;}return\
    \ s;};\n    auto mid=extras.size()/2;auto left=enumerate(0,mid),right=enumerate(mid,extras.size());std::sort(right.begin(),right.end());std::uint32_t\
    \ lc=0,rc=0;DessertSelection out{bases[0],0,std::vector<std::uint8_t>(extras.size())};\n\
    \    auto diff=[&](U x){return x<=target?target-x:x-target;};for(std::size_t i=0;i<bases.size();++i)for(auto\
    \ [ls,lcode]:left){U fixed=ls+bases[i],goal=target>fixed?target-fixed:0;\n   \
    \     auto it=std::lower_bound(right.begin(),right.end(),std::pair<U,std::uint32_t>{goal,0});auto\
    \ try_it=[&](auto q){U sum=fixed+q->first;if(diff(sum)<diff(out.cost)||(diff(sum)==diff(out.cost)&&sum<out.cost)){out.cost=sum;out.base=i;lc=lcode;rc=q->second;}};\n\
    \        if(it!=right.end())try_it(it);\n        if(it!=right.begin())try_it(--it);}\n\
    \    for(std::size_t i=0;i<extras.size();++i){auto&code=i<mid?lc:rc;out.copies[i]=std::uint8_t(code%3);code/=3;}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BaseDoubleToppingCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BaseDoubleToppingCost.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DessertSelection{std::uint64_t cost;std::size_t\
    \ base;std::vector<std::uint8_t> copies;};\ninline std::optional<DessertSelection>\
    \ base_double_topping_cost(std::span<const std::uint32_t> bases,std::span<const\
    \ std::uint32_t> extras,std::uint64_t target){\n    using U=std::uint64_t;if(extras.size()>22)throw\
    \ std::length_error(\"at most 22 toppings\");if(bases.empty())return std::nullopt;\n\
    \    auto enumerate=[&](std::size_t l,std::size_t h){std::vector<std::pair<U,std::uint32_t>>\
    \ s{{0,0}};std::uint32_t stride=1;for(auto i=l;i<h;++i){auto n=s.size();s.reserve(n*3);for(std::size_t\
    \ j=0;j<n;++j){auto [v,c]=s[j];s.emplace_back(v+extras[i],c+stride);s.emplace_back(v+2*U(extras[i]),c+2*stride);}stride*=3;}return\
    \ s;};\n    auto mid=extras.size()/2;auto left=enumerate(0,mid),right=enumerate(mid,extras.size());std::sort(right.begin(),right.end());std::uint32_t\
    \ lc=0,rc=0;DessertSelection out{bases[0],0,std::vector<std::uint8_t>(extras.size())};\n\
    \    auto diff=[&](U x){return x<=target?target-x:x-target;};for(std::size_t i=0;i<bases.size();++i)for(auto\
    \ [ls,lcode]:left){U fixed=ls+bases[i],goal=target>fixed?target-fixed:0;\n   \
    \     auto it=std::lower_bound(right.begin(),right.end(),std::pair<U,std::uint32_t>{goal,0});auto\
    \ try_it=[&](auto q){U sum=fixed+q->first;if(diff(sum)<diff(out.cost)||(diff(sum)==diff(out.cost)&&sum<out.cost)){out.cost=sum;out.base=i;lc=lcode;rc=q->second;}};\n\
    \        if(it!=right.end())try_it(it);\n        if(it!=right.begin())try_it(--it);}\n\
    \    for(std::size_t i=0;i<extras.size();++i){auto&code=i<mid?lc:rc;out.copies[i]=std::uint8_t(code%3);code/=3;}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BaseDoubleToppingCost.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BaseDoubleToppingCost.hpp
layout: document
title: "\u4E00\u3064\u306E\u30D9\u30FC\u30B9\u3068\u5404\u4E8C\u53E3\u307E\u3067\u306E\
  \u30C8\u30C3\u30D4\u30F3\u30B0\u3067\u76EE\u6A19\u4FA1\u683C\u306B\u8FD1\u3065\u3051\
  \u308B"
---

一つのベースを選び、各トッピングを0・1・2個から選ぶ。総額と目標価格の絶対差を小さくする。同差なら安い方を優先する。 最良の価格、ベースの元添字、各トッピングの個数を返す。

## API

`base_double_topping_cost(bases,extras,target)`。価格は非負32ビット、目標は非負64ビット、トッピング22種類以下。ベースなしは `nullopt`。

~~~cpp
#include "daily/algorithm/BaseDoubleToppingCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> b{1,7},t{3,4}; auto p=base_double_topping_cost(b,t,10); assert(p && p->cost==10);
}
~~~

## 正当性と計算量

トッピングを二つに分けて各半分の3進選択を列挙する。ベースと前半の選択を固定すると、残りは後半の価格和のうち目標との差が最も小さいものを選べばよい。整列した後半を下限検索し、その位置と直前を比較する。

ベース数 $B$、トッピング数 $T$、$L=3^{\lfloor T/2\rfloor},R=3^{\lceil T/2\rceil}$ として時間 $O((BL+R)\log(R+2))$、空間 $O(L+R)$。
