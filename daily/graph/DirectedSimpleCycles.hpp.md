---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_cuts_paths_cycles.cpp
    title: tests/daily_graph_cuts_paths_cycles.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp
    title: verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DirectedSimpleCycles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedSimpleCycles.hpp
  bundledCode: "#line 2 \"daily/graph/DirectedSimpleCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedSimpleCycles.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DirectedSimpleCycles.hpp\"\
    \n#include <limits>\n#include <set>\n#include <span>\n#include <stdexcept>\n#line\
    \ 11 \"daily/graph/DirectedSimpleCycles.hpp\"\n\nnamespace eez::daily {\n\n//\
    \ Johnson's cycle listing; emit receives a non-closed vertex sequence.\n// Returning\
    \ false from emit stops immediately and the function returns false.\ntemplate<class\
    \ Emit>\nbool enumerate_directed_simple_cycles(std::vector<std::vector<int>> graph,Emit\
    \ emit) {\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many directed cycle vertices\");\n    const\
    \ int n=static_cast<int>(graph.size());\n    for (auto& adj:graph) {\n       \
    \ for (int v:adj) if (v<0 || v>=n) throw std::out_of_range(\"directed cycle vertex\"\
    );\n        std::sort(adj.begin(),adj.end());\n        adj.erase(std::unique(adj.begin(),adj.end()),adj.end());\n\
    \    }\n    for (int low=0;low<n;) {\n        std::vector<std::vector<int>> rest(n);\n\
    \        for (int u=low;u<n;++u)\n            rest[u].assign(std::lower_bound(graph[u].begin(),graph[u].end(),low),graph[u].end());\n\
    \        const auto scc=scc_ids(rest);\n        std::vector<int> count(scc.count);\n\
    \        for (int u=low;u<n;++u) ++count[scc.id[u]];\n        int s=low;\n   \
    \     while (s<n && count[scc.id[s]]==1 && !std::binary_search(rest[s].begin(),rest[s].end(),s))\
    \ ++s;\n        if (s==n) break;\n        const int component=scc.id[s];\n   \
    \     std::vector<bool> blocked(n);\n        std::vector<std::set<int>> waits(n);\n\
    \        std::vector<int> path,pending;\n        auto unblock=[&](int v) {\n \
    \           pending.push_back(v);\n            while (!pending.empty()) {\n  \
    \              const int u=pending.back(); pending.pop_back();\n             \
    \   if (!blocked[u]) continue;\n                blocked[u]=false;\n          \
    \      for (int w:waits[u]) if (blocked[w]) pending.push_back(w);\n          \
    \      waits[u].clear();\n            }\n        };\n        struct Frame { int\
    \ v; std::size_t next=0; bool found=false; };\n        std::vector<Frame> stack;\n\
    \        auto add=[&](int v){ blocked[v]=true; path.push_back(v); stack.push_back({v,0,false});\
    \ };\n        add(s);\n        while (!stack.empty()) {\n            auto& frame=stack.back();\n\
    \            const int v=frame.v;\n            if (frame.next<rest[v].size())\
    \ {\n                const int w=rest[v][frame.next++];\n                if (scc.id[w]!=component)\
    \ continue;\n                if (w==s) {\n                    if (!emit(std::span<const\
    \ int>(path))) return false;\n                    frame.found=true;\n        \
    \        } else if (!blocked[w]) add(w);\n                continue;\n        \
    \    }\n            const bool found=frame.found;\n            if (found) unblock(v);\n\
    \            else for (int w:rest[v]) if (scc.id[w]==component) waits[w].insert(v);\n\
    \            stack.pop_back(); path.pop_back();\n            if (!stack.empty()\
    \ && found) stack.back().found=true;\n        }\n        low=s+1;\n    }\n   \
    \ return true;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedSimpleCycles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DirectedSimpleCycles.hpp.html\n\
    #include \"StronglyConnectedComponents.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <limits>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Johnson's cycle listing; emit receives\
    \ a non-closed vertex sequence.\n// Returning false from emit stops immediately\
    \ and the function returns false.\ntemplate<class Emit>\nbool enumerate_directed_simple_cycles(std::vector<std::vector<int>>\
    \ graph,Emit emit) {\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many directed cycle vertices\");\n    const\
    \ int n=static_cast<int>(graph.size());\n    for (auto& adj:graph) {\n       \
    \ for (int v:adj) if (v<0 || v>=n) throw std::out_of_range(\"directed cycle vertex\"\
    );\n        std::sort(adj.begin(),adj.end());\n        adj.erase(std::unique(adj.begin(),adj.end()),adj.end());\n\
    \    }\n    for (int low=0;low<n;) {\n        std::vector<std::vector<int>> rest(n);\n\
    \        for (int u=low;u<n;++u)\n            rest[u].assign(std::lower_bound(graph[u].begin(),graph[u].end(),low),graph[u].end());\n\
    \        const auto scc=scc_ids(rest);\n        std::vector<int> count(scc.count);\n\
    \        for (int u=low;u<n;++u) ++count[scc.id[u]];\n        int s=low;\n   \
    \     while (s<n && count[scc.id[s]]==1 && !std::binary_search(rest[s].begin(),rest[s].end(),s))\
    \ ++s;\n        if (s==n) break;\n        const int component=scc.id[s];\n   \
    \     std::vector<bool> blocked(n);\n        std::vector<std::set<int>> waits(n);\n\
    \        std::vector<int> path,pending;\n        auto unblock=[&](int v) {\n \
    \           pending.push_back(v);\n            while (!pending.empty()) {\n  \
    \              const int u=pending.back(); pending.pop_back();\n             \
    \   if (!blocked[u]) continue;\n                blocked[u]=false;\n          \
    \      for (int w:waits[u]) if (blocked[w]) pending.push_back(w);\n          \
    \      waits[u].clear();\n            }\n        };\n        struct Frame { int\
    \ v; std::size_t next=0; bool found=false; };\n        std::vector<Frame> stack;\n\
    \        auto add=[&](int v){ blocked[v]=true; path.push_back(v); stack.push_back({v,0,false});\
    \ };\n        add(s);\n        while (!stack.empty()) {\n            auto& frame=stack.back();\n\
    \            const int v=frame.v;\n            if (frame.next<rest[v].size())\
    \ {\n                const int w=rest[v][frame.next++];\n                if (scc.id[w]!=component)\
    \ continue;\n                if (w==s) {\n                    if (!emit(std::span<const\
    \ int>(path))) return false;\n                    frame.found=true;\n        \
    \        } else if (!blocked[w]) add(w);\n                continue;\n        \
    \    }\n            const bool found=frame.found;\n            if (found) unblock(v);\n\
    \            else for (int w:rest[v]) if (scc.id[w]==component) waits[w].insert(v);\n\
    \            stack.pop_back(); path.pop_back();\n            if (!stack.empty()\
    \ && found) stack.back().found=true;\n        }\n        low=s+1;\n    }\n   \
    \ return true;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/graph/DirectedSimpleCycles.hpp
  requiredBy:
  - tests/daily_graph_cuts_paths_cycles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp
