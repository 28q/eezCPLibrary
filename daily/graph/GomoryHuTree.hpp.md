---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_cuts_paths_cycles.cpp
    title: tests/daily_graph_cuts_paths_cycles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/GomoryHuTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GomoryHuTree.hpp
  bundledCode: "#line 2 \"daily/graph/GomoryHuTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/GomoryHuTree.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    daily/tree/TreePathLift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n\
    #line 4 \"daily/tree/TreePathLift.hpp\"\n#include <bit>\n#line 6 \"daily/tree/TreePathLift.hpp\"\
    \n#include <optional>\n#include <span>\n#line 9 \"daily/tree/TreePathLift.hpp\"\
    \n#include <utility>\n#line 11 \"daily/tree/TreePathLift.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Binary lifting with an independently labelled value in each edge direction.\n\
    template<class T,class Op>\nclass TreePathLift {\npublic:\n    struct Edge { int\
    \ a,b; T a_to_b,b_to_a; };\n\nprivate:\n    T one_;\n    Op op_;\n    std::vector<int>\
    \ component_,depth_;\n    std::vector<std::vector<int>> up_;\n    std::vector<std::vector<T>>\
    \ asc_,desc_;\n\n    void check(int v) const {\n        if (v<0 || std::size_t(v)>=depth_.size())\
    \ throw std::out_of_range(\"tree lifting vertex\");\n    }\n\npublic:\n    TreePathLift(int\
    \ n,std::span<const Edge> edges,T one,Op op,std::span<const int> preferred_roots={})\n\
    \        :one_(std::move(one)),op_(std::move(op)) {\n        using Id=std::size_t;\n\
    \        if (n<0) throw std::invalid_argument(\"negative forest size\");\n   \
    \     const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));\n\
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
    \ }\n        return op_(left,right);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 13 \"daily/graph/GomoryHuTree.hpp\"\n\nnamespace eez::daily {\nstruct UndirectedCutEdge\
    \ { int u,v; long long capacity; };\n\nclass GomoryHuTree {\n    using Label=std::pair<long\
    \ long,int>;\n    struct Min { Label operator()(Label a,Label b) const { return\
    \ std::min(a,b); } };\n    using Lift=TreePathLift<Label,Min>;\n    static constexpr\
    \ Label identity{std::numeric_limits<long long>::max(),std::numeric_limits<int>::max()};\n\
    \    int n_;\n    std::vector<UndirectedCutEdge> tree_;\n    Lift index_;\n\n\
    \    static std::vector<UndirectedCutEdge> build(int n,std::span<const UndirectedCutEdge>\
    \ edges) {\n        if (n<0) throw std::invalid_argument(\"negative cut tree size\"\
    );\n        long long total=0;\n        for (auto [a,b,c]:edges) {\n         \
    \   if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range(\"cut tree edge\"\
    );\n            if (c<0) throw std::invalid_argument(\"negative cut capacity\"\
    );\n            if (a==b) continue;\n            if (c>std::numeric_limits<long\
    \ long>::max()-total) throw std::overflow_error(\"cut capacity sum\");\n     \
    \       total+=c;\n        }\n        std::vector<int> parent(n,0);\n        std::vector<long\
    \ long> cut(n);\n        for (int s=1;s<n;++s) {\n            int t=parent[s];\n\
    \            MaxFlow flow(n);\n            for (auto [a,b,c]:edges) if (a!=b &&\
    \ c) { flow.add_edge(a,b,c); flow.add_edge(b,a,c); }\n            const auto value=flow.flow(s,t);\n\
    \            const auto side=flow.min_cut(s);\n            for (int i=1;i<n;++i)\
    \ if (i!=s && parent[i]==t && side[i]) parent[i]=s;\n            if (t!=0 && side[parent[t]])\
    \ {\n                parent[s]=parent[t]; parent[t]=s; cut[s]=cut[t]; cut[t]=value;\n\
    \            } else cut[s]=value;\n        }\n        std::vector<UndirectedCutEdge>\
    \ out;\n        for (int v=1;v<n;++v) out.push_back({v,parent[v],cut[v]});\n \
    \       return out;\n    }\n    static std::vector<Lift::Edge> labels(const std::vector<UndirectedCutEdge>&\
    \ edges) {\n        std::vector<Lift::Edge> v;\n        for (int i=0;i<static_cast<int>(edges.size());++i)\
    \ {\n            const auto [a,b,w]=edges[i];\n            const Label x{w,i};\n\
    \            v.push_back({a,b,x,x});\n        }\n        return v;\n    }\n  \
    \  std::optional<Label> witness(int a,int b) const {\n        const auto x=index_.fold(a,b);\n\
    \        if (a==b) return std::nullopt;\n        return x;\n    }\n\npublic:\n\
    \    GomoryHuTree(int n,std::span<const UndirectedCutEdge> edges)\n        :n_(n),tree_(build(n,edges)),index_(n,labels(tree_),identity,Min{})\
    \ {}\n    const std::vector<UndirectedCutEdge>& tree_edges() const { return tree_;\
    \ }\n    std::optional<long long> cut_value(int a,int b) const {\n        const\
    \ auto w=witness(a,b);\n        if (!w) return std::nullopt;\n        return w->first;\n\
    \    }\n    std::optional<std::vector<bool>> source_side(int a,int b) const {\n\
    \        const auto w=witness(a,b);\n        if (!w) return std::nullopt;\n  \
    \      std::vector<std::vector<int>> g(n_);\n        for (int i=0;i<static_cast<int>(tree_.size());++i)\
    \ if (i!=w->second) {\n            auto [u,v,c]=tree_[i]; (void)c;\n         \
    \   g[u].push_back(v); g[v].push_back(u);\n        }\n        std::vector<bool>\
    \ side(n_);\n        std::vector<int> todo{a}; side[a]=true;\n        for (std::size_t\
    \ i=0;i<todo.size();++i)\n            for (int v:g[todo[i]]) if (!side[v]) { side[v]=true;\
    \ todo.push_back(v); }\n        return side;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GomoryHuTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/GomoryHuTree.hpp.html\n#include\
    \ \"MaxFlow.hpp\"\n#include \"../tree/TreePathLift.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct UndirectedCutEdge { int u,v; long long capacity; };\n\nclass GomoryHuTree\
    \ {\n    using Label=std::pair<long long,int>;\n    struct Min { Label operator()(Label\
    \ a,Label b) const { return std::min(a,b); } };\n    using Lift=TreePathLift<Label,Min>;\n\
    \    static constexpr Label identity{std::numeric_limits<long long>::max(),std::numeric_limits<int>::max()};\n\
    \    int n_;\n    std::vector<UndirectedCutEdge> tree_;\n    Lift index_;\n\n\
    \    static std::vector<UndirectedCutEdge> build(int n,std::span<const UndirectedCutEdge>\
    \ edges) {\n        if (n<0) throw std::invalid_argument(\"negative cut tree size\"\
    );\n        long long total=0;\n        for (auto [a,b,c]:edges) {\n         \
    \   if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range(\"cut tree edge\"\
    );\n            if (c<0) throw std::invalid_argument(\"negative cut capacity\"\
    );\n            if (a==b) continue;\n            if (c>std::numeric_limits<long\
    \ long>::max()-total) throw std::overflow_error(\"cut capacity sum\");\n     \
    \       total+=c;\n        }\n        std::vector<int> parent(n,0);\n        std::vector<long\
    \ long> cut(n);\n        for (int s=1;s<n;++s) {\n            int t=parent[s];\n\
    \            MaxFlow flow(n);\n            for (auto [a,b,c]:edges) if (a!=b &&\
    \ c) { flow.add_edge(a,b,c); flow.add_edge(b,a,c); }\n            const auto value=flow.flow(s,t);\n\
    \            const auto side=flow.min_cut(s);\n            for (int i=1;i<n;++i)\
    \ if (i!=s && parent[i]==t && side[i]) parent[i]=s;\n            if (t!=0 && side[parent[t]])\
    \ {\n                parent[s]=parent[t]; parent[t]=s; cut[s]=cut[t]; cut[t]=value;\n\
    \            } else cut[s]=value;\n        }\n        std::vector<UndirectedCutEdge>\
    \ out;\n        for (int v=1;v<n;++v) out.push_back({v,parent[v],cut[v]});\n \
    \       return out;\n    }\n    static std::vector<Lift::Edge> labels(const std::vector<UndirectedCutEdge>&\
    \ edges) {\n        std::vector<Lift::Edge> v;\n        for (int i=0;i<static_cast<int>(edges.size());++i)\
    \ {\n            const auto [a,b,w]=edges[i];\n            const Label x{w,i};\n\
    \            v.push_back({a,b,x,x});\n        }\n        return v;\n    }\n  \
    \  std::optional<Label> witness(int a,int b) const {\n        const auto x=index_.fold(a,b);\n\
    \        if (a==b) return std::nullopt;\n        return x;\n    }\n\npublic:\n\
    \    GomoryHuTree(int n,std::span<const UndirectedCutEdge> edges)\n        :n_(n),tree_(build(n,edges)),index_(n,labels(tree_),identity,Min{})\
    \ {}\n    const std::vector<UndirectedCutEdge>& tree_edges() const { return tree_;\
    \ }\n    std::optional<long long> cut_value(int a,int b) const {\n        const\
    \ auto w=witness(a,b);\n        if (!w) return std::nullopt;\n        return w->first;\n\
    \    }\n    std::optional<std::vector<bool>> source_side(int a,int b) const {\n\
    \        const auto w=witness(a,b);\n        if (!w) return std::nullopt;\n  \
    \      std::vector<std::vector<int>> g(n_);\n        for (int i=0;i<static_cast<int>(tree_.size());++i)\
    \ if (i!=w->second) {\n            auto [u,v,c]=tree_[i]; (void)c;\n         \
    \   g[u].push_back(v); g[v].push_back(u);\n        }\n        std::vector<bool>\
    \ side(n_);\n        std::vector<int> todo{a}; side[a]=true;\n        for (std::size_t\
    \ i=0;i<todo.size();++i)\n            for (int v:g[todo[i]]) if (!side[v]) { side[v]=true;\
    \ todo.push_back(v); }\n        return side;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: daily/graph/GomoryHuTree.hpp
  requiredBy:
  - tests/daily_graph_cuts_paths_cycles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/GomoryHuTree.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u5168\u9802\u70B9\u5BFE\u6700\u5C0F\u30AB\
  \u30C3\u30C8"
