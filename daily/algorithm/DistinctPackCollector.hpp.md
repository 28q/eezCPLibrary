---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctPackCollector.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctPackCollector.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctPackCollector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctPackCollector.hpp.html\n\
    #include <algorithm>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<long double> distinct_pack_collector(unsigned\
    \ types,unsigned per_pack){\n    if(per_pack>types||types>250)throw std::invalid_argument(\"\
    0 <= pack <= types <= 250\");\n    if(!types)return 0.L;\n    if(!per_pack)return\
    \ std::nullopt;\n    std::vector<std::vector<long double>> comb(types+1,std::vector<long\
    \ double>(types+1));comb[0][0]=1;\n    for(unsigned n=1;n<=types;++n){comb[n][0]=1;for(unsigned\
    \ j=1;j<=n;++j)comb[n][j]=comb[n-1][j]+comb[n-1][j-1];}\n    std::vector<long\
    \ double> e(types+1);for(auto i=types;i-->0;){long double num=comb[types][per_pack],den=0;\n\
    \        for(unsigned j=1;j<=std::min(types-i,per_pack);++j){auto w=comb[types-i][j]*comb[i][per_pack-j];num+=w*e[i+j];den+=w;}e[i]=num/den;}return\
    \ e[0];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctPackCollector.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctPackCollector.hpp.html\n\
    #include <algorithm>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<long double> distinct_pack_collector(unsigned\
    \ types,unsigned per_pack){\n    if(per_pack>types||types>250)throw std::invalid_argument(\"\
    0 <= pack <= types <= 250\");\n    if(!types)return 0.L;\n    if(!per_pack)return\
    \ std::nullopt;\n    std::vector<std::vector<long double>> comb(types+1,std::vector<long\
    \ double>(types+1));comb[0][0]=1;\n    for(unsigned n=1;n<=types;++n){comb[n][0]=1;for(unsigned\
    \ j=1;j<=n;++j)comb[n][j]=comb[n-1][j]+comb[n-1][j-1];}\n    std::vector<long\
    \ double> e(types+1);for(auto i=types;i-->0;){long double num=comb[types][per_pack],den=0;\n\
    \        for(unsigned j=1;j<=std::min(types-i,per_pack);++j){auto w=comb[types-i][j]*comb[i][per_pack-j];num+=w*e[i+j];den+=w;}e[i]=num/den;}return\
    \ e[0];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctPackCollector.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctPackCollector.hpp
layout: document
title: "\u4E00\u30D1\u30C3\u30AF\u5185\u306F\u91CD\u8907\u306A\u3057\u306E\u30AB\u30FC\
  \u30C9\u3092\u8CB7\u3044\u8DB3\u3057\u3001\u5168\u7A2E\u985E\u304C\u96C6\u307E\u308B\
  \u671F\u5F85\u30D1\u30C3\u30AF\u6570\u3092\u6C42\u3081\u308B"
---

全 $C$ 種類から異なる $D$ 種を一様に選んだカードが一パックに入る。パック同士は独立で、初期所持は0種類。 全種類がそろうまでに買うパック数の期待値を返す。

## API

`distinct_pack_collector(types,per_pack)`。$0\le D\le C\le250$。空のパックでは非空の集合を集められないため `nullopt`。

~~~cpp
#include "daily/algorithm/DistinctPackCollector.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(distinct_pack_collector(2,1)==3.L && distinct_pack_collector(5,5)==1.L);
}
~~~

## 正当性と計算量

$i$ 種所持時に新たに $j$ 種を得るパック数は $w_j=\binom{C-i}j\binom i{D-j}$。$j=0$ だけが自己ループなので、$E_i=(\binom CD+\sum_{j>0}w_j E_{i+j})/\sum_{j>0}w_j$。分母は正の項を直接足し、近い浮動小数の引き算を避ける。

時間 $O(C^2)$、空間 $O(C^2)$。
