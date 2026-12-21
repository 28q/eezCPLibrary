---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/incremental_bridge_forest.cpp
    title: tests/incremental_bridge_forest.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp
    title: verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBridgeForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalBridgeForest.hpp
  bundledCode: "#line 2 \"daily/graph/IncrementalBridgeForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBridgeForest.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Bridges under edge insertions\
    \ in an undirected multigraph.\nclass IncrementalBridgeForest {\n    // Separate\
    \ DSUs: ordinary connectivity never depends on forest orientation.\n    std::vector<int>\
    \ cc,ecc,anchor,parent,parent_edge,retired,path_a,path_b;\n    std::vector<std::uint64_t>\
    \ seen;\n    std::vector<bool> bridge;\n    std::uint64_t epoch=0;\n    int active=0;\n\
    \n    static std::size_t checked_size(int n) {\n        if(n<0) throw std::invalid_argument(\"\
    negative bridge forest size\");\n        return std::size_t(n);\n    }\n    void\
    \ check(int u) const {\n        if(u<0 || u>=int(cc.size())) throw std::out_of_range(\"\
    invalid vertex\");\n    }\n    static int find(std::vector<int>& rep,int u) {\n\
    \        int root=u;\n        while(rep[root]>=0) root=rep[root];\n        while(u!=root)\
    \ {\n            int p=rep[u];\n            rep[u]=root;\n            u=p;\n \
    \       }\n        return root;\n    }\n    static int unite(std::vector<int>&\
    \ rep,int a,int b) {\n        if(a==b) return a;\n        if(rep[a]>rep[b]) std::swap(a,b);\n\
    \        rep[a]+=rep[b];\n        rep[b]=a;\n        return a;\n    }\n    int\
    \ block(int v) {\n        return v==-1 ? -1 : anchor[find(ecc,v)];\n    }\n  \
    \  // Reverse both vertex and edge links on the path up the smaller forest.\n\
    \    void reroot(int v) {\n        int child=-1,child_edge=-1;\n        while(v!=-1)\
    \ {\n            const int above=block(parent[v]),edge=parent_edge[v];\n     \
    \       parent[v]=child;\n            parent_edge[v]=child_edge;\n           \
    \ child=v;\n            child_edge=edge;\n            v=above;\n        }\n  \
    \  }\n    void contract(int a,int b) {\n        ++epoch; // at most INT_MAX successful\
    \ edge insertions\n        path_a.clear(); path_b.clear();\n        int lca=-1;\n\
    \        auto step=[&](int& v,std::vector<int>& path) {\n            if(v==-1)\
    \ return false;\n            v=block(v);\n            path.push_back(v);\n   \
    \         if(seen[v]==epoch) {lca=v;return true;}\n            seen[v]=epoch;\n\
    \            v=parent[v];\n            return false;\n        };\n        while(!step(a,path_a)\
    \ && !step(b,path_b)) {}\n        int root=find(ecc,lca);\n        auto erase_path=[&](const\
    \ std::vector<int>& path) {\n            for(int v:path) {\n                if(v==lca)\
    \ break;\n                int id=parent_edge[v];\n                assert(id>=0\
    \ && bridge[id]);\n                bridge[id]=false;\n                --active;\n\
    \                retired.push_back(id);\n                root=unite(ecc,root,find(ecc,v));\n\
    \            }\n        };\n        erase_path(path_a);\n        erase_path(path_b);\n\
    \        // The DSU root is chosen by size; the physical forest node stays LCA.\n\
    \        anchor[root]=lca;\n    }\n\npublic:\n    explicit IncrementalBridgeForest(int\
    \ n)\n        : cc(checked_size(n),-1),ecc(cc.size(),-1),anchor(cc.size()),\n\
    \          parent(cc.size(),-1),parent_edge(cc.size(),-1),seen(cc.size()) {\n\
    \        std::iota(anchor.begin(),anchor.end(),0);\n    }\n    int connected_component(int\
    \ v) { check(v); return find(cc,v); }\n    int two_edge_component(int v) { check(v);\
    \ return block(v); }\n    bool connected(int u,int v) { return connected_component(u)==connected_component(v);\
    \ }\n    bool two_edge_connected(int u,int v) { return two_edge_component(u)==two_edge_component(v);\
    \ }\n    int bridge_count() const { return active; }\n    bool is_bridge(int id)\
    \ const { return bridge.at(id); }\n\n    // Retired IDs from the latest successful\
    \ add_edge, in unspecified order.\n    std::span<const int> last_retired() const\
    \ { return retired; }\n\n    int add_edge(int u,int v) {\n        check(u); check(v);\n\
    \        if(bridge.size()>=std::size_t(std::numeric_limits<int>::max()))\n   \
    \         throw std::length_error(\"too many bridge forest edges\");\n       \
    \ const int id=int(bridge.size());\n        bridge.push_back(false);\n       \
    \ retired.clear();\n        int a=block(u),b=block(v);\n        if(a==b) return\
    \ id;\n        int ca=find(cc,a),cb=find(cc,b);\n        if(ca==cb) contract(a,b);\n\
    \        else {\n            if(cc[ca]<cc[cb]) { std::swap(a,b); std::swap(ca,cb);\
    \ }\n            reroot(a);\n            parent[a]=b;\n            parent_edge[a]=id;\n\
    \            unite(cc,ca,cb);\n            bridge[id]=true;\n            ++active;\n\
    \        }\n        return id;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalBridgeForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBridgeForest.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Bridges under edge insertions\
    \ in an undirected multigraph.\nclass IncrementalBridgeForest {\n    // Separate\
    \ DSUs: ordinary connectivity never depends on forest orientation.\n    std::vector<int>\
    \ cc,ecc,anchor,parent,parent_edge,retired,path_a,path_b;\n    std::vector<std::uint64_t>\
    \ seen;\n    std::vector<bool> bridge;\n    std::uint64_t epoch=0;\n    int active=0;\n\
    \n    static std::size_t checked_size(int n) {\n        if(n<0) throw std::invalid_argument(\"\
    negative bridge forest size\");\n        return std::size_t(n);\n    }\n    void\
    \ check(int u) const {\n        if(u<0 || u>=int(cc.size())) throw std::out_of_range(\"\
    invalid vertex\");\n    }\n    static int find(std::vector<int>& rep,int u) {\n\
    \        int root=u;\n        while(rep[root]>=0) root=rep[root];\n        while(u!=root)\
    \ {\n            int p=rep[u];\n            rep[u]=root;\n            u=p;\n \
    \       }\n        return root;\n    }\n    static int unite(std::vector<int>&\
    \ rep,int a,int b) {\n        if(a==b) return a;\n        if(rep[a]>rep[b]) std::swap(a,b);\n\
    \        rep[a]+=rep[b];\n        rep[b]=a;\n        return a;\n    }\n    int\
    \ block(int v) {\n        return v==-1 ? -1 : anchor[find(ecc,v)];\n    }\n  \
    \  // Reverse both vertex and edge links on the path up the smaller forest.\n\
    \    void reroot(int v) {\n        int child=-1,child_edge=-1;\n        while(v!=-1)\
    \ {\n            const int above=block(parent[v]),edge=parent_edge[v];\n     \
    \       parent[v]=child;\n            parent_edge[v]=child_edge;\n           \
    \ child=v;\n            child_edge=edge;\n            v=above;\n        }\n  \
    \  }\n    void contract(int a,int b) {\n        ++epoch; // at most INT_MAX successful\
    \ edge insertions\n        path_a.clear(); path_b.clear();\n        int lca=-1;\n\
    \        auto step=[&](int& v,std::vector<int>& path) {\n            if(v==-1)\
    \ return false;\n            v=block(v);\n            path.push_back(v);\n   \
    \         if(seen[v]==epoch) {lca=v;return true;}\n            seen[v]=epoch;\n\
    \            v=parent[v];\n            return false;\n        };\n        while(!step(a,path_a)\
    \ && !step(b,path_b)) {}\n        int root=find(ecc,lca);\n        auto erase_path=[&](const\
    \ std::vector<int>& path) {\n            for(int v:path) {\n                if(v==lca)\
    \ break;\n                int id=parent_edge[v];\n                assert(id>=0\
    \ && bridge[id]);\n                bridge[id]=false;\n                --active;\n\
    \                retired.push_back(id);\n                root=unite(ecc,root,find(ecc,v));\n\
    \            }\n        };\n        erase_path(path_a);\n        erase_path(path_b);\n\
    \        // The DSU root is chosen by size; the physical forest node stays LCA.\n\
    \        anchor[root]=lca;\n    }\n\npublic:\n    explicit IncrementalBridgeForest(int\
    \ n)\n        : cc(checked_size(n),-1),ecc(cc.size(),-1),anchor(cc.size()),\n\
    \          parent(cc.size(),-1),parent_edge(cc.size(),-1),seen(cc.size()) {\n\
    \        std::iota(anchor.begin(),anchor.end(),0);\n    }\n    int connected_component(int\
    \ v) { check(v); return find(cc,v); }\n    int two_edge_component(int v) { check(v);\
    \ return block(v); }\n    bool connected(int u,int v) { return connected_component(u)==connected_component(v);\
    \ }\n    bool two_edge_connected(int u,int v) { return two_edge_component(u)==two_edge_component(v);\
    \ }\n    int bridge_count() const { return active; }\n    bool is_bridge(int id)\
    \ const { return bridge.at(id); }\n\n    // Retired IDs from the latest successful\
    \ add_edge, in unspecified order.\n    std::span<const int> last_retired() const\
    \ { return retired; }\n\n    int add_edge(int u,int v) {\n        check(u); check(v);\n\
    \        if(bridge.size()>=std::size_t(std::numeric_limits<int>::max()))\n   \
    \         throw std::length_error(\"too many bridge forest edges\");\n       \
    \ const int id=int(bridge.size());\n        bridge.push_back(false);\n       \
    \ retired.clear();\n        int a=block(u),b=block(v);\n        if(a==b) return\
    \ id;\n        int ca=find(cc,a),cb=find(cc,b);\n        if(ca==cb) contract(a,b);\n\
    \        else {\n            if(cc[ca]<cc[cb]) { std::swap(a,b); std::swap(ca,cb);\
    \ }\n            reroot(a);\n            parent[a]=b;\n            parent_edge[a]=id;\n\
    \            unite(cc,ca,cb);\n            bridge[id]=true;\n            ++active;\n\
    \        }\n        return id;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/IncrementalBridgeForest.hpp
  requiredBy:
  - tests/incremental_bridge_forest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp
