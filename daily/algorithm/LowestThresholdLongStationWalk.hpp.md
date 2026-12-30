---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LowestThresholdLongStationWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowestThresholdLongStationWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/LowestThresholdLongStationWalk.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/LowestThresholdLongStationWalk.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LowestThresholdLongStationWalk.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct LowestThresholdLongStationWalk\
    \ {\n    using Arc=std::pair<int,int>;\n    static std::optional<int> minimum(std::span<const\
    \ int> value,std::span<const Arc> road,std::uint64_t k){\n        using namespace\
    \ transport_detail;int n=size(value.size());check(k>0);std::vector<std::vector<int>>g(n);for(auto[u,v]:road){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}\n\
    \        std::vector<int> limits(value.begin(),value.end());std::sort(limits.begin(),limits.end());limits.erase(std::unique(limits.begin(),limits.end()),limits.end());\n\
    \        auto can=[&](int lim){std::vector<std::size_t>d(n);std::vector<int>q,dist(n,1);std::size_t\
    \ active=0;\n            for(int i=0;i<n;++i)if(value[i]<=lim){++active;for(int\
    \ j:g[i])if(value[j]<=lim)++d[j];}\n            for(int i=0;i<n;++i)if(value[i]<=lim&&d[i]==0)q.push_back(i);\n\
    \            for(std::size_t j=0;j<q.size();++j){int u=q[j];if(U(dist[u])>=k)return\
    \ true;for(int v:g[u])if(value[v]<=lim){dist[v]=std::max(dist[v],dist[u]+1);if(--d[v]==0)q.push_back(v);}}\n\
    \            return q.size()!=active;};\n        std::size_t lo=0,hi=limits.size();while(lo<hi){auto\
    \ m=lo+(hi-lo)/2;if(can(limits[m]))hi=m;else lo=m+1;}\n        if(lo==limits.size())return\
    \ {};\n        return limits[lo];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowestThresholdLongStationWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LowestThresholdLongStationWalk.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct LowestThresholdLongStationWalk {\n    using Arc=std::pair<int,int>;\n\
    \    static std::optional<int> minimum(std::span<const int> value,std::span<const\
    \ Arc> road,std::uint64_t k){\n        using namespace transport_detail;int n=size(value.size());check(k>0);std::vector<std::vector<int>>g(n);for(auto[u,v]:road){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}\n\
    \        std::vector<int> limits(value.begin(),value.end());std::sort(limits.begin(),limits.end());limits.erase(std::unique(limits.begin(),limits.end()),limits.end());\n\
    \        auto can=[&](int lim){std::vector<std::size_t>d(n);std::vector<int>q,dist(n,1);std::size_t\
    \ active=0;\n            for(int i=0;i<n;++i)if(value[i]<=lim){++active;for(int\
    \ j:g[i])if(value[j]<=lim)++d[j];}\n            for(int i=0;i<n;++i)if(value[i]<=lim&&d[i]==0)q.push_back(i);\n\
    \            for(std::size_t j=0;j<q.size();++j){int u=q[j];if(U(dist[u])>=k)return\
    \ true;for(int v:g[u])if(value[v]<=lim){dist[v]=std::max(dist[v],dist[u]+1);if(--d[v]==0)q.push_back(v);}}\n\
    \            return q.size()!=active;};\n        std::size_t lo=0,hi=limits.size();while(lo<hi){auto\
    \ m=lo+(hi-lo)/2;if(can(limits[m]))hi=m;else lo=m+1;}\n        if(lo==limits.size())return\
    \ {};\n        return limits[lo];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LowestThresholdLongStationWalk.hpp
  requiredBy:
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/batch2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LowestThresholdLongStationWalk.hpp
layout: document
title: "\u3061\u3087\u3046\u3069 K \u9802\u70B9\u3092\u8A18\u9332\u3059\u308B\u6B69\
  \u9053\u306E\u6700\u5927\u9802\u70B9\u91CD\u307F\u6700\u5C0F\u5316"
---

## 問題

駅に値が付いた有向網が与えられる。通過する駅値の最大ができるだけ小さいように、任意の始点からちょうど $K$ 駅を記録した歩行を選ぶときの最小上限を求める。

## API

`minimum(value, road, k)`。各駅値は符号付き整数、$K$ は正の 64 ビット値。$K$ は辺数ではなく始点も含む訪問数。再訪可。空の網や実現不能の場合は `nullopt`。

## 計算量

時間 $O((N+M)\log N)$、空間 $O(N+M)$。

## なぜ正しいか

駅値の上限を上げるほど使える駅は増える。ある上限で誘導したグラフに閉路があれば、閉路から歩き始めて何駅でも記録できる。閉路がなければトポロジカル順に最長路の頂点数を求める。いずれかで $K$ 駅に達したらちょうどそこで止まれる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LowestThresholdLongStationWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=LowestThresholdLongStationWalk;std::vector<int> v{5,1,2};std::vector<P::Arc> e{{1,2},{2,1}};
    assert(P::minimum(v,e,1000000000000ULL)==2);
}
~~~
{% endraw %}
