---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_edge_cut_metrics.cpp
    title: tests/daily_tree_edge_cut_metrics.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
    title: verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeEdgeCutMetrics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeEdgeCutMetrics.hpp
  bundledCode: "#line 2 \"daily/tree/TreeEdgeCutMetrics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeEdgeCutMetrics.hpp.html\n\
    #line 2 \"daily/tree/TreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter\
    \ {\n    std::int64_t length = 0, radius = 0;\n    std::vector<int> path, centers;\n\
    \    std::vector<std::int64_t> eccentricity;\n};\n\n// Nonnegative lengths. A\
    \ zero-edge path is allowed; centers are vertices.\ninline TreeDiameter tree_diameter(int\
    \ n, std::span<const TreeLengthEdge> edges) {\n    if (n < 0 || edges.size() !=\
    \ (n ? std::size_t(n - 1) : 0))\n        throw std::invalid_argument(\"expected\
    \ a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 4 \"daily/tree/TreeEdgeCutMetrics.hpp\"\
    \n#include <array>\n#include <cstddef>\n#line 12 \"daily/tree/TreeEdgeCutMetrics.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreeCutSideMetrics {\n    std::size_t vertex_count;\n\
    \    std::int64_t eccentricity,diameter;\n    int farthest,diameter_start,diameter_end;\n\
    };\n\ninline std::vector<std::array<TreeCutSideMetrics,2>> tree_edge_cut_metrics(\n\
    \    int n,std::span<const TreeLengthEdge> edges) {\n    using Id=std::size_t;\n\
    \    using I=std::int64_t;\n    using Side=TreeCutSideMetrics;\n    if(n<0) throw\
    \ std::invalid_argument(\"negative edge-cut forest size\");\n    struct Arc {int\
    \ to;Id edge;unsigned at;};\n    std::vector<std::vector<Arc>> graph(n);\n   \
    \ for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];\n        if(u<0\
    \ || u>=n || v<0 || v>=n) throw std::out_of_range(\"edge-cut forest endpoint\"\
    );\n        if(w<0) throw std::invalid_argument(\"negative edge-cut length\");\n\
    \        graph[u].push_back({v,i,0});graph[v].push_back({u,i,1});\n    }\n   \
    \ auto add=[](I a,I b) {\n        if(a>std::numeric_limits<I>::max()-b) throw\
    \ std::overflow_error(\"edge-cut path length\");\n        return a+b;\n    };\n\
    \    auto base=[](int u){return Side{1,0,0,u,u,u};};\n    auto candidate=[](Side&\
    \ a,I d,int u,int v) {\n        if(u>v) std::swap(u,v);\n        if(d>a.diameter\
    \ || (d==a.diameter && std::pair{u,v}<std::pair{a.diameter_start,a.diameter_end}))\
    \ {\n            a.diameter=d;a.diameter_start=u;a.diameter_end=v;\n        }\n\
    \    };\n    auto farthest=[](Side& a,I d,int v) {\n        if(d>a.eccentricity\
    \ || (d==a.eccentricity && v<a.farthest)) {\n            a.eccentricity=d;a.farthest=v;\n\
    \        }\n    };\n    // The two inputs share just the center vertex. Cross\
    \ paths go through it.\n    auto combine=[&](Side a,const Side& b) {\n       \
    \ candidate(a,b.diameter,b.diameter_start,b.diameter_end);\n        candidate(a,add(a.eccentricity,b.eccentricity),a.farthest,b.farthest);\n\
    \        farthest(a,b.eccentricity,b.farthest);\n        a.vertex_count+=b.vertex_count-1;\n\
    \        return a;\n    };\n    auto extend=[&](Side a,int center,I length) {\n\
    \        ++a.vertex_count;\n        a.eccentricity=add(a.eccentricity,length);\n\
    \        candidate(a,a.eccentricity,a.farthest,center);\n        candidate(a,0,center,center);\n\
    \        farthest(a,0,center);\n        return a;\n    };\n    std::vector<int>\
    \ order;\n    std::vector<Id> parent_edge(n,edges.size());\n    std::vector<unsigned>\
    \ parent_side(n);\n    std::vector<bool> seen(n);\n    for(int s=0;s<n;++s) if(!seen[s])\
    \ {\n        const Id start=order.size();\n        seen[s]=true;order.push_back(s);\n\
    \        for(Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for(auto [v,e,side]:graph[u]) if(e!=parent_edge[u]) {\n         \
    \       if(seen[v]) throw std::invalid_argument(\"edge-cut input must be a forest\"\
    );\n                seen[v]=true;\n                parent_edge[v]=e;parent_side[v]=side^1U;order.push_back(v);\n\
    \            }\n        }\n    }\n    std::vector<std::array<Side,2>> out(edges.size());\n\
    \    auto neighbor=[&](int u,Arc a) {\n        return extend(out[a.edge][a.at^1U],u,edges[a.edge].length);\n\
    \    };\n    for(auto it=order.rbegin();it!=order.rend();++it) {\n        const\
    \ int u=*it;\n        if(parent_edge[u]==edges.size()) continue;\n        auto\
    \ side=base(u);\n        for(auto a:graph[u]) if(a.edge!=parent_edge[u]) side=combine(side,neighbor(u,a));\n\
    \        out[parent_edge[u]][parent_side[u]]=side;\n    }\n    std::vector<Side>\
    \ prefix;\n    for(int u:order) {\n        const auto& row=graph[u];\n       \
    \ prefix.resize(row.size()+1);\n        prefix[0]=base(u);\n        for(Id i=0;i<row.size();++i)\
    \ prefix[i+1]=combine(prefix[i],neighbor(u,row[i]));\n        auto suffix=base(u);\n\
    \        for(Id i=row.size();i-->0;) {\n            const auto a=row[i];\n   \
    \         out[a.edge][a.at]=combine(prefix[i],suffix);\n            suffix=combine(neighbor(u,a),suffix);\n\
    \        }\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeEdgeCutMetrics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeEdgeCutMetrics.hpp.html\n\
    #include \"TreeDiameter.hpp\"\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TreeCutSideMetrics\
    \ {\n    std::size_t vertex_count;\n    std::int64_t eccentricity,diameter;\n\
    \    int farthest,diameter_start,diameter_end;\n};\n\ninline std::vector<std::array<TreeCutSideMetrics,2>>\
    \ tree_edge_cut_metrics(\n    int n,std::span<const TreeLengthEdge> edges) {\n\
    \    using Id=std::size_t;\n    using I=std::int64_t;\n    using Side=TreeCutSideMetrics;\n\
    \    if(n<0) throw std::invalid_argument(\"negative edge-cut forest size\");\n\
    \    struct Arc {int to;Id edge;unsigned at;};\n    std::vector<std::vector<Arc>>\
    \ graph(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"edge-cut forest\
    \ endpoint\");\n        if(w<0) throw std::invalid_argument(\"negative edge-cut\
    \ length\");\n        graph[u].push_back({v,i,0});graph[v].push_back({u,i,1});\n\
    \    }\n    auto add=[](I a,I b) {\n        if(a>std::numeric_limits<I>::max()-b)\
    \ throw std::overflow_error(\"edge-cut path length\");\n        return a+b;\n\
    \    };\n    auto base=[](int u){return Side{1,0,0,u,u,u};};\n    auto candidate=[](Side&\
    \ a,I d,int u,int v) {\n        if(u>v) std::swap(u,v);\n        if(d>a.diameter\
    \ || (d==a.diameter && std::pair{u,v}<std::pair{a.diameter_start,a.diameter_end}))\
    \ {\n            a.diameter=d;a.diameter_start=u;a.diameter_end=v;\n        }\n\
    \    };\n    auto farthest=[](Side& a,I d,int v) {\n        if(d>a.eccentricity\
    \ || (d==a.eccentricity && v<a.farthest)) {\n            a.eccentricity=d;a.farthest=v;\n\
    \        }\n    };\n    // The two inputs share just the center vertex. Cross\
    \ paths go through it.\n    auto combine=[&](Side a,const Side& b) {\n       \
    \ candidate(a,b.diameter,b.diameter_start,b.diameter_end);\n        candidate(a,add(a.eccentricity,b.eccentricity),a.farthest,b.farthest);\n\
    \        farthest(a,b.eccentricity,b.farthest);\n        a.vertex_count+=b.vertex_count-1;\n\
    \        return a;\n    };\n    auto extend=[&](Side a,int center,I length) {\n\
    \        ++a.vertex_count;\n        a.eccentricity=add(a.eccentricity,length);\n\
    \        candidate(a,a.eccentricity,a.farthest,center);\n        candidate(a,0,center,center);\n\
    \        farthest(a,0,center);\n        return a;\n    };\n    std::vector<int>\
    \ order;\n    std::vector<Id> parent_edge(n,edges.size());\n    std::vector<unsigned>\
    \ parent_side(n);\n    std::vector<bool> seen(n);\n    for(int s=0;s<n;++s) if(!seen[s])\
    \ {\n        const Id start=order.size();\n        seen[s]=true;order.push_back(s);\n\
    \        for(Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for(auto [v,e,side]:graph[u]) if(e!=parent_edge[u]) {\n         \
    \       if(seen[v]) throw std::invalid_argument(\"edge-cut input must be a forest\"\
    );\n                seen[v]=true;\n                parent_edge[v]=e;parent_side[v]=side^1U;order.push_back(v);\n\
    \            }\n        }\n    }\n    std::vector<std::array<Side,2>> out(edges.size());\n\
    \    auto neighbor=[&](int u,Arc a) {\n        return extend(out[a.edge][a.at^1U],u,edges[a.edge].length);\n\
    \    };\n    for(auto it=order.rbegin();it!=order.rend();++it) {\n        const\
    \ int u=*it;\n        if(parent_edge[u]==edges.size()) continue;\n        auto\
    \ side=base(u);\n        for(auto a:graph[u]) if(a.edge!=parent_edge[u]) side=combine(side,neighbor(u,a));\n\
    \        out[parent_edge[u]][parent_side[u]]=side;\n    }\n    std::vector<Side>\
    \ prefix;\n    for(int u:order) {\n        const auto& row=graph[u];\n       \
    \ prefix.resize(row.size()+1);\n        prefix[0]=base(u);\n        for(Id i=0;i<row.size();++i)\
    \ prefix[i+1]=combine(prefix[i],neighbor(u,row[i]));\n        auto suffix=base(u);\n\
    \        for(Id i=row.size();i-->0;) {\n            const auto a=row[i];\n   \
    \         out[a.edge][a.at]=combine(prefix[i],suffix);\n            suffix=combine(neighbor(u,a),suffix);\n\
    \        }\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: false
  path: daily/tree/TreeEdgeCutMetrics.hpp
  requiredBy:
  - tests/daily_tree_edge_cut_metrics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
