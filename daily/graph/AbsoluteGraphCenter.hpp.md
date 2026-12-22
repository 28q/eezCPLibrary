---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/absolute_graph_center.cpp
    title: tests/absolute_graph_center.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp
    title: verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/AbsoluteGraphCenter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/AbsoluteGraphCenter.hpp
  bundledCode: "#line 2 \"daily/graph/AbsoluteGraphCenter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/AbsoluteGraphCenter.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Center of a weighted undirected graph, including\
    \ points inside edges.\nclass AbsoluteGraphCenter {\npublic:\n    using Weight=std::uint64_t;\n\
    \    using Wide=__uint128_t;\n    struct Edge { int u,v; Weight weight; };\n \
    \   struct Center {\n        Wide twice_radius;\n        int vertex,edge; // edge\
    \ == -1 at a vertex, vertex == -1 inside an edge\n        Wide twice_offset; //\
    \ measured from edges[edge].u\n    };\n    struct Tree { Center center; std::vector<int>\
    \ edges; };\n\nprivate:\n    static constexpr Wide inf=~Wide(0);\n    using Item=std::pair<Wide,int>;\n\
    \    using Adj=std::vector<std::vector<std::pair<int,int>>>;\n    std::vector<Edge>\
    \ edges;\n    Adj adj;\n    struct Search { std::vector<Wide> dist; std::vector<int>\
    \ parent; };\n\n    Search dijkstra(std::span<const Item> seeds,int scale) const\
    \ {\n        Search a{std::vector<Wide>(adj.size(),inf),std::vector<int>(adj.size(),-1)};\n\
    \        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;\n\
    \        for(auto [d,u]:seeds) if(d<a.dist[u]) {\n            a.dist[u]=d;\n \
    \           pending.emplace(d,u);\n        }\n        while(!pending.empty())\
    \ {\n            auto [d,u]=pending.top(); pending.pop();\n            if(d!=a.dist[u])\
    \ continue;\n            for(auto [v,id]:adj[u]) {\n                Wide next=d+Wide(edges[id].weight)*scale;\n\
    \                if(next>=a.dist[v]) continue;\n                a.dist[v]=next;\
    \ a.parent[v]=id;\n                pending.emplace(next,v);\n            }\n \
    \       }\n        return a;\n    }\n\npublic:\n    AbsoluteGraphCenter(int n,std::vector<Edge>\
    \ input) : edges(std::move(input)) {\n        if(n<=0) throw std::invalid_argument(\"\
    empty graph\");\n        if(edges.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many graph edges\");\n        adj.resize(n);\n\
    \        for(int id=0;id<int(edges.size());++id) {\n            auto [u,v,w]=edges[id];\n\
    \            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"edge endpoint\"\
    );\n            adj[u].emplace_back(v,id);\n            adj[v].emplace_back(u,id);\n\
    \        }\n    }\n\n    std::optional<Center> center(std::span<const int> terminals)\
    \ const {\n        if(terminals.empty()) throw std::invalid_argument(\"empty terminal\
    \ set\");\n        const int n=int(adj.size());\n        std::vector<int> labels(terminals.begin(),terminals.end());\n\
    \        std::sort(labels.begin(),labels.end());\n        labels.erase(std::unique(labels.begin(),labels.end()),labels.end());\n\
    \        for(int v:labels) if(v<0 || v>=n) throw std::out_of_range(\"terminal\
    \ vertex\");\n        const int k=int(labels.size());\n        std::vector<std::vector<Wide>>\
    \ dist;\n        for(int v:labels) {\n            const Item seed{0,v};\n    \
    \        auto d=dijkstra(std::span<const Item>(&seed,1),1).dist;\n           \
    \ if(d[labels.front()]==inf) return std::nullopt;\n            dist.push_back(std::move(d));\n\
    \        }\n        Center best{inf,-1,-1,0};\n        std::vector<std::vector<int>>\
    \ order(n);\n        for(int u=0;u<n;++u) if(dist[0][u]!=inf) {\n            auto&\
    \ row=order[u];\n            row.resize(k);\n            std::iota(row.begin(),row.end(),0);\n\
    \            std::sort(row.begin(),row.end(),[&](int a,int b){return dist[a][u]>dist[b][u];});\n\
    \            Wide radius=2*dist[row[0]][u];\n            if(radius<best.twice_radius)\
    \ best={radius,u,-1,0};\n        }\n\n        for(int id=0;id<int(edges.size());++id)\
    \ {\n            auto [u,v,weight]=edges[id];\n            if(u==v || !weight\
    \ || order[u].empty()) continue;\n            const Wide w=weight, end=2*w;\n\
    \            Wide prev_cut=0, prev_dv=0;\n            bool switched=false;\n \
    \           const auto& row=order[u];\n            for(int i=0;i<k;) {\n     \
    \           Wide du=dist[row[i]][u],dv=0;\n                do { dv=std::max(dv,dist[row[i++]][v]);\
    \ }\n                while(i<k && dist[row[i]][u]==du);\n                if(switched\
    \ && dv<=prev_dv) continue; // dominated terminal pair\n\n                const\
    \ Wide cut=dv+w-du;\n                Wide x=prev_cut;\n                Wide radius=2*du+x;\n\
    \                if(switched) {\n                    // Envelope on [prev_cut,cut]\
    \ is max(flat_up+x,flat_down-x).\n                    const Wide flat_up=2*du,flat_down=2*(w+prev_dv);\n\
    \                    if(flat_down>flat_up) x=std::clamp((flat_down-flat_up)/2,prev_cut,cut);\n\
    \                    radius=std::max(flat_up+x,flat_down-x);\n               \
    \ }\n                if(x && x<end && radius<best.twice_radius)\n            \
    \        best={radius,-1,id,x};\n                switched=true;\n            \
    \    prev_cut=cut; prev_dv=dv;\n            }\n            // After the last switch\
    \ all lines decrease, so the endpoint\n            // already examined among the\
    \ vertices is optimal on that tail.\n        }\n        return best;\n    }\n\n\
    \    std::optional<Tree> minimum_diameter_spanning_tree() const {\n        std::vector<int>\
    \ terminals(adj.size());\n        std::iota(terminals.begin(),terminals.end(),0);\n\
    \        auto c=center(terminals);\n        if(!c) return std::nullopt;\n    \
    \    std::vector<Item> seeds;\n        if(c->edge==-1) seeds.emplace_back(0,c->vertex);\n\
    \        else {\n            auto [u,v,w]=edges[c->edge];\n            seeds.emplace_back(c->twice_offset,u);\n\
    \            seeds.emplace_back(2*Wide(w)-c->twice_offset,v);\n        }\n   \
    \     auto search=dijkstra(seeds,2);\n        std::vector<int> result;\n     \
    \   int roots=0;\n        for(int id:search.parent) {\n            if(id==-1)\
    \ ++roots;\n            else result.push_back(id);\n        }\n        if(roots==2)\
    \ result.push_back(c->edge);\n        return Tree{*c,std::move(result)};\n   \
    \ }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/AbsoluteGraphCenter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/AbsoluteGraphCenter.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Center of a weighted undirected graph, including\
    \ points inside edges.\nclass AbsoluteGraphCenter {\npublic:\n    using Weight=std::uint64_t;\n\
    \    using Wide=__uint128_t;\n    struct Edge { int u,v; Weight weight; };\n \
    \   struct Center {\n        Wide twice_radius;\n        int vertex,edge; // edge\
    \ == -1 at a vertex, vertex == -1 inside an edge\n        Wide twice_offset; //\
    \ measured from edges[edge].u\n    };\n    struct Tree { Center center; std::vector<int>\
    \ edges; };\n\nprivate:\n    static constexpr Wide inf=~Wide(0);\n    using Item=std::pair<Wide,int>;\n\
    \    using Adj=std::vector<std::vector<std::pair<int,int>>>;\n    std::vector<Edge>\
    \ edges;\n    Adj adj;\n    struct Search { std::vector<Wide> dist; std::vector<int>\
    \ parent; };\n\n    Search dijkstra(std::span<const Item> seeds,int scale) const\
    \ {\n        Search a{std::vector<Wide>(adj.size(),inf),std::vector<int>(adj.size(),-1)};\n\
    \        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;\n\
    \        for(auto [d,u]:seeds) if(d<a.dist[u]) {\n            a.dist[u]=d;\n \
    \           pending.emplace(d,u);\n        }\n        while(!pending.empty())\
    \ {\n            auto [d,u]=pending.top(); pending.pop();\n            if(d!=a.dist[u])\
    \ continue;\n            for(auto [v,id]:adj[u]) {\n                Wide next=d+Wide(edges[id].weight)*scale;\n\
    \                if(next>=a.dist[v]) continue;\n                a.dist[v]=next;\
    \ a.parent[v]=id;\n                pending.emplace(next,v);\n            }\n \
    \       }\n        return a;\n    }\n\npublic:\n    AbsoluteGraphCenter(int n,std::vector<Edge>\
    \ input) : edges(std::move(input)) {\n        if(n<=0) throw std::invalid_argument(\"\
    empty graph\");\n        if(edges.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many graph edges\");\n        adj.resize(n);\n\
    \        for(int id=0;id<int(edges.size());++id) {\n            auto [u,v,w]=edges[id];\n\
    \            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"edge endpoint\"\
    );\n            adj[u].emplace_back(v,id);\n            adj[v].emplace_back(u,id);\n\
    \        }\n    }\n\n    std::optional<Center> center(std::span<const int> terminals)\
    \ const {\n        if(terminals.empty()) throw std::invalid_argument(\"empty terminal\
    \ set\");\n        const int n=int(adj.size());\n        std::vector<int> labels(terminals.begin(),terminals.end());\n\
    \        std::sort(labels.begin(),labels.end());\n        labels.erase(std::unique(labels.begin(),labels.end()),labels.end());\n\
    \        for(int v:labels) if(v<0 || v>=n) throw std::out_of_range(\"terminal\
    \ vertex\");\n        const int k=int(labels.size());\n        std::vector<std::vector<Wide>>\
    \ dist;\n        for(int v:labels) {\n            const Item seed{0,v};\n    \
    \        auto d=dijkstra(std::span<const Item>(&seed,1),1).dist;\n           \
    \ if(d[labels.front()]==inf) return std::nullopt;\n            dist.push_back(std::move(d));\n\
    \        }\n        Center best{inf,-1,-1,0};\n        std::vector<std::vector<int>>\
    \ order(n);\n        for(int u=0;u<n;++u) if(dist[0][u]!=inf) {\n            auto&\
    \ row=order[u];\n            row.resize(k);\n            std::iota(row.begin(),row.end(),0);\n\
    \            std::sort(row.begin(),row.end(),[&](int a,int b){return dist[a][u]>dist[b][u];});\n\
    \            Wide radius=2*dist[row[0]][u];\n            if(radius<best.twice_radius)\
    \ best={radius,u,-1,0};\n        }\n\n        for(int id=0;id<int(edges.size());++id)\
    \ {\n            auto [u,v,weight]=edges[id];\n            if(u==v || !weight\
    \ || order[u].empty()) continue;\n            const Wide w=weight, end=2*w;\n\
    \            Wide prev_cut=0, prev_dv=0;\n            bool switched=false;\n \
    \           const auto& row=order[u];\n            for(int i=0;i<k;) {\n     \
    \           Wide du=dist[row[i]][u],dv=0;\n                do { dv=std::max(dv,dist[row[i++]][v]);\
    \ }\n                while(i<k && dist[row[i]][u]==du);\n                if(switched\
    \ && dv<=prev_dv) continue; // dominated terminal pair\n\n                const\
    \ Wide cut=dv+w-du;\n                Wide x=prev_cut;\n                Wide radius=2*du+x;\n\
    \                if(switched) {\n                    // Envelope on [prev_cut,cut]\
    \ is max(flat_up+x,flat_down-x).\n                    const Wide flat_up=2*du,flat_down=2*(w+prev_dv);\n\
    \                    if(flat_down>flat_up) x=std::clamp((flat_down-flat_up)/2,prev_cut,cut);\n\
    \                    radius=std::max(flat_up+x,flat_down-x);\n               \
    \ }\n                if(x && x<end && radius<best.twice_radius)\n            \
    \        best={radius,-1,id,x};\n                switched=true;\n            \
    \    prev_cut=cut; prev_dv=dv;\n            }\n            // After the last switch\
    \ all lines decrease, so the endpoint\n            // already examined among the\
    \ vertices is optimal on that tail.\n        }\n        return best;\n    }\n\n\
    \    std::optional<Tree> minimum_diameter_spanning_tree() const {\n        std::vector<int>\
    \ terminals(adj.size());\n        std::iota(terminals.begin(),terminals.end(),0);\n\
    \        auto c=center(terminals);\n        if(!c) return std::nullopt;\n    \
    \    std::vector<Item> seeds;\n        if(c->edge==-1) seeds.emplace_back(0,c->vertex);\n\
    \        else {\n            auto [u,v,w]=edges[c->edge];\n            seeds.emplace_back(c->twice_offset,u);\n\
    \            seeds.emplace_back(2*Wide(w)-c->twice_offset,v);\n        }\n   \
    \     auto search=dijkstra(seeds,2);\n        std::vector<int> result;\n     \
    \   int roots=0;\n        for(int id:search.parent) {\n            if(id==-1)\
    \ ++roots;\n            else result.push_back(id);\n        }\n        if(roots==2)\
    \ result.push_back(c->edge);\n        return Tree{*c,std::move(result)};\n   \
    \ }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/AbsoluteGraphCenter.hpp
  requiredBy:
  - tests/absolute_graph_center.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp
