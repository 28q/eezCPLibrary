---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  - icon: ':warning:'
    path: daily/tree/NearestActiveTreeVertex.hpp
    title: "\u68EE\u4E0A\u306E\u6700\u5BC4\u308A\u6709\u52B9\u9802\u70B9"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeRadiusCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeRadiusCover.hpp
  bundledCode: "#line 2 \"daily/tree/TreeRadiusCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeRadiusCover.hpp.html\n\
    #line 2 \"daily/tree/NearestActiveTreeVertex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/tree/NearestActiveTreeVertex.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <set>\n\
    #line 12 \"daily/tree/NearestActiveTreeVertex.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct NearestActiveTreeHit { int vertex; std::int64_t distance; };\n\nclass\
    \ NearestActiveTreeVertex {\n    CentroidDecomposition tree_;\n    std::vector<std::set<std::pair<int,int>>>\
    \ available_;\n    std::vector<bool> active_;\n\n    void check(int v) const {\n\
    \        if (v<0 || static_cast<std::size_t>(v)>=active_.size()) throw std::out_of_range(\"\
    active tree vertex\");\n    }\n\npublic:\n    NearestActiveTreeVertex(int n,std::span<const\
    \ std::pair<int,int>> edges)\n        :tree_(n,edges,true),available_(n),active_(n)\
    \ {}\n    bool active(int v) const { check(v); return active_[v]; }\n    bool\
    \ set_active(int v,bool value=true) {\n        check(v);\n        if (active_[v]==value)\
    \ return false;\n        active_[v]=value;\n        for (int c=v;c!=-1;c=tree_.parent[c])\
    \ {\n            const std::pair key{tree_.dist[v][tree_.level[c]],v};\n     \
    \       if (value) available_[c].insert(key);\n            else available_[c].erase(key);\n\
    \        }\n        return true;\n    }\n    std::optional<NearestActiveTreeHit>\
    \ nearest(int v) const {\n        check(v);\n        std::optional<std::pair<std::int64_t,int>>\
    \ best;\n        for (int c=v;c!=-1;c=tree_.parent[c]) if (!available_[c].empty())\
    \ {\n            const auto [d,w]=*available_[c].begin();\n            const std::pair\
    \ candidate{std::int64_t(d)+tree_.dist[v][tree_.level[c]],w};\n            if\
    \ (!best || candidate<*best) best=candidate;\n        }\n        if (!best) return\
    \ std::nullopt;\n        return NearestActiveTreeHit{best->second,best->first};\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/tree/TreePathLift.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n#line\
    \ 4 \"daily/tree/TreePathLift.hpp\"\n#include <bit>\n#line 11 \"daily/tree/TreePathLift.hpp\"\
    \n\nnamespace eez::daily {\n\n// Binary lifting with an independently labelled\
    \ value in each edge direction.\ntemplate<class T,class Op>\nclass TreePathLift\
    \ {\npublic:\n    struct Edge { int a,b; T a_to_b,b_to_a; };\n\nprivate:\n   \
    \ T one_;\n    Op op_;\n    std::vector<int> component_,depth_;\n    std::vector<std::vector<int>>\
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
    \ }\n        return op_(left,right);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 11 \"daily/tree/TreeRadiusCover.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ TreeRadiusCoverResult { std::vector<int> centers,separated; };\n\ninline TreeRadiusCoverResult\
    \ cover_tree_terminals(\n    int n,std::span<const std::pair<int,int>> edges,\n\
    \    std::span<const int> terminals,std::int64_t radius) {\n    if (radius<0)\
    \ throw std::invalid_argument(\"negative tree cover radius\");\n    auto unit=[](char,char){return\
    \ char(0);};\n    using Lift=TreePathLift<char,decltype(unit)>;\n    std::vector<Lift::Edge>\
    \ lift_edges;\n    for (auto [a,b]:edges) lift_edges.push_back({a,b,0,0});\n \
    \   const Lift tree(n,lift_edges,0,unit);\n    NearestActiveTreeVertex nearest(n,edges);\n\
    \    std::vector<std::pair<int,int>> sorted;\n    for (int v:terminals) sorted.emplace_back(-tree.depth(v),v);\n\
    \    std::sort(sorted.begin(),sorted.end());\n    TreeRadiusCoverResult out;\n\
    \    for (auto [d,v]:sorted) {\n        const auto c=nearest.nearest(v);\n   \
    \     if (c && c->distance<=radius) continue;\n        const int a=tree.ancestor(v,static_cast<int>(std::min<std::int64_t>(-d,radius)));\n\
    \        nearest.set_active(a);\n        out.centers.push_back(a); out.separated.push_back(v);\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeRadiusCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeRadiusCover.hpp.html\n#include\
    \ \"NearestActiveTreeVertex.hpp\"\n#include \"TreePathLift.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TreeRadiusCoverResult {\
    \ std::vector<int> centers,separated; };\n\ninline TreeRadiusCoverResult cover_tree_terminals(\n\
    \    int n,std::span<const std::pair<int,int>> edges,\n    std::span<const int>\
    \ terminals,std::int64_t radius) {\n    if (radius<0) throw std::invalid_argument(\"\
    negative tree cover radius\");\n    auto unit=[](char,char){return char(0);};\n\
    \    using Lift=TreePathLift<char,decltype(unit)>;\n    std::vector<Lift::Edge>\
    \ lift_edges;\n    for (auto [a,b]:edges) lift_edges.push_back({a,b,0,0});\n \
    \   const Lift tree(n,lift_edges,0,unit);\n    NearestActiveTreeVertex nearest(n,edges);\n\
    \    std::vector<std::pair<int,int>> sorted;\n    for (int v:terminals) sorted.emplace_back(-tree.depth(v),v);\n\
    \    std::sort(sorted.begin(),sorted.end());\n    TreeRadiusCoverResult out;\n\
    \    for (auto [d,v]:sorted) {\n        const auto c=nearest.nearest(v);\n   \
    \     if (c && c->distance<=radius) continue;\n        const int a=tree.ancestor(v,static_cast<int>(std::min<std::int64_t>(-d,radius)));\n\
    \        nearest.set_active(a);\n        out.centers.push_back(a); out.separated.push_back(v);\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/NearestActiveTreeVertex.hpp
  - daily/tree/CentroidDecomposition.hpp
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: daily/tree/TreeRadiusCover.hpp
  requiredBy:
  - tests/daily_graph_resilience_and_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeRadiusCover.hpp
