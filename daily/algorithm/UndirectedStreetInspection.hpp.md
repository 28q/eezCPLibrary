---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/graph/SmallTerminalTJoin.hpp
    title: "\u5C11\u6570\u7AEF\u70B9\u306E\u6700\u5C0F\u91CD\u307F T-join (SmallTerminalTJoin)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UndirectedStreetInspection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UndirectedStreetInspection.hpp
  bundledCode: "#line 2 \"daily/algorithm/UndirectedStreetInspection.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UndirectedStreetInspection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UndirectedStreetInspection.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/SmallTerminalTJoin.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalTJoin.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#line 6 \"daily/graph/SmallTerminalTJoin.hpp\"\
    \n#include <functional>\n#line 8 \"daily/graph/SmallTerminalTJoin.hpp\"\n#include\
    \ <optional>\n#include <queue>\n#line 12 \"daily/graph/SmallTerminalTJoin.hpp\"\
    \n#include <utility>\n#line 14 \"daily/graph/SmallTerminalTJoin.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct TJoinEdge { int u,v; std::int64_t weight; };\nstruct TJoinResult\
    \ { std::int64_t weight; std::vector<std::size_t> edges; };\n\n// The odd-degree\
    \ vertices of the returned edge subset are exactly terminals.\ninline std::optional<TJoinResult>\
    \ minimum_small_terminal_t_join(\n    int n,std::span<const TJoinEdge> edges,std::span<const\
    \ int> terminals) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   using Mask=std::uint32_t;\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    constexpr U max_cost=std::numeric_limits<std::int64_t>::max();\n    if(n<0)\
    \ throw std::invalid_argument(\"negative T-join vertex count\");\n    if(terminals.size()>22)\
    \ throw std::length_error(\"at most 22 T-join terminals\");\n    auto check=[&](int\
    \ v) {\n        if(v<0 || v>=n) throw std::out_of_range(\"T-join vertex\");\n\
    \    };\n    std::vector<bool> marked(n);\n    for(int v:terminals) {\n      \
    \  check(v);\n        if(marked[v]) throw std::invalid_argument(\"duplicate T-join\
    \ terminal\");\n        marked[v]=true;\n    }\n    U total=0;\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];check(u);check(v);\n\
    \        if(w<0) throw std::invalid_argument(\"negative T-join weight\");\n  \
    \      if(U(w)>max_cost-total) throw std::overflow_error(\"T-join input weight\
    \ sum\");\n        total+=U(w);\n        if(u!=v) {adj[u].push_back(i);adj[v].push_back(i);}\n\
    \    }\n    const auto k=static_cast<unsigned>(terminals.size());\n    if(k&1U)\
    \ return std::nullopt;\n    if(!k) return TJoinResult{0,{}};\n    auto other=[&](Id\
    \ e,int v) {return edges[e].u==v?edges[e].v:edges[e].u;};\n    auto shortest=[&](int\
    \ source,std::vector<Id>* pred) {\n        using Item=std::pair<U,int>;\n    \
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;\n \
    \       std::vector<U> d(n,inf);\n        if(pred) pred->assign(n,edges.size());\n\
    \        d[source]=0;queue.emplace(0,source);\n        while(!queue.empty()) {\n\
    \            auto [dist,u]=queue.top();queue.pop();\n            if(d[u]!=dist)\
    \ continue;\n            for(Id e:adj[u]) {\n                int v=other(e,u);\n\
    \                const U cost=dist+U(edges[e].weight); // at most 2 * INT64_MAX.\n\
    \                if(cost<=total && cost<d[v]) {\n                    d[v]=cost;\n\
    \                    if(pred) (*pred)[v]=e;\n                    queue.emplace(cost,v);\n\
    \                }\n            }\n        }\n        return d;\n    };\n    std::vector<std::vector<U>>\
    \ distance(k,std::vector<U>(k));\n    for(unsigned i=0;i+1<k;++i) {\n        const\
    \ auto d=shortest(terminals[i],nullptr);\n        for(unsigned j=i+1;j<k;++j)\
    \ distance[i][j]=d[terminals[j]];\n    }\n\n    const Mask count=Mask{1}<<k;\n\
    \    std::vector<U> dp(count,inf);\n    std::vector<unsigned char> matched(count);\n\
    \    dp[0]=0;\n    for(Mask mask=1;mask<count;++mask) if(!(std::popcount(mask)&1))\
    \ {\n        const auto i=std::countr_zero(mask);\n        const Mask rest=mask^(Mask{1}<<i);\n\
    \        for(Mask choices=rest;choices;choices&=choices-1) {\n            const\
    \ auto j=std::countr_zero(choices);\n            const U tail=dp[rest^(Mask{1}<<j)],d=distance[i][j];\n\
    \            if(tail!=inf && d<=total-tail && tail+d<dp[mask]) {\n           \
    \     dp[mask]=tail+d;matched[mask]=static_cast<unsigned char>(j);\n         \
    \   }\n        }\n    }\n    if(dp.back()==inf) return std::nullopt;\n    std::vector<bool>\
    \ selected(edges.size());\n    std::vector<Id> predecessor;\n    for(Mask mask=count-1;mask;)\
    \ {\n        const auto i=std::countr_zero(mask);\n        const auto j=matched[mask];\n\
    \        const int s=terminals[i];\n        (void)shortest(s,&predecessor);\n\
    \        for(int v=terminals[j];v!=s;) {\n            const Id e=predecessor[v];\n\
    \            selected[e]=!selected[e];v=other(e,v);\n        }\n        mask^=(Mask{1}<<i)|(Mask{1}<<j);\n\
    \    }\n    TJoinResult ans{static_cast<std::int64_t>(dp.back()),{}};\n    for(Id\
    \ i=0;i<edges.size();++i) if(selected[i]) ans.edges.push_back(i);\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 6 \"daily/algorithm/UndirectedStreetInspection.hpp\"\
    \nnamespace eez::daily {\nstruct StreetInspectionPlan {\n    std::uint64_t cost;\n\
    \    std::vector<std::size_t> edges;\n};\n// Traverse every given undirected edge\
    \ >=1 time, from depot to requested finish.\ninline std::optional<StreetInspectionPlan>\n\
    undirected_street_inspection(int n, std::span<const TJoinEdge> edges, int depot,\
    \ int finish) {\n    using namespace transport_detail;\n    auto valid = [&](int\
    \ v) { return v >= 0 && v < n; };\n    check(valid(depot) && valid(finish));\n\
    \    std::vector<int> odd(n);\n    odd[depot] ^= 1;\n    odd[finish] ^= 1;\n \
    \   std::vector<std::vector<std::size_t>> adj(n);\n    std::vector<std::size_t>\
    \ original;\n    U base = 0;\n    auto put = [&](std::size_t e) {\n        auto\
    \ [u, v, w] = edges[e];\n        (void)w;\n        auto id = original.size();\n\
    \        original.push_back(e);\n        adj[u].push_back(id);\n        adj[v].push_back(id);\n\
    \    };\n    for (std::size_t i = 0; i < edges.size(); ++i) {\n        auto [u,\
    \ v, w] = edges[i];\n        check(valid(u) && valid(v) && w >= 0);\n        odd[u]\
    \ ^= 1;\n        odd[v] ^= 1;\n        base = add(base, U(w));\n        put(i);\n\
    \    }\n    std::vector<int> term;\n    for (int v = 0; v < n; ++v)\n        if\
    \ (odd[v])\n            term.push_back(v);\n    auto join = minimum_small_terminal_t_join(n,\
    \ edges, term);\n    if (!join)\n        return std::nullopt;\n    for (auto e\
    \ : join->edges)\n        put(e);\n    std::vector<bool> used(original.size());\n\
    \    std::vector<int> verts{depot};\n    std::vector<std::size_t> stack, back;\n\
    \    while (!verts.empty()) {\n        int u = verts.back();\n        auto &list\
    \ = adj[u];\n        while (!list.empty() && used[list.back()])\n            list.pop_back();\n\
    \        if (list.empty()) {\n            verts.pop_back();\n            if (!stack.empty())\
    \ {\n                back.push_back(original[stack.back()]);\n               \
    \ stack.pop_back();\n            }\n            continue;\n        }\n       \
    \ auto id = list.back();\n        list.pop_back();\n        used[id] = true;\n\
    \        auto [a, b, w] = edges[original[id]];\n        (void)w;\n        verts.push_back(u\
    \ == a ? b : a);\n        stack.push_back(id);\n    }\n    if (back.size() !=\
    \ original.size())\n        return std::nullopt;\n    std::reverse(back.begin(),\
    \ back.end());\n    return StreetInspectionPlan{add(base, U(join->weight)), std::move(back)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UndirectedStreetInspection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UndirectedStreetInspection.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/SmallTerminalTJoin.hpp\"\
    \nnamespace eez::daily {\nstruct StreetInspectionPlan {\n    std::uint64_t cost;\n\
    \    std::vector<std::size_t> edges;\n};\n// Traverse every given undirected edge\
    \ >=1 time, from depot to requested finish.\ninline std::optional<StreetInspectionPlan>\n\
    undirected_street_inspection(int n, std::span<const TJoinEdge> edges, int depot,\
    \ int finish) {\n    using namespace transport_detail;\n    auto valid = [&](int\
    \ v) { return v >= 0 && v < n; };\n    check(valid(depot) && valid(finish));\n\
    \    std::vector<int> odd(n);\n    odd[depot] ^= 1;\n    odd[finish] ^= 1;\n \
    \   std::vector<std::vector<std::size_t>> adj(n);\n    std::vector<std::size_t>\
    \ original;\n    U base = 0;\n    auto put = [&](std::size_t e) {\n        auto\
    \ [u, v, w] = edges[e];\n        (void)w;\n        auto id = original.size();\n\
    \        original.push_back(e);\n        adj[u].push_back(id);\n        adj[v].push_back(id);\n\
    \    };\n    for (std::size_t i = 0; i < edges.size(); ++i) {\n        auto [u,\
    \ v, w] = edges[i];\n        check(valid(u) && valid(v) && w >= 0);\n        odd[u]\
    \ ^= 1;\n        odd[v] ^= 1;\n        base = add(base, U(w));\n        put(i);\n\
    \    }\n    std::vector<int> term;\n    for (int v = 0; v < n; ++v)\n        if\
    \ (odd[v])\n            term.push_back(v);\n    auto join = minimum_small_terminal_t_join(n,\
    \ edges, term);\n    if (!join)\n        return std::nullopt;\n    for (auto e\
    \ : join->edges)\n        put(e);\n    std::vector<bool> used(original.size());\n\
    \    std::vector<int> verts{depot};\n    std::vector<std::size_t> stack, back;\n\
    \    while (!verts.empty()) {\n        int u = verts.back();\n        auto &list\
    \ = adj[u];\n        while (!list.empty() && used[list.back()])\n            list.pop_back();\n\
    \        if (list.empty()) {\n            verts.pop_back();\n            if (!stack.empty())\
    \ {\n                back.push_back(original[stack.back()]);\n               \
    \ stack.pop_back();\n            }\n            continue;\n        }\n       \
    \ auto id = list.back();\n        list.pop_back();\n        used[id] = true;\n\
    \        auto [a, b, w] = edges[original[id]];\n        (void)w;\n        verts.push_back(u\
    \ == a ? b : a);\n        stack.push_back(id);\n    }\n    if (back.size() !=\
    \ original.size())\n        return std::nullopt;\n    std::reverse(back.begin(),\
    \ back.end());\n    return StreetInspectionPlan{add(base, U(join->weight)), std::move(back)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/SmallTerminalTJoin.hpp
  isVerificationFile: false
  path: daily/algorithm/UndirectedStreetInspection.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UndirectedStreetInspection.hpp
