---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_15.cpp
    title: tests/sequence_transport/batch2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_15.cpp
    title: tests/sequence_transport/official2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRetreatCapitalLayers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRetreatCapitalLayers.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleRetreatCapitalLayers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRetreatCapitalLayers.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SingleRetreatCapitalLayers.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> single_retreat_capital_layers(int\
    \ n,const std::vector<std::pair<int,int>>& arcs,int capital){\n    using namespace\
    \ transport_detail;\n    check(capital>=0 && capital<n);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:arcs){check(u>=0 && u<n && v>=0 && v<n);g[u].push_back(v);}\n\
    \    std::vector<int> q{capital},d(n,-1);d[capital]=0;\n    for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push_back(v);}}\n    check(size(q.size())==n);auto\
    \ best=d;\n    for(auto it=q.rbegin();it!=q.rend();++it){int u=*it;for(int v:g[u])best[u]=std::min(best[u],d[u]<d[v]?best[v]:d[v]);}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRetreatCapitalLayers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRetreatCapitalLayers.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> single_retreat_capital_layers(int n,const std::vector<std::pair<int,int>>&\
    \ arcs,int capital){\n    using namespace transport_detail;\n    check(capital>=0\
    \ && capital<n);std::vector<std::vector<int>> g(n);\n    for(auto [u,v]:arcs){check(u>=0\
    \ && u<n && v>=0 && v<n);g[u].push_back(v);}\n    std::vector<int> q{capital},d(n,-1);d[capital]=0;\n\
    \    for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push_back(v);}}\n\
    \    check(size(q.size())==n);auto best=d;\n    for(auto it=q.rbegin();it!=q.rend();++it){int\
    \ u=*it;for(int v:g[u])best[u]=std::min(best[u],d[u]<d[v]?best[v]:d[v]);}\n  \
    \  return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleRetreatCapitalLayers.hpp
  requiredBy:
  - tests/sequence_transport/official2_15.cpp
  - tests/sequence_transport/batch2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleRetreatCapitalLayers.hpp
layout: document
title: "\u59CB\u70B9\u8DDD\u96E2\u975E\u5897\u52A0\u306E\u8FBA\u3092\u9AD8\u3005\u4E00\
  \u5EA6\u901A\u308B\u6700\u5C0F\u5230\u9054\u8DDD\u96E2\u5C64"
---

## 問題

有向道路網と全駅に到達できる首都に対し、首都からの距離が増えない辺を高々一度使って各駅から到達できる最小距離層を求める。

## API

`single_retreat_capital_layers(n, arcs, capital)`。駅は $[0,N)$、全駅が首都から到達可能。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

BFS 距離が増加する辺だけなら層順の DAG。距離が増えない辺を使った後でさらに進んでも、直後の駅より小さい層にはならない。したがって増加辺は次駅の最良値、非増加辺は次駅の距離そのものを候補にし、層の降順に計算すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRetreatCapitalLayers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto d=single_retreat_capital_layers(3,{{0,1},{1,2},{2,0}},0);
    assert((d==std::vector<int>{0,0,0}));
}
~~~
{% endraw %}
