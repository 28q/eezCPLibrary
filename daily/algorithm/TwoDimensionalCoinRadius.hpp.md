---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDimensionalCoinRadius.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDimensionalCoinRadius.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoDimensionalCoinRadius.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDimensionalCoinRadius.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<std::size_t>> two_dimensional_coin_radius(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> coins,std::uint32_t r,std::size_t state_limit=4000000){\n\
    \    using U=std::uint64_t;if(!r)return std::vector<std::size_t>{};U axis=U(r)+1;if(axis>state_limit/axis)throw\
    \ std::length_error(\"disk state budget\");std::size_t sz=std::size_t(axis*axis);\n\
    \    std::vector<std::size_t> from(sz,sz),which(sz),queue{0};from[0]=0;U goal=U(r)*r;for(std::size_t\
    \ h=0;h<queue.size();++h){auto id=queue[h];U x=id/axis,y=id%axis;\n        for(std::size_t\
    \ c=0;c<coins.size();++c){auto [dx,dy]=coins[c];U u=x+dx,v=y+dy;if(u>r||v>r)continue;U\
    \ cmp=goal-u*u;if(v*v>cmp)continue;\n            auto j=std::size_t(u*axis+v);if(from[j]!=sz)continue;from[j]=id;which[j]=c;if(v*v==cmp){std::vector<std::size_t>\
    \ path;for(auto i=j;i;i=from[i])path.push_back(which[i]);std::reverse(path.begin(),path.end());return\
    \ path;}queue.push_back(j);}}\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDimensionalCoinRadius.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDimensionalCoinRadius.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<std::size_t>> two_dimensional_coin_radius(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> coins,std::uint32_t r,std::size_t state_limit=4000000){\n\
    \    using U=std::uint64_t;if(!r)return std::vector<std::size_t>{};U axis=U(r)+1;if(axis>state_limit/axis)throw\
    \ std::length_error(\"disk state budget\");std::size_t sz=std::size_t(axis*axis);\n\
    \    std::vector<std::size_t> from(sz,sz),which(sz),queue{0};from[0]=0;U goal=U(r)*r;for(std::size_t\
    \ h=0;h<queue.size();++h){auto id=queue[h];U x=id/axis,y=id%axis;\n        for(std::size_t\
    \ c=0;c<coins.size();++c){auto [dx,dy]=coins[c];U u=x+dx,v=y+dy;if(u>r||v>r)continue;U\
    \ cmp=goal-u*u;if(v*v>cmp)continue;\n            auto j=std::size_t(u*axis+v);if(from[j]!=sz)continue;from[j]=id;which[j]=c;if(v*v==cmp){std::vector<std::size_t>\
    \ path;for(auto i=j;i;i=from[i])path.push_back(which[i]);std::reverse(path.begin(),path.end());return\
    \ path;}queue.push_back(j);}}\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoDimensionalCoinRadius.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoDimensionalCoinRadius.hpp
layout: document
title: "\u4E8C\u6210\u5206\u306E\u786C\u8CA8\u3092\u91CD\u306D\u3066\u6307\u5B9A\u534A\
  \u5F84\u306B\u5C4A\u304F\u6700\u5C11\u679A\u6570\u3092\u6C42\u3081\u308B"
---

硬貨は二つの非負成分を持つ。各種類を何枚でも選び、成分別に合計した座標を $(x,y)$ とする。  $x^2+y^2=R^2$ に届く最少枚数と使った硬貨の種類列を返す。

## API

`two_dimensional_coin_radius(coins,r,state_limit=4000000)`。`nullopt` は到達不能。0半径は空手順。成分0の硬貨も許す。$(R+1)^2$ 状態を確保できない上限では `length_error`。

~~~cpp
#include "daily/algorithm/TwoDimensionalCoinRadius.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> c{ {1,2},{2,2} }; auto p=two_dimensional_coin_radius(c,5); assert(p && p->size()==2);
}
~~~

## 正当性と計算量

原点から硬貨一枚を足す辺の重みは全て1。非負成分しか足さないため、既に目標円の外側の座標から円周には戻れず捨ててよい。内側の座標を幅優先に探索して最初に円周に届く経路が最短である。

硬貨種類数 $M$ として時間 $O((M+1)(R+1)^2)$、空間 $O((R+1)^2)$。
