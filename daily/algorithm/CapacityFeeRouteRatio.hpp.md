---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityFeeRouteRatio.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityFeeRouteRatio.hpp
  bundledCode: "#line 2 \"daily/algorithm/CapacityFeeRouteRatio.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityFeeRouteRatio.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/ShortestPath.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n#line\
    \ 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/ShortestPath.hpp\"\
    \n#include <deque>\n#include <functional>\n#line 9 \"daily/graph/ShortestPath.hpp\"\
    \n#include <optional>\n#include <queue>\n#line 12 \"daily/graph/ShortestPath.hpp\"\
    \n#include <utility>\n#line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedArc { int to; std::int64_t cost; };\nusing WeightedDigraph\
    \ = std::vector<std::vector<WeightedArc>>;\nstruct ShortestPaths {\n    std::vector<std::optional<std::int64_t>>\
    \ dist;\n    std::vector<int> parent; // -1 at sources and unreachable vertices\n\
    \    std::vector<int> path(int to) const {\n        if (!dist.at(to)) return {};\n\
    \        std::vector<int> vs;\n        for (int v = to; v != -1; v = parent[v])\
    \ vs.push_back(v);\n        std::reverse(vs.begin(), vs.end()); return vs;\n \
    \   }\n};\n\ninline ShortestPaths bfs(const std::vector<std::vector<int>>& g,\
    \ const std::vector<int>& sources) {\n    ShortestPaths r; r.dist.resize(g.size());\
    \ r.parent.assign(g.size(), -1);\n    std::queue<int> q;\n    for (int s : sources)\
    \ if (!r.dist.at(s)) { r.dist[s] = 0; q.push(s); }\n    while (!q.empty()) {\n\
    \        int v = q.front(); q.pop();\n        for (int u : g[v]) if (!r.dist.at(u))\
    \ {\n            r.dist[u] = *r.dist[v]+1; r.parent[u] = v; q.push(u);\n     \
    \   }\n    }\n    return r;\n}\ninline ShortestPaths bfs(const std::vector<std::vector<int>>&\
    \ g, int source) {\n    return bfs(g, std::vector<int>{source});\n}\n\nnamespace\
    \ shortest_path_detail {\nusing Item = std::pair<std::int64_t,int>;\ntemplate<class\
    \ Push, class Pop, class Empty>\nShortestPaths search(const WeightedDigraph& g,\
    \ const std::vector<int>& sources,\n                     bool binary, Push push,\
    \ Pop pop, Empty empty) {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(),\
    \ -1);\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s},\
    \ 0); }\n    while (!empty()) {\n        auto [d,v] = pop();\n        if (d !=\
    \ *r.dist[v]) continue;\n        for (auto [w,c] : g[v]) {\n            auto&\
    \ best = r.dist.at(w);\n            if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"\
    edge cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() -\
    \ d) continue;\n            if (!best || d+c < *best) {\n                best\
    \ = d+c; r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n\
    \    }\n    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
    \ dijkstra(const WeightedDigraph& g, const std::vector<int>& sources) {\n    using\
    \ namespace shortest_path_detail;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    return search(g, sources, false, [&](Item x, auto){q.push(x);},\n  \
    \                [&]{auto x = q.top(); q.pop(); return x;}, [&]{return q.empty();});\n\
    }\ninline ShortestPaths dijkstra(const WeightedDigraph& g, int source) {\n   \
    \ return dijkstra(g, std::vector<int>{source});\n}\ninline ShortestPaths zero_one_bfs(const\
    \ WeightedDigraph& g, const std::vector<int>& sources) {\n    using namespace\
    \ shortest_path_detail;\n    std::deque<Item> q;\n    return search(g, sources,\
    \ true, [&](Item x, auto c){if (c) q.push_back(x); else q.push_front(x);},\n \
    \                 [&]{auto x = q.front(); q.pop_front(); return x;}, [&]{return\
    \ q.empty();});\n}\ninline ShortestPaths zero_one_bfs(const WeightedDigraph& g,\
    \ int source) {\n    return zero_one_bfs(g, std::vector<int>{source});\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #line 5 \"daily/math/RationalCompare.hpp\"\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 8 \"\
    daily/algorithm/CapacityFeeRouteRatio.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ FreightPipe{int u,v;std::uint32_t fee,capacity;};\ninline std::optional<std::pair<std::uint32_t,std::int64_t>>\
    \ capacity_fee_ratio(int n,std::span<const FreightPipe>pipes,int s,int t){\n \
    \   using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&s!=t);std::vector<std::uint32_t>caps;for(auto\
    \ [u,v,w,c]:pipes){\n        check(u>=0&&u<n&&v>=0&&v<n&&w>0&&c>0);caps.push_back(c);}\n\
    \    std::sort(caps.begin(),caps.end());caps.erase(std::unique(caps.begin(),caps.end()),caps.end());\n\
    \    std::optional<std::pair<std::uint32_t,std::int64_t>>best;for(auto cap:caps){WeightedDigraph\
    \ g(n);for(auto [u,v,w,c]:pipes)if(c>=cap){g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \        auto val=dijkstra(g,s).dist[t];if(val&&(!best||rational_compare(cap,*val,best->first,best->second)>0))best=std::pair{cap,*val};}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityFeeRouteRatio.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityFeeRouteRatio.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include \"../math/RationalCompare.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct FreightPipe{int u,v;std::uint32_t fee,capacity;};\n\
    inline std::optional<std::pair<std::uint32_t,std::int64_t>> capacity_fee_ratio(int\
    \ n,std::span<const FreightPipe>pipes,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&s!=t);std::vector<std::uint32_t>caps;for(auto\
    \ [u,v,w,c]:pipes){\n        check(u>=0&&u<n&&v>=0&&v<n&&w>0&&c>0);caps.push_back(c);}\n\
    \    std::sort(caps.begin(),caps.end());caps.erase(std::unique(caps.begin(),caps.end()),caps.end());\n\
    \    std::optional<std::pair<std::uint32_t,std::int64_t>>best;for(auto cap:caps){WeightedDigraph\
    \ g(n);for(auto [u,v,w,c]:pipes)if(c>=cap){g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \        auto val=dijkstra(g,s).dist[t];if(val&&(!best||rational_compare(cap,*val,best->first,best->second)>0))best=std::pair{cap,*val};}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: daily/algorithm/CapacityFeeRouteRatio.hpp
  requiredBy:
  - tests/sequence_transport/batch2_06.cpp
  - tests/sequence_transport/official2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CapacityFeeRouteRatio.hpp
layout: document
title: "\u7D4C\u8DEF\u6700\u5C0F\u8F38\u9001\u91CF\u3092\u7DCF\u8CBB\u7528\u3067\u5272\
  \u3063\u305F\u52B9\u7387\u3092\u6700\u5927\u306B\u3059\u308B"
---

## 問題

各辺に正の費用と一回の輸送上限がある。経路を一つ選び最小辺容量対総費用の最大比を正確に返す。

## API

`capacity_fee_ratio(n,roads,s,t)`。`FreightPipe{u,v,fee,capacity}` は費用・容量が正の無向路。$s\ne t$。`(経路の最小容量,総費用)` を返し、到達不能なら `nullopt`。浮動小数を使わずに比較する。

## 計算量

異なる容量が $B$ 種で、時間 $O(B(N+M)\log(N+M)+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

最適解の容量は必ずある道路の容量のいずれか。候補 $c$ 以上の道路に限定すれば、$c$ を輸送できる最少費用が最短路で求まる。最適経路の真の容量を選んだ反復はその最適値に達する。比の比較に既存のオーバーフローしない有理数比較を用いる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CapacityFeeRouteRatio.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<FreightPipe>e{{0,2,2,2},{0,1,2,9},{1,2,3,9}};
    auto x=capacity_fee_ratio(3,e,0,2);assert(x && x->first==9 && x->second==5);
}
~~~
{% endraw %}
