---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_toolbox.cpp
    title: tests/daily_graph_toolbox.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp
    title: verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ComplementGraph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ComplementGraph.hpp
  bundledCode: "#line 2 \"daily/graph/ComplementGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ComplementGraph.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// The input\
    \ describes the original graph, not its potentially dense complement.\nclass ComplementGraph\
    \ {\n    std::vector<std::vector<int>> adj_;\n    void check(int v) const {\n\
    \        if (v < 0 || std::size_t(v) >= adj_.size()) throw std::out_of_range(\"\
    complement graph vertex\");\n    }\n\n    std::vector<int> remaining() const {\n\
    \        std::vector<int> rest(adj_.size());\n        std::iota(rest.begin(),\
    \ rest.end(), 0);\n        return rest;\n    }\n\n    template<class Discover>\n\
    \    void scan(std::vector<int>& queue, std::vector<int>& rest,\n            \
    \  std::vector<int>& stamp, Discover discover) const {\n        for (std::size_t\
    \ j = 0; j < queue.size(); ++j) {\n            int u = queue[j];\n           \
    \ for (int v : adj_[u]) stamp[v] = u;\n            for (std::size_t i = 0; i <\
    \ rest.size();) {\n                int v = rest[i];\n                if (stamp[v]\
    \ == u) { ++i; continue; }\n                rest[i] = rest.back(); rest.pop_back();\n\
    \                discover(u,v);\n                queue.push_back(v);\n       \
    \     }\n        }\n    }\n\npublic:\n    struct Components {\n        std::vector<int>\
    \ component;\n        std::vector<std::vector<int>> groups;\n    };\n    struct\
    \ BFS {\n        std::vector<int> distance, parent;\n    };\n\n    ComplementGraph(int\
    \ n, std::span<const std::pair<int,int>> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n        for (auto [u,v] : edges)\
    \ {\n            check(u); check(v);\n            if (u != v) { adj_[u].push_back(v);\
    \ adj_[v].push_back(u); }\n        }\n    }\n\n    Components components() const\
    \ {\n        auto rest = remaining();\n        std::vector<int> stamp(adj_.size(),-1),\
    \ component(adj_.size());\n        Components c{std::move(component), {}};\n \
    \       while (!rest.empty()) {\n            int root = rest.back(); rest.pop_back();\n\
    \            int id = int(c.groups.size());\n            c.component[root] = id;\n\
    \            c.groups.push_back({root});\n            scan(c.groups.back(), rest,\
    \ stamp, [&](int, int v) { c.component[v] = id; });\n        }\n        return\
    \ c;\n    }\n\n    BFS bfs(int s) const {\n        check(s);\n        auto rest\
    \ = remaining();\n        rest[s] = rest.back(); rest.pop_back();\n        std::vector<int>\
    \ stamp(adj_.size(),-1), queue{s};\n        BFS b{std::vector<int>(adj_.size(),-1),\
    \ std::vector<int>(adj_.size(),-1)};\n        b.distance[s] = 0;\n        scan(queue,\
    \ rest, stamp, [&](int u, int v) {\n            b.distance[v] = b.distance[u]\
    \ + 1;\n            b.parent[v] = u;\n        });\n        return b;\n    }\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ComplementGraph.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ComplementGraph.hpp.html\n#include\
    \ <cstddef>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// The input describes\
    \ the original graph, not its potentially dense complement.\nclass ComplementGraph\
    \ {\n    std::vector<std::vector<int>> adj_;\n    void check(int v) const {\n\
    \        if (v < 0 || std::size_t(v) >= adj_.size()) throw std::out_of_range(\"\
    complement graph vertex\");\n    }\n\n    std::vector<int> remaining() const {\n\
    \        std::vector<int> rest(adj_.size());\n        std::iota(rest.begin(),\
    \ rest.end(), 0);\n        return rest;\n    }\n\n    template<class Discover>\n\
    \    void scan(std::vector<int>& queue, std::vector<int>& rest,\n            \
    \  std::vector<int>& stamp, Discover discover) const {\n        for (std::size_t\
    \ j = 0; j < queue.size(); ++j) {\n            int u = queue[j];\n           \
    \ for (int v : adj_[u]) stamp[v] = u;\n            for (std::size_t i = 0; i <\
    \ rest.size();) {\n                int v = rest[i];\n                if (stamp[v]\
    \ == u) { ++i; continue; }\n                rest[i] = rest.back(); rest.pop_back();\n\
    \                discover(u,v);\n                queue.push_back(v);\n       \
    \     }\n        }\n    }\n\npublic:\n    struct Components {\n        std::vector<int>\
    \ component;\n        std::vector<std::vector<int>> groups;\n    };\n    struct\
    \ BFS {\n        std::vector<int> distance, parent;\n    };\n\n    ComplementGraph(int\
    \ n, std::span<const std::pair<int,int>> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n        for (auto [u,v] : edges)\
    \ {\n            check(u); check(v);\n            if (u != v) { adj_[u].push_back(v);\
    \ adj_[v].push_back(u); }\n        }\n    }\n\n    Components components() const\
    \ {\n        auto rest = remaining();\n        std::vector<int> stamp(adj_.size(),-1),\
    \ component(adj_.size());\n        Components c{std::move(component), {}};\n \
    \       while (!rest.empty()) {\n            int root = rest.back(); rest.pop_back();\n\
    \            int id = int(c.groups.size());\n            c.component[root] = id;\n\
    \            c.groups.push_back({root});\n            scan(c.groups.back(), rest,\
    \ stamp, [&](int, int v) { c.component[v] = id; });\n        }\n        return\
    \ c;\n    }\n\n    BFS bfs(int s) const {\n        check(s);\n        auto rest\
    \ = remaining();\n        rest[s] = rest.back(); rest.pop_back();\n        std::vector<int>\
    \ stamp(adj_.size(),-1), queue{s};\n        BFS b{std::vector<int>(adj_.size(),-1),\
    \ std::vector<int>(adj_.size(),-1)};\n        b.distance[s] = 0;\n        scan(queue,\
    \ rest, stamp, [&](int u, int v) {\n            b.distance[v] = b.distance[u]\
    \ + 1;\n            b.parent[v] = u;\n        });\n        return b;\n    }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/ComplementGraph.hpp
  requiredBy:
  - tests/daily_graph_toolbox.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp
