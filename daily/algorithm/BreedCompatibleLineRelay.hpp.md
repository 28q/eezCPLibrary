---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_08.cpp
    title: tests/sequence_transport/batch2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_08.cpp
    title: tests/sequence_transport/official2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BreedCompatibleLineRelay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreedCompatibleLineRelay.hpp
  bundledCode: "#line 2 \"daily/algorithm/BreedCompatibleLineRelay.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BreedCompatibleLineRelay.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BreedCompatibleLineRelay.hpp\"\
    \n#include <deque>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> breed_compatible_line_relay(const std::vector<int>&\
    \ breed,\n    const std::vector<std::vector<int>>& allowed,std::size_t max_states=5000000){\n\
    \    using namespace transport_detail;int n=size(breed.size()),k=size(allowed.size());check(n>0&&k>0);\n\
    \    for(auto& row:allowed){check(size(row.size())==k);bits(row);}for(int b:breed)check(b>=0&&b<k);\n\
    \    if(n==1)return 0;\n    if(static_cast<std::size_t>(n)>max_states/static_cast<std::size_t>(k))throw\
    \ std::length_error(\"relay states\");\n    auto idx=[n](int b,int p){return static_cast<std::size_t>(b)*n+p;};\n\
    \    constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(static_cast<std::size_t>(n)*k,inf);\n\
    \    std::deque<std::pair<std::size_t,U>> q;auto relax=[&](int b,int p,U x,bool\
    \ free){\n        auto s=idx(b,p);if(x>=d[s])return;d[s]=x;if(free)q.emplace_front(s,x);else\
    \ q.emplace_back(s,x);};\n    relax(breed[0],0,0,true);\n    while(!q.empty()){auto\
    \ [s,x]=q.front();q.pop_front();if(x!=d[s])continue;\n        int b=static_cast<int>(s/n),p=static_cast<int>(s%n);\n\
    \        if(p==n-1&&allowed[b][breed[p]])return x;\n        if(p)relax(b,p-1,x+1,false);\n\
    \        if(p+1<n)relax(b,p+1,x+1,false);\n        if(allowed[b][breed[p]])relax(breed[p],p,x,true);}\n\
    \    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreedCompatibleLineRelay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BreedCompatibleLineRelay.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ breed_compatible_line_relay(const std::vector<int>& breed,\n    const std::vector<std::vector<int>>&\
    \ allowed,std::size_t max_states=5000000){\n    using namespace transport_detail;int\
    \ n=size(breed.size()),k=size(allowed.size());check(n>0&&k>0);\n    for(auto&\
    \ row:allowed){check(size(row.size())==k);bits(row);}for(int b:breed)check(b>=0&&b<k);\n\
    \    if(n==1)return 0;\n    if(static_cast<std::size_t>(n)>max_states/static_cast<std::size_t>(k))throw\
    \ std::length_error(\"relay states\");\n    auto idx=[n](int b,int p){return static_cast<std::size_t>(b)*n+p;};\n\
    \    constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(static_cast<std::size_t>(n)*k,inf);\n\
    \    std::deque<std::pair<std::size_t,U>> q;auto relax=[&](int b,int p,U x,bool\
    \ free){\n        auto s=idx(b,p);if(x>=d[s])return;d[s]=x;if(free)q.emplace_front(s,x);else\
    \ q.emplace_back(s,x);};\n    relax(breed[0],0,0,true);\n    while(!q.empty()){auto\
    \ [s,x]=q.front();q.pop_front();if(x!=d[s])continue;\n        int b=static_cast<int>(s/n),p=static_cast<int>(s%n);\n\
    \        if(p==n-1&&allowed[b][breed[p]])return x;\n        if(p)relax(b,p-1,x+1,false);\n\
    \        if(p+1<n)relax(b,p+1,x+1,false);\n        if(allowed[b][breed[p]])relax(breed[p],p,x,true);}\n\
    \    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BreedCompatibleLineRelay.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BreedCompatibleLineRelay.hpp
layout: document
title: "\u7A2E\u985E\u3054\u3068\u306E\u4F1D\u9054\u5236\u9650\u306E\u4E0B\u3067\u4E00\
  \u5217\u306E\u53D7\u53D6\u4EBA\u3078\u6700\u5C11\u6642\u9593\u3067\u4F1D\u8A00\u3059\
  \u308B"
---

## 問題

位置iからjへ伝えるには種類間の許可行列が真で時間は距離。多段中継で端から端へ伝える最少時間。

## API

`breed_compatible_line_relay(breed, allowed, max_states=5000000)`。ラベルは $[0,K)$、相手への伝達許可は $K\times K$ 二値行列。初めから同じ地点なら 0、到達不能なら `nullopt`。状態予算を超えれば `length_error`。

## 計算量

$N$ 地点、$K$ 種で時間・空間 $O(NK+K^2)$（行列の検査を含む）。

## なぜ正しいか

発信品種と現在位置を状態にする。送信中に左右の隣へ一歩進む操作の費用は 1、互換性がある現在地で実際の受取人に渡す操作は 0 で発信品種が切り替わる。任意の中継経路を同費用の状態経路に写せる。逆に状態経路の折り返しは二人の間の直進に短縮できる。終点は単に通過するだけでは受信にならず、終点品種へ渡せる状態の最小値を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BreedCompatibleLineRelay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=breed_compatible_line_relay({0,1,2},{{0,1,0},{0,0,1},{0,0,0}});
    assert(a && *a==2);
}
~~~
{% endraw %}