documentation_of: daily/graph/IncrementalBridgeForest.hpp
layout: document
title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u6A4B\u30FB\u4E8C\u8FBA\u9023\
  \u7D50\u6210\u5206 (IncrementalBridgeForest)"
---

無向グラフへの辺の追加に対して、現在の橋と二辺連結成分を求める。
二辺連結成分は、すべての橋を除いたグラフの連結成分です。
自己ループや平行辺を許し、同じ端点の辺も別の ID で扱います。

```cpp
#include "daily/graph/IncrementalBridgeForest.hpp"

int main() {
    eez::daily::IncrementalBridgeForest f(2);
    int a = f.add_edge(0, 1);
    if (!f.is_bridge(a)) return 1;
    int b = f.add_edge(0, 1);
    auto retired = f.last_retired();
    return f.is_bridge(a) || f.is_bridge(b)
        || retired.size() != 1 || retired[0] != a;
}
```

## API

`eez::daily::IncrementalBridgeForest(int n)` は頂点だけのグラフで初期化します。
頂点 ID と辺 ID は $0$ 始まり。負の頂点数は `std::invalid_argument`、範囲外の頂点・辺 ID は `std::out_of_range`。追加できる辺は高々 `INT_MAX` 本で、それを超える追加は `std::length_error`。

