---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch04.cpp
    title: tests/sequence_transport/batch04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoundStockDelivery.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoundStockDelivery.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleRoundStockDelivery.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoundStockDelivery.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoundStockDelivery.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/MaxFlow.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n#line 4\
    \ \"daily/graph/MaxFlow.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/MaxFlow.hpp\"\
    \n#include <queue>\n#line 9 \"daily/graph/MaxFlow.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Dinic's algorithm with an explicit DFS stack.\nclass MaxFlow {\n   \
    \ struct Arc { int to; long long cap; };\n    std::vector<std::vector<std::size_t>>\
    \ adj_;\n    std::vector<Arc> arcs_;\n\n    void check(int v) const {\n      \
    \  if (v < 0 || static_cast<std::size_t>(v) >= adj_.size())\n            throw\
    \ std::out_of_range(\"max-flow vertex\");\n    }\n\npublic:\n    struct Edge {\
    \ int from, to; long long capacity, flow; };\n\n    explicit MaxFlow(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n  \
    \      adj_.resize(n);\n    }\n\n    std::size_t add_edge(int u, int v, long long\
    \ cap) {\n        check(u); check(v);\n        if (cap < 0) throw std::invalid_argument(\"\
    negative capacity\");\n        const auto i = arcs_.size();\n        adj_[u].push_back(i);\
    \ adj_[v].push_back(i + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u,\
    \ 0});\n        return i / 2;\n    }\n\n    std::size_t edge_count() const { return\
    \ arcs_.size() / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >=\
    \ edge_count()) throw std::out_of_range(\"max-flow edge\");\n        const auto\
    \ &a = arcs_[2 * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap\
    \ + b.cap, b.cap};\n    }\n\n    // Returns the additional flow, up to limit,\
    \ in the current residual network.\n    long long flow(int s, int t, long long\
    \ limit = std::numeric_limits<long long>::max()) {\n        check(s); check(t);\n\
    \        if (s == t || limit < 0) throw std::invalid_argument(\"invalid max-flow\
    \ terminals or limit\");\n        std::vector<int> level(adj_.size());\n     \
    \   std::vector<std::size_t> next(adj_.size()), path;\n        std::vector<long\
    \ long> cap;\n        long long sent = 0;\n        while (sent < limit) {\n  \
    \          std::fill(level.begin(), level.end(), -1);\n            std::queue<int>\
    \ q;\n            q.push(s); level[s] = 0;\n            while (!q.empty()) {\n\
    \                const int u = q.front(); q.pop();\n                for (auto\
    \ i : adj_[u]) {\n                    auto [v, c] = arcs_[i];\n              \
    \      if (c > 0 && level[v] == -1) {\n                        level[v] = level[u]\
    \ + 1;\n                        q.push(v);\n                    }\n          \
    \      }\n            }\n            if (level[t] == -1) break;\n            std::fill(next.begin(),\
    \ next.end(), 0);\n            while (sent < limit) {\n                path.clear();\
    \ cap.clear(); cap.push_back(limit - sent);\n                int u = s;\n    \
    \            while (u != t) {\n                    auto& p = next[u];\n      \
    \              while (p < adj_[u].size()) {\n                        auto [v,\
    \ c] = arcs_[adj_[u][p]];\n                        if (c > 0 && level[v] == level[u]\
    \ + 1) break;\n                        ++p;\n                    }\n         \
    \           if (p == adj_[u].size()) {\n                        if (path.empty())\
    \ break;\n                        u = arcs_[path.back() ^ 1].to;\n           \
    \             path.pop_back(); cap.pop_back();\n                        ++next[u];\n\
    \                    } else {\n                        auto i = adj_[u][p];\n\
    \                        path.push_back(i);\n                        cap.push_back(std::min(cap.back(),\
    \ arcs_[i].cap));\n                        u = arcs_[i].to;\n                \
    \    }\n                }\n                if (u != t) break;\n              \
    \  const auto f = cap.back();\n                for (auto i : path) {\n       \
    \             arcs_[i].cap -= f;\n                    arcs_[i ^ 1].cap += f;\n\
    \                }\n                sent += f;\n            }\n        }\n   \
    \     return sent;\n    }\n\n    // Source-side reachability in the current residual\
    \ graph.\n    std::vector<bool> min_cut(int s) const {\n        check(s);\n  \
    \      std::vector<bool> reachable(adj_.size());\n        std::queue<int> q;\n\
    \        q.push(s); reachable[s] = true;\n        while (!q.empty()) {\n     \
    \       int u = q.front(); q.pop();\n            for (auto i : adj_[u]) {\n  \
    \              auto [v, c] = arcs_[i];\n                if (c > 0 && !reachable[v])\
    \ {\n                    reachable[v] = true;\n                    q.push(v);\n\
    \                }\n            }\n        }\n        return reachable;\n    }\n\
    };\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/SingleRoundStockDelivery.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\nstruct StockShippingArc {\n   \
    \ int from, to;\n    std::uint32_t capacity;\n};\n// Each unit may stay or take\
    \ one named directed link (no same-round forwarding).\ninline std::optional<std::vector<std::uint32_t>>\n\
    single_round_stock_delivery(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q,\n                            std::span<const StockShippingArc>\
    \ arcs) {\n    using namespace transport_detail;\n    check(p.size() == q.size());\n\
    \    int n = size(p.size());\n    if (n > (std::numeric_limits<int>::max() - 2)\
    \ / 2)\n        throw std::length_error(\"stock split graph\");\n    int s = 2\
    \ * n, t = s + 1;\n    MaxFlow g(t + 1);\n    long long supply = 0, demand = 0;\n\
    \    for (int i = 0; i < n; ++i) {\n        g.add_edge(s, i, p[i]);\n        g.add_edge(i\
    \ + n, t, q[i]);\n        g.add_edge(i, i + n, p[i]);\n        supply += p[i];\n\
    \        demand += q[i];\n    }\n    std::vector<std::size_t> id;\n    for (auto\
    \ [u, v, c] : arcs) {\n        check(u >= 0 && u < n && v >= 0 && v < n);\n  \
    \      id.push_back(g.add_edge(u, n + v, c));\n    }\n    if (supply != demand\
    \ || g.flow(s, t, supply) != supply)\n        return std::nullopt;\n    std::vector<std::uint32_t>\
    \ ans;\n    for (auto i : id)\n        ans.push_back(static_cast<std::uint32_t>(g.edge(i).flow));\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoundStockDelivery.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoundStockDelivery.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/MaxFlow.hpp\"\n#include\
    \ <optional>\nnamespace eez::daily {\nstruct StockShippingArc {\n    int from,\
    \ to;\n    std::uint32_t capacity;\n};\n// Each unit may stay or take one named\
    \ directed link (no same-round forwarding).\ninline std::optional<std::vector<std::uint32_t>>\n\
    single_round_stock_delivery(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q,\n                            std::span<const StockShippingArc>\
    \ arcs) {\n    using namespace transport_detail;\n    check(p.size() == q.size());\n\
    \    int n = size(p.size());\n    if (n > (std::numeric_limits<int>::max() - 2)\
    \ / 2)\n        throw std::length_error(\"stock split graph\");\n    int s = 2\
    \ * n, t = s + 1;\n    MaxFlow g(t + 1);\n    long long supply = 0, demand = 0;\n\
    \    for (int i = 0; i < n; ++i) {\n        g.add_edge(s, i, p[i]);\n        g.add_edge(i\
    \ + n, t, q[i]);\n        g.add_edge(i, i + n, p[i]);\n        supply += p[i];\n\
    \        demand += q[i];\n    }\n    std::vector<std::size_t> id;\n    for (auto\
    \ [u, v, c] : arcs) {\n        check(u >= 0 && u < n && v >= 0 && v < n);\n  \
    \      id.push_back(g.add_edge(u, n + v, c));\n    }\n    if (supply != demand\
    \ || g.flow(s, t, supply) != supply)\n        return std::nullopt;\n    std::vector<std::uint32_t>\
    \ ans;\n    for (auto i : id)\n        ans.push_back(static_cast<std::uint32_t>(g.edge(i).flow));\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleRoundStockDelivery.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleRoundStockDelivery.hpp
