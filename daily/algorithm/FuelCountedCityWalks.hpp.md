---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FuelCountedCityWalks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FuelCountedCityWalks.hpp
  bundledCode: "#line 2 \"daily/algorithm/FuelCountedCityWalks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FuelCountedCityWalks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FuelCountedCityWalks.hpp\"\
    \n#include <array>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ fuel_counted_city_walks(std::span<const std::int32_t> x,int s,int t,int fuel,std::uint32_t\
    \ mod) {\n    using namespace transport_detail; const int n=size(x.size());\n\
    \    check(s>=0&&s<n&&t>=0&&t<n&&fuel>=0&&mod!=0);\n    std::vector<std::pair<std::int32_t,int>>\
    \ a;\n    for(int i=0;i<n;++i)a.emplace_back(x[i],i);\n    std::sort(a.begin(),a.end());\n\
    \    std::vector<std::uint64_t> gap(n);int answer_index=-1;\n    for(int i=0;i<n;++i){\n\
    \        if(a[i].second==s) answer_index=i;\n        if(i) {check(a[i-1].first!=a[i].first);gap[i]=static_cast<std::int64_t>(a[i].first)-a[i-1].first;}\n\
    \    }\n    const auto levels=static_cast<std::size_t>(fuel)+1;\n    using Cell=std::array<std::uint32_t,3>;\n\
    \    if(levels>std::vector<Cell>().max_size()/static_cast<std::size_t>(n))throw\
    \ std::length_error(\"fuel DP\");\n    std::vector<Cell> dp(levels*n);\n    for(std::size_t\
    \ f=0;f<levels;++f) for(int i=0;i<n;++i) {\n        auto& z=dp[f*n+i];\n     \
    \   if(i && gap[i]<=f) {\n            const auto& p=dp[(f-static_cast<std::size_t>(gap[i]))*n+i-1];\n\
    \            z[0]=(std::uint64_t(p[0])+p[2])%mod;\n        }\n        if(i+1<n\
    \ && gap[i+1]<=f) {\n            const auto& p=dp[(f-static_cast<std::size_t>(gap[i+1]))*n+i+1];\n\
    \            z[1]=(std::uint64_t(p[1])+p[2])%mod;\n        }\n        z[2]=(std::uint64_t(z[0])+z[1]+(a[i].second==t))%mod;\n\
    \    }\n    return dp[(levels-1)*n+answer_index][2];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FuelCountedCityWalks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FuelCountedCityWalks.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::uint32_t fuel_counted_city_walks(std::span<const\
    \ std::int32_t> x,int s,int t,int fuel,std::uint32_t mod) {\n    using namespace\
    \ transport_detail; const int n=size(x.size());\n    check(s>=0&&s<n&&t>=0&&t<n&&fuel>=0&&mod!=0);\n\
    \    std::vector<std::pair<std::int32_t,int>> a;\n    for(int i=0;i<n;++i)a.emplace_back(x[i],i);\n\
    \    std::sort(a.begin(),a.end());\n    std::vector<std::uint64_t> gap(n);int\
    \ answer_index=-1;\n    for(int i=0;i<n;++i){\n        if(a[i].second==s) answer_index=i;\n\
    \        if(i) {check(a[i-1].first!=a[i].first);gap[i]=static_cast<std::int64_t>(a[i].first)-a[i-1].first;}\n\
    \    }\n    const auto levels=static_cast<std::size_t>(fuel)+1;\n    using Cell=std::array<std::uint32_t,3>;\n\
    \    if(levels>std::vector<Cell>().max_size()/static_cast<std::size_t>(n))throw\
    \ std::length_error(\"fuel DP\");\n    std::vector<Cell> dp(levels*n);\n    for(std::size_t\
    \ f=0;f<levels;++f) for(int i=0;i<n;++i) {\n        auto& z=dp[f*n+i];\n     \
    \   if(i && gap[i]<=f) {\n            const auto& p=dp[(f-static_cast<std::size_t>(gap[i]))*n+i-1];\n\
    \            z[0]=(std::uint64_t(p[0])+p[2])%mod;\n        }\n        if(i+1<n\
    \ && gap[i+1]<=f) {\n            const auto& p=dp[(f-static_cast<std::size_t>(gap[i+1]))*n+i+1];\n\
    \            z[1]=(std::uint64_t(p[1])+p[2])%mod;\n        }\n        z[2]=(std::uint64_t(z[0])+z[1]+(a[i].second==t))%mod;\n\
    \    }\n    return dp[(levels-1)*n+answer_index][2];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FuelCountedCityWalks.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FuelCountedCityWalks.hpp
layout: document
title: "\u4E00\u6B21\u5143\u5168\u7D50\u5408\u30B0\u30E9\u30D5\u306E\u8DDD\u96E2\u548C\
  \u4E88\u7B97\u5185\u306E\u6B69\u9053\u6570"
---

## 問題

数直線上の相異なる都市間を任意に移動でき、1回ごとに座標差の絶対値だけ燃料を使う。燃料予算内で始点から終点に到達して停止する経路列の個数を法 $m$ で求める。

## API

`fuel_counted_city_walks(x,s,t,fuel,mod)` は都市を0始まりの入力順に受け取り、経路数の剰余を返す。同じ都市への自己遷移は不可だが、終点を通りすぎてから戻ってもよい。$s=t$ の空経路も数える。座標は符号付き32ビット、法は任意の正の32ビット整数。

## 計算量

$F$ を燃料として、時間 $O(N\log N+N(F+1))$、領域 $O(N(F+1))$。

## なぜ正しいか

座標を昇順に整列する。左方向の全遷移和は隣の都市への直接遷移と、その隣の都市からさらに左への遷移和に分解できる。どちらも隣との距離だけ減らした燃料状態を参照し、右方向も同様。距離が正なので燃料の昇順で全状態が決まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FuelCountedCityWalks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> x{2,3,6,8,4};
    assert(fuel_counted_city_walks(x,1,3,5,1'000'000'007)==4);
}
~~~
{% endraw %}
