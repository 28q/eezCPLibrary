---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_14.cpp
    title: tests/multiset_expansion_14.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_14_samples.cpp
    title: tests/multiset_expansion_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoFacedDistinctDisplays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoFacedDistinctDisplays.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoFacedDistinctDisplays.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoFacedDistinctDisplays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::size_t two_faced_distinct_displays(std::span<const\
    \ std::pair<std::int64_t,std::int64_t>> cards){\n    std::map<std::int64_t,std::size_t>\
    \ id;for(auto [a,b]:cards){id.emplace(a,0);id.emplace(b,0);}std::size_t n=0;for(auto&kv:id)kv.second=n++;\n\
    \    std::vector<std::size_t> parent(n),size(n,1),edges(n);std::iota(parent.begin(),parent.end(),std::size_t(0));\n\
    \    auto root=[&](std::size_t x){while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}return\
    \ x;};\n    for(auto [a,b]:cards){auto u=root(id.at(a)),v=root(id.at(b));if(u!=v){if(size[u]<size[v])std::swap(u,v);parent[v]=u;size[u]+=size[v];edges[u]+=edges[v];}++edges[u];}\n\
    \    std::size_t out=0;for(std::size_t i=0;i<n;++i)if(parent[i]==i)out+=std::min(size[i],edges[i]);return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoFacedDistinctDisplays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoFacedDistinctDisplays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::size_t two_faced_distinct_displays(std::span<const\
    \ std::pair<std::int64_t,std::int64_t>> cards){\n    std::map<std::int64_t,std::size_t>\
    \ id;for(auto [a,b]:cards){id.emplace(a,0);id.emplace(b,0);}std::size_t n=0;for(auto&kv:id)kv.second=n++;\n\
    \    std::vector<std::size_t> parent(n),size(n,1),edges(n);std::iota(parent.begin(),parent.end(),std::size_t(0));\n\
    \    auto root=[&](std::size_t x){while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}return\
    \ x;};\n    for(auto [a,b]:cards){auto u=root(id.at(a)),v=root(id.at(b));if(u!=v){if(size[u]<size[v])std::swap(u,v);parent[v]=u;size[u]+=size[v];edges[u]+=edges[v];}++edges[u];}\n\
    \    std::size_t out=0;for(std::size_t i=0;i<n;++i)if(parent[i]==i)out+=std::min(size[i],edges[i]);return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoFacedDistinctDisplays.hpp
  requiredBy:
  - tests/multiset_expansion_14_samples.cpp
  - tests/multiset_expansion_14.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoFacedDistinctDisplays.hpp
layout: document
title: "\u4E8C\u8272\u306E\u9762\u304C\u3042\u308B\u5168\u3066\u306E\u672D\u306B\u3064\
  \u3044\u3066\u4E00\u9762\u3092\u9078\u3073\u3001\u898B\u3048\u308B\u8272\u6570\u3092\
  \u6700\u5927\u5316\u3059\u308B"
---

各札の表と裏に色番号が一つずつ書かれている。札ごとに見せる面を独立に一つ選ぶ。 同時に見える異なる色の最大数を求める。

## API

`two_faced_distinct_displays(cards)` は符号付き64ビットの色番号対を受け取る。両面同色・同型の札の重複も可。

~~~cpp
#include "daily/algorithm/TwoFacedDistinctDisplays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int64_t,std::int64_t>> a{ {1,2},{2,3},{2,2} }; assert(two_faced_distinct_displays(a)==3);
}
~~~

## 正当性と計算量

色を頂点、札を無向辺とする。連結成分の辺数を $E$、頂点数を $V$ とすれば上限は $\min(E,V)$。木は根以外の各頂点に親辺を向ければ $V-1$ 色。サイクルがあれば周上は循環方向を向け、外側へ木を伸ばせば全 $V$ 色になる。自己ループ・二重辺も同様。

札数 $N$ として座標圧縮と成分合算を含め時間 $O(N\log N)$、空間 $O(N)$。
