---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/MandatoryDominoWitness.hpp
    title: "\u6307\u5B9A\u30BB\u30EB\u3092\u5FC5\u305A\u30C9\u30DF\u30CE\u3067\u8986\
      \u3046\u6DF7\u5408\u6577\u304D\u8A70\u3081\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: tests/daily_structured_graph.cpp
    title: tests/daily_structured_graph.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BoundedFlow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BoundedFlow.hpp
  bundledCode: "#line 2 \"daily/graph/BoundedFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BoundedFlow.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"\
    daily/graph/BoundedFlow.hpp\"\n#include <optional>\n#include <span>\n#line 9 \"\
    daily/graph/BoundedFlow.hpp\"\n\nnamespace eez::daily {\n\nstruct BoundedFlowEdge\
    \ { int from,to; long long lower,upper; };\n\n// Find an edge-flow witness with\
    \ the given outflow minus inflow at each vertex.\ninline std::optional<std::vector<long\
    \ long>> bounded_circulation(\n    int n,std::span<const BoundedFlowEdge> edges,std::span<const\
    \ long long> net_out={}) {\n    constexpr auto hi=std::numeric_limits<long long>::max(),\
    \ lo=std::numeric_limits<long long>::min();\n    if (n<0 || (!net_out.empty()\
    \ && net_out.size()!=std::size_t(n)))\n        throw std::invalid_argument(\"\
    invalid circulation size or balance list\");\n    if (n>std::numeric_limits<int>::max()-2)\
    \ throw std::length_error(\"circulation too large\");\n    auto sum=[](long long\
    \ a,long long b) {\n        if ((b>0 && a>hi-b) || (b<0 && a<lo-b)) throw std::overflow_error(\"\
    circulation balance overflow\");\n        return a+b;\n    };\n    std::vector<long\
    \ long> d(n);\n    if (!net_out.empty()) d.assign(net_out.begin(),net_out.end());\n\
    \    MaxFlow g(n+2);\n    for (auto [u,v,low,up]:edges) {\n        if (u<0 ||\
    \ u>=n || v<0 || v>=n) throw std::out_of_range(\"circulation vertex\");\n    \
    \    if (low<0 || low>up) throw std::invalid_argument(\"invalid flow bounds\"\
    );\n        g.add_edge(u,v,up-low);\n        if (u!=v) { d[u]=sum(d[u],-low);\
    \ d[v]=sum(d[v],low); }\n    }\n    long long pos=0,neg=0;\n    for (int u=0;u<n;++u)\
    \ {\n        if (d[u]>0) { pos=sum(pos,d[u]); g.add_edge(n,u,d[u]); }\n      \
    \  if (d[u]<0) {\n            if (d[u]==lo) throw std::overflow_error(\"circulation\
    \ balance overflow\");\n            neg=sum(neg,-d[u]); g.add_edge(u,n+1,-d[u]);\n\
    \        }\n    }\n    if (pos!=neg || g.flow(n,n+1,pos)!=pos) return std::nullopt;\n\
    \    std::vector<long long> flow;\n    flow.reserve(edges.size());\n    for (std::size_t\
    \ i=0;i<edges.size();++i) flow.push_back(edges[i].lower+g.edge(i).flow);\n   \
    \ return flow;\n}\n\ninline std::optional<std::vector<long long>> bounded_flow(\n\
    \    int n,std::span<const BoundedFlowEdge> edges,int s,int t,long long value)\
    \ {\n    if (n<0 || s<0 || s>=n || t<0 || t>=n || s==t || value<0)\n        throw\
    \ std::invalid_argument(\"invalid terminals or flow value\");\n    if (n>std::numeric_limits<int>::max()-2)\
    \ throw std::length_error(\"circulation too large\");\n    std::vector<long long>\
    \ d(n);\n    d[s]=value; d[t]=-value;\n    return bounded_circulation(n,edges,d);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BoundedFlow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BoundedFlow.hpp.html\n#include\
    \ \"MaxFlow.hpp\"\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BoundedFlowEdge\
    \ { int from,to; long long lower,upper; };\n\n// Find an edge-flow witness with\
    \ the given outflow minus inflow at each vertex.\ninline std::optional<std::vector<long\
    \ long>> bounded_circulation(\n    int n,std::span<const BoundedFlowEdge> edges,std::span<const\
    \ long long> net_out={}) {\n    constexpr auto hi=std::numeric_limits<long long>::max(),\
    \ lo=std::numeric_limits<long long>::min();\n    if (n<0 || (!net_out.empty()\
    \ && net_out.size()!=std::size_t(n)))\n        throw std::invalid_argument(\"\
    invalid circulation size or balance list\");\n    if (n>std::numeric_limits<int>::max()-2)\
    \ throw std::length_error(\"circulation too large\");\n    auto sum=[](long long\
    \ a,long long b) {\n        if ((b>0 && a>hi-b) || (b<0 && a<lo-b)) throw std::overflow_error(\"\
    circulation balance overflow\");\n        return a+b;\n    };\n    std::vector<long\
    \ long> d(n);\n    if (!net_out.empty()) d.assign(net_out.begin(),net_out.end());\n\
    \    MaxFlow g(n+2);\n    for (auto [u,v,low,up]:edges) {\n        if (u<0 ||\
    \ u>=n || v<0 || v>=n) throw std::out_of_range(\"circulation vertex\");\n    \
    \    if (low<0 || low>up) throw std::invalid_argument(\"invalid flow bounds\"\
    );\n        g.add_edge(u,v,up-low);\n        if (u!=v) { d[u]=sum(d[u],-low);\
    \ d[v]=sum(d[v],low); }\n    }\n    long long pos=0,neg=0;\n    for (int u=0;u<n;++u)\
    \ {\n        if (d[u]>0) { pos=sum(pos,d[u]); g.add_edge(n,u,d[u]); }\n      \
    \  if (d[u]<0) {\n            if (d[u]==lo) throw std::overflow_error(\"circulation\
    \ balance overflow\");\n            neg=sum(neg,-d[u]); g.add_edge(u,n+1,-d[u]);\n\
    \        }\n    }\n    if (pos!=neg || g.flow(n,n+1,pos)!=pos) return std::nullopt;\n\
    \    std::vector<long long> flow;\n    flow.reserve(edges.size());\n    for (std::size_t\
    \ i=0;i<edges.size();++i) flow.push_back(edges[i].lower+g.edge(i).flow);\n   \
    \ return flow;\n}\n\ninline std::optional<std::vector<long long>> bounded_flow(\n\
    \    int n,std::span<const BoundedFlowEdge> edges,int s,int t,long long value)\
    \ {\n    if (n<0 || s<0 || s>=n || t<0 || t>=n || s==t || value<0)\n        throw\
    \ std::invalid_argument(\"invalid terminals or flow value\");\n    if (n>std::numeric_limits<int>::max()-2)\
    \ throw std::length_error(\"circulation too large\");\n    std::vector<long long>\
    \ d(n);\n    d[s]=value; d[t]=-value;\n    return bounded_circulation(n,edges,d);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/graph/BoundedFlow.hpp
  requiredBy:
  - daily/algorithm/MandatoryDominoWitness.hpp
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  - tests/daily_structured_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/BoundedFlow.hpp
layout: document
title: "\u4E0A\u4E0B\u9650\u5236\u7D04\u4ED8\u304D\u30D5\u30ED\u30FC\u306E\u5B9F\u884C\
  \u53EF\u80FD\u6027"
