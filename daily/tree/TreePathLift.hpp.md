---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/GomoryHuTree.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u5168\u9802\u70B9\u5BFE\u6700\u5C0F\
      \u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineTreePathMo.hpp
    title: "\u6728\u306E\u30D1\u30B9\u96C6\u5408\u306B\u5BFE\u3059\u308B\u4E00\u62EC\
      \u7167\u4F1A\uFF08Mo \u6CD5\uFF09"
  - icon: ':warning:'
    path: daily/tree/TreePathIntersection.hpp
    title: "\u6728\u306E\u4E8C\u3064\u306E\u30D1\u30B9\u306E\u5171\u901A\u90E8\u5206"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathOrderStatistics.hpp
    title: "\u6728\u30D1\u30B9\u4E0A\u306E\u5024\u306E\u9806\u4F4D\u3068\u9078\u629E"
  - icon: ':warning:'
    path: daily/tree/TreeRadiusCover.hpp
    title: "\u68EE\u306E\u6307\u5B9A\u9802\u70B9\u3092\u8986\u3046\u6700\u5C11\u306E\
      \u4E2D\u5FC3"
  - icon: ':warning:'
    path: tests/daily_graph_cuts_paths_cycles.cpp
    title: tests/daily_graph_cuts_paths_cycles.cpp
  - icon: ':warning:'
    path: tests/daily_graph_games_and_forests.cpp
    title: tests/daily_graph_games_and_forests.cpp
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  - icon: ':warning:'
    path: tests/daily_graph_witnesses.cpp
    title: tests/daily_graph_witnesses.cpp
  - icon: ':warning:'
    path: tests/daily_structured_graph.cpp
    title: tests/daily_structured_graph.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-jump-on-tree-lift.test.cpp
    title: verify/verify-yosupo-tree/yosupo-jump-on-tree-lift.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-range-kth-smallest-tree-path.test.cpp
    title: verify/verify-yosupo-tree/yosupo-range-kth-smallest-tree-path.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-static-range-distinct-tree-mo.test.cpp
    title: verify/verify-yosupo-tree/yosupo-static-range-distinct-tree-mo.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathLift.hpp
  bundledCode: "#line 2 \"daily/tree/TreePathLift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Binary lifting with an independently labelled value\
    \ in each edge direction.\ntemplate<class T,class Op>\nclass TreePathLift {\n\
    public:\n    struct Edge { int a,b; T a_to_b,b_to_a; };\n\nprivate:\n    T one_;\n\
    \    Op op_;\n    std::vector<int> component_,depth_;\n    std::vector<std::vector<int>>\
    \ up_;\n    std::vector<std::vector<T>> asc_,desc_;\n\n    void check(int v) const\
    \ {\n        if (v<0 || std::size_t(v)>=depth_.size()) throw std::out_of_range(\"\
    tree lifting vertex\");\n    }\n\npublic:\n    TreePathLift(int n,std::span<const\
    \ Edge> edges,T one,Op op,std::span<const int> preferred_roots={})\n        :one_(std::move(one)),op_(std::move(op))\
    \ {\n        using Id=std::size_t;\n        if (n<0) throw std::invalid_argument(\"\
    negative forest size\");\n        const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));\n\
    \        component_.assign(n,-1); depth_.assign(n,0);\n        up_.assign(levels,std::vector<int>(n));\n\
    \        asc_.assign(levels,std::vector<T>(n,one_));\n        desc_.assign(levels,std::vector<T>(n,one_));\n\
    \        std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            int a=edges[i].a,b=edges[i].b;\n            check(a); check(b);\n\
    \            adj[a].push_back(i); adj[b].push_back(i);\n        }\n        std::vector<Id>\
    \ incoming(n,edges.size());\n        std::vector<int> queue;\n        const auto\
    \ visit=[&](int root) {\n            if (component_[root]!=-1) return;\n     \
    \       queue.clear(); queue.push_back(root);\n            component_[root]=up_[0][root]=root;\n\
    \            for (Id i=0;i<queue.size();++i) {\n                int u=queue[i];\n\
    \                for (Id j:adj[u]) {\n                    if (j==incoming[u])\
    \ continue;\n                    const auto& e=edges[j];\n                   \
    \ bool forward=e.a==u;\n                    int v=forward ? e.b:e.a;\n       \
    \             if (component_[v]!=-1) throw std::invalid_argument(\"tree lifting\
    \ input is not a forest\");\n                    component_[v]=root; up_[0][v]=u;\
    \ depth_[v]=depth_[u]+1;\n                    asc_[0][v]=forward ? e.b_to_a:e.a_to_b;\n\
    \                    desc_[0][v]=forward ? e.a_to_b:e.b_to_a;\n              \
    \      incoming[v]=j;\n                    queue.push_back(v);\n             \
    \   }\n            }\n        };\n        for (int root:preferred_roots) { check(root);\
    \ visit(root); }\n        for (int root=0;root<n;++root) visit(root);\n      \
    \  for (int k=1;k<levels;++k) for (int v=0;v<n;++v) {\n            int middle=up_[k-1][v];\n\
    \            up_[k][v]=up_[k-1][middle];\n            asc_[k][v]=op_(asc_[k-1][v],asc_[k-1][middle]);\n\
    \            desc_[k][v]=op_(desc_[k-1][middle],desc_[k-1][v]);\n        }\n \
    \   }\n\n    int depth(int v) const { check(v); return depth_[v]; }\n    int root(int\
    \ v) const { check(v); return component_[v]; }\n    int ancestor(int v,int k)\
    \ const {\n        check(v);\n        if (k<0) throw std::invalid_argument(\"\
    negative tree ancestor distance\");\n        if (k>depth_[v]) return -1;\n   \
    \     for (int i=0;k;++i,k>>=1) if (k&1) v=up_[i][v];\n        return v;\n   \
    \ }\n    int lca(int a,int b) const {\n        check(a); check(b);\n        if\
    \ (component_[a]!=component_[b]) return -1;\n        if (depth_[a]<depth_[b])\
    \ std::swap(a,b);\n        a=ancestor(a,depth_[a]-depth_[b]);\n        if (a==b)\
    \ return a;\n        for (int k=int(up_.size());k-->0;) if (up_[k][a]!=up_[k][b])\
    \ {\n            a=up_[k][a]; b=up_[k][b];\n        }\n        return up_[0][a];\n\
    \    }\n    int kth_on_path(int a,int b,int k) const {\n        if (k<0) throw\
    \ std::invalid_argument(\"negative path position\");\n        int w=lca(a,b);\n\
    \        if (w<0) return -1;\n        int x=depth_[a]-depth_[w],y=depth_[b]-depth_[w];\n\
    \        if (k>x+y) return -1;\n        return k<=x ? ancestor(a,k):ancestor(b,x+y-k);\n\
    \    }\n    std::optional<T> fold_up(int v,int k) const {\n        check(v);\n\
    \        if (k<0) throw std::invalid_argument(\"negative tree ancestor distance\"\
    );\n        if (k>depth_[v]) return std::nullopt;\n        T acc=one_;\n     \
    \   for (int i=0;k;++i,k>>=1) if (k&1) { acc=op_(acc,asc_[i][v]); v=up_[i][v];\
    \ }\n        return acc;\n    }\n    std::optional<T> fold(int a,int b) const\
    \ {\n        int w=lca(a,b);\n        if (w<0) return std::nullopt;\n        T\
    \ left=*fold_up(a,depth_[a]-depth_[w]),right=one_;\n        for (int i=0,k=depth_[b]-depth_[w];k;++i,k>>=1)\
    \ if (k&1) {\n            right=op_(desc_[i][b],right); b=up_[i][b];\n       \
    \ }\n        return op_(left,right);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathLift.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <cstddef>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Binary lifting with an independently labelled value in each\
    \ edge direction.\ntemplate<class T,class Op>\nclass TreePathLift {\npublic:\n\
    \    struct Edge { int a,b; T a_to_b,b_to_a; };\n\nprivate:\n    T one_;\n   \
    \ Op op_;\n    std::vector<int> component_,depth_;\n    std::vector<std::vector<int>>\
    \ up_;\n    std::vector<std::vector<T>> asc_,desc_;\n\n    void check(int v) const\
    \ {\n        if (v<0 || std::size_t(v)>=depth_.size()) throw std::out_of_range(\"\
    tree lifting vertex\");\n    }\n\npublic:\n    TreePathLift(int n,std::span<const\
    \ Edge> edges,T one,Op op,std::span<const int> preferred_roots={})\n        :one_(std::move(one)),op_(std::move(op))\
    \ {\n        using Id=std::size_t;\n        if (n<0) throw std::invalid_argument(\"\
    negative forest size\");\n        const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));\n\
    \        component_.assign(n,-1); depth_.assign(n,0);\n        up_.assign(levels,std::vector<int>(n));\n\
    \        asc_.assign(levels,std::vector<T>(n,one_));\n        desc_.assign(levels,std::vector<T>(n,one_));\n\
    \        std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            int a=edges[i].a,b=edges[i].b;\n            check(a); check(b);\n\
    \            adj[a].push_back(i); adj[b].push_back(i);\n        }\n        std::vector<Id>\
    \ incoming(n,edges.size());\n        std::vector<int> queue;\n        const auto\
    \ visit=[&](int root) {\n            if (component_[root]!=-1) return;\n     \
    \       queue.clear(); queue.push_back(root);\n            component_[root]=up_[0][root]=root;\n\
    \            for (Id i=0;i<queue.size();++i) {\n                int u=queue[i];\n\
    \                for (Id j:adj[u]) {\n                    if (j==incoming[u])\
    \ continue;\n                    const auto& e=edges[j];\n                   \
    \ bool forward=e.a==u;\n                    int v=forward ? e.b:e.a;\n       \
    \             if (component_[v]!=-1) throw std::invalid_argument(\"tree lifting\
    \ input is not a forest\");\n                    component_[v]=root; up_[0][v]=u;\
    \ depth_[v]=depth_[u]+1;\n                    asc_[0][v]=forward ? e.b_to_a:e.a_to_b;\n\
    \                    desc_[0][v]=forward ? e.a_to_b:e.b_to_a;\n              \
    \      incoming[v]=j;\n                    queue.push_back(v);\n             \
    \   }\n            }\n        };\n        for (int root:preferred_roots) { check(root);\
    \ visit(root); }\n        for (int root=0;root<n;++root) visit(root);\n      \
    \  for (int k=1;k<levels;++k) for (int v=0;v<n;++v) {\n            int middle=up_[k-1][v];\n\
    \            up_[k][v]=up_[k-1][middle];\n            asc_[k][v]=op_(asc_[k-1][v],asc_[k-1][middle]);\n\
    \            desc_[k][v]=op_(desc_[k-1][middle],desc_[k-1][v]);\n        }\n \
    \   }\n\n    int depth(int v) const { check(v); return depth_[v]; }\n    int root(int\
    \ v) const { check(v); return component_[v]; }\n    int ancestor(int v,int k)\
    \ const {\n        check(v);\n        if (k<0) throw std::invalid_argument(\"\
    negative tree ancestor distance\");\n        if (k>depth_[v]) return -1;\n   \
    \     for (int i=0;k;++i,k>>=1) if (k&1) v=up_[i][v];\n        return v;\n   \
    \ }\n    int lca(int a,int b) const {\n        check(a); check(b);\n        if\
    \ (component_[a]!=component_[b]) return -1;\n        if (depth_[a]<depth_[b])\
    \ std::swap(a,b);\n        a=ancestor(a,depth_[a]-depth_[b]);\n        if (a==b)\
    \ return a;\n        for (int k=int(up_.size());k-->0;) if (up_[k][a]!=up_[k][b])\
    \ {\n            a=up_[k][a]; b=up_[k][b];\n        }\n        return up_[0][a];\n\
    \    }\n    int kth_on_path(int a,int b,int k) const {\n        if (k<0) throw\
    \ std::invalid_argument(\"negative path position\");\n        int w=lca(a,b);\n\
    \        if (w<0) return -1;\n        int x=depth_[a]-depth_[w],y=depth_[b]-depth_[w];\n\
    \        if (k>x+y) return -1;\n        return k<=x ? ancestor(a,k):ancestor(b,x+y-k);\n\
    \    }\n    std::optional<T> fold_up(int v,int k) const {\n        check(v);\n\
    \        if (k<0) throw std::invalid_argument(\"negative tree ancestor distance\"\
    );\n        if (k>depth_[v]) return std::nullopt;\n        T acc=one_;\n     \
    \   for (int i=0;k;++i,k>>=1) if (k&1) { acc=op_(acc,asc_[i][v]); v=up_[i][v];\
    \ }\n        return acc;\n    }\n    std::optional<T> fold(int a,int b) const\
    \ {\n        int w=lca(a,b);\n        if (w<0) return std::nullopt;\n        T\
    \ left=*fold_up(a,depth_[a]-depth_[w]),right=one_;\n        for (int i=0,k=depth_[b]-depth_[w];k;++i,k>>=1)\
    \ if (k&1) {\n            right=op_(desc_[i][b],right); b=up_[i][b];\n       \
    \ }\n        return op_(left,right);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreePathLift.hpp
  requiredBy:
  - daily/tree/OfflineTreePathMo.hpp
  - daily/tree/TreeRadiusCover.hpp
  - daily/tree/TreePathOrderStatistics.hpp
  - daily/tree/TreePathIntersection.hpp
  - daily/graph/GomoryHuTree.hpp
  - tests/daily_graph_games_and_forests.cpp
  - tests/daily_graph_cuts_paths_cycles.cpp
  - tests/daily_graph_witnesses.cpp
  - tests/daily_graph_resilience_and_cover.cpp
  - tests/daily_structured_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-static-range-distinct-tree-mo.test.cpp
  - verify/verify-yosupo-tree/yosupo-jump-on-tree-lift.test.cpp
  - verify/verify-yosupo-tree/yosupo-range-kth-smallest-tree-path.test.cpp
