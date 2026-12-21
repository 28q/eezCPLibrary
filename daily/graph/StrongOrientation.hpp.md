---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_witnesses.cpp
    title: tests/daily_graph_witnesses.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/StrongOrientation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StrongOrientation.hpp
  bundledCode: "#line 2 \"daily/graph/StrongOrientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StrongOrientation.hpp.html\n\
    #line 2 \"daily/graph/Lowlink.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct Lowlink\
    \ {\n    struct Bridge { int from_component, to_component; std::size_t edge_id;\
    \ };\n    std::vector<int> order, low, component;\n    std::vector<bool> articulation,\
    \ is_bridge;\n    std::vector<std::vector<int>> groups;\n    std::vector<Bridge>\
    \ bridge_forest;\n\n    Lowlink(int n, std::span<const std::pair<int, int>> edges)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n\
    \        using Size = std::size_t;\n        const Size no_edge = edges.size();\n\
    \        std::vector<std::vector<Size>> adj(n);\n        for (Size i = 0; i <\
    \ edges.size(); ++i) {\n            auto [u, v] = edges[i];\n            if (u\
    \ < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"lowlink vertex\"\
    );\n            adj[u].push_back(i); adj[v].push_back(i);\n        }\n       \
    \ const auto other = [&](int v, Size i) {\n            auto [a, b] = edges[i];\n\
    \            return v == a ? b : a;\n        };\n        order.assign(n, -1);\
    \ low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/graph/StrongOrientation.hpp\"\
    \n#include <optional>\n#line 9 \"daily/graph/StrongOrientation.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// The output at index i is an orientation of input edge i.\n\
    inline std::optional<std::vector<std::pair<int,int>>> strong_orientation(\n  \
    \  int n,std::span<const std::pair<int,int>> edges) {\n    using Id=std::size_t;\n\
    \    Lowlink cut(n,edges);\n    if (cut.groups.size()>1) return std::nullopt;\
    \ // bridge or disconnected\n    std::vector<std::pair<int,int>> out(edges.size());\n\
    \    if (!n) return out;\n    std::vector<std::vector<Id>> adj(n);\n    for (Id\
    \ i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];\n        adj[u].push_back(i);\
    \ adj[v].push_back(i);\n    }\n    std::vector<bool> seen(n),used(edges.size());\n\
    \    std::vector<std::pair<int,Id>> stack{{0,0}};\n    seen[0]=true;\n    while\
    \ (!stack.empty()) {\n        auto& [u,k]=stack.back();\n        if (k==adj[u].size())\
    \ { stack.pop_back(); continue; }\n        const auto id=adj[u][k++];\n      \
    \  if (used[id]) continue;\n        used[id]=true;\n        const auto [a,b]=edges[id];\n\
    \        const int v=u==a ? b : a;\n        out[id]={u,v};\n        if (!seen[v])\
    \ { seen[v]=true; stack.emplace_back(v,0); }\n    }\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StrongOrientation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/StrongOrientation.hpp.html\n\
    #include \"Lowlink.hpp\"\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// The output\
    \ at index i is an orientation of input edge i.\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ strong_orientation(\n    int n,std::span<const std::pair<int,int>> edges) {\n\
    \    using Id=std::size_t;\n    Lowlink cut(n,edges);\n    if (cut.groups.size()>1)\
    \ return std::nullopt; // bridge or disconnected\n    std::vector<std::pair<int,int>>\
    \ out(edges.size());\n    if (!n) return out;\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for (Id i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];\n\
    \        adj[u].push_back(i); adj[v].push_back(i);\n    }\n    std::vector<bool>\
    \ seen(n),used(edges.size());\n    std::vector<std::pair<int,Id>> stack{{0,0}};\n\
    \    seen[0]=true;\n    while (!stack.empty()) {\n        auto& [u,k]=stack.back();\n\
    \        if (k==adj[u].size()) { stack.pop_back(); continue; }\n        const\
    \ auto id=adj[u][k++];\n        if (used[id]) continue;\n        used[id]=true;\n\
    \        const auto [a,b]=edges[id];\n        const int v=u==a ? b : a;\n    \
    \    out[id]={u,v};\n        if (!seen[v]) { seen[v]=true; stack.emplace_back(v,0);\
    \ }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/Lowlink.hpp
  isVerificationFile: false
  path: daily/graph/StrongOrientation.hpp
  requiredBy:
  - tests/daily_graph_witnesses.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/StrongOrientation.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u5F37\u9023\u7D50\u306A\u5411\u304D\u4ED8\
  \u3051"
---

無向多重グラフに対し、全ての辺に向きを付けて強連結になる向き付けを求める。

自己ループ・並行辺を許す。空グラフと単頂点グラフも扱う。頂点番号は 0 始まり。

## API

`strong_orientation(n, edges)` は辺入力順の有向辺列を `optional` で返す。非連結、または橋がある場合は `nullopt`。負の頂点数や範囲外の辺端点は `nullopt` ではなく、それぞれ `std::invalid_argument`・`std::out_of_range`。
空グラフは成功を表す空の辺列を返す（nullopt とは異なる）。自己ループは向き付け後も自己ループ。辺の順序や重複は保存する。

## 計算量

時間・領域ともに $O(N+M)$。Lowlink で橋と連結性を判定し、DFS 木の辺は親から子へ、残りは子孫から祖先へ向ける。

```cpp
#include "daily/graph/StrongOrientation.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1},{1,2},{2,0}};
    auto v = eez::daily::strong_orientation(3,e);
    return !(v && v->size()==e.size());
}
```