documentation_of: daily/tree/TreeEdgeCutMetrics.hpp
layout: document
title: "\u6728\u306E\u5404\u8FBA\u3092\u5207\u3063\u305F\u4E21\u5074\u306E\u76F4\u5F84\
  \u3068\u30B5\u30A4\u30BA (TreeEdgeCutMetrics)"
---

非負長さ付きの無向森が与えられる。各辺を一つだけ切ったとき、その両側の連結成分のサイズ・直径と、元の辺の端点からの最遠距離を求める。

## 問題例

森の各辺を単独で削除したときの両側の連結成分の頂点数、直径・端点および元の辺端点からの最遠点を求める。

切断辺を通るパスの最大長は、両側の端点からの最遠距離と、その辺の長さの和です。これと両側の直径を比較することで、[Library Checker: Tree Diameter](https://judge.yosupo.jp/problem/tree_diameter) の木全体の直径も求められます。

## API

- `tree_edge_cut_metrics(n,edges)`: 非負長さの `TreeLengthEdge{u,v,length}` を持つ無向森。
- `result[i][0]` は入力辺 $i$ を消したときの u 側、`result[i][1]` は v 側。
- `vertex_count` はその側の頂点数（`size_t`）。他の連結成分は含めない。`eccentricity`・`farthest` は元の端点からその側の最遠距離と頂点 ID。
- `diameter`・`diameter_start`・`diameter_end` は側の直径と端点 ID。長さ $0$ の一点パスを許す。
- 同距離の最遠頂点は ID 最小。直径端点は昇順で返し、同長ならその組が辞書順最小。両端同一の一点も候補に含める。
- 切断前の各連結成分の直径が `int64_t` に収まること（範囲超過は std::overflow_error）。離れた成分の辺長や、枝分かれを含む全辺長の合計に対する制限ではない。
  切断同士は独立。他の成分の頂点は答えに含まない。辺がなければ、孤立頂点があっても結果列は空。非空の頂点集合の前処理は行う。

各側の頂点 ID は元のグラフ上の番号。長さ 0 の枝では、最遠点や端点が入力辺に接する頂点と一致するとは限らない。
閉路・平行辺・自己ループや負の辺長は std::invalid_argument、範囲外の端点は std::out_of_range。

## 計算量

時間・領域ともに $O(N)$。
$N$ は頂点数です。 C++20、AVX2 不要です。

各頂点の隣接方向ごとの部分木の最長の枝と直径を集約する。前後の累積値で切る辺だけを除くため、全辺の両側を線形時間で調べられる。

```cpp
#include "daily/tree/TreeEdgeCutMetrics.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TreeLengthEdge> edges{ {0, 1, 8}, {1, 2, 3}, {2, 3, 4} };
    const auto result = tree_edge_cut_metrics(4, edges);
    assert(result[1][0].diameter == 8 && result[1][1].diameter == 4);
}
```
