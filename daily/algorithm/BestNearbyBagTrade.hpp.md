---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestNearbyBagTrade.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestNearbyBagTrade.hpp
  bundledCode: "#line 2 \"daily/algorithm/BestNearbyBagTrade.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestNearbyBagTrade.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct NearbyBagTrade{std::size_t left,right;std::int64_t sum;};\ninline std::optional<NearbyBagTrade>\
    \ best_nearby_bag_trade(std::span<const std::int64_t> a,std::span<const std::int64_t>b,std::uint64_t\
    \ d){\n    constexpr auto bound=std::numeric_limits<std::int64_t>::max()/2;\n\
    \    for(auto x:a)if(x < -bound||x>bound)throw std::out_of_range(\"price\");\n\
    \    for(auto y:b)if(y < -bound||y>bound)throw std::out_of_range(\"price\");\n\
    \    std::vector<std::pair<std::int64_t,std::size_t>> v;for(std::size_t j=0;j<b.size();++j)v.emplace_back(b[j],j);std::sort(v.begin(),v.end());std::optional<NearbyBagTrade>\
    \ best;\n    for(std::size_t i=0;i<a.size();++i){auto x=std::int64_t(a[i]);auto\
    \ it=std::upper_bound(v.begin(),v.end(),x,[d](auto y,auto z){return y<z.first\
    \ && std::uint64_t(z.first-y)>d;});\n        if(it!=v.begin()){--it;if((it->first>=x\
    \ || std::uint64_t(x-it->first)<=d) && (!best||x+it->first>best->sum))best=NearbyBagTrade{i,it->second,x+it->first};}}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestNearbyBagTrade.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestNearbyBagTrade.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct NearbyBagTrade{std::size_t left,right;std::int64_t sum;};\ninline std::optional<NearbyBagTrade>\
    \ best_nearby_bag_trade(std::span<const std::int64_t> a,std::span<const std::int64_t>b,std::uint64_t\
    \ d){\n    constexpr auto bound=std::numeric_limits<std::int64_t>::max()/2;\n\
    \    for(auto x:a)if(x < -bound||x>bound)throw std::out_of_range(\"price\");\n\
    \    for(auto y:b)if(y < -bound||y>bound)throw std::out_of_range(\"price\");\n\
    \    std::vector<std::pair<std::int64_t,std::size_t>> v;for(std::size_t j=0;j<b.size();++j)v.emplace_back(b[j],j);std::sort(v.begin(),v.end());std::optional<NearbyBagTrade>\
    \ best;\n    for(std::size_t i=0;i<a.size();++i){auto x=std::int64_t(a[i]);auto\
    \ it=std::upper_bound(v.begin(),v.end(),x,[d](auto y,auto z){return y<z.first\
    \ && std::uint64_t(z.first-y)>d;});\n        if(it!=v.begin()){--it;if((it->first>=x\
    \ || std::uint64_t(x-it->first)<=d) && (!best||x+it->first>best->sum))best=NearbyBagTrade{i,it->second,x+it->first};}}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BestNearbyBagTrade.hpp
  requiredBy:
  - tests/multiset_expansion_08.cpp
  - tests/multiset_expansion_08_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestNearbyBagTrade.hpp
layout: document
title: "\u4E8C\u5217\u306E\u7D76\u5BFE\u5DEE D \u4EE5\u4E0B\u306E\u6DFB\u5B57\u5BFE\
  \u306B\u304A\u3051\u308B\u548C\u306E\u6700\u5927\u5024"
---

別々の二袋から一つずつ選ぶ。選んだ値の絶対差は $D$ 以下でなければならない。 二品の和が最大となる元の添字とその和を返す。

## API

`best_nearby_bag_trade(a,b,d)` は二つの整数列（絶対値が $2^{62}-1$ 以下）と非負64ビット上限から最適な添字と64ビット和を返す。不可能は `nullopt`。

~~~cpp
#include "daily/algorithm/BestNearbyBagTrade.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> a{6,13},b{7,10}; auto z=best_nearby_bag_trade(a,b,3); assert(z && z->sum==23 && z->left==1);
}
~~~

## 正当性と計算量

左の候補 $x$ を固定すると、右の値は $[x-D,x+D]$ に限られる。そのうち最大の値が最適である。右の袋を整列し上端以下の最後の候補を調べ、下端も満たせば比較する。

長さ $N,M$ に対して時間 $O((M+N)\log(M+2))$、空間 $O(M)$。
