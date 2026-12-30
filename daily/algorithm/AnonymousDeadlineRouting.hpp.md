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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AnonymousDeadlineRouting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnonymousDeadlineRouting.hpp
  bundledCode: "#line 2 \"daily/algorithm/AnonymousDeadlineRouting.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnonymousDeadlineRouting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AnonymousDeadlineRouting.hpp.html\n\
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
    };\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/AnonymousDeadlineRouting.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\nusing AnonymousMoves\
    \ = std::vector<std::vector<std::pair<int, int>>>;\n// Wait or move by one undirected\
    \ edge; no shared destination and no head-on swap.\ninline std::optional<AnonymousMoves>\n\
    anonymous_deadline_routing(std::span<const int> p, std::span<const int> q,\n \
    \                          std::span<const std::pair<int, int>> edges, int rounds,\n\
    \                           std::size_t max_cells = 100000) {\n    using namespace\
    \ transport_detail;\n    check(p.size() == q.size() && rounds >= 0);\n    int\
    \ n = size(p.size());\n    bits(p);\n    bits(q);\n    for (auto [u, v] : edges)\n\
    \        check(u >= 0 && u < n && v >= 0 && v < n && u != v);\n    const auto\
    \ layer_count = std::size_t(rounds) + 1;\n    if (layer_count > max_cells || (n\
    \ && layer_count > max_cells / std::size_t(n)) ||\n        (n && layer_count >\
    \ std::size_t(std::numeric_limits<int>::max() - 2) / 2 / std::size_t(n)))\n  \
    \      throw std::length_error(\"routing time grid\");\n    int agents = 0, goals\
    \ = 0;\n    for (int i = 0; i < n; ++i) {\n        agents += p[i];\n        goals\
    \ += q[i];\n    }\n    if (agents != goals)\n        return std::nullopt;\n  \
    \  AnonymousMoves ans(rounds);\n    if (!agents)\n        return ans;\n    int\
    \ s = 2 * int(layer_count * std::size_t(n)), t = s + 1;\n    MaxFlow net(t + 1);\n\
    \    auto vin = [n](int h, int v) { return 2 * (h * n + v); };\n    struct Step\
    \ {\n        int round, u, v;\n        std::size_t id;\n    };\n    std::vector<Step>\
    \ tr;\n    for (int h = 0; h <= rounds; ++h) {\n        for (int v = 0; v < n;\
    \ ++v) {\n            int z = vin(h, v);\n            net.add_edge(z, z + 1, 1);\n\
    \            if (!h && p[v])\n                net.add_edge(s, z, 1);\n       \
    \     if (h == rounds && q[v])\n                net.add_edge(z + 1, t, 1);\n \
    \           if (h < rounds)\n                net.add_edge(z + 1, vin(h + 1, v),\
    \ 1);\n        }\n        if (h < rounds)\n            for (auto [u, v] : edges)\
    \ {\n                auto a = net.add_edge(vin(h, u) + 1, vin(h + 1, v), 1),\n\
    \                     b = net.add_edge(vin(h, v) + 1, vin(h + 1, u), 1);\n   \
    \             tr.push_back({h, u, v, a});\n                tr.push_back({h, v,\
    \ u, b});\n            }\n    }\n    if (net.flow(s, t, agents) != agents)\n \
    \       return std::nullopt;\n    std::vector<int> to(n, -1), touched;\n    std::size_t\
    \ j = 0;\n    for (int h = 0; h < rounds; ++h) {\n        while (j < tr.size()\
    \ && tr[j].round == h) {\n            auto [when, u, v, id] = tr[j++];\n     \
    \       (void)when;\n            if (net.edge(id).flow) {\n                to[u]\
    \ = v;\n                touched.push_back(u);\n            }\n        }\n    \
    \    for (int u : touched)\n            if (to[to[u]] != u)\n                ans[h].emplace_back(u,\
    \ to[u]);\n        for (int u : touched)\n            to[u] = -1;\n        touched.clear();\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnonymousDeadlineRouting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AnonymousDeadlineRouting.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/MaxFlow.hpp\"\n#include\
    \ <optional>\n#include <utility>\nnamespace eez::daily {\nusing AnonymousMoves\
    \ = std::vector<std::vector<std::pair<int, int>>>;\n// Wait or move by one undirected\
    \ edge; no shared destination and no head-on swap.\ninline std::optional<AnonymousMoves>\n\
    anonymous_deadline_routing(std::span<const int> p, std::span<const int> q,\n \
    \                          std::span<const std::pair<int, int>> edges, int rounds,\n\
    \                           std::size_t max_cells = 100000) {\n    using namespace\
    \ transport_detail;\n    check(p.size() == q.size() && rounds >= 0);\n    int\
    \ n = size(p.size());\n    bits(p);\n    bits(q);\n    for (auto [u, v] : edges)\n\
    \        check(u >= 0 && u < n && v >= 0 && v < n && u != v);\n    const auto\
    \ layer_count = std::size_t(rounds) + 1;\n    if (layer_count > max_cells || (n\
    \ && layer_count > max_cells / std::size_t(n)) ||\n        (n && layer_count >\
    \ std::size_t(std::numeric_limits<int>::max() - 2) / 2 / std::size_t(n)))\n  \
    \      throw std::length_error(\"routing time grid\");\n    int agents = 0, goals\
    \ = 0;\n    for (int i = 0; i < n; ++i) {\n        agents += p[i];\n        goals\
    \ += q[i];\n    }\n    if (agents != goals)\n        return std::nullopt;\n  \
    \  AnonymousMoves ans(rounds);\n    if (!agents)\n        return ans;\n    int\
    \ s = 2 * int(layer_count * std::size_t(n)), t = s + 1;\n    MaxFlow net(t + 1);\n\
    \    auto vin = [n](int h, int v) { return 2 * (h * n + v); };\n    struct Step\
    \ {\n        int round, u, v;\n        std::size_t id;\n    };\n    std::vector<Step>\
    \ tr;\n    for (int h = 0; h <= rounds; ++h) {\n        for (int v = 0; v < n;\
    \ ++v) {\n            int z = vin(h, v);\n            net.add_edge(z, z + 1, 1);\n\
    \            if (!h && p[v])\n                net.add_edge(s, z, 1);\n       \
    \     if (h == rounds && q[v])\n                net.add_edge(z + 1, t, 1);\n \
    \           if (h < rounds)\n                net.add_edge(z + 1, vin(h + 1, v),\
    \ 1);\n        }\n        if (h < rounds)\n            for (auto [u, v] : edges)\
    \ {\n                auto a = net.add_edge(vin(h, u) + 1, vin(h + 1, v), 1),\n\
    \                     b = net.add_edge(vin(h, v) + 1, vin(h + 1, u), 1);\n   \
    \             tr.push_back({h, u, v, a});\n                tr.push_back({h, v,\
    \ u, b});\n            }\n    }\n    if (net.flow(s, t, agents) != agents)\n \
    \       return std::nullopt;\n    std::vector<int> to(n, -1), touched;\n    std::size_t\
    \ j = 0;\n    for (int h = 0; h < rounds; ++h) {\n        while (j < tr.size()\
    \ && tr[j].round == h) {\n            auto [when, u, v, id] = tr[j++];\n     \
    \       (void)when;\n            if (net.edge(id).flow) {\n                to[u]\
    \ = v;\n                touched.push_back(u);\n            }\n        }\n    \
    \    for (int u : touched)\n            if (to[to[u]] != u)\n                ans[h].emplace_back(u,\
    \ to[u]);\n        for (int u : touched)\n            to[u] = -1;\n        touched.clear();\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/AnonymousDeadlineRouting.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AnonymousDeadlineRouting.hpp
layout: document
title: "\u533F\u540D\u30C8\u30FC\u30AF\u30F3\u306E\u540C\u6642\u79FB\u52D5\u3068\u885D\
  \u7A81\u30FB\u9006\u8D70\u7981\u6B62\u306B\u3088\u308B\u6307\u5B9A\u6642\u523B\u914D\
  \u7F6E\u5909\u63DB"
---

## 問題


無向グラフの0/1占有配置 $P,Q$ が与えられる。各時刻に各トークンが待機または一辺移動し、同一頂点への同時到達と同一辺の逆向き同時使用を禁止するとき、指定時刻に $Q$ を作れるか求める。 可否と時刻別の有向辺移動列。

## API

`anonymous_deadline_routing(p,q,edges,rounds,max_cells=100000)` は可否・各ラウンドの有向移動一覧を返す。

駒は区別しない。同時に移動先を空けることは可能。辺は異なる2頂点の組。動かない駒は出力を省く。時間層数または層数×頂点数が max_cells を超えると length_error。ラベルごとの行先指定には使えない。

## 計算量

$V'=O((T+1)N+1)$、$E'=O((T+1)N+TM)$ は時間展開後の頂点・辺数。 時間 $O(V'^2 E')$、領域 $O(V'+E')$。

## なぜ正しいか

時刻ごとに頂点を複製し、頂点を通る容量を1にしたフローを作る。有効な動きは整数流になる。逆向きに同じ辺を使う2駒が見つかったら、その2駒を共に待機させても次の匿名配置は同じ。従って逆走を除いた実行手順を取り出せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AnonymousDeadlineRouting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0}, q{0,0,1};
    std::vector<std::pair<int,int>> e{ {0,1},{1,2}};
    auto s=anonymous_deadline_routing(p,q,e,2);assert(s && s->size()==2);
}
~~~
{% endraw %}
