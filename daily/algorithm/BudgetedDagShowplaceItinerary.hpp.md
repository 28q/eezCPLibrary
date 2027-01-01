---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_37.cpp
    title: tests/sequence_transport/batch2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_37.cpp
    title: tests/sequence_transport/official2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedDagShowplaceItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedDagShowplaceItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetedDagShowplaceItinerary.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedDagShowplaceItinerary.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BudgetedDagShowplaceItinerary.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct BudgetedDagShowplaceItinerary\
    \ {\n    struct Arc{int u,v;std::uint32_t time;};struct Plan{std::uint64_t time;std::vector<int>\
    \ stations;};\n    static std::optional<Plan> best(int n,const std::vector<Arc>&\
    \ arc,int s,int t,std::uint64_t budget,std::size_t max_cells=32000000) {\n   \
    \     using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);size(arc.size());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);for(auto\
    \ [u,v,w]:arc){(void)w;check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);++deg[v];}\n\
    \        std::vector<int>q;for(int v=0;v<n;++v)if(!deg[v])q.push_back(v);for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(!--deg[u])q.push_back(u);check(size(q.size())==n);\n\
    \        if(std::size_t(n)>max_cells/std::size_t(n))throw std::length_error(\"\
    itinerary predecessor budget\");\n        std::vector<int>parent(std::size_t(n)*n,-1);constexpr\
    \ U inf=std::numeric_limits<U>::max();std::vector<U>d(n,inf);d[s]=0;int best_k=s==t?0:-1;U\
    \ time=0;\n        for(int k=1;k<n;++k){std::vector<U>next(n,inf);bool reached=false;for(auto\
    \ [u,v,w]:arc)if(d[u]!=inf&&d[u]+w<=budget&&d[u]+w<next[v]){\n               \
    \ next[v]=d[u]+w;parent[std::size_t(k)*n+v]=u;reached=true;}\n            if(!reached)break;\n\
    \            if(next[t]!=inf){best_k=k;time=next[t];}d.swap(next);}\n        if(best_k<0)return\
    \ std::nullopt;\n        std::vector<int>path{t};for(int k=best_k;k>0;--k)path.push_back(parent[std::size_t(k)*n+path.back()]);std::reverse(path.begin(),path.end());return\
    \ Plan{time,std::move(path)};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedDagShowplaceItinerary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedDagShowplaceItinerary.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct BudgetedDagShowplaceItinerary {\n    struct Arc{int\
    \ u,v;std::uint32_t time;};struct Plan{std::uint64_t time;std::vector<int> stations;};\n\
    \    static std::optional<Plan> best(int n,const std::vector<Arc>& arc,int s,int\
    \ t,std::uint64_t budget,std::size_t max_cells=32000000) {\n        using namespace\
    \ transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);size(arc.size());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);for(auto\
    \ [u,v,w]:arc){(void)w;check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);++deg[v];}\n\
    \        std::vector<int>q;for(int v=0;v<n;++v)if(!deg[v])q.push_back(v);for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(!--deg[u])q.push_back(u);check(size(q.size())==n);\n\
    \        if(std::size_t(n)>max_cells/std::size_t(n))throw std::length_error(\"\
    itinerary predecessor budget\");\n        std::vector<int>parent(std::size_t(n)*n,-1);constexpr\
    \ U inf=std::numeric_limits<U>::max();std::vector<U>d(n,inf);d[s]=0;int best_k=s==t?0:-1;U\
    \ time=0;\n        for(int k=1;k<n;++k){std::vector<U>next(n,inf);bool reached=false;for(auto\
    \ [u,v,w]:arc)if(d[u]!=inf&&d[u]+w<=budget&&d[u]+w<next[v]){\n               \
    \ next[v]=d[u]+w;parent[std::size_t(k)*n+v]=u;reached=true;}\n            if(!reached)break;\n\
    \            if(next[t]!=inf){best_k=k;time=next[t];}d.swap(next);}\n        if(best_k<0)return\
    \ std::nullopt;\n        std::vector<int>path{t};for(int k=best_k;k>0;--k)path.push_back(parent[std::size_t(k)*n+path.back()]);std::reverse(path.begin(),path.end());return\
    \ Plan{time,std::move(path)};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BudgetedDagShowplaceItinerary.hpp
  requiredBy:
  - tests/sequence_transport/official2_37.cpp
  - tests/sequence_transport/batch2_37.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedDagShowplaceItinerary.hpp
layout: document
title: "\u8FBA\u91CD\u307F\u548C\u4E0A\u9650\u4ED8\u304DDAG\u306E\u59CB\u70B9\u7D42\
  \u70B9\u9593\u6700\u5927\u9802\u70B9\u6570\u30D1\u30B9"
---

## 問題

非負の移動時間が付いた有向非巡回網と締切が与えられる。始点から終点へ移動する行程のうち、締切内の訪問駅数が最大の行程を求める。

## API

`BudgetedDagShowplaceItinerary::best(n,arcs,s,t,budget,max_cells=32000000)` は `optional<Plan{time,stations}>`。道路 `Arc{u,v,time}` の時間は `uint32_t`。無効な DAG は `invalid_argument`、復元表上限超過は `length_error`。

## 計算量

時間 $O(N(N+M))$、空間 $O(N^2+M)$。

## なぜ正しいか

通過した辺数を一増やすごとに各駅への最短時間を全辺で緩和する。各段の最良の親を保存し、締切内に終点へ届いた最大の段から復元する。DAG では経路の長さが $N-1$ 以下なので全候補を覆う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BudgetedDagShowplaceItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using D=BudgetedDagShowplaceItinerary;
    std::vector<D::Arc> e{{0,2,1},{0,1,2},{1,2,3}};
    auto z=D::best(3,e,0,2,5);
    assert(z && z->stations.size()==3 && z->time==5);
}
~~~
{% endraw %}
