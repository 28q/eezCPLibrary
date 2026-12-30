---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_14.cpp
    title: tests/sequence_transport/batch2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_14.cpp
    title: tests/sequence_transport/official2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteTeamGroupPairCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BipartiteTeamGroupPairCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/BipartiteTeamGroupPairCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteTeamGroupPairCount.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BipartiteTeamGroupPairCount.hpp\"\
    \n#include <tuple>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ bipartite_team_group_pair_count(int groups,const std::vector<int>& g,const std::vector<std::pair<int,int>>&\
    \ edges){\n    using namespace transport_detail;\n    int n=size(g.size());check(groups>=0);for(int\
    \ x:g)check(0<=x && x<groups);\n    std::vector<std::vector<int>> inner(n);\n\
    \    for(auto [u,v]:edges){check(0<=u && u<n && 0<=v && v<n);if(g[u]==g[v]){inner[u].push_back(v);inner[v].push_back(u);}}\n\
    \    std::vector<int> comp(n,-1),col(n),bad(groups);\n    for(int r=0;r<n;++r)if(comp[r]<0){\n\
    \        std::vector<int> q{r};comp[r]=r;\n        for(std::size_t i=0;i<q.size();++i){int\
    \ v=q[i];for(int u:inner[v]){\n            if(comp[u]<0){comp[u]=r;col[u]=col[v]^1;q.push_back(u);}else\
    \ if(col[u]==col[v])bad[g[r]]=1;\n        }}\n    }\n    U good=0;for(int b:bad)good+=!b;U\
    \ ans=good?good*(good-1)/2:0;\n    using E=std::tuple<int,int,int,int,int>;\n\
    \    std::vector<E> sorted;\n    for(auto [u,v]:edges)if(g[u]!=g[v] && !bad[g[u]]\
    \ && !bad[g[v]]){\n        if(g[u]>g[v])std::swap(u,v);\n        sorted.emplace_back(g[u],g[v],comp[u],comp[v],1^col[u]^col[v]);\n\
    \    }\n    std::sort(sorted.begin(),sorted.end());\n    std::vector<std::vector<std::pair<int,int>>>\
    \ links(n);std::vector<int> stamp(n,-1);\n    for(std::size_t i=0;i<sorted.size();){\n\
    \        auto [a,b,c0,c1,k]=sorted[i];(void)c0;(void)c1;(void)k;\n        std::vector<int>\
    \ touched;\n        do{auto [aa,bb,u,v,rel]=sorted[i++];(void)aa;(void)bb;\n \
    \           if(links[u].empty())touched.push_back(u);\n            if(links[v].empty())touched.push_back(v);\n\
    \            links[u].emplace_back(v,rel);links[v].emplace_back(u,rel);\n    \
    \    }while(i<sorted.size() && std::get<0>(sorted[i])==a && std::get<1>(sorted[i])==b);\n\
    \        bool ok=true;\n        for(int r:touched)if(stamp[r]<0){\n          \
    \  std::vector<int> q{r};stamp[r]=0;\n            for(std::size_t j=0;j<q.size();++j){int\
    \ v=q[j];for(auto [u,w]:links[v]){\n                int want=stamp[v]^w;if(stamp[u]<0){stamp[u]=want;q.push_back(u);}else\
    \ if(stamp[u]!=want)ok=false;\n            }}\n        }\n        if(!ok)--ans;\n\
    \        for(int v:touched){links[v].clear();stamp[v]=-1;}\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BipartiteTeamGroupPairCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteTeamGroupPairCount.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <tuple>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::uint64_t bipartite_team_group_pair_count(int\
    \ groups,const std::vector<int>& g,const std::vector<std::pair<int,int>>& edges){\n\
    \    using namespace transport_detail;\n    int n=size(g.size());check(groups>=0);for(int\
    \ x:g)check(0<=x && x<groups);\n    std::vector<std::vector<int>> inner(n);\n\
    \    for(auto [u,v]:edges){check(0<=u && u<n && 0<=v && v<n);if(g[u]==g[v]){inner[u].push_back(v);inner[v].push_back(u);}}\n\
    \    std::vector<int> comp(n,-1),col(n),bad(groups);\n    for(int r=0;r<n;++r)if(comp[r]<0){\n\
    \        std::vector<int> q{r};comp[r]=r;\n        for(std::size_t i=0;i<q.size();++i){int\
    \ v=q[i];for(int u:inner[v]){\n            if(comp[u]<0){comp[u]=r;col[u]=col[v]^1;q.push_back(u);}else\
    \ if(col[u]==col[v])bad[g[r]]=1;\n        }}\n    }\n    U good=0;for(int b:bad)good+=!b;U\
    \ ans=good?good*(good-1)/2:0;\n    using E=std::tuple<int,int,int,int,int>;\n\
    \    std::vector<E> sorted;\n    for(auto [u,v]:edges)if(g[u]!=g[v] && !bad[g[u]]\
    \ && !bad[g[v]]){\n        if(g[u]>g[v])std::swap(u,v);\n        sorted.emplace_back(g[u],g[v],comp[u],comp[v],1^col[u]^col[v]);\n\
    \    }\n    std::sort(sorted.begin(),sorted.end());\n    std::vector<std::vector<std::pair<int,int>>>\
    \ links(n);std::vector<int> stamp(n,-1);\n    for(std::size_t i=0;i<sorted.size();){\n\
    \        auto [a,b,c0,c1,k]=sorted[i];(void)c0;(void)c1;(void)k;\n        std::vector<int>\
    \ touched;\n        do{auto [aa,bb,u,v,rel]=sorted[i++];(void)aa;(void)bb;\n \
    \           if(links[u].empty())touched.push_back(u);\n            if(links[v].empty())touched.push_back(v);\n\
    \            links[u].emplace_back(v,rel);links[v].emplace_back(u,rel);\n    \
    \    }while(i<sorted.size() && std::get<0>(sorted[i])==a && std::get<1>(sorted[i])==b);\n\
    \        bool ok=true;\n        for(int r:touched)if(stamp[r]<0){\n          \
    \  std::vector<int> q{r};stamp[r]=0;\n            for(std::size_t j=0;j<q.size();++j){int\
    \ v=q[j];for(auto [u,w]:links[v]){\n                int want=stamp[v]^w;if(stamp[u]<0){stamp[u]=want;q.push_back(u);}else\
    \ if(stamp[u]!=want)ok=false;\n            }}\n        }\n        if(!ok)--ans;\n\
    \        for(int v:touched){links[v].clear();stamp[v]=-1;}\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BipartiteTeamGroupPairCount.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BipartiteTeamGroupPairCount.hpp
