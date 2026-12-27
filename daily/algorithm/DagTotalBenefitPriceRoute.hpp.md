---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_32.cpp
    title: tests/sequence_transport/batch2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_32.cpp
    title: tests/sequence_transport/official2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DagTotalBenefitPriceRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DagTotalBenefitPriceRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/DagTotalBenefitPriceRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DagTotalBenefitPriceRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DagTotalBenefitPriceRoute.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct DagTotalBenefitPriceRoute\
    \ {\n    struct Edge{int from,to;std::uint32_t benefit,price;};\n    static std::optional<long\
    \ double> maximum(int n,std::span<const Edge> edges,int s,int t,int rounds=80){\n\
    \        using transport_detail::check;check(0<=s&&s<t&&t<n&&rounds>0);std::vector<std::vector<Edge>>g(n);long\
    \ double lo=0,hi=0;\n        for(auto e:edges){check(0<=e.from&&e.from<e.to&&e.to<n&&e.price>0);g[e.from].push_back(e);hi=std::max(hi,static_cast<long\
    \ double>(e.benefit)/e.price);}\n        auto test=[&](long double x){std::vector<long\
    \ double>dp(n,-std::numeric_limits<long double>::infinity());dp[s]=0;\n      \
    \      for(int i=s;i<t;++i)for(auto e:g[i])dp[e.to]=std::max(dp[e.to],dp[i]+e.benefit-x*e.price);\n\
    \            return dp[t]>=0;};\n        if(!test(0))return {};\n        for(int\
    \ i=0;i<rounds;++i){auto m=(lo+hi)/2;if(m==lo||m==hi)break;if(test(m))lo=m;else\
    \ hi=m;}\n        return lo;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DagTotalBenefitPriceRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DagTotalBenefitPriceRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct DagTotalBenefitPriceRoute {\n    struct Edge{int from,to;std::uint32_t\
    \ benefit,price;};\n    static std::optional<long double> maximum(int n,std::span<const\
    \ Edge> edges,int s,int t,int rounds=80){\n        using transport_detail::check;check(0<=s&&s<t&&t<n&&rounds>0);std::vector<std::vector<Edge>>g(n);long\
    \ double lo=0,hi=0;\n        for(auto e:edges){check(0<=e.from&&e.from<e.to&&e.to<n&&e.price>0);g[e.from].push_back(e);hi=std::max(hi,static_cast<long\
    \ double>(e.benefit)/e.price);}\n        auto test=[&](long double x){std::vector<long\
    \ double>dp(n,-std::numeric_limits<long double>::infinity());dp[s]=0;\n      \
    \      for(int i=s;i<t;++i)for(auto e:g[i])dp[e.to]=std::max(dp[e.to],dp[i]+e.benefit-x*e.price);\n\
    \            return dp[t]>=0;};\n        if(!test(0))return {};\n        for(int\
    \ i=0;i<rounds;++i){auto m=(lo+hi)/2;if(m==lo||m==hi)break;if(test(m))lo=m;else\
    \ hi=m;}\n        return lo;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DagTotalBenefitPriceRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_32.cpp
  - tests/sequence_transport/official2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DagTotalBenefitPriceRoute.hpp
layout: document
title: "\u524D\u5411\u304D\u8DEF\u7DDA\u306B\u304A\u3051\u308B\u7DCF\u4FBF\u76CA\u5BFE\
  \u7DCF\u8CBB\u7528\u6BD4\u306E\u6700\u5927\u5316"
---

## 問題

番号の増加方向に進む各区間の便益と正の費用が与えられる。指定駅間の経路の総便益を総費用で割った最大値を求める。

## API

`maximum(n, edges, s, t, rounds=80)`。`Edge{from,to,benefit,price}` は $from<to$、費用正、便益非負。$s<t$。`long double` の二分探索による近似であり、厳密分数ではない。

## 計算量

反復回数 $I$ として時間 $O((N+M)I)$、空間 $O(N+M)$。

## なぜ正しいか

試行比率を $r$ として各辺を便益から $r$ 倍の費用を引いた実数に置き換える。経路の総和が非負ならその経路の比率は $r$ 以上で、正の費用によりこの判定は単調。頂点番号順の最長路 DP で判定し、最も大きな比率を二分探索する。全辺の便益費用比の最大値が上界。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DagTotalBenefitPriceRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=DagTotalBenefitPriceRoute;std::vector<P::Edge> e{{0,1,5,1},{1,2,1,1},{0,2,8,3}};
    auto a=P::maximum(3,e,0,2);assert(a && *a>2.999L && *a<3.001L);
}
~~~
{% endraw %}
