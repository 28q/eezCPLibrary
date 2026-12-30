---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/YardRanks.hpp
    title: daily/algorithm/detail/YardRanks.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBeltDispatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBeltDispatch.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularBeltDispatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBeltDispatch.hpp.html\n\
    #line 2 \"daily/algorithm/detail/YardRanks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/YardRanks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/YardRanks.hpp\"\
    \n#include <map>\n#include <optional>\nnamespace eez::daily::transport_detail\
    \ {\ninline std::optional<std::vector<int>> ranks(std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    int n=size(q.size());std::map<int,int>\
    \ pos;\n    for(int i=0;i<n;++i) check(pos.emplace(q[i],i).second);\n    std::vector<int>\
    \ a(n);std::vector<char> seen(n);\n    for(int i=0;i<n;++i){auto it=pos.find(p[i]);if(it==pos.end())return\
    \ std::nullopt;\n        a[i]=it->second;check(!seen[a[i]]);seen[a[i]]=1;}\n \
    \   return a;\n}\n}\n#line 4 \"daily/algorithm/CircularBeltDispatch.hpp\"\nnamespace\
    \ eez::daily {\nstruct CircularBeltPlan {std::uint64_t rotations=0;std::vector<int>\
    \ turns;};\n// A rotation advances the live front by one car in either direction;\
    \ pop only at the front.\ninline std::optional<CircularBeltPlan> circular_belt_dispatch(std::span<const\
    \ int> p,std::span<const int> q){\n    auto r=transport_detail::ranks(p,q);if(!r)return\
    \ std::nullopt;\n    const auto n=r->size();std::vector<int> bit(n+1),pos(n);\n\
    \    for(std::size_t i=1;i<=n;++i){bit[i]=int(i&-i);pos[(*r)[i-1]]=static_cast<int>(i-1);}\n\
    \    auto sum=[&](std::size_t i){int s=0;for(;i;i-=i&-i)s+=bit[i];return s;};\n\
    \    int f=0;CircularBeltPlan ans;\n    for(std::size_t j=0;j<n;++j){int k=sum(pos[j]);const\
    \ int live=static_cast<int>(n-j);\n        int cw=k-f;if(cw<0)cw+=live;int turn=cw<=live-cw?cw:cw-live;\n\
    \        ans.rotations+=static_cast<std::uint64_t>(turn>=0?turn:-turn);ans.turns.push_back(turn);\n\
    \        for(auto i=std::size_t(pos[j])+1;i<=n;i+=i&-i)--bit[i];\n        f=k==live-1?0:k;\n\
    \    }\n    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBeltDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBeltDispatch.hpp.html\n\
    #include \"detail/YardRanks.hpp\"\nnamespace eez::daily {\nstruct CircularBeltPlan\
    \ {std::uint64_t rotations=0;std::vector<int> turns;};\n// A rotation advances\
    \ the live front by one car in either direction; pop only at the front.\ninline\
    \ std::optional<CircularBeltPlan> circular_belt_dispatch(std::span<const int>\
    \ p,std::span<const int> q){\n    auto r=transport_detail::ranks(p,q);if(!r)return\
    \ std::nullopt;\n    const auto n=r->size();std::vector<int> bit(n+1),pos(n);\n\
    \    for(std::size_t i=1;i<=n;++i){bit[i]=int(i&-i);pos[(*r)[i-1]]=static_cast<int>(i-1);}\n\
    \    auto sum=[&](std::size_t i){int s=0;for(;i;i-=i&-i)s+=bit[i];return s;};\n\
    \    int f=0;CircularBeltPlan ans;\n    for(std::size_t j=0;j<n;++j){int k=sum(pos[j]);const\
    \ int live=static_cast<int>(n-j);\n        int cw=k-f;if(cw<0)cw+=live;int turn=cw<=live-cw?cw:cw-live;\n\
    \        ans.rotations+=static_cast<std::uint64_t>(turn>=0?turn:-turn);ans.turns.push_back(turn);\n\
    \        for(auto i=std::size_t(pos[j])+1;i<=n;i+=i&-i)--bit[i];\n        f=k==live-1?0:k;\n\
    \    }\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/YardRanks.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularBeltDispatch.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularBeltDispatch.hpp
layout: document
title: "\u5FAA\u74B0\u5217\u306E\u56DE\u8EE2\u3068\u524A\u9664\u306B\u3088\u308B\u6307\
  \u5B9A\u9806\u5217\u306E\u53D6\u5F97"
---

## 問題

異なる番号の荷物が円形に並ぶ。ベルトを左右へ1つずつ回して先頭を取り出し、全荷物を $Q$ の順に取り出す最少回転数を求める。

## API

`circular_belt_dispatch(p,q)` は最少回転数・各取り出し前の符号付き回転量を返す。

取り出し後は元の円周順で次の荷物が先頭となる。正は現在先頭を末尾へ送る回転、負は逆方向。取り出し自体は回転に数えない。

車両番号は各列内で相異なること。長さまたは番号集合の不一致は `nullopt`。

## 計算量

$N$ は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

対象の現在順位をFenwick木で求め、生存数を法とする前後の距離の小さい方を選ぶ。どちら向きに到達しても取り出した後の円順と先頭が同じなので、各回の局所最短は全体最短でもある。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularBeltDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,4}, q{4,2,3,1};
    auto s=circular_belt_dispatch(p,q); assert(s && s->rotations==2);
}
~~~
{% endraw %}