layout: document
title: "\u4E2D\u7D99\u306A\u3057\u306E\u5BB9\u91CF\u4ED8\u304D\u8FBA\u79FB\u9001\u3067\
  \u4E8C\u5206\u5E03\u3092\u4E00\u81F4\u3055\u305B\u308B\u53EF\u5426"
---

## 問題

各頂点の初期量 $P$、目標量 $Q$、容量付き有向辺を与える。各単位を元の頂点に残すか一辺だけ移送して、目標配置 $Q$ を実現できるか求める。

## API

`single_round_stock_delivery(p,q,arcs)` は可否・各入力辺で運ぶ個数を返す。

各路線は (from,to,capacity)。到着直後の荷物を同じラウンドに再出荷することはできない。在庫と容量は uint32_t。並行辺、自己辺も可。

## 計算量

$V=2N+2$、$E=O(N+M)$ は分割後のフローグラフの頂点・辺数。 時間 $O(V^2E)$、領域 $O(V+E)$。

## なぜ正しいか

始点側と終点側に頂点を複製する。各元在庫から行先への容量制約、同じ場所に留める選択、各目標個数を流量で表現する。全在庫が流れたときに限り実現でき、整数流をそのまま各辺の出荷数にできる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRoundStockDelivery.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{2,0}, q{0,2};
    std::vector<StockShippingArc> e{ {0,1,2}};
    auto a=single_round_stock_delivery(p,q,e);assert(a && (*a)[0]==2);
}
~~~
{% endraw %}