layout: document
title: "\u6307\u5B9A\u59CB\u70B9\u7D42\u70B9\u306E\u5168\u8FBA\u5DE1\u56DE\u6700\u77ED\
  \u8DEF\uFF08\u4E2D\u56FD\u4EBA\u90F5\u4FBF\u914D\u9054\u554F\u984C\uFF09"
---

## 問題

重み付き無向道路、車庫、終了地点が与えられる。全入力辺を少なくとも1度通って終了地点に着く最小費用と走行辺列を求める。

## API

`undirected_street_inspection(n,edges,depot,finish)` は最小費用と辺番号つきの巡回経路を返す。

自己辺・並行辺・重み0に対応。車庫と終点が同じ場合は閉じた経路。必要な奇偶補正頂点は22以下、道路重み合計は int64_t 以下。条件上限超過を到達不能とは区別する。

## 計算量

$K$ は奇偶補正が必要な頂点数、$N,M$ は頂点・辺数。 時間 $O(K(N+M)\log(M+2)+K2^K+N+M)$、領域 $O(N+M+2^K)$。

## なぜ正しいか

全辺を1回ずつ通る下界をまず置く。始終点を考慮して次数が合わない頂点だけを端とする最小T-joinが、重複して走るべき最小費用を与える。補った多重グラフでEuler路を復元し、車庫から全辺が連結かも実際に確かめる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UndirectedStreetInspection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<TJoinEdge> e{ {0,1,3},{1,2,2}};auto s=undirected_street_inspection(3,e,0,0);
    assert(s && s->cost==10 && s->edges.size()==4);
}
~~~
{% endraw %}
