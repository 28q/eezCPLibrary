---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/ranked_interval_schedule_index.cpp
    title: benchmarks/ranked_interval_schedule_index.cpp
  - icon: ':warning:'
    path: tests/k_shortest_walk.cpp
    title: tests/k_shortest_walk.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp
    title: verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/KShortestWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KShortestWalk.hpp
  bundledCode: "#line 2 \"daily/graph/KShortestWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KShortestWalk.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Eppstein\
    \ sidetracks, with lazy sorted enumeration for any source.\nclass KShortestWalk\
    \ {\npublic:\n    using Cost=std::uint64_t;\n    struct Edge { int from,to; Cost\
    \ weight; };\n    struct Walk { Cost cost; std::size_t handle; };\n\nprivate:\n\
    \    struct Node { Cost extra; int edge,left,right,rank; };\n    std::vector<Edge>\
    \ edges;\n    int target;\n    std::vector<Cost> dist;\n    std::vector<bool>\
    \ reached;\n    std::vector<int> successor,root;\n    std::vector<Node> arena{{0,-1,0,0,0}};\n\
    \n    static bool fits(Cost a,Cost b) {\n        return a<=std::numeric_limits<Cost>::max()-b;\n\
    \    }\n    int new_node(Node h) {\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sidetrack heap exceeds int index\");\n\
    \        const int i=int(arena.size());\n        arena.push_back(h);\n       \
    \ return i;\n    }\n    int meld(int a,int b,bool persistent) {\n        if (!a\
    \ || !b) return a?a:b;\n        if (std::pair{arena[b].extra,arena[b].edge}<std::pair{arena[a].extra,arena[a].edge})\n\
    \            std::swap(a,b);\n        Node h=arena[a]; // recursive meld may grow\
    \ the arena\n        h.right=meld(h.right,b,persistent);\n        if (arena[h.left].rank<arena[h.right].rank)\
    \ std::swap(h.left,h.right);\n        h.rank=arena[h.right].rank+1;\n        if\
    \ (persistent) return new_node(h);\n        arena[a]=h;\n        return a;\n \
    \   }\n\npublic:\n    KShortestWalk(int n,std::vector<Edge> input,int t)\n   \
    \     : edges(std::move(input)),target(t) {\n        if (t<0 || t>=n) throw std::invalid_argument(\"\
    invalid walk target\");\n        if (edges.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many walk edges\");\n        dist.resize(n);\n\
    \        reached.resize(n);\n        successor.assign(n,-1);\n        root.resize(n);\n\
    \        std::vector<int> order;\n        {\n            std::vector<std::vector<int>>\
    \ incoming(n);\n            for(int i=0;i<int(edges.size());++i) {\n         \
    \       auto [u,v,w]=edges[i];\n                if(u<0 || u>=n || v<0 || v>=n)\n\
    \                    throw std::out_of_range(\"invalid edge endpoint\");\n   \
    \             incoming[v].push_back(i);\n            }\n            using Item=std::pair<Cost,int>;\n\
    \            std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n\
    \            q.emplace(0,t);\n            reached[t]=true;\n            while(!q.empty())\
    \ {\n                auto [d,v]=q.top(); q.pop();\n                if(d!=dist[v])\
    \ continue;\n                order.push_back(v);\n                for(int id:incoming[v])\
    \ {\n                    auto [u,unused,w]=edges[id];\n                    if(!fits(d,w))\
    \ continue;\n                    const Cost nd=d+w;\n                    if(reached[u]\
    \ && nd>=dist[u]) continue;\n                    reached[u]=true;\n          \
    \          dist[u]=nd;\n                    successor[u]=id; // the head finalized\
    \ strictly before u\n                    q.emplace(nd,u);\n                }\n\
    \            }\n        }\n        arena.reserve(edges.size()+1);\n        for(int\
    \ id=0;id<int(edges.size());++id) {\n            auto [u,v,w]=edges[id];\n   \
    \         if(!reached[u] || !reached[v] || successor[u]==id || !fits(w,dist[v]))\n\
    \                continue;\n            int p=new_node({w+dist[v]-dist[u],id,0,0,1});\n\
    \            root[u]=meld(root[u],p,false);\n        }\n        for(int u:order)\
    \ if(successor[u]!=-1)\n            root[u]=meld(root[u],root[edges[successor[u]].to],true);\n\
    \    }\n\n    class Enumerator {\n        friend class KShortestWalk;\n      \
    \  const KShortestWalk* index;\n        int source;\n        bool started=false;\n\
    \        struct Path { std::size_t previous; int edge; };\n        std::vector<Path>\
    \ emitted;\n        // order breaks equal-cost ties without imposing a path-length\
    \ bound.\n        using Item=std::tuple<Cost,std::size_t,int,std::size_t>;\n \
    \       std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;\n\
    \        std::size_t order=0;\n\n        Enumerator(const KShortestWalk& graph,int\
    \ s) : index(&graph),source(s) {}\n        void offer(Cost base,int node,std::size_t\
    \ previous,Cost subtract=0) {\n            if(node && fits(base-subtract,index->arena[node].extra))\n\
    \                pending.emplace(base-subtract+index->arena[node].extra,\n   \
    \                             order++,node,previous);\n        }\n\n    public:\n\
    \        std::optional<Walk> next() {\n            if(!index->reached[source])\
    \ return std::nullopt;\n            if(!started) {\n                started=true;\n\
    \                emitted.push_back({0,-1});\n                Cost shortest=index->dist[source];\n\
    \                offer(shortest,index->root[source],0);\n                return\
    \ Walk{shortest,0};\n            }\n            if(pending.empty()) return std::nullopt;\n\
    \            auto [cost,unused,node,previous]=pending.top();\n            pending.pop();\n\
    \            auto h=index->arena[node];\n            const std::size_t handle=emitted.size();\n\
    \            emitted.push_back({previous,h.edge});\n            offer(cost,h.left,previous,h.extra);\n\
    \            offer(cost,h.right,previous,h.extra);\n            offer(cost,index->root[index->edges[h.edge].to],handle);\n\
    \            return Walk{cost,handle};\n        }\n\n        // A handle belongs\
    \ to this enumerator; witness storage is allocated\n        // only for this call,\
    \ not for every emitted walk.\n        std::vector<int> edge_ids(std::size_t handle)\
    \ const {\n            if(handle>=emitted.size()) throw std::out_of_range(\"invalid\
    \ walk handle\");\n            std::vector<int> detours,answer;\n            for(std::size_t\
    \ h=handle;h;h=emitted[h].previous)\n                detours.push_back(emitted[h].edge);\n\
    \            int u=source;\n            auto follow=[&](int v) {\n           \
    \     while(u!=v) {\n                    int id=index->successor[u];\n       \
    \             answer.push_back(id);\n                    u=index->edges[id].to;\n\
    \                }\n            };\n            for(auto i=detours.rbegin();i!=detours.rend();++i)\
    \ {\n                auto edge=index->edges[*i];\n                follow(edge.from);\n\
    \                answer.push_back(*i);\n                u=edge.to;\n         \
    \   }\n            follow(index->target);\n            return answer;\n      \
    \  }\n    };\n\n    Enumerator enumerate(int source) const & {\n        if(source<0\
    \ || source>=int(dist.size())) throw std::out_of_range(\"invalid walk source\"\
    );\n        return Enumerator(*this,source);\n    }\n    Enumerator enumerate(int)\
    \ const && = delete;\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KShortestWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/KShortestWalk.hpp.html\n\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n#include\
    \ <optional>\n#include <queue>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Eppstein sidetracks,\
    \ with lazy sorted enumeration for any source.\nclass KShortestWalk {\npublic:\n\
    \    using Cost=std::uint64_t;\n    struct Edge { int from,to; Cost weight; };\n\
    \    struct Walk { Cost cost; std::size_t handle; };\n\nprivate:\n    struct Node\
    \ { Cost extra; int edge,left,right,rank; };\n    std::vector<Edge> edges;\n \
    \   int target;\n    std::vector<Cost> dist;\n    std::vector<bool> reached;\n\
    \    std::vector<int> successor,root;\n    std::vector<Node> arena{{0,-1,0,0,0}};\n\
    \n    static bool fits(Cost a,Cost b) {\n        return a<=std::numeric_limits<Cost>::max()-b;\n\
    \    }\n    int new_node(Node h) {\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sidetrack heap exceeds int index\");\n\
    \        const int i=int(arena.size());\n        arena.push_back(h);\n       \
    \ return i;\n    }\n    int meld(int a,int b,bool persistent) {\n        if (!a\
    \ || !b) return a?a:b;\n        if (std::pair{arena[b].extra,arena[b].edge}<std::pair{arena[a].extra,arena[a].edge})\n\
    \            std::swap(a,b);\n        Node h=arena[a]; // recursive meld may grow\
    \ the arena\n        h.right=meld(h.right,b,persistent);\n        if (arena[h.left].rank<arena[h.right].rank)\
    \ std::swap(h.left,h.right);\n        h.rank=arena[h.right].rank+1;\n        if\
    \ (persistent) return new_node(h);\n        arena[a]=h;\n        return a;\n \
    \   }\n\npublic:\n    KShortestWalk(int n,std::vector<Edge> input,int t)\n   \
    \     : edges(std::move(input)),target(t) {\n        if (t<0 || t>=n) throw std::invalid_argument(\"\
    invalid walk target\");\n        if (edges.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many walk edges\");\n        dist.resize(n);\n\
    \        reached.resize(n);\n        successor.assign(n,-1);\n        root.resize(n);\n\
    \        std::vector<int> order;\n        {\n            std::vector<std::vector<int>>\
    \ incoming(n);\n            for(int i=0;i<int(edges.size());++i) {\n         \
    \       auto [u,v,w]=edges[i];\n                if(u<0 || u>=n || v<0 || v>=n)\n\
    \                    throw std::out_of_range(\"invalid edge endpoint\");\n   \
    \             incoming[v].push_back(i);\n            }\n            using Item=std::pair<Cost,int>;\n\
    \            std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n\
    \            q.emplace(0,t);\n            reached[t]=true;\n            while(!q.empty())\
    \ {\n                auto [d,v]=q.top(); q.pop();\n                if(d!=dist[v])\
    \ continue;\n                order.push_back(v);\n                for(int id:incoming[v])\
    \ {\n                    auto [u,unused,w]=edges[id];\n                    if(!fits(d,w))\
    \ continue;\n                    const Cost nd=d+w;\n                    if(reached[u]\
    \ && nd>=dist[u]) continue;\n                    reached[u]=true;\n          \
    \          dist[u]=nd;\n                    successor[u]=id; // the head finalized\
    \ strictly before u\n                    q.emplace(nd,u);\n                }\n\
    \            }\n        }\n        arena.reserve(edges.size()+1);\n        for(int\
    \ id=0;id<int(edges.size());++id) {\n            auto [u,v,w]=edges[id];\n   \
    \         if(!reached[u] || !reached[v] || successor[u]==id || !fits(w,dist[v]))\n\
    \                continue;\n            int p=new_node({w+dist[v]-dist[u],id,0,0,1});\n\
    \            root[u]=meld(root[u],p,false);\n        }\n        for(int u:order)\
    \ if(successor[u]!=-1)\n            root[u]=meld(root[u],root[edges[successor[u]].to],true);\n\
    \    }\n\n    class Enumerator {\n        friend class KShortestWalk;\n      \
    \  const KShortestWalk* index;\n        int source;\n        bool started=false;\n\
    \        struct Path { std::size_t previous; int edge; };\n        std::vector<Path>\
    \ emitted;\n        // order breaks equal-cost ties without imposing a path-length\
    \ bound.\n        using Item=std::tuple<Cost,std::size_t,int,std::size_t>;\n \
    \       std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;\n\
    \        std::size_t order=0;\n\n        Enumerator(const KShortestWalk& graph,int\
    \ s) : index(&graph),source(s) {}\n        void offer(Cost base,int node,std::size_t\
    \ previous,Cost subtract=0) {\n            if(node && fits(base-subtract,index->arena[node].extra))\n\
    \                pending.emplace(base-subtract+index->arena[node].extra,\n   \
    \                             order++,node,previous);\n        }\n\n    public:\n\
    \        std::optional<Walk> next() {\n            if(!index->reached[source])\
    \ return std::nullopt;\n            if(!started) {\n                started=true;\n\
    \                emitted.push_back({0,-1});\n                Cost shortest=index->dist[source];\n\
    \                offer(shortest,index->root[source],0);\n                return\
    \ Walk{shortest,0};\n            }\n            if(pending.empty()) return std::nullopt;\n\
    \            auto [cost,unused,node,previous]=pending.top();\n            pending.pop();\n\
    \            auto h=index->arena[node];\n            const std::size_t handle=emitted.size();\n\
    \            emitted.push_back({previous,h.edge});\n            offer(cost,h.left,previous,h.extra);\n\
    \            offer(cost,h.right,previous,h.extra);\n            offer(cost,index->root[index->edges[h.edge].to],handle);\n\
    \            return Walk{cost,handle};\n        }\n\n        // A handle belongs\
    \ to this enumerator; witness storage is allocated\n        // only for this call,\
    \ not for every emitted walk.\n        std::vector<int> edge_ids(std::size_t handle)\
    \ const {\n            if(handle>=emitted.size()) throw std::out_of_range(\"invalid\
    \ walk handle\");\n            std::vector<int> detours,answer;\n            for(std::size_t\
    \ h=handle;h;h=emitted[h].previous)\n                detours.push_back(emitted[h].edge);\n\
    \            int u=source;\n            auto follow=[&](int v) {\n           \
    \     while(u!=v) {\n                    int id=index->successor[u];\n       \
    \             answer.push_back(id);\n                    u=index->edges[id].to;\n\
    \                }\n            };\n            for(auto i=detours.rbegin();i!=detours.rend();++i)\
    \ {\n                auto edge=index->edges[*i];\n                follow(edge.from);\n\
    \                answer.push_back(*i);\n                u=edge.to;\n         \
    \   }\n            follow(index->target);\n            return answer;\n      \
    \  }\n    };\n\n    Enumerator enumerate(int source) const & {\n        if(source<0\
    \ || source>=int(dist.size())) throw std::out_of_range(\"invalid walk source\"\
    );\n        return Enumerator(*this,source);\n    }\n    Enumerator enumerate(int)\
    \ const && = delete;\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/KShortestWalk.hpp
  requiredBy:
  - tests/k_shortest_walk.cpp
  - benchmarks/ranked_interval_schedule_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp
