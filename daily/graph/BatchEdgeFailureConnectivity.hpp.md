---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/RollbackUnionFind.hpp
    title: "\u5DFB\u304D\u623B\u3057\u4ED8\u304D Union-Find"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/cactus_vertex_failures.cpp
    title: benchmarks/cactus_vertex_failures.cpp
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BatchEdgeFailureConnectivity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BatchEdgeFailureConnectivity.hpp
  bundledCode: "#line 2 \"daily/graph/BatchEdgeFailureConnectivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BatchEdgeFailureConnectivity.hpp.html\n\
    #line 2 \"daily/data-structure/RollbackUnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackUnionFind.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass RollbackUnionFind {\n    struct Change { int\
    \ a, b, size_a, size_b; };\n    std::vector<int> parent_;\n    std::vector<Change>\
    \ history_;\n    int components_;\n\n    static std::size_t checked(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative rollback DSU size\"\
    );\n        return std::size_t(n);\n    }\n\npublic:\n    explicit RollbackUnionFind(int\
    \ n) : parent_(checked(n), -1), components_(n) {}\n    int leader(int v) const\
    \ {\n        while (parent_.at(v) >= 0) v = parent_[v];\n        return v;\n \
    \   }\n    bool same(int a, int b) const { return leader(a) == leader(b); }\n\
    \    int size(int v) const { return -parent_[leader(v)]; }\n    int component_count()\
    \ const noexcept { return components_; }\n\n    bool merge(int a, int b) {\n \
    \       a = leader(a); b = leader(b);\n        if (a == b) return false;\n   \
    \     if (parent_[a] > parent_[b]) std::swap(a, b);\n        history_.push_back({a,\
    \ b, parent_[a], parent_[b]});\n        parent_[a] += parent_[b];\n        parent_[b]\
    \ = a;\n        --components_;\n        return true;\n    }\n    std::size_t snapshot()\
    \ const noexcept { return history_.size(); }\n    bool undo() {\n        if (history_.empty())\
    \ return false;\n        const auto [a, b, pa, pb] = history_.back();\n      \
    \  history_.pop_back();\n        parent_[a] = pa; parent_[b] = pb;\n        ++components_;\n\
    \        return true;\n    }\n    void rollback(std::size_t token) {\n       \
    \ if (token > snapshot()) throw std::out_of_range(\"rollback DSU depth\");\n \
    \       while (snapshot() > token) undo();\n    }\n};\n\n} // namespace eez::daily\n\
    #line 5 \"daily/graph/BatchEdgeFailureConnectivity.hpp\"\n#include <limits>\n\
    #include <span>\n#line 10 \"daily/graph/BatchEdgeFailureConnectivity.hpp\"\n\n\
    namespace eez::daily {\n\nstruct BatchEdgeFailureQuery { int a,b; std::vector<std::size_t>\
    \ removed_edges; };\nstruct BatchEdgeFailureAnswer { bool connected; int components,size_a,size_b;\
    \ };\n\n// Each query starts from the original undirected graph.\ninline std::vector<BatchEdgeFailureAnswer>\
    \ batch_edge_failure_connectivity(\n    int n,std::span<const std::pair<int,int>>\
    \ edges,std::span<const BatchEdgeFailureQuery> queries) {\n    using Size=std::size_t;\n\
    \    if (n<0) throw std::invalid_argument(\"negative edge-failure graph size\"\
    );\n    auto check=[&](int v) { if (v<0 || v>=n) throw std::out_of_range(\"batch\
    \ failure vertex\"); };\n    for (auto [u,v]:edges) { check(u);check(v); }\n \
    \   const Size q=queries.size();\n    if (!q) return {};\n    std::vector<std::vector<Size>>\
    \ absent(edges.size());\n    for (Size i=0;i<q;++i) {\n        check(queries[i].a);\
    \ check(queries[i].b);\n        for (Size e:queries[i].removed_edges) {\n    \
    \        auto& v=absent.at(e);\n            if (v.empty() || v.back()!=i) v.push_back(i);\n\
    \        }\n    }\n    Size base=1;\n    while (base<q) {\n        if (base>std::numeric_limits<Size>::max()/2)\
    \ throw std::length_error(\"too many failure queries\");\n        base*=2;\n \
    \   }\n    if (base>std::vector<std::vector<Size>>{}.max_size()/2) throw std::length_error(\"\
    too many failure queries\");\n    std::vector<std::vector<Size>> active(2*base);\n\
    \    RollbackUnionFind uf(n);\n    auto include=[&](Size l,Size r,Size edge) {\n\
    \        for (l+=base,r+=base;l<r;l/=2,r/=2) {\n            if (l&1) active[l++].push_back(edge);\n\
    \            if (r&1) active[--r].push_back(edge);\n        }\n    };\n    for\
    \ (Size i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];\n      \
    \  if (u==v) continue;\n        if (absent[i].empty()) { uf.merge(u,v); continue;\
    \ }\n        Size begin=0;\n        for (Size time:absent[i]) { include(begin,time,i);\
    \ begin=time+1; }\n        include(begin,q,i);\n    }\n    std::vector<BatchEdgeFailureAnswer>\
    \ result(q);\n    auto solve=[&](auto&& self,Size node)->void {\n        const\
    \ auto saved=uf.snapshot();\n        for (Size e:active[node]) uf.merge(edges[e].first,edges[e].second);\n\
    \        if (node<base) { self(self,node*2); self(self,node*2+1); }\n        else\
    \ if (node-base<q) {\n            const Size i=node-base;\n            const int\
    \ a=queries[i].a,b=queries[i].b;\n            result[i]={uf.same(a,b),uf.component_count(),uf.size(a),uf.size(b)};\n\
    \        }\n        uf.rollback(saved);\n    };\n    solve(solve,1);\n    return\
    \ result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BatchEdgeFailureConnectivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BatchEdgeFailureConnectivity.hpp.html\n\
    #include \"../data-structure/RollbackUnionFind.hpp\"\n#include <cstddef>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct BatchEdgeFailureQuery { int a,b;\
    \ std::vector<std::size_t> removed_edges; };\nstruct BatchEdgeFailureAnswer {\
    \ bool connected; int components,size_a,size_b; };\n\n// Each query starts from\
    \ the original undirected graph.\ninline std::vector<BatchEdgeFailureAnswer> batch_edge_failure_connectivity(\n\
    \    int n,std::span<const std::pair<int,int>> edges,std::span<const BatchEdgeFailureQuery>\
    \ queries) {\n    using Size=std::size_t;\n    if (n<0) throw std::invalid_argument(\"\
    negative edge-failure graph size\");\n    auto check=[&](int v) { if (v<0 || v>=n)\
    \ throw std::out_of_range(\"batch failure vertex\"); };\n    for (auto [u,v]:edges)\
    \ { check(u);check(v); }\n    const Size q=queries.size();\n    if (!q) return\
    \ {};\n    std::vector<std::vector<Size>> absent(edges.size());\n    for (Size\
    \ i=0;i<q;++i) {\n        check(queries[i].a); check(queries[i].b);\n        for\
    \ (Size e:queries[i].removed_edges) {\n            auto& v=absent.at(e);\n   \
    \         if (v.empty() || v.back()!=i) v.push_back(i);\n        }\n    }\n  \
    \  Size base=1;\n    while (base<q) {\n        if (base>std::numeric_limits<Size>::max()/2)\
    \ throw std::length_error(\"too many failure queries\");\n        base*=2;\n \
    \   }\n    if (base>std::vector<std::vector<Size>>{}.max_size()/2) throw std::length_error(\"\
    too many failure queries\");\n    std::vector<std::vector<Size>> active(2*base);\n\
    \    RollbackUnionFind uf(n);\n    auto include=[&](Size l,Size r,Size edge) {\n\
    \        for (l+=base,r+=base;l<r;l/=2,r/=2) {\n            if (l&1) active[l++].push_back(edge);\n\
    \            if (r&1) active[--r].push_back(edge);\n        }\n    };\n    for\
    \ (Size i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];\n      \
    \  if (u==v) continue;\n        if (absent[i].empty()) { uf.merge(u,v); continue;\
    \ }\n        Size begin=0;\n        for (Size time:absent[i]) { include(begin,time,i);\
    \ begin=time+1; }\n        include(begin,q,i);\n    }\n    std::vector<BatchEdgeFailureAnswer>\
    \ result(q);\n    auto solve=[&](auto&& self,Size node)->void {\n        const\
    \ auto saved=uf.snapshot();\n        for (Size e:active[node]) uf.merge(edges[e].first,edges[e].second);\n\
    \        if (node<base) { self(self,node*2); self(self,node*2+1); }\n        else\
    \ if (node-base<q) {\n            const Size i=node-base;\n            const int\
    \ a=queries[i].a,b=queries[i].b;\n            result[i]={uf.same(a,b),uf.component_count(),uf.size(a),uf.size(b)};\n\
    \        }\n        uf.rollback(saved);\n    };\n    solve(solve,1);\n    return\
    \ result;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/RollbackUnionFind.hpp
  isVerificationFile: false
  path: daily/graph/BatchEdgeFailureConnectivity.hpp
  requiredBy:
  - tests/daily_graph_resilience_and_cover.cpp
  - benchmarks/cactus_vertex_failures.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/BatchEdgeFailureConnectivity.hpp