layout: document
title: "\u68EE\u306E\u6307\u5B9A\u9802\u70B9\u3092\u8986\u3046\u6700\u5C11\u306E\u4E2D\
  \u5FC3"
---

辺重みなしの森、指定頂点の集合、距離上限に対し、全指定頂点がいずれかの中心から上限以内になる最少個数の中心を求める。

中心には指定されていない頂点も選べます。距離は辺数で、各成分を独立に覆います。
  半径は非負の `int64_t`。半径が $0$ なら、異なる指定頂点をすべて中心にします。指定頂点の重複は結果を増やしません。

## 問題例

無重みの森の指定頂点集合に対し、各指定頂点から辺数の上限以内に選択頂点が存在するよう選択頂点数を最小化する。

## API

`cover_tree_terminals(n, edges, terminals, radius)` に、$0$ 始まりの森と指定頂点列を渡す。範囲外の頂点は `std::out_of_range`、負の半径・閉路（自己ループ・平行辺を含む）などは `std::invalid_argument`。
- `centers`：最少個数の中心の列。指定頂点がなければ空だが、森の検査と前処理は行う。
- `separated`：指定頂点の部分集合。同じ成分の二頂点は距離が半径の $2$ 倍を超え、別成分の二頂点も一つの中心では同時に覆えない。
  `centers[i]` は `separated[i]` を処理したときに選んだ中心です。集合の大きさが中心数に一致し、最適性の証明になります。

## 計算量

頂点数 $N$、重複込みの指定頂点数 $T$、実際に選んだ中心数 $K$ とする。重心分解とダブリングを含む時間は $O((N+T)\log(N+T)+K\log N\log K)$、領域 $O(N\log N+T)$。$N\le1$ での頂点側の処理は定数。
指定頂点ごとの最近傍探索は $O(\log N)$。中心を追加する場合だけ各重心の集合を更新する。深い指定頂点から見て未被覆なら、半径分の祖先（途中で根に達すれば根）を選ぶ。

```cpp
#include "daily/tree/TreeRadiusCover.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2} };
    std::vector<int> points={0,2};
    auto a=eez::daily::cover_tree_terminals(3,e,points,1);
    return !(a.centers==std::vector<int>{1} && a.separated.size()==1);
}
```
