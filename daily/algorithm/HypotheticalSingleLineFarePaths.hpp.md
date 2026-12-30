---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HypotheticalSingleLineFarePaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HypotheticalSingleLineFarePaths.hpp
  bundledCode: "#line 2 \"daily/algorithm/HypotheticalSingleLineFarePaths.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HypotheticalSingleLineFarePaths.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/tree/OfflineLCA.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#include\
    \ <cstddef>\n#line 7 \"daily/tree/OfflineLCA.hpp\"\n#include <utility>\n#line\
    \ 9 \"daily/tree/OfflineLCA.hpp\"\n\nnamespace eez::daily {\n\n// Parent -1 denotes\
    \ a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 5 \"daily/algorithm/HypotheticalSingleLineFarePaths.hpp\"\
    \n#include <array>\n#include <map>\n#line 8 \"daily/algorithm/HypotheticalSingleLineFarePaths.hpp\"\
    \n\nnamespace eez::daily {\nstruct HypotheticalSingleLineFarePaths {\n    struct\
    \ Query{int from,to,color;std::uint32_t replacement;};\n    static std::vector<std::uint64_t>\
    \ solve(std::span<const int> p,std::span<const int> color,std::span<const std::uint32_t>\
    \ length,std::span<const Query> queries){\n        using namespace transport_detail;Tree\
    \ t(p);check(p.size()==color.size()&&p.size()==length.size());int q=size(queries.size());\n\
    \        std::vector<std::pair<int,int>> ends;for(auto x:queries)ends.emplace_back(x.from,x.to);auto\
    \ l=offline_lca(p,ends);\n        std::vector<std::vector<std::pair<int,int>>>\
    \ at(t.n);for(int i=0;i<q;++i){\n            at[queries[i].from].emplace_back(i,0);at[queries[i].to].emplace_back(i,1);at[l[i]].emplace_back(i,2);}\n\
    \        std::vector<std::array<U,3>> vals(q);std::map<int,std::pair<U,U>> f;U\
    \ sum=0;std::vector<std::pair<int,bool>> stack{{t.root,false}};\n        while(!stack.empty()){auto[u,exit]=stack.back();stack.pop_back();if(exit){if(p[u]>=0){auto\
    \ &x=f[color[u]];--x.first;x.second-=length[u];sum-=length[u];}continue;}\n  \
    \          if(p[u]>=0){auto &x=f[color[u]];++x.first;x.second+=length[u];sum+=length[u];}\n\
    \            for(auto [i,j]:at[u]){const auto [c,w]=f[queries[i].color];vals[i][j]=sum-w+c*queries[i].replacement;}\n\
    \            stack.emplace_back(u,true);for(int v:t.child[u])stack.emplace_back(v,false);\n\
    \        }\n        std::vector<U> ans;for(auto[a,b,c]:vals)ans.push_back((a-c)+(b-c));return\
    \ ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HypotheticalSingleLineFarePaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HypotheticalSingleLineFarePaths.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../tree/OfflineLCA.hpp\"\n#include\
    \ <array>\n#include <map>\n#include <utility>\n\nnamespace eez::daily {\nstruct\
    \ HypotheticalSingleLineFarePaths {\n    struct Query{int from,to,color;std::uint32_t\
    \ replacement;};\n    static std::vector<std::uint64_t> solve(std::span<const\
    \ int> p,std::span<const int> color,std::span<const std::uint32_t> length,std::span<const\
    \ Query> queries){\n        using namespace transport_detail;Tree t(p);check(p.size()==color.size()&&p.size()==length.size());int\
    \ q=size(queries.size());\n        std::vector<std::pair<int,int>> ends;for(auto\
    \ x:queries)ends.emplace_back(x.from,x.to);auto l=offline_lca(p,ends);\n     \
    \   std::vector<std::vector<std::pair<int,int>>> at(t.n);for(int i=0;i<q;++i){\n\
    \            at[queries[i].from].emplace_back(i,0);at[queries[i].to].emplace_back(i,1);at[l[i]].emplace_back(i,2);}\n\
    \        std::vector<std::array<U,3>> vals(q);std::map<int,std::pair<U,U>> f;U\
    \ sum=0;std::vector<std::pair<int,bool>> stack{{t.root,false}};\n        while(!stack.empty()){auto[u,exit]=stack.back();stack.pop_back();if(exit){if(p[u]>=0){auto\
    \ &x=f[color[u]];--x.first;x.second-=length[u];sum-=length[u];}continue;}\n  \
    \          if(p[u]>=0){auto &x=f[color[u]];++x.first;x.second+=length[u];sum+=length[u];}\n\
    \            for(auto [i,j]:at[u]){const auto [c,w]=f[queries[i].color];vals[i][j]=sum-w+c*queries[i].replacement;}\n\
    \            stack.emplace_back(u,true);for(int v:t.child[u])stack.emplace_back(v,false);\n\
    \        }\n        std::vector<U> ans;for(auto[a,b,c]:vals)ans.push_back((a-c)+(b-c));return\
    \ ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: daily/algorithm/HypotheticalSingleLineFarePaths.hpp
  requiredBy:
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/official2_29.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HypotheticalSingleLineFarePaths.hpp
layout: document
title: "\u8FBA\u8272\u4E00\u7A2E\u985E\u3060\u3051\u306E\u91CD\u307F\u3092\u5909\u66F4\
  \u3057\u305F\u6728\u8DDD\u96E2\u30AF\u30A8\u30EA"
---

## 問題

色と長さ付きの木の道路について、一つの色の全道路長を仮に同じ値に替えたときの二駅間距離を照会ごとに求める。

## API

`HypotheticalSingleLineFarePaths::solve(parent, color, length, queries)`。`color[v],length[v]` は親辺の整数色と非負32 bit運賃（根は無視）。`Query{from,to,color,replacement}`。照会は互いに独立。

## 計算量

$Q$ 件で時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$。

## なぜ正しいか

DFS 中の根から現在地までの総額と、各色の辺数・長さ合計を持つ。仮運賃なら旧色合計を引き、新単価と辺数の積を足せばよい。始終点とその LCA でこの根経路長を評価し、共通接頭辞の分を相殺する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HypotheticalSingleLineFarePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=HypotheticalSingleLineFarePaths;
    const std::vector<int> p{-1,0,1}, c{0,5,6};const std::vector<std::uint32_t> w{0,8,7};
    assert(R::solve(p,c,w,std::vector<R::Query>{{0,2,5,1}})[0]==8);
}
~~~
{% endraw %}