documentation_of: daily/graph/DirectedSimpleCycles.hpp
layout: document
title: "\u6709\u5411\u5358\u7D14\u9589\u8DEF\u306E\u5168\u5217\u6319"
---

有向グラフに対し、同じ頂点を二度通らない閉路を、巡回シフトによる重複を除いて列挙する。

閉路は最小番号の頂点から始まり、先頭を末尾に繰り返さない頂点列です。
自己ループは一要素の閉路、平行辺は一本とみなします。辺番号の選択は区別しません。
向きの異なる頂点列は、巡回シフトで一致しない限り別の閉路です。

## 問題例

依存グラフで循環参照をすべて列挙する。同じ循環を開始位置違いで重複表示せず、上限件数で停止する。

## API

`enumerate_directed_simple_cycles(graph, emit)` に $0$ 始まりの有向隣接リストを渡す。関数は値渡しで、渡した左辺値を変更しない。範囲外の端点は `std::out_of_range`、頂点数が `INT_MAX` を超えると `std::length_error`。
`emit(span<const int>)` が偽を返すと、その閉路が最後の候補であっても関数は偽を返します。
すべてのコールバックが続行を返せば真。閉路がなければ呼び出さず真を返す。閉路の最小頂点は非減少だが、同じ最小頂点を持つ閉路の順序は契約しない。列を後から使うにはコールバック内でコピーする。

## 計算量

Johnson の列挙法。頂点数 $N$、入力辺数 $M$、重複除去後の辺数 $D$、実際にコールバックへ渡した閉路数 $C$ とする。
コールバックの費用を除く時間は $O(N+M\log(M+2)+(C+1)(N+D)\log(N+2))$、領域 $O(N+M)$。列挙開始前の端点検査と整列は途中停止でも行う。閉路数は指数的になり得る。強連結成分内で不要な再探索をブロックする。

```cpp
#include "daily/graph/DirectedSimpleCycles.hpp"
int main() {
    int n=0;
    bool done=eez::daily::enumerate_directed_simple_cycles({ {1},{0} },[&](auto c){
        if(c.size()==2) ++n;
        return false;
    });
    return !(!done && n==1);
}
```
