---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_queries_and_order.cpp
    title: tests/daily_graph_queries_and_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/EdgeFailureConnectivity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/EdgeFailureConnectivity.hpp
  bundledCode: "#line 2 \"daily/graph/EdgeFailureConnectivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/EdgeFailureConnectivity.hpp.html\n\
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
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/graph/EdgeFailureConnectivity.hpp\"\
    \n\nnamespace eez::daily {\n\n// Preprocess a static undirected multigraph for\
    \ connectivity after one edge removal.\nclass EdgeFailureConnectivity {\n    std::vector<int>\
    \ block_, root_, in_, out_, child_;\n    int components_=0;\n\n    void check(int\
    \ v) const {\n        if (v<0 || static_cast<std::size_t>(v)>=block_.size())\n\
    \            throw std::out_of_range(\"edge failure vertex\");\n    }\npublic:\n\
    \    EdgeFailureConnectivity(int n,std::span<const std::pair<int,int>> edges)\
    \ {\n        auto cut=Lowlink(n,edges);\n        block_=std::move(cut.component);\n\
    \        const int k=static_cast<int>(cut.groups.size());\n        root_.assign(k,-1);\
    \ in_.resize(k); out_.resize(k); child_.assign(edges.size(),-1);\n        std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ adj(k);\n        for (auto [u,v,i]:cut.bridge_forest) { adj[u].emplace_back(v,i);\
    \ adj[v].emplace_back(u,i); }\n        int timer=0;\n        std::vector<std::pair<int,std::size_t>>\
    \ stack;\n        for (int r=0;r<k;++r) if (root_[r]==-1) {\n            ++components_;\n\
    \            root_[r]=r; in_[r]=timer++; stack.emplace_back(r,0);\n          \
    \  while (!stack.empty()) {\n                auto &[u,i]=stack.back();\n     \
    \           if (i==adj[u].size()) { out_[u]=timer; stack.pop_back(); continue;\
    \ }\n                const auto [v,e]=adj[u][i++];\n                if (root_[v]!=-1)\
    \ continue;\n                root_[v]=r; in_[v]=timer++; child_[e]=v; stack.emplace_back(v,0);\n\
    \            }\n        }\n    }\n    int components() const { return components_;\
    \ }\n    bool is_bridge(std::size_t edge) const { return child_.at(edge)!=-1;\
    \ }\n    int components_without(std::size_t edge) const { return components_+int(is_bridge(edge));\
    \ }\n    bool connected_without(int a,int b,std::size_t edge) const {\n      \
    \  check(a); check(b);\n        const int c=child_.at(edge),u=block_[a],v=block_[b];\n\
    \        if (root_[u]!=root_[v]) return false;\n        if (c==-1) return true;\n\
    \        const auto within=[&](int x) { return in_[c]<=in_[x] && in_[x]<out_[c];\
    \ };\n        return within(u)==within(v);\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/EdgeFailureConnectivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/EdgeFailureConnectivity.hpp.html\n\
    #include \"Lowlink.hpp\"\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Preprocess\
    \ a static undirected multigraph for connectivity after one edge removal.\nclass\
    \ EdgeFailureConnectivity {\n    std::vector<int> block_, root_, in_, out_, child_;\n\
    \    int components_=0;\n\n    void check(int v) const {\n        if (v<0 || static_cast<std::size_t>(v)>=block_.size())\n\
    \            throw std::out_of_range(\"edge failure vertex\");\n    }\npublic:\n\
    \    EdgeFailureConnectivity(int n,std::span<const std::pair<int,int>> edges)\
    \ {\n        auto cut=Lowlink(n,edges);\n        block_=std::move(cut.component);\n\
    \        const int k=static_cast<int>(cut.groups.size());\n        root_.assign(k,-1);\
    \ in_.resize(k); out_.resize(k); child_.assign(edges.size(),-1);\n        std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ adj(k);\n        for (auto [u,v,i]:cut.bridge_forest) { adj[u].emplace_back(v,i);\
    \ adj[v].emplace_back(u,i); }\n        int timer=0;\n        std::vector<std::pair<int,std::size_t>>\
    \ stack;\n        for (int r=0;r<k;++r) if (root_[r]==-1) {\n            ++components_;\n\
    \            root_[r]=r; in_[r]=timer++; stack.emplace_back(r,0);\n          \
    \  while (!stack.empty()) {\n                auto &[u,i]=stack.back();\n     \
    \           if (i==adj[u].size()) { out_[u]=timer; stack.pop_back(); continue;\
    \ }\n                const auto [v,e]=adj[u][i++];\n                if (root_[v]!=-1)\
    \ continue;\n                root_[v]=r; in_[v]=timer++; child_[e]=v; stack.emplace_back(v,0);\n\
    \            }\n        }\n    }\n    int components() const { return components_;\
    \ }\n    bool is_bridge(std::size_t edge) const { return child_.at(edge)!=-1;\
    \ }\n    int components_without(std::size_t edge) const { return components_+int(is_bridge(edge));\
    \ }\n    bool connected_without(int a,int b,std::size_t edge) const {\n      \
    \  check(a); check(b);\n        const int c=child_.at(edge),u=block_[a],v=block_[b];\n\
    \        if (root_[u]!=root_[v]) return false;\n        if (c==-1) return true;\n\
    \        const auto within=[&](int x) { return in_[c]<=in_[x] && in_[x]<out_[c];\
    \ };\n        return within(u)==within(v);\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/Lowlink.hpp
  isVerificationFile: false
  path: daily/graph/EdgeFailureConnectivity.hpp
  requiredBy:
  - tests/daily_graph_queries_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/EdgeFailureConnectivity.hpp
layout: document
title: "\u8FBA\u3092\u4E00\u672C\u9664\u3044\u305F\u3068\u304D\u306E\u9023\u7D50\u6027"
---

無向多重グラフと辺の除去質問に対し、指定した辺一本を消した後の二頂点の連結性を求める。

自己ループ・並行辺を許す。各質問は独立で、元のグラフを変更しない。頂点番号・辺番号は 0 始まり。

## API

`EdgeFailureConnectivity(n, edges)` に無向辺の頂点対を渡す。
- `connected_without(u,v,edge)`：指定辺を除いた後に $u,v$ が連結か。
  元から別成分なら偽。指定辺が別成分にある場合は元の連結性を返します。
- `components_without(edge)`：辺除去後の全グラフでの成分数。橋を除いた場合だけ元より $1$ 増えます。
- `is_bridge(edge)` / `components()`：辺が橋かどうか / 元の連結成分数。

範囲外の頂点・辺番号は `std::out_of_range`。辺がないグラフでも元の成分数は照会できますが、有効な辺除去照会はありません。指定した二頂点がもともと非連結でも、辺番号を検査します。

## 計算量

前処理時間・領域 $O(N+M)$、一質問 $O(1)$。辺二重連結成分を縮約し、橋の片側を DFS の連続区間で表す。

```cpp
#include "daily/graph/EdgeFailureConnectivity.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{1,2} };
    eez::daily::EdgeFailureConnectivity index(3,e);
    return index.connected_without(0,2,0) || !index.connected_without(0,2,1);
}
```