documentation_of: daily/tree/TreePathLift.hpp
layout: document
title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\u30C0\
  \u30D6\u30EA\u30F3\u30B0"
---

各辺の向きごとに値を持つ無向森に対し、祖先やパス上の頂点を求め、始点から終点への順序で辺値を結合する。

頂点は 0 始まり。入力は無向森。辺の自己ループや多重辺は閉路として拒否する。
値の型 `T` はコピー構築・コピー代入可能で、`op` は結合的、`one` はその両側単位元。交換則は不要です。
照会が `const` なので、`op` も `const` で呼び出せる必要があります。

## API

- `TreePathLift<T,Op>(n,edges,one,op,preferred_roots={})`: `Edge{a,b,a_to_b,b_to_a}` の列を渡す。
  各成分で優先根のうち最初のものを根とし、指定がなければ最小番号を根とする。優先根の重複指定は可だが、無視される位置でもその頂点番号は検査する。空の森は辺・優先根とも空で構築できる。
- `depth(v)`、`root(v)`: 根からの深さ、根の番号。
- `ancestor(v,k)`、`lca(a,b)`、`kth_on_path(a,b,k)`: $k$ 辺上の祖先、最小共通祖先、パスの始点から $k$ 辺後の頂点。答えがなければ `-1`。
- `fold_up(v,k)`、`fold(a,b)`: 昇り $k$ 辺、または $a\to b$ の順に結合した値。該当経路がなければ `nullopt`。$a=b$ や $k=0$ の空のパスは単位元です。

負の $k$ は `std::invalid_argument`、範囲外の頂点は `std::out_of_range`。別の木の LCA・`kth_on_path` は $-1$、別の木への `fold` は値なし。これらは成分の検査だけで定数時間。

## 計算量

頂点数 $N$、優先根リストの入力件数（重複込み）を $P$ とすると、構築 $O(N\log N+P)$、領域 $O(N\log N)$。$N\le1$ では優先根の検査以外は定数。
有効な頂点を持つ場合、各祖先・パス操作は $O(\log N)$。`depth` と `root` は $O(1)$。
値と結合のコストを定数時間とした計算量。値が変化する場合は HLD と区間データ構造を使う。

```cpp
#include <string>
#include "daily/tree/TreePathLift.hpp"
int main() {
    auto op=[](const std::string& a,const std::string& b){ return a+b; };
    using L=eez::daily::TreePathLift<std::string,decltype(op)>;
    std::vector<L::Edge> e = { {0,1,"a","A"}, {0,2,"b","B"} };
    L f(3,e,"",op);
    return !(f.fold(1,2)=="Ab" && f.kth_on_path(1,2,1)==0);
}
```
