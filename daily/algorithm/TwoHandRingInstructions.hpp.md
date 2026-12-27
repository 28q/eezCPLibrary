---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_09.cpp
    title: tests/sequence_transport/batch2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_09.cpp
    title: tests/sequence_transport/official2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHandRingInstructions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHandRingInstructions.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoHandRingInstructions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHandRingInstructions.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TwoHandRingInstructions.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t two_hand_ring_instructions(int\
    \ n,int left,int right,const std::vector<std::pair<int,int>>& orders){\n    using\
    \ namespace transport_detail;check(n>=3&&left>=0&&left<n&&right>=0&&right<n&&left!=right);size(orders.size());\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>dp(n,hi),next(n,hi);dp[right]=0;int\
    \ last_hand=0,last_pos=left;\n    auto steps=[n](int a,int b,int dir){int x=dir==1?b-a:a-b;return\
    \ x<0?x+n:x;};\n    for(auto [hand,target]:orders){check((hand==0||hand==1)&&target>=0&&target<n);std::fill(next.begin(),next.end(),hi);\n\
    \        for(int i=0;i<n;++i)if(dp[i]!=hi){int a=last_hand==hand?last_pos:i,b=last_hand==hand?i:last_pos;\n\
    \            for(int dir:{1,-1}){int go=steps(a,target,dir),block=steps(a,b,dir),p=b;U\
    \ extra=0;\n                if(block<=go){p=dir==1?(target+1==n?0:target+1):(target?target-1:n-1);extra=U(go-block)+1;}\n\
    \                next[p]=std::min(next[p],dp[i]+go+extra);}}\n        dp.swap(next);last_hand=hand;last_pos=target;}\n\
    \    return *std::min_element(dp.begin(),dp.end());\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHandRingInstructions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHandRingInstructions.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t two_hand_ring_instructions(int n,int left,int right,const\
    \ std::vector<std::pair<int,int>>& orders){\n    using namespace transport_detail;check(n>=3&&left>=0&&left<n&&right>=0&&right<n&&left!=right);size(orders.size());\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>dp(n,hi),next(n,hi);dp[right]=0;int\
    \ last_hand=0,last_pos=left;\n    auto steps=[n](int a,int b,int dir){int x=dir==1?b-a:a-b;return\
    \ x<0?x+n:x;};\n    for(auto [hand,target]:orders){check((hand==0||hand==1)&&target>=0&&target<n);std::fill(next.begin(),next.end(),hi);\n\
    \        for(int i=0;i<n;++i)if(dp[i]!=hi){int a=last_hand==hand?last_pos:i,b=last_hand==hand?i:last_pos;\n\
    \            for(int dir:{1,-1}){int go=steps(a,target,dir),block=steps(a,b,dir),p=b;U\
    \ extra=0;\n                if(block<=go){p=dir==1?(target+1==n?0:target+1):(target?target-1:n-1);extra=U(go-block)+1;}\n\
    \                next[p]=std::min(next[p],dp[i]+go+extra);}}\n        dp.swap(next);last_hand=hand;last_pos=target;}\n\
    \    return *std::min_element(dp.begin(),dp.end());\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoHandRingInstructions.hpp
  requiredBy:
  - tests/sequence_transport/batch2_09.cpp
  - tests/sequence_transport/official2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoHandRingInstructions.hpp
layout: document
title: "\u4E8C\u3064\u306E\u624B\u3092\u885D\u7A81\u3055\u305B\u305A\u5186\u5468\u306E\
  \u6307\u5B9A\u4F4D\u7F6E\u3078\u9806\u306B\u5230\u9054\u3055\u305B\u308B"
---

## 問題

円周上で異なる位置にある左右の手を隣接位置に動かす。指定された手を順に指定位置へ置く最少総手数。

## API

`two_hand_ring_instructions(n, left, right, orders)`。$N\ge3$。命令は `(0=左 または 1=右, 到達位置)` の列。手を交差・重複させず、指定外の手も動かせる。返り値は `uint64_t`。

## 計算量

$N$ 個の位置、$Q$ 個の命令に対して時間 $O(NQ+N)$、空間 $O(N)$。

## なぜ正しいか

命令直後は指定の手の位置が固定なので、もう一方の位置だけを状態にする。指定の手が向かう二方向を試す。進路上に相手がいれば、目標のすぐ先まで同じ向きに退かせる最少距離を払う。相手をさらに余分に動かす手は命令達成後に繰り越せる。円を直線に展開すると二手の順序は変わらず、指定の手の折り返しや一周以上の余分な移動を省いても、上記の終了位置から元の位置への差だけで追随できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoHandRingInstructions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(two_hand_ring_instructions(4,0,1,{{0,1},{1,3}})==3);
}
~~~
{% endraw %}