---

各有向辺の流量に下限と上限があるグラフに対し、頂点ごとの流出超過量を満たすフローが存在するか判定し、一つ復元する。

頂点番号は 0 始まり。下限・上限・収支は `long long` で、$0\leq\mathrm{lower}\leq\mathrm{upper}$。
自己ループと平行辺を許す。

## API

- `bounded_circulation(n,edges,net_out)`: `BoundedFlowEdge{from,to,lower,upper}` の列を渡す。`net_out[v]` は頂点 $v$ の流出量から流入量を引いたもの。空の列または省略時は全頂点で $0$。非空なら長さを $N$ とします。
- `bounded_flow(n,edges,s,t,value)`: $s$ から $t$ に非負の値 `value` を**ちょうど**流す条件。ほかの頂点の流出超過量は $0$。同じ始点・終点は指定できません。最大流量を探索する API ではありません。

どちらも各辺の流量を入力順に返し、不可能なら `std::nullopt`。
  流出超過量の総和が $0$ でなければ実現できません。頂点数 $0$ で辺もなければ、空の解を返します。自己ループの流量は頂点収支に寄与せず、復元では下限値になります。
下限を差し引く各段階の収支や、正負それぞれの不足流量の絶対値合計が `long long` に収まらない場合は `std::overflow_error`。

## 計算量

頂点数 $N$、辺数 $M$。補助始点・終点を追加した Dinic 法を一回実行するため、時間 $O(N^2(N+M))$、領域 $O(N+M)$（$N\geq 1$）。頂点数も辺数も $0$ なら時間・領域 $O(1)$。

```cpp
#include "daily/graph/BoundedFlow.hpp"
int main() {
    using namespace eez::daily;
    std::vector<BoundedFlowEdge> e = { {0,1,2,4}, {1,2,1,3} };
    auto f = bounded_flow(3,e,0,2,3);
    return !(f && (*f)[0]==3 && (*f)[1]==3);
}
```