layout: document
title: "\u8907\u6570\u8FBA\u3092\u540C\u6642\u306B\u9664\u3044\u305F\u9023\u7D50\u6027"
---

無向多重グラフと、辺の除去集合を指定する独立な質問列に対し、除去後の二頂点の連結性・所属成分サイズ・成分数を求める。

各質問は元のグラフからやり直す。自己ループと平行辺を許し、除去対象は 0 始まりの辺番号で指定する。除去集合で同じ番号が重複しても一回として扱う。

## 問題例

複数の道路を未使用にする事故シナリオごとに、二都市が連結か、何都市の成分に属するかを求める。

## API

`batch_edge_failure_connectivity(n, edges, queries)`。質問型は `BatchEdgeFailureQuery{a,b,removed_edges}`。結果は照会の入力順で、`connected` は二頂点の連結性、`components` はグラフ全体の成分数、
`size_a` と `size_b` は指定した各頂点が属する成分の大きさです。
除去する辺がない照会も使えます。辺番号や頂点番号が範囲外なら `std::out_of_range`。照会が空でも入力辺の端点を検査します。

## 計算量

頂点数 $N$、辺数 $M$、質問数 $Q$、除去リストの総長 $R$、各照会内の重複を除いた総長 $D$ とする。
$Q\geq 1$ の時間は $O(N+R+(M+Q+D\log(Q+2))\log(N+2))$、領域は $O(N+M+Q+D\log(Q+2))$。
$Q=0$ なら入力辺の検査だけを行い、時間 $O(M)$、追加領域 $O(1)$。この検査は辺がなければ定数時間。一度も消されない辺を先に併合し、残りの有効質問区間をセグメント木に載せて巻き戻し Union–Find を使う。

```cpp
#include "daily/graph/BatchEdgeFailureConnectivity.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{0,2} };
    std::vector<eez::daily::BatchEdgeFailureQuery> q={ {0,2,{0,2} },{0,2,{1} } };
    auto a=eez::daily::batch_edge_failure_connectivity(3,e,q);
    return !(!a[0].connected && a[0].size_a==1 && a[1].connected);
}
```
