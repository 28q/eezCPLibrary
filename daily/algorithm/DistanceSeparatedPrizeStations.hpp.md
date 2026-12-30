---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistanceSeparatedPrizeStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistanceSeparatedPrizeStations.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistanceSeparatedPrizeStations.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/DistanceSeparatedPrizeStations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DistanceSeparatedPrizeStations.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t distance_separated_prize_stations(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& prize,std::uint32_t k){\n\
    \    using namespace transport_detail;Tree t(p);check(p.size()==prize.size());if(k>=static_cast<std::uint32_t>(t.n-1))return\
    \ *std::max_element(prize.begin(),prize.end());\n    int d=static_cast<int>(k)+1;using\
    \ I=std::int64_t;using A=std::vector<I>;std::vector<A> f(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;A a(static_cast<std::size_t>(d)+1,-1);a[0]=prize[v];a[d]=0;\n        for(int\
    \ u:t.child[v]){A b(a.size(),-1);for(int i=0;i<=d;++i){int j=i==d?d:i+1;b[j]=std::max(b[j],f[u][i]);}\n\
    \            A sa=a,sb=b,nx(a.size(),-1);for(int i=d-1;i>=0;--i){sa[i]=std::max(sa[i],sa[i+1]);sb[i]=std::max(sb[i],sb[i+1]);}\n\
    \            for(int i=0;i<=d;++i){int l=std::max(i,d-i);if(a[i]>=0 && sb[l]>=0)nx[i]=a[i]+sb[l];if(b[i]>=0\
    \ && sa[l]>=0)nx[i]=std::max(nx[i],b[i]+sa[l]);}\n            a.swap(nx);A().swap(f[u]);}f[v]=std::move(a);}\n\
    \    return static_cast<U>(*std::max_element(f[t.root].begin(),f[t.root].end()));\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistanceSeparatedPrizeStations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistanceSeparatedPrizeStations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ distance_separated_prize_stations(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ prize,std::uint32_t k){\n    using namespace transport_detail;Tree t(p);check(p.size()==prize.size());if(k>=static_cast<std::uint32_t>(t.n-1))return\
    \ *std::max_element(prize.begin(),prize.end());\n    int d=static_cast<int>(k)+1;using\
    \ I=std::int64_t;using A=std::vector<I>;std::vector<A> f(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;A a(static_cast<std::size_t>(d)+1,-1);a[0]=prize[v];a[d]=0;\n        for(int\
    \ u:t.child[v]){A b(a.size(),-1);for(int i=0;i<=d;++i){int j=i==d?d:i+1;b[j]=std::max(b[j],f[u][i]);}\n\
    \            A sa=a,sb=b,nx(a.size(),-1);for(int i=d-1;i>=0;--i){sa[i]=std::max(sa[i],sa[i+1]);sb[i]=std::max(sb[i],sb[i+1]);}\n\
    \            for(int i=0;i<=d;++i){int l=std::max(i,d-i);if(a[i]>=0 && sb[l]>=0)nx[i]=a[i]+sb[l];if(b[i]>=0\
    \ && sa[l]>=0)nx[i]=std::max(nx[i],b[i]+sa[l]);}\n            a.swap(nx);A().swap(f[u]);}f[v]=std::move(a);}\n\
    \    return static_cast<U>(*std::max_element(f[t.root].begin(),f[t.root].end()));\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DistanceSeparatedPrizeStations.hpp
  requiredBy:
  - tests/sequence_transport/official2_22.cpp
  - tests/sequence_transport/batch2_22.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistanceSeparatedPrizeStations.hpp
layout: document
title: "\u9802\u70B9\u5BFE\u8DDD\u96E2\u304C K \u3088\u308A\u5927\u304D\u3044\u6728\
  \u306E\u6700\u5927\u91CD\u307F\u9802\u70B9\u96C6\u5408"
---

## 問題

賞品付き木に対し、選んだ二駅の辺距離が全て K より大きくなるように駅を選ぶ。最大賞品合計を求める。

## API

`distance_separated_prize_stations(parent,prize,k)`。賞品は非負 32 bit、距離上限 $k$ は非負。$k=0$ なら全駅を選べる。

## 計算量

$D=\min(N,K+1)$ として時間・空間 $O(ND)$。$K\ge N-1$ は時間・空間 $O(N)$。

## なぜ正しいか

各部分木から選ぶとき、根から最近の選択駅までの距離を $K+1$ で打ち切って状態にする（未選択も打切り値）。二つの子グループ間で最も近い一対は両側の最近距離の和なので、その和が $K$ を超える場合だけ合併できる。合併後の最近距離を固定すると片側は等号、他方は下限のみになり、後方最大値を使えば一段 $O(D)$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DistanceSeparatedPrizeStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(distance_separated_prize_stations({-1,0,1,2},{2,4,3,5},1)==9);
}
~~~
{% endraw %}
