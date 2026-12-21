---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BottleneckShortestRoutes.hpp
    title: "\u6700\u5927\u8FBA\u30EA\u30B9\u30AF\u3092\u6700\u5C0F\u5316\u3059\u308B\
      \u6700\u77ED\u7D4C\u8DEF (BottleneckShortestRoutes)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BottleneckShortestRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BottleneckShortestRoutes.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass BottleneckShortestRoutes {\npublic:\n    using Value =\
    \ std::uint64_t;\n    struct Arc { int from, to; Value risk, length; };\n    struct\
    \ Route {\n        Value risk;\n        // nullopt means reachable, but the optimal\
    \ length exceeds Value.\n        std::optional<Value> length;\n        std::vector<std::size_t>\
    \ edges;\n    };\n\n    BottleneckShortestRoutes(int n, std::span<const Arc> arcs,\
    \ int source) : source_(source) {\n        if (n <= 0 || source < 0 || source\
    \ >= n)\n            throw std::invalid_argument(\"BottleneckShortestRoutes: invalid\
    \ source\");\n        arcs_.assign(arcs.begin(), arcs.end());\n        out_.resize(n);\n\
    \        for (std::size_t i = 0; i < arcs_.size(); ++i) {\n            check(arcs_[i].from);\n\
    \            check(arcs_[i].to);\n            out_[arcs_[i].from].push_back(i);\n\
    \        }\n        bottleneck_ = dijkstra([](Value current, const Arc& e) ->\
    \ std::optional<Value> {\n            return std::max(current, e.risk);\n    \
    \    });\n    }\n\n    std::optional<Value> minimum_risk(int target) const {\n\
    \        check(target);\n        return bottleneck_.distance[target];\n    }\n\
    \n    std::optional<std::vector<std::size_t>> minimum_risk_path(int target) const\
    \ {\n        if (!minimum_risk(target)) return std::nullopt;\n        return recover(bottleneck_,\
    \ target);\n    }\n\n    std::optional<Route> shortest_at_minimum_risk(int target)\
    \ const {\n        const auto risk = minimum_risk(target);\n        if (!risk)\
    \ return std::nullopt;\n        return shortest(materialize(*risk), target, *risk);\n\
    \    }\n\n    // One length-Dijkstra per distinct minimum risk of a reachable\
    \ target.\n    std::vector<std::optional<Route>> shortest_batch(std::span<const\
    \ int> targets) const {\n        std::map<Value, std::vector<std::size_t>> buckets;\n\
    \        std::vector<std::optional<Route>> result(targets.size());\n        for\
    \ (std::size_t i = 0; i < targets.size(); ++i)\n            if (const auto risk\
    \ = minimum_risk(targets[i])) buckets[*risk].push_back(i);\n        for (const\
    \ auto& [risk, ids] : buckets) {\n            const auto search = materialize(risk);\n\
    \            for (auto i : ids) result[i] = shortest(search, targets[i], risk);\n\
    \        }\n        return result;\n    }\n\nprivate:\n    struct Search {\n \
    \       std::vector<std::optional<Value>> distance;\n        std::vector<std::size_t>\
    \ parent_edge;\n    };\n    int source_;\n    std::vector<Arc> arcs_;\n    std::vector<std::vector<std::size_t>>\
    \ out_;\n    Search bottleneck_;\n\n    void check(int v) const {\n        if\
    \ (v < 0 || static_cast<std::size_t>(v) >= out_.size())\n            throw std::invalid_argument(\"\
    BottleneckShortestRoutes: vertex out of range\");\n    }\n\n    template<class\
    \ Extend>\n    Search dijkstra(Extend extend) const {\n        Search s{std::vector<std::optional<Value>>(out_.size()),\
    \ std::vector<std::size_t>(out_.size())};\n        using Key = std::pair<Value,\
    \ int>;\n        std::priority_queue<Key, std::vector<Key>, std::greater<Key>>\
    \ heap;\n        s.distance[source_] = 0;\n        heap.emplace(0, source_);\n\
    \        while (!heap.empty()) {\n            const auto [d, u] = heap.top();\n\
    \            heap.pop();\n            if (s.distance[u] != d) continue;\n    \
    \        for (auto id : out_[u]) {\n                const auto& e = arcs_[id];\n\
    \                const auto nd = extend(d, e);\n                if (!nd || (s.distance[e.to]\
    \ && *s.distance[e.to] <= *nd)) continue;\n                s.distance[e.to] =\
    \ nd;\n                s.parent_edge[e.to] = id;\n                heap.emplace(*nd,\
    \ e.to);\n            }\n        }\n        return s;\n    }\n\n    Search materialize(Value\
    \ cap) const {\n        return dijkstra([cap](Value current, const Arc& e) ->\
    \ std::optional<Value> {\n            if (e.risk > cap || e.length > std::numeric_limits<Value>::max()\
    \ - current)\n                return std::nullopt;\n            return current\
    \ + e.length;\n        });\n    }\n\n    std::vector<std::size_t> recover(const\
    \ Search& s, int target) const {\n        std::vector<std::size_t> path;\n   \
    \     for (int v = target; v != source_;) {\n            auto id = s.parent_edge[v];\n\
    \            path.push_back(id);\n            v = arcs_[id].from;\n        }\n\
    \        std::reverse(path.begin(), path.end());\n        return path;\n    }\n\
    \n    Route shortest(const Search& s, int target, Value risk) const {\n      \
    \  if (!s.distance[target]) return {risk, std::nullopt, {}};\n        return {risk,\
    \ s.distance[target], recover(s, target)};\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_bottleneck_shortest_routes.cpp\"\n\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n\nusing R = eez::daily::BottleneckShortestRoutes;\n\
    using V = R::Value;\n\nint main() {\n    std::mt19937 rng(341557);\n    for (int\
    \ t = 0; t < 4500; ++t) {\n        const int n = 1 + static_cast<int>(rng() %\
    \ 8), src = static_cast<int>(rng() % n);\n        std::vector<R::Arc> arcs;\n\
    \        for (std::size_t j = 0, m = rng() % 20; j < m; ++j)\n            arcs.push_back({static_cast<int>(rng()\
    \ % n), static_cast<int>(rng() % n), rng() % 6, rng() % 10});\n        R index(n,\
    \ arcs, src);\n        std::vector<std::optional<std::pair<V,V>>> oracle(n);\n\
    \        const auto dfs = [&](const auto& self, int v, int used, V risk, V len)\
    \ -> void {\n            const auto value = std::pair{risk,len};\n           \
    \ if (!oracle[v] || value < *oracle[v]) oracle[v] = value;\n            for (const\
    \ auto& e : arcs) if (e.from == v && (used >> e.to & 1) == 0)\n              \
    \  self(self, e.to, used | (1 << e.to), std::max(risk,e.risk), len + e.length);\n\
    \        };\n        dfs(dfs, src, 1 << src, 0, 0);\n        std::vector<int>\
    \ targets(n);\n        std::iota(targets.begin(), targets.end(), 0);\n       \
    \ targets.push_back(src);\n        std::shuffle(targets.begin(), targets.end(),\
    \ rng);\n        const auto batch = index.shortest_batch(targets);\n        for\
    \ (std::size_t i = 0; i < targets.size(); ++i) {\n            const int v = targets[i];\n\
    \            const auto risk = index.minimum_risk(v);\n            const auto\
    \ any = index.minimum_risk_path(v);\n            const auto one = index.shortest_at_minimum_risk(v);\n\
    \            assert(risk.has_value() == oracle[v].has_value());\n            assert(any.has_value()\
    \ == risk.has_value() && one.has_value() == risk.has_value() &&\n            \
    \       batch[i].has_value() == risk.has_value());\n            if (!risk) continue;\n\
    \            assert(*risk == oracle[v]->first);\n            const auto check\
    \ = [&](const std::vector<std::size_t>& path, std::optional<V> length) {\n   \
    \             int u = src;\n                V a = 0, b = 0;\n                assert(path.size()\
    \ < static_cast<std::size_t>(n));\n                for (auto id : path) {\n  \
    \                  assert(id < arcs.size());\n                    const auto&\
    \ e = arcs[id];\n                    assert(e.from == u);\n                  \
    \  u = e.to;\n                    a = std::max(a, e.risk);\n                 \
    \   b += e.length;\n                }\n                assert(u == v && a == *risk\
    \ && (!length || b == *length));\n            };\n            check(*any, std::nullopt);\n\
    \            for (const auto* route : {&*one, &*batch[i]}) {\n               \
    \ assert(route->risk == *risk && route->length == oracle[v]->second);\n      \
    \          check(route->edges, route->length);\n            }\n        }\n   \
    \ }\n    const auto top = std::numeric_limits<V>::max();\n    const std::vector<R::Arc>\
    \ wide{{0,1,top,top},{1,2,0,1},{0,3,0,top},{3,4,0,1},{0,4,2,0}};\n    R boundary(6,\
    \ wide, 0);\n    assert(boundary.shortest_at_minimum_risk(1)->length == top);\n\
    \    assert(boundary.shortest_at_minimum_risk(2)->risk == top && !boundary.shortest_at_minimum_risk(2)->length);\n\
    \    assert(boundary.shortest_at_minimum_risk(4)->risk == 0 && !boundary.shortest_at_minimum_risk(4)->length);\n\
    \    assert(!boundary.shortest_at_minimum_risk(5));\n    const std::vector<R::Arc>\
    \ trap{{0,1,1,100},{0,1,2,1},{1,2,4,1}};\n    assert(R(3, trap, 0).shortest_at_minimum_risk(2)->length\
    \ == 2);\n    std::vector<R::Arc> chain;\n    for (int i = 1; i < 120001; ++i)\
    \ chain.push_back({i-1,i,static_cast<V>(i%5),1});\n    const auto large = R(120001,\
    \ chain, 0).shortest_at_minimum_risk(120000);\n    assert(large->risk == 4 &&\
    \ large->length == 120000 && large->edges.size() == 120000);\n}\n"
  code: "#include \"../daily/graph/BottleneckShortestRoutes.hpp\"\n\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n\nusing R = eez::daily::BottleneckShortestRoutes;\n\
    using V = R::Value;\n\nint main() {\n    std::mt19937 rng(341557);\n    for (int\
    \ t = 0; t < 4500; ++t) {\n        const int n = 1 + static_cast<int>(rng() %\
    \ 8), src = static_cast<int>(rng() % n);\n        std::vector<R::Arc> arcs;\n\
    \        for (std::size_t j = 0, m = rng() % 20; j < m; ++j)\n            arcs.push_back({static_cast<int>(rng()\
    \ % n), static_cast<int>(rng() % n), rng() % 6, rng() % 10});\n        R index(n,\
    \ arcs, src);\n        std::vector<std::optional<std::pair<V,V>>> oracle(n);\n\
    \        const auto dfs = [&](const auto& self, int v, int used, V risk, V len)\
    \ -> void {\n            const auto value = std::pair{risk,len};\n           \
    \ if (!oracle[v] || value < *oracle[v]) oracle[v] = value;\n            for (const\
    \ auto& e : arcs) if (e.from == v && (used >> e.to & 1) == 0)\n              \
    \  self(self, e.to, used | (1 << e.to), std::max(risk,e.risk), len + e.length);\n\
    \        };\n        dfs(dfs, src, 1 << src, 0, 0);\n        std::vector<int>\
    \ targets(n);\n        std::iota(targets.begin(), targets.end(), 0);\n       \
    \ targets.push_back(src);\n        std::shuffle(targets.begin(), targets.end(),\
    \ rng);\n        const auto batch = index.shortest_batch(targets);\n        for\
    \ (std::size_t i = 0; i < targets.size(); ++i) {\n            const int v = targets[i];\n\
    \            const auto risk = index.minimum_risk(v);\n            const auto\
    \ any = index.minimum_risk_path(v);\n            const auto one = index.shortest_at_minimum_risk(v);\n\
    \            assert(risk.has_value() == oracle[v].has_value());\n            assert(any.has_value()\
    \ == risk.has_value() && one.has_value() == risk.has_value() &&\n            \
    \       batch[i].has_value() == risk.has_value());\n            if (!risk) continue;\n\
    \            assert(*risk == oracle[v]->first);\n            const auto check\
    \ = [&](const std::vector<std::size_t>& path, std::optional<V> length) {\n   \
    \             int u = src;\n                V a = 0, b = 0;\n                assert(path.size()\
    \ < static_cast<std::size_t>(n));\n                for (auto id : path) {\n  \
    \                  assert(id < arcs.size());\n                    const auto&\
    \ e = arcs[id];\n                    assert(e.from == u);\n                  \
    \  u = e.to;\n                    a = std::max(a, e.risk);\n                 \
    \   b += e.length;\n                }\n                assert(u == v && a == *risk\
    \ && (!length || b == *length));\n            };\n            check(*any, std::nullopt);\n\
    \            for (const auto* route : {&*one, &*batch[i]}) {\n               \
    \ assert(route->risk == *risk && route->length == oracle[v]->second);\n      \
    \          check(route->edges, route->length);\n            }\n        }\n   \
    \ }\n    const auto top = std::numeric_limits<V>::max();\n    const std::vector<R::Arc>\
    \ wide{{0,1,top,top},{1,2,0,1},{0,3,0,top},{3,4,0,1},{0,4,2,0}};\n    R boundary(6,\
    \ wide, 0);\n    assert(boundary.shortest_at_minimum_risk(1)->length == top);\n\
    \    assert(boundary.shortest_at_minimum_risk(2)->risk == top && !boundary.shortest_at_minimum_risk(2)->length);\n\
    \    assert(boundary.shortest_at_minimum_risk(4)->risk == 0 && !boundary.shortest_at_minimum_risk(4)->length);\n\
    \    assert(!boundary.shortest_at_minimum_risk(5));\n    const std::vector<R::Arc>\
    \ trap{{0,1,1,100},{0,1,2,1},{1,2,4,1}};\n    assert(R(3, trap, 0).shortest_at_minimum_risk(2)->length\
    \ == 2);\n    std::vector<R::Arc> chain;\n    for (int i = 1; i < 120001; ++i)\
    \ chain.push_back({i-1,i,static_cast<V>(i%5),1});\n    const auto large = R(120001,\
    \ chain, 0).shortest_at_minimum_risk(120000);\n    assert(large->risk == 4 &&\
    \ large->length == 120000 && large->edges.size() == 120000);\n}\n"
  dependsOn:
  - daily/graph/BottleneckShortestRoutes.hpp
  isVerificationFile: false
  path: tests/daily_bottleneck_shortest_routes.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_bottleneck_shortest_routes.cpp
layout: document
redirect_from:
- /library/tests/daily_bottleneck_shortest_routes.cpp
- /library/tests/daily_bottleneck_shortest_routes.cpp.html
title: tests/daily_bottleneck_shortest_routes.cpp
---