layout: document
title: "\u30B0\u30EB\u30FC\u30D7\u306E\u4E8C\u3064\u3092\u9078\u3093\u3060\u8A98\u5C0E\
  \u90E8\u5206\u30B0\u30E9\u30D5\u306E\u4E8C\u90E8\u6027\u3092\u6E80\u305F\u3059\u7D44\
  \u6570"
---

## 問題

所属組と同時配属を禁止する辺に対し、二組が合同で全員を衝突のない二班に分けられる非順序組対を数える。

## API

`bipartite_team_group_pair_count(groups, group, conflicts)`。組番号は $[0,G)$。空組も選べる。自己衝突がある頂点の所属組は選べない。

## 計算量

頂点数 $N$、禁止辺数 $M$、組数 $G$ に対し、時間 $O(N+G+M\log M)$、空間 $O(N+M+G)$。

## なぜ正しいか

組内部を先に二色に分け、単独でも矛盾する組を除く。単色組内の各連結成分で残る自由度は二班名を交換するかだけ。異なる二組間の禁止辺は、その両成分の交換フラグ間の等号または不等号になる。組対ごとにこの小グラフを二色伝播し、矛盾した組対のみ差し引く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BipartiteTeamGroupPairCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(bipartite_team_group_pair_count(3,{0,0,1},{{0,1},{1,2},{0,2}})==2);
}
~~~
{% endraw %}
