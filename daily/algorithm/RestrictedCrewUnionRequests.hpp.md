---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_18.cpp
    title: tests/sequence_transport/batch2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_18.cpp
    title: tests/sequence_transport/official2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedCrewUnionRequests.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedCrewUnionRequests.hpp
  bundledCode: "#line 2 \"daily/algorithm/RestrictedCrewUnionRequests.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedCrewUnionRequests.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RestrictedCrewUnionRequests.hpp\"\
    \n#include <numeric>\n#include <set>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<bool> restricted_crew_union_requests(int n,const std::vector<std::pair<int,int>>&\
    \ forbidden,const std::vector<std::pair<int,int>>& requests){\n    using namespace\
    \ transport_detail;check(n>=0);std::vector<int> p(n),sz(n,1);std::iota(p.begin(),p.end(),0);std::vector<std::set<int>>\
    \ block(n);\n    auto index=[&](int a,int b){check(a>=0 && a<n && b>=0 && b<n);};\n\
    \    for(auto[a,b]:forbidden){index(a,b);check(a!=b);block[a].insert(b);block[b].insert(a);}\n\
    \    auto find=[&](int u){while(u!=p[u]){p[u]=p[p[u]];u=p[u];}return u;};std::vector<bool>\
    \ accepted;\n    for(auto[a,b]:requests){index(a,b);a=find(a);b=find(b);bool can=a==b\
    \ || !block[a].contains(b);accepted.push_back(can);if(!can || a==b)continue;\n\
    \        if(sz[a]<sz[b])std::swap(a,b);\n        for(int v:block[b]){block[v].erase(b);block[v].insert(a);block[a].insert(v);}block[b].clear();p[b]=a;sz[a]+=sz[b];\n\
    \    }\n    return accepted;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedCrewUnionRequests.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedCrewUnionRequests.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <set>\n#include\
    \ <utility>\n\nnamespace eez::daily {\ninline std::vector<bool> restricted_crew_union_requests(int\
    \ n,const std::vector<std::pair<int,int>>& forbidden,const std::vector<std::pair<int,int>>&\
    \ requests){\n    using namespace transport_detail;check(n>=0);std::vector<int>\
    \ p(n),sz(n,1);std::iota(p.begin(),p.end(),0);std::vector<std::set<int>> block(n);\n\
    \    auto index=[&](int a,int b){check(a>=0 && a<n && b>=0 && b<n);};\n    for(auto[a,b]:forbidden){index(a,b);check(a!=b);block[a].insert(b);block[b].insert(a);}\n\
    \    auto find=[&](int u){while(u!=p[u]){p[u]=p[p[u]];u=p[u];}return u;};std::vector<bool>\
    \ accepted;\n    for(auto[a,b]:requests){index(a,b);a=find(a);b=find(b);bool can=a==b\
    \ || !block[a].contains(b);accepted.push_back(can);if(!can || a==b)continue;\n\
    \        if(sz[a]<sz[b])std::swap(a,b);\n        for(int v:block[b]){block[v].erase(b);block[v].insert(a);block[a].insert(v);}block[b].clear();p[b]=a;sz[a]+=sz[b];\n\
    \    }\n    return accepted;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RestrictedCrewUnionRequests.hpp
  requiredBy:
  - tests/sequence_transport/batch2_18.cpp
  - tests/sequence_transport/official2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RestrictedCrewUnionRequests.hpp
layout: document
title: "\u7981\u6B62\u9802\u70B9\u5BFE\u306E\u540C\u6210\u5206\u6240\u5C5E\u3092\u907F\
  \u3051\u308B\u6210\u5206\u4F75\u5408\u30AF\u30A8\u30EA"
---

## 問題

初めは一人ずつの班に対し、禁止ペアを同班にしない範囲で二人の班を合流させる。要求を順に受理したかを返す。

## API

`restricted_crew_union_requests(n, forbidden, requests)`。異なる人の無向禁止ペアを指定する。

## 計算量

禁止ペア数 $R$、要求数 $Q$ として時間 $O(N+(R\log N+Q)\log N)$、空間 $O(N+R+Q)$。

## なぜ正しいか

二班間に禁止ペアがあるかを代表元の隣接集合に持つ。合併できたら小人数の班を大きい班に吸収し、関係先の代表を付け替える。移動する禁止関係の端点は元の所属人数が倍以上になるため、各端点の付け替えは対数回。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RestrictedCrewUnionRequests.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((restricted_crew_union_requests(3,{{0,1}},{{0,2},{2,1}})==std::vector<bool>{true,false}));
}
~~~
{% endraw %}