documentation_of: daily/graph/KShortestWalk.hpp
layout: document
title: "\u59CB\u70B9\u304B\u3089\u7D42\u70B9\u3078\u306E\u77ED\u3044\u30A6\u30A9\u30FC\
  \u30AF K \u672C\u306E\u5217\u6319\uFF08\u518D\u8A2A\u53EF\uFF09"
---

重みが非負の有向グラフと固定した終点に対し、指定した始点から終点への歩道を、短いものから必要な件数だけ求める。
頂点や辺を繰り返す歩道を許し、辺 ID の列が違えば別々に数えます。
平行辺、自己ループ、重み 0 も使えます。

```cpp
#include "daily/graph/KShortestWalk.hpp"

int main() {
    using eez::daily::KShortestWalk;
    std::vector<KShortestWalk::Edge> edges;
    edges.push_back({0, 2, 3});
    edges.push_back({1, 2, 1});
    edges.push_back({0, 1, 1});
    KShortestWalk index(3, std::move(edges), 2);
    auto from0 = index.enumerate(0);
    auto from1 = index.enumerate(1);
    auto a = from0.next(), b = from1.next();
    if (!a || !b || a->cost != 2 || b->cost != 1) return 1;
    return from0.edge_ids(a->handle) != std::vector<int>{2, 1};
}
```