- `int add_edge(u,v)`：無向辺を追加し、入力順の新しい辺 ID を返します。
  自己ループや、すでに同じ二辺連結成分に属する頂点同士をつなぐ辺にも ID を発行します。削除は扱いません。
- `bool is_bridge(id) const` / `int bridge_count() const`:
  現在その辺が橋かどうか / 橋の総数です。
- `last_retired() const`: 直近の追加により橋でなくなった既存の辺 ID を
  `std::span<const int>` で返します。順序は未規定です。
  同じ辺 ID は全履歴で 1 回しか現れません。追加前は空。次の辺追加、またはオブジェクトへの代入・移動・破棄より前に使い、必要ならコピーします。
- `connected(u,v)` / `two_edge_connected(u,v)`:
  二頂点が同じ連結成分 / 二辺連結成分に属するかどうかです。
- `connected_component(v)` / `two_edge_component(v)`:
  現在の成分の代表頂点を返します。追加後に変わることがあります。

## 仕組みと計算量

通常の連結成分と二辺連結成分を、別々のサイズ付き Union-Find で扱います。
異なる連結成分をつなぐ辺は橋になり、小さい側の森で根までの向きを反転します。
同じ連結成分をつなぐ辺は閉路を作り、その橋のパス上の二辺連結成分を併合します。

各頂点が小さい側の根変更に関与する回数は $O(\log N)$ です。
閉路の探索は両端から交互に登り、消える橋の個数に比例する回数だけ森のリンクをたどる。各橋の消滅は高々 1 回。
Union-Find の探索を $O(\log N)$ と数える保守的な上界では、
初期化は $O(N)$。$N\ge2$ で $M$ 回の追加全体は時間 $O(N\log^2 N+M\log N)$、領域 $O(N+M)$。
成分の照会単体は $O(\log N)$、橋の判定と総数の取得は $O(1)$。頂点が $1$ 個なら、各追加・照会は定数時間。
再帰を使わず、C++20・SIMD 不要です。

背景: [Westbrook–Tarjan, Maintaining bridge-connected and biconnected components on-line](https://doi.org/10.1007/BF01758773)。
