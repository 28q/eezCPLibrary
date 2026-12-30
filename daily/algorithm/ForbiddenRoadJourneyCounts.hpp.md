---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenRoadJourneyCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenRoadJourneyCounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForbiddenRoadJourneyCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenRoadJourneyCounts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ForbiddenRoadJourneyCounts.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct ForbiddenRoadJourneyCounts\
    \ {\n    using Edge=std::pair<int,int>;\n    static std::vector<int> solve(int\
    \ n,std::span<const Edge> forbidden,int source,int k,int mod=998244353){\n   \
    \     using transport_detail::check;check(n>0&&0<=source&&source<n&&k>=0&&mod>0);std::vector<Edge>\
    \ e;\n        for(auto[a,b]:forbidden){check(0<=a&&a<n&&0<=b&&b<n&&a!=b);if(a>b)std::swap(a,b);e.emplace_back(a,b);}\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());\n\
    \        std::vector<int> dp(n),t(n);dp[source]=1%mod;\n        auto sub=[&](int\
    \ a,int b){return a>=b?a-b:mod-(b-a);};\n        for(int j=0;j<k;++j){std::int64_t\
    \ sum=0;for(int v:dp)sum+=v;int x=int(sum%mod);\n            for(int i=0;i<n;++i)t[i]=sub(x,dp[i]);\n\
    \            for(auto[a,b]:e){t[a]=sub(t[a],dp[b]);t[b]=sub(t[b],dp[a]);}dp.swap(t);\n\
    \        }\n        return dp;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenRoadJourneyCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenRoadJourneyCounts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct ForbiddenRoadJourneyCounts {\n    using Edge=std::pair<int,int>;\n\
    \    static std::vector<int> solve(int n,std::span<const Edge> forbidden,int source,int\
    \ k,int mod=998244353){\n        using transport_detail::check;check(n>0&&0<=source&&source<n&&k>=0&&mod>0);std::vector<Edge>\
    \ e;\n        for(auto[a,b]:forbidden){check(0<=a&&a<n&&0<=b&&b<n&&a!=b);if(a>b)std::swap(a,b);e.emplace_back(a,b);}\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());\n\
    \        std::vector<int> dp(n),t(n);dp[source]=1%mod;\n        auto sub=[&](int\
    \ a,int b){return a>=b?a-b:mod-(b-a);};\n        for(int j=0;j<k;++j){std::int64_t\
    \ sum=0;for(int v:dp)sum+=v;int x=int(sum%mod);\n            for(int i=0;i<n;++i)t[i]=sub(x,dp[i]);\n\
    \            for(auto[a,b]:e){t[a]=sub(t[a],dp[b]);t[b]=sub(t[b],dp[a]);}dp.swap(t);\n\
    \        }\n        return dp;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ForbiddenRoadJourneyCounts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForbiddenRoadJourneyCounts.hpp
layout: document
title: "\u81EA\u5DF1\u30EB\u30FC\u30D7\u30FB\u6307\u5B9A\u8FBA\u3092\u9664\u3044\u305F\
  \u5B8C\u5168\u30B0\u30E9\u30D5\u306E K \u6B69\u306E\u6B69\u9053\u6570"
---

## 問題

完全無向グラフから指定辺と自己ループを除いた駅網が与えられる。始点からちょうど $K$ 回移動する旅程数を各終点について求める。

## API

`solve(n, roads, source, k, mod)` は全終点の個数を返す。`roads` は通行不可の辺（0 始まり、重複・ループなし）。`mod > 0`、既定値は $998244353$。

## 計算量

時間 $O(N+M\log M+K(N+M))$、空間 $O(N+M)$（ここで $M$ は禁止辺数）。

## なぜ正しいか

各ステップで直前の全終点の旅程数を合計する。次の駅 $v$ にはこの全体から、自己ループ分と $v$ への禁止辺を使う分を引けばよく、道が多数ある完全グラフ本体を組み立てる必要がない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ForbiddenRoadJourneyCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=ForbiddenRoadJourneyCounts; std::vector<P::Edge> no{{0,1}};
    auto a=P::solve(3,no,0,2); assert(a[0]==1 && a[1]==1 && a[2]==0);
}
~~~
{% endraw %}