## API

型名は `eez::daily::KShortestWalk` です。頂点番号・辺 ID は 0 始まりです。
`Edge` は `from, to, weight` を持ち、重みは符号なし 64 bit 整数です。

- `KShortestWalk(n, edges, t)`: 静的な有向グラフと終点 t を渡す。終点が範囲外なら `std::invalid_argument`、辺端点が範囲外なら `std::out_of_range`。辺数は `INT_MAX` 未満。
- `enumerate(s) const`: 始点 s 用の独立した列挙器を返します。
  始点が範囲外なら `std::out_of_range`。元のインデックスに参照を保持するため、一時オブジェクトからは呼べない。列挙器を使い終わるまで元のインデックスを移動・破棄・置換しない。
- 列挙器の `next()`: 次の歩道の `cost` と `handle` を返します。
  列挙できる範囲の歩道が残っていなければ `std::nullopt`。同じコストの順番は未規定。
  到達可能な重み 0 の閉路により、同じコストの歩道が無限にある場合もある。その同値クラスより重い歩道まで順位が進むとは限らない。
- 列挙器の `edge_ids(handle) const`: 取り出した歩道を辺 ID の列として復元します。
  ハンドルは取得した列挙器に属し、その後に `next()` を呼んでも使える。未取得の数値や他の列挙器のハンドルは使わない。
  現在の取得件数以上のハンドルは `std::out_of_range`。別列挙器から渡した同じ数値を検出する仕組みはない。

始点と終点が同じなら空の歩道も数えます。一度終点を通ったあと、別の辺を経由して
再び終点に戻る歩道も対象です。コストが `UINT64_MAX` を超える歩道だけは列挙せず、
ちょうど `UINT64_MAX` のコストは有効。グラフ上で終点に到達できても、最短歩道のコストがその上限を超える場合、最初から `next()` は `nullopt`。

[Eppstein の方法](https://www.ics.uci.edu/~eppstein/pubs/Epp-SJC-98.pdf)に従い、
最短路木の辺と、それ以外の辺への寄り道に分けます。
寄り道の候補を永続左偏木で共有し、列挙器ではコストの優先度付きキューで扱います。
頂点数を $N$、辺数を $M$、その和を $X$ とする。
前処理は $$O(X\log X)$$（$X=1$ は定数時間）、領域は $$O(X+N\log M)$$（$M\le1$ は $$O(X)$$）。
1 列挙器で先頭 $K$ 件を取り出す時間は $O(K\log K)$、追加領域は $O(K)$。
辺数 $L$ の歩道を復元する時間と一時領域は $O(L)$。復元を呼ぶまで辺列自体は保存しない。先頭 $1$ 件までの列挙と辺を含まない歩道の復元は時間・追加領域とも定数。