---

容量付き無向グラフに対し、任意の相異なる二頂点を分離する最小カット値と分離集合を求める。

容量は非負。自己ループを除く入力容量の総和は符号付き64ビットに収まること（超過は `std::overflow_error`）。
平行辺を許し、自己ループは非負容量と端点を検査した後で無視する。非連結な頂点対の値は 0。連結でも容量 0 の辺をまたぐだけなら最小カット値は 0 になり得る。

## 問題例

道路ごとに遮断容量がある。指定した都市の組ごとに分離の最小費用と、分離後に片側へ残る都市を求める。

## API

`GomoryHuTree(n, edges)` に `UndirectedCutEdge{u,v,capacity}` の列を渡す。
- `cut_value(a,b)`: 最小カット値。
- `source_side(a,b)`: 最小カットの $a$ 側の頂点集合を真偽値列で返す。複数の最小カットがある場合はその一つで、相手側の指定を入れ替えると同じ木辺を選ぶので元の集合の補集合になる。
- `tree_edges()`: カット木の辺列への const 参照。入力辺の部分集合とは限らず、返す const 参照は管理器の寿命を超えて使わない。$N>0$ なら、元のグラフが非連結でも $N-1$ 辺（重み 0 の辺を含み得る）。
- 有効な同一頂点を指定すると値・集合ともに `nullopt`。範囲外の頂点は `std::out_of_range`。

## 計算量

前処理で最大流を $\max(N-1,0)$ 回解く。Dinic の一般上界で時間 $O(N^3M+N^2)$、領域 $O(M+N\log N)$。値の照会は $O(\log N)$、分離集合の復元は時間・一時領域とも $O(N)$。頂点数 0 は構築できるが、有効な照会はない。カット木上の二頂点間の最小重み辺が答えに対応する。

```cpp
#include "daily/graph/GomoryHuTree.hpp"
int main() {
    std::vector<eez::daily::UndirectedCutEdge> e={ {0,1,3},{1,2,2} };
    eez::daily::GomoryHuTree t(3,e);
    auto side=t.source_side(0,2);
    return !(t.cut_value(0,2)==2 && side && (*side)[0] && !(*side)[2]);
}
```
