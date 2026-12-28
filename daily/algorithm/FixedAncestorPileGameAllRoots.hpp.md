---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_41.cpp
    title: tests/sequence_transport/batch2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_41.cpp
    title: tests/sequence_transport/official2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedAncestorPileGameAllRoots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedAncestorPileGameAllRoots.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedAncestorPileGameAllRoots.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FixedAncestorPileGameAllRoots.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FixedAncestorPileGameAllRoots.hpp\"\
    \n\nnamespace eez::daily {\nstruct FixedAncestorPileGameAllRoots {\n    static\
    \ std::vector<bool> first_wins(const std::vector<int>& p,const std::vector<std::uint64_t>&\
    \ piles,int k){\n        transport_detail::Tree t(p);transport_detail::check(k>0&&p.size()==piles.size());\n\
    \        std::vector<bool> ans(t.n);if(k>=t.n)return ans;\n        std::size_t\
    \ m=2*std::size_t(k);using U=std::uint64_t;\n        std::vector<std::vector<U>>\
    \ down(t.n,std::vector<U>(m)),all(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ u=*it;down[u][0]^=piles[u];\n            for(int v:t.child[u])for(std::size_t\
    \ j=0;j<m;++j)down[u][(j+1)%m]^=down[v][j];}\n        all[t.root]=down[t.root];for(int\
    \ u:t.order){U x=0;for(std::size_t j=k;j<m;++j)x^=all[u][j];ans[u]=x!=0;\n   \
    \         for(int v:t.child[u]){all[v]=down[v];for(std::size_t j=0;j<m;++j)all[v][(j+1)%m]^=all[u][j]^down[v][(j+m-1)%m];}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedAncestorPileGameAllRoots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedAncestorPileGameAllRoots.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct FixedAncestorPileGameAllRoots\
    \ {\n    static std::vector<bool> first_wins(const std::vector<int>& p,const std::vector<std::uint64_t>&\
    \ piles,int k){\n        transport_detail::Tree t(p);transport_detail::check(k>0&&p.size()==piles.size());\n\
    \        std::vector<bool> ans(t.n);if(k>=t.n)return ans;\n        std::size_t\
    \ m=2*std::size_t(k);using U=std::uint64_t;\n        std::vector<std::vector<U>>\
    \ down(t.n,std::vector<U>(m)),all(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ u=*it;down[u][0]^=piles[u];\n            for(int v:t.child[u])for(std::size_t\
    \ j=0;j<m;++j)down[u][(j+1)%m]^=down[v][j];}\n        all[t.root]=down[t.root];for(int\
    \ u:t.order){U x=0;for(std::size_t j=k;j<m;++j)x^=all[u][j];ans[u]=x!=0;\n   \
    \         for(int v:t.child[u]){all[v]=down[v];for(std::size_t j=0;j<m;++j)all[v][(j+1)%m]^=all[u][j]^down[v][(j+m-1)%m];}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FixedAncestorPileGameAllRoots.hpp
  requiredBy:
  - tests/sequence_transport/official2_41.cpp
  - tests/sequence_transport/batch2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedAncestorPileGameAllRoots.hpp
layout: document
title: "\u8377\u7269\u3092\u6307\u5B9A\u6BB5\u6570\u4E0A\u306E\u7956\u5148\u3078\u79FB\
  \u3059\u30B2\u30FC\u30E0\u306E\u6839\u5225\u52DD\u6557"
---

## 問題

一つの山から好きな正数の荷物を指定段数上の祖先へ移す。全ての根の選択について交互ゲームの勝者を求める。

## API

`first_wins(parent,piles,k)`。個数は非負の 64 ビット整数、$K>0$。

## 計算量

時間・空間 $O(NK)$。$K\ge N$ なら $O(N)$。

## なぜ正しいか

深さを長さ $K$ の帯に分け、奇数番目の帯にある山の XOR を考える。0 なら一手で寄与する山が一つだけ増減し、必ず非零になる。非零なら通常の Nim のように奇数帯の山を一つ減らして 0 にできる。距離の $2K$ による剰余別の XOR を持ち、根を隣に移して全根を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FixedAncestorPileGameAllRoots.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((FixedAncestorPileGameAllRoots::first_wins({-1,0,1},{1,0,0},1)==std::vector<bool>{false,true,false}));
}
~~~
{% endraw %}
