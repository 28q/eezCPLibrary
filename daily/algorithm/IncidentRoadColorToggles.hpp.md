---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncidentRoadColorToggles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncidentRoadColorToggles.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncidentRoadColorToggles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncidentRoadColorToggles.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IncidentRoadColorToggles.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct ColoredToggleRoad{int\
    \ a,b,color;};\nstruct IncidentRoadTogglePlan{int color;std::vector<int>vertices;};\n\
    inline std::optional<IncidentRoadTogglePlan> incident_road_color_toggles(int n,const\
    \ std::vector<ColoredToggleRoad>&roads){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<std::pair<int,int>>>g(n);for(auto[a,b,c]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b&&(c==0||c==1));g[a].emplace_back(b,c);g[b].emplace_back(a,c);}\n\
    \    std::optional<IncidentRoadTogglePlan>best;for(int target:{0,1}){bool good=true;std::vector<int>value(n,-1),ans;\n\
    \        for(int s=0;s<n&&good;++s)if(value[s]<0){std::vector<int>q{s};value[s]=0;int\
    \ ones=0;for(std::size_t i=0;i<q.size()&&good;++i){int u=q[i];ones+=value[u];\n\
    \                for(auto[v,c]:g[u]){int x=value[u]^c^target;if(value[v]<0){value[v]=x;q.push_back(v);}else\
    \ if(value[v]!=x){good=false;break;}}}\n            bool chosen=ones<=size(q.size())-ones;for(int\
    \ v:q)if(value[v]==chosen)ans.push_back(v);}\n        if(good&&(!best||ans.size()<best->vertices.size()))best=IncidentRoadTogglePlan{target,std::move(ans)};}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncidentRoadColorToggles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncidentRoadColorToggles.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct ColoredToggleRoad{int a,b,color;};\nstruct IncidentRoadTogglePlan{int\
    \ color;std::vector<int>vertices;};\ninline std::optional<IncidentRoadTogglePlan>\
    \ incident_road_color_toggles(int n,const std::vector<ColoredToggleRoad>&roads){\n\
    \    using namespace transport_detail;check(n>=0);std::vector<std::vector<std::pair<int,int>>>g(n);for(auto[a,b,c]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b&&(c==0||c==1));g[a].emplace_back(b,c);g[b].emplace_back(a,c);}\n\
    \    std::optional<IncidentRoadTogglePlan>best;for(int target:{0,1}){bool good=true;std::vector<int>value(n,-1),ans;\n\
    \        for(int s=0;s<n&&good;++s)if(value[s]<0){std::vector<int>q{s};value[s]=0;int\
    \ ones=0;for(std::size_t i=0;i<q.size()&&good;++i){int u=q[i];ones+=value[u];\n\
    \                for(auto[v,c]:g[u]){int x=value[u]^c^target;if(value[v]<0){value[v]=x;q.push_back(v);}else\
    \ if(value[v]!=x){good=false;break;}}}\n            bool chosen=ones<=size(q.size())-ones;for(int\
    \ v:q)if(value[v]==chosen)ans.push_back(v);}\n        if(good&&(!best||ans.size()<best->vertices.size()))best=IncidentRoadTogglePlan{target,std::move(ans)};}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IncidentRoadColorToggles.hpp
  requiredBy:
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncidentRoadColorToggles.hpp
layout: document
title: "\u9802\u70B9\u306E\u63A5\u7D9A\u9053\u8DEF\u306E\u8272\u3092\u4E00\u6589\u53CD\
  \u8EE2\u3057\u5168\u8FBA\u540C\u8272\u306B\u3059\u308B\u6700\u5C11\u64CD\u4F5C"
---

## 問題

二色の無向辺に対し、頂点一つに接続する辺全部を一斉反転できる。全辺が同色となる最少の頂点反転集合を求める。

## API

`incident_road_color_toggles(n, roads)`。`ColoredToggleRoad{a,b,color}` は自己ループなし、色は 0/1。各操作は頂点に接続する全辺の色を反転。`{color,vertices}` を返し、同じ手数なら最終色 0 を優先。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

同じ頂点を二回反転しても打ち消すので、各頂点の操作回数は 0 または 1 だけでよい。目標色 $t$ を決めると、辺ごとに両端の操作ビットの XOR が「辺の色 XOR $t$」になる。連結成分内の一頂点を 0 に固定して二通りのビットを伝播し、矛盾があればその目標は不可能。成分全体を反転したもう一つの解と比べ、少ない方だけを採れば最小になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncidentRoadColorToggles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=incident_road_color_toggles(3,{{0,1,0},{1,2,1}});
    assert(r && r->vertices.size()==1);
}
~~~
{% endraw %}
