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
    - https://28q.github.io/eezCPLibrary/daily/graph/BridgeAugmentation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BridgeAugmentation.hpp
  bundledCode: "#line 2 \"daily/graph/BridgeAugmentation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BridgeAugmentation.hpp.html\n\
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
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/graph/BridgeAugmentation.hpp\"\
    \n\nnamespace eez::daily {\n\n// Connected input. Added edges may be parallel\
    \ to previous input edges.\ninline std::vector<std::pair<int,int>> augment_bridges(\n\
    \    int n,std::span<const std::pair<int,int>> edges) {\n    const Lowlink cut(n,edges);\n\
    \    if (!n) return {};\n    const int k=static_cast<int>(cut.groups.size());\n\
    \    if (cut.bridge_forest.size()+1!=cut.groups.size())\n        throw std::invalid_argument(\"\
    bridge augmentation requires a connected graph\");\n    if (k==1) return {};\n\
    \    std::vector<std::vector<int>> adj(k);\n    for (auto [u,v,id]:cut.bridge_forest)\
    \ {\n        (void)id;\n        adj[u].push_back(v); adj[v].push_back(u);\n  \
    \  }\n    std::vector<int> leaf;\n    std::vector<std::pair<int,int>> stack{{0,-1}};\n\
    \    while (!stack.empty()) {\n        const auto [u,p]=stack.back(); stack.pop_back();\n\
    \        if (adj[u].size()==1) leaf.push_back(cut.groups[u].front());\n      \
    \  for (int v:adj[u]) if (v!=p) stack.emplace_back(v,u);\n    }\n    if (leaf.size()%2)\
    \ leaf.push_back(leaf.front());\n    const auto half=leaf.size()/2;\n    std::vector<std::pair<int,int>>\
    \ out;\n    for (std::size_t i=0;i<half;++i) out.emplace_back(leaf[i],leaf[i+half]);\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BridgeAugmentation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BridgeAugmentation.hpp.html\n\
    #include \"Lowlink.hpp\"\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Connected\
    \ input. Added edges may be parallel to previous input edges.\ninline std::vector<std::pair<int,int>>\
    \ augment_bridges(\n    int n,std::span<const std::pair<int,int>> edges) {\n \
    \   const Lowlink cut(n,edges);\n    if (!n) return {};\n    const int k=static_cast<int>(cut.groups.size());\n\
    \    if (cut.bridge_forest.size()+1!=cut.groups.size())\n        throw std::invalid_argument(\"\
    bridge augmentation requires a connected graph\");\n    if (k==1) return {};\n\
    \    std::vector<std::vector<int>> adj(k);\n    for (auto [u,v,id]:cut.bridge_forest)\
    \ {\n        (void)id;\n        adj[u].push_back(v); adj[v].push_back(u);\n  \
    \  }\n    std::vector<int> leaf;\n    std::vector<std::pair<int,int>> stack{{0,-1}};\n\
    \    while (!stack.empty()) {\n        const auto [u,p]=stack.back(); stack.pop_back();\n\
    \        if (adj[u].size()==1) leaf.push_back(cut.groups[u].front());\n      \
    \  for (int v:adj[u]) if (v!=p) stack.emplace_back(v,u);\n    }\n    if (leaf.size()%2)\
    \ leaf.push_back(leaf.front());\n    const auto half=leaf.size()/2;\n    std::vector<std::pair<int,int>>\
    \ out;\n    for (std::size_t i=0;i<half;++i) out.emplace_back(leaf[i],leaf[i+half]);\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/Lowlink.hpp
  isVerificationFile: false
  path: daily/graph/BridgeAugmentation.hpp
  requiredBy:
  - tests/daily_graph_witnesses.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/BridgeAugmentation.hpp
layout: document
title: "\u6700\u5C11\u672C\u6570\u306E\u8FBA\u3067\u6A4B\u3092\u89E3\u6D88"
---

連結な無向多重グラフに対し、追加後のグラフに橋が一本も残らないような最少本数の追加辺を求める。

自己ループと平行辺を含むグラフを扱います。追加辺にも平行辺を使えます。
単純グラフのままにする制約はありません。たとえば 2 頂点 1 辺では元の辺と同じ端点対を 1 本追加します。
頂点番号は $0$ 始まり。空グラフ、または橋が既にない連結グラフでは空列を返します。

## API

`augment_bridges(n, edges)` は追加する無向辺の頂点対を返す。非空で非連結、または頂点数が負なら `std::invalid_argument`。範囲外の辺端点は `std::out_of_range`。追加辺だけを返し、元の辺は結果に含めません。

## 計算量

時間・領域ともに $O(N+M)$。辺二重連結成分を縮約し、橋の木の DFS 葉順を作る。葉の個数 $L$ が奇数なら最初の葉を末尾にも加えて、列の向かい側の葉を結ぶ。非自明な橋の木では $\lceil L/2\rceil$ 本が必要十分。

```cpp
#include "daily/graph/BridgeAugmentation.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1},{1,2}};
    return eez::daily::augment_bridges(3,e).size()!=1;
}
```