documentation_of: daily/graph/AbsoluteGraphCenter.hpp
layout: document
title: "\u8FBA\u306E\u5185\u90E8\u3092\u542B\u3080\u7121\u5411\u30B0\u30E9\u30D5\u306E\
  \u7D76\u5BFE\u4E2D\u5FC3\u3068\u6700\u5C0F\u76F4\u5F84\u5168\u57DF\u6728"
---

非負重みの無向グラフ上で、指定された頂点までの最大距離を最小にする点を
求めます。頂点だけでなく、辺の内部に中心がある場合も扱います。
全頂点を対象にすると、得られた中心から最小直径全域木を構成できます。

```cpp
#include "daily/graph/AbsoluteGraphCenter.hpp"

int main() {
    using eez::daily::AbsoluteGraphCenter;
    std::vector<AbsoluteGraphCenter::Edge> edges;
    edges.push_back({0, 1, 5});
    AbsoluteGraphCenter graph(2, std::move(edges));
    auto t = graph.minimum_diameter_spanning_tree();
    if (!t || t->center.twice_radius != 5) return 1;
    return t->center.edge != 0 || t->center.twice_offset != 5;
}
```

## API

`eez::daily::AbsoluteGraphCenter(int n, std::vector<Edge> edges)`。
頂点番号・辺 ID は 0 始まり、`Edge` のフィールドは
`u, v, weight` です。重みは非負の `std::uint64_t` で、
重み 0・平行辺・自己ループを許す。0 重みの辺と自己ループの内部は追加候補として調べない（端点で同等以上の解が得られる）。頂点数は正（違反は `std::invalid_argument`）、辺数は `INT_MAX` 以下。

