---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch01.cpp
    title: tests/sequence_transport/batch01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRadiusCollectionWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeRadiusCollectionWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeRadiusCollectionWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRadiusCollectionWalk.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreeRadiusCollectionWalk.hpp\"\
    \n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\n// Start anywhere,\
    \ collect marked vertices within radius of ANY visited vertex, and return.\ninline\
    \ std::vector<int> tree_radius_collection_walk(std::span<const int> parent,\n\
    \        std::span<const int> marked,int radius) {\n    using namespace transport_detail;Tree\
    \ t(parent);\n    check(marked.size()==parent.size() && radius>=0);bits(marked);\n\
    \    if(std::find(marked.begin(),marked.end(),1)==marked.end()) return {t.root};\n\
    \    std::vector<std::vector<int>> adj=t.child;\n    std::vector<int> degree(t.n);std::vector<char>\
    \ live(t.n,1);\n    std::queue<int> q;\n    for(int v=0;v<t.n;++v){if(v!=t.root)adj[v].push_back(parent[v]);\n\
    \        degree[v]=static_cast<int>(adj[v].size()); if(degree[v]<=1 && !marked[v])q.push(v);}\n\
    \    while(!q.empty()){\n        int v=q.front();q.pop();live[v]=0;\n        for(int\
    \ u:adj[v])if(live[u] && --degree[u]==1 && !marked[u])q.push(u);\n    }\n    for(int\
    \ v=0;v<t.n;++v)if(live[v] && degree[v]<=1)q.push(v);\n    int here=q.front();\n\
    \    while(radius-->0 && !q.empty()){\n        for(auto k=q.size();k--;) {\n \
    \           int v=q.front();q.pop();here=v;live[v]=0;\n            for(int u:adj[v])if(live[u]\
    \ && --degree[u]==1)q.push(u);\n        }\n    }\n    auto it=std::find(live.begin(),live.end(),1);\n\
    \    if(it==live.end())return {here};\n    const int root=static_cast<int>(it-live.begin());\n\
    \    struct Frame {int v,p;std::size_t i;};std::vector<Frame> st{{root,-1,0}};\n\
    \    std::vector<int> walk{root};\n    while(!st.empty()){\n        auto& f=st.back();\
    \ if(f.i==adj[f.v].size()){\n            st.pop_back();if(!st.empty())walk.push_back(st.back().v);continue;\n\
    \        }\n        int u=adj[f.v][f.i++];if(live[u] && u!=f.p){walk.push_back(u);st.push_back({u,f.v,0});}\n\
    \    }\n    return walk;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeRadiusCollectionWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRadiusCollectionWalk.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <utility>\n\n\
    namespace eez::daily {\n// Start anywhere, collect marked vertices within radius\
    \ of ANY visited vertex, and return.\ninline std::vector<int> tree_radius_collection_walk(std::span<const\
    \ int> parent,\n        std::span<const int> marked,int radius) {\n    using namespace\
    \ transport_detail;Tree t(parent);\n    check(marked.size()==parent.size() &&\
    \ radius>=0);bits(marked);\n    if(std::find(marked.begin(),marked.end(),1)==marked.end())\
    \ return {t.root};\n    std::vector<std::vector<int>> adj=t.child;\n    std::vector<int>\
    \ degree(t.n);std::vector<char> live(t.n,1);\n    std::queue<int> q;\n    for(int\
    \ v=0;v<t.n;++v){if(v!=t.root)adj[v].push_back(parent[v]);\n        degree[v]=static_cast<int>(adj[v].size());\
    \ if(degree[v]<=1 && !marked[v])q.push(v);}\n    while(!q.empty()){\n        int\
    \ v=q.front();q.pop();live[v]=0;\n        for(int u:adj[v])if(live[u] && --degree[u]==1\
    \ && !marked[u])q.push(u);\n    }\n    for(int v=0;v<t.n;++v)if(live[v] && degree[v]<=1)q.push(v);\n\
    \    int here=q.front();\n    while(radius-->0 && !q.empty()){\n        for(auto\
    \ k=q.size();k--;) {\n            int v=q.front();q.pop();here=v;live[v]=0;\n\
    \            for(int u:adj[v])if(live[u] && --degree[u]==1)q.push(u);\n      \
    \  }\n    }\n    auto it=std::find(live.begin(),live.end(),1);\n    if(it==live.end())return\
    \ {here};\n    const int root=static_cast<int>(it-live.begin());\n    struct Frame\
    \ {int v,p;std::size_t i;};std::vector<Frame> st{{root,-1,0}};\n    std::vector<int>\
    \ walk{root};\n    while(!st.empty()){\n        auto& f=st.back(); if(f.i==adj[f.v].size()){\n\
    \            st.pop_back();if(!st.empty())walk.push_back(st.back().v);continue;\n\
    \        }\n        int u=adj[f.v][f.i++];if(live[u] && u!=f.p){walk.push_back(u);st.push_back({u,f.v,0});}\n\
    \    }\n    return walk;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeRadiusCollectionWalk.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeRadiusCollectionWalk.hpp
layout: document
title: "\u6728\u306E\u6307\u5B9A\u70B9\u3092\u8DDD\u96E2\u5236\u7D04\u5185\u304B\u3089\
  \u56DE\u53CE\u3059\u308B\u9589\u6B69\u9053\u6700\u77ED\u8DDD\u96E2"
---

## 問題

木上の印と半径 $R$ が与えられる。任意の頂点から出発し、訪れた頂点から距離 $R$ 以内の印を回収して出発点に戻る最短の歩道を求める。

## API

`tree_radius_collection_walk(parent,marked,radius)` は最短の閉じた歩道（移動回数は長さ−1）を返す。

marked は0/1、radius は非負。印がない場合も始点を1個返す。始点を固定する問題や最後に帰還しなくてよい問題とは異なる。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

印の最小連結部分木を、印のない葉を繰り返し除去して作る。次に葉を同時に R 層除く。残った辺は両側に半径以上離れた印があるため通行必須。残る木を往復すれば全て回収できる。辺が残らなければ中央で動かずに取れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeRadiusCollectionWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1,2,3}, marked{1,0,0,0,1};
    auto walk=tree_radius_collection_walk(parent,marked,1);
    assert(walk.size()==5 && walk.front()==walk.back());
}
~~~
{% endraw %}
