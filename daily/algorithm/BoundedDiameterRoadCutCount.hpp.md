---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_16.cpp
    title: tests/sequence_transport/batch2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_16.cpp
    title: tests/sequence_transport/official2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterRoadCutCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedDiameterRoadCutCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedDiameterRoadCutCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterRoadCutCount.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BoundedDiameterRoadCutCount.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t bounded_diameter_road_cut_count(const\
    \ std::vector<int>& p,int diameter,std::uint32_t mod){\n    using namespace transport_detail;Tree\
    \ t(p);check(diameter>=0 && mod);diameter=std::min(diameter,t.n-1);\n    std::vector<std::vector<U>>\
    \ dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;dp[v]={1%mod};\n\
    \        for(int u:t.child[v]){auto& a=dp[v];auto& b=dp[u];int A=size(a.size()),B=size(b.size());\n\
    \            std::vector<U> next(std::max(A,std::min(diameter+1,B+1)));U sum=0;for(U\
    \ x:b)sum=(sum+x)%mod;\n            for(int i=0;i<A;++i){next[i]=(next[i]+a[i]*sum)%mod;\n\
    \                for(int j=0;j<B && j<diameter-i;++j){int h=std::max(i,j+1);next[h]=(next[h]+a[i]*b[j])%mod;}}\n\
    \            a.swap(next);std::vector<U>().swap(b);\n        }\n    }\n    U ans=0;for(U\
    \ x:dp[t.root])ans=(ans+x)%mod;return static_cast<std::uint32_t>(ans);\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedDiameterRoadCutCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterRoadCutCount.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ bounded_diameter_road_cut_count(const std::vector<int>& p,int diameter,std::uint32_t\
    \ mod){\n    using namespace transport_detail;Tree t(p);check(diameter>=0 && mod);diameter=std::min(diameter,t.n-1);\n\
    \    std::vector<std::vector<U>> dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;dp[v]={1%mod};\n        for(int u:t.child[v]){auto& a=dp[v];auto& b=dp[u];int\
    \ A=size(a.size()),B=size(b.size());\n            std::vector<U> next(std::max(A,std::min(diameter+1,B+1)));U\
    \ sum=0;for(U x:b)sum=(sum+x)%mod;\n            for(int i=0;i<A;++i){next[i]=(next[i]+a[i]*sum)%mod;\n\
    \                for(int j=0;j<B && j<diameter-i;++j){int h=std::max(i,j+1);next[h]=(next[h]+a[i]*b[j])%mod;}}\n\
    \            a.swap(next);std::vector<U>().swap(b);\n        }\n    }\n    U ans=0;for(U\
    \ x:dp[t.root])ans=(ans+x)%mod;return static_cast<std::uint32_t>(ans);\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BoundedDiameterRoadCutCount.hpp
  requiredBy:
  - tests/sequence_transport/official2_16.cpp
  - tests/sequence_transport/batch2_16.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedDiameterRoadCutCount.hpp
layout: document
title: "\u5404\u9023\u7D50\u6210\u5206\u306E\u76F4\u5F84\u304C D \u4EE5\u4E0B\u3068\
  \u306A\u308B\u6728\u306E\u8FBA\u524A\u9664\u96C6\u5408\u6570"
---

## 問題

木と直径上限 D に対し、道路を外して各成分の直径を D 以下にする切断集合の個数を求める。

## API

`bounded_diameter_road_cut_count(parent, diameter, mod)`。無重みの木、非負の上限、正の `uint32_t` の法。最少カットを一つ返す `partition_tree_diameter` とは別の計数問題。

## 計算量

時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

子を順に組み込む。親側・子側の部分木はいずれも内部で上限を満たしており、境界頂点を含む成分の高さだけ残せばよい。辺を切れば親の状態は不変。残すと子側と親側の最長高さの和に 1 を足した値が新たな跨ぎ直径になる。併合する二群のサイズの積の総和は、各頂点対を初めて同群にする時に課金して $O(N^2)$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedDiameterRoadCutCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(bounded_diameter_road_cut_count({-1,0,1},1,100)==3);
}
~~~
{% endraw %}