- `center(std::span<const int> terminals) const`:
  非空の頂点集合に対する絶対中心。`std::optional<Center>` を返し、
  指定頂点が異なる連結成分に分かれていれば `std::nullopt` です。
  同じ頂点を複数回指定しても結果は変わらない。空の指定は `std::invalid_argument`、範囲外の指定は `std::out_of_range`。
  指定頂点が同じ成分にあれば、指定されていない成分が別にあっても中心を返す。頂点で最適半径を達成できれば、辺の内部にも同じ半径の点があっても頂点を返す。
- `minimum_diameter_spanning_tree() const`:
  連結グラフの最小直径全域木。`Tree` には `center` と辺 ID の列
  `edges` が入り、木の直径は `center.twice_radius` です。
  グラフが非連結なら `std::nullopt` を返します。

`Center` の `twice_radius` は最適な最大距離の 2 倍です。
中心が頂点なら `vertex` が頂点番号で `edge=-1`、辺の内部なら
`vertex=-1` で `edge` が辺 ID、`twice_offset` がその辺の u 側端点からの
距離の 2 倍です。距離は符号なし 128 bit で扱い、丸めません。

各指定頂点から最短距離を求めます。辺上の点からある頂点への距離は、
辺の左右の端点を経由する二通りのうち短い方です。
端点での距離の組から、両側とも他の組以下になる組を除くと、
端点に対する距離の大小が逆順に並びます。
これを使い、増加する直線と減少する直線の上側包絡の最小値を調べます。

最小直径全域木は絶対中心からの最短路木です。
中心が辺の内部なら辺を分割した仮想頂点として求め、
最後に仮想頂点を取り除き、必要な場合は元の辺でつなぎます。
参考: [Hakimi](https://doi.org/10.1287/opre.12.3.450),
[Hassin・Tamir](https://www.tau.ac.il/~hassin/diameter_95.pdf)。

$N$ 頂点、$M$ 辺、重複込みの指定数 $P$、異なる指定頂点数 $K$ とし、$X=N+M$ とする。グラフ構築は時間・保持領域とも $$O(N+M)$$。以下は構築後に一回照会する費用で、重複を除くためのソート費用も含む。異なる指定頂点数は $K\le N$ のため、頂点ごとの整列と辺の走査もこの上界に含まれる。
時間 $$O(P\log P+KX\log X)$$、ピーク領域 $$O(P+NK+X)$$。$P=1$ の整列、$X=1$ のグラフ処理はそれぞれ定数時間。全頂点の最小直径全域木では $P=K=N$ で、復元の最短路探索もこの上界に含む。GCC / Clang の非標準 128 bit 整数を使いますが、
SIMD は不要です。