documentation_of: daily/graph/ComplementGraph.hpp
layout: document
title: "\u88DC\u30B0\u30E9\u30D5\u306E BFS\u30FB\u9023\u7D50\u6210\u5206"
---

無向グラフの辺リストに対し、元のグラフで結ばれていない頂点対を辺とする補グラフの連結成分と、指定始点からの最短距離を求める。

頂点は 0 始まり。補グラフには自己ループを作らない。入力の重複辺と自己ループは結果に影響しない。

## API

- `ComplementGraph(n,edges)`: 元の無向辺 `(u,v)` のリストを渡す。
- `components()`: 各頂点の成分番号 `component` と、成分ごとの頂点列 `groups`。
- `bfs(s)`: 元の辺ではなく**補グラフの辺**を通る、始点からの最短距離 `distance` とその直前頂点 `parent`。距離は辺数で、始点の距離は 0。到達不能の距離と、始点・到達不能頂点の直前頂点は `-1`。

空グラフの成分列は空。負の頂点数は `std::invalid_argument`。存在しない頂点を辺や BFS の始点に渡すと `std::out_of_range`。自己ループの端点も検査します。

## 計算量

頂点数 $N$、入力辺数 $M$ として、構築・各操作ともに $O(N+M)$ 時間。本体は $O(N+M)$ 領域を保持し、各操作の追加領域は出力込み $O(N)$。
未訪問頂点を調べたとき、補辺なら訪問済みに移し、そうでなければ必ず元の辺が一本ある。このため、補辺を列挙しなくても全走査回数は $O(N+M)$。

```cpp
#include "daily/graph/ComplementGraph.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1} };
    eez::daily::ComplementGraph g(3,e);
    return !(g.components().groups.size()==1 && g.bfs(0).distance[1]==2);
}
```
