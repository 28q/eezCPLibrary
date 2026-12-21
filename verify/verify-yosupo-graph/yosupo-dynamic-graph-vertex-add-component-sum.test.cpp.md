---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/OfflineLifetimes.hpp
    title: "\u6709\u52B9\u671F\u9593\u4ED8\u304D\u306E\u8FFD\u52A0\u30FB\u524A\u9664\
      \u3092\u30AA\u30D5\u30E9\u30A4\u30F3\u51E6\u7406\u3059\u308B (OfflineLifetimes)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum
    links:
    - https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum\"\
    \n#line 2 \"daily/algorithm/OfflineLifetimes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct Lifetime { int begin, end, id; };\n\n// At\
    \ each time t, calls answer(t) with all begin <= t < end events applied\n// to\
    \ the initial state. Overlapping occurrences of the same ID apply twice.\n// Application\
    \ order is unspecified; answers must be independent of it.\n// State supplies\
    \ snapshot(), apply(id), rollback(token), answer(t).\n// Outputs written by answer()\
    \ must survive rollback.\ntemplate<class State>\nvoid run_lifetimes(int times,\
    \ std::span<const Lifetime> events, State& state) {\n    assert(times >= 0);\n\
    \    std::size_t size = 1;\n    while (size < std::size_t(times)) size *= 2;\n\
    \    if (times == 0) return;\n    std::vector<std::vector<int>> buckets(2 * size);\n\
    \    for (auto [begin, end, id] : events) {\n        assert(0 <= begin && begin\
    \ <= end && end <= times);\n        auto l = size + begin, r = size + end;\n \
    \       for (; l < r; l /= 2, r /= 2) {\n            if (l % 2) buckets[l++].push_back(id);\n\
    \            if (r % 2) buckets[--r].push_back(id);\n        }\n    }\n    auto\
    \ visit = [&](auto&& self, std::size_t i, std::size_t l, std::size_t r) -> void\
    \ {\n        if (l >= std::size_t(times)) return;\n        const auto saved =\
    \ state.snapshot();\n        for (int id : buckets[i]) state.apply(id);\n    \
    \    if (r-l == 1) state.answer(int(l));\n        else {\n            auto m =\
    \ l+(r-l)/2;\n            self(self, 2*i, l, m);\n            self(self, 2*i+1,\
    \ m, r);\n        }\n        state.rollback(saved);\n    };\n    visit(visit,\
    \ 1, 0, size);\n}\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp\"\
    \n\n#include <algorithm>\n#include <iostream>\n#include <map>\n#include <utility>\n\
    \nstruct Event { int u, v; long long delta; };\nstruct State {\n    std::vector<int>\
    \ parent;\n    std::vector<long long> sum;\n    const std::vector<Event>& events;\n\
    \    const std::vector<int>& ask;\n    struct Undo { int a,b,pa,pb; long long\
    \ old_sum; };\n    std::vector<Undo> undo;\n    int root(int v) const {\n    \
    \    while (parent[v] >= 0) v = parent[v];\n        return v;\n    }\n    std::size_t\
    \ snapshot() const { return undo.size(); }\n    void apply(int id) {\n       \
    \ auto [u,v,d] = events[id];\n        int a = root(u);\n        if (v == -1) {\n\
    \            undo.push_back({a,-1,0,0,sum[a]});\n            sum[a] += d;\n  \
    \          return;\n        }\n        int b = root(v);\n        if (a == b) return;\n\
    \        if (parent[a] > parent[b]) std::swap(a,b);\n        undo.push_back({a,b,parent[a],parent[b],sum[a]});\n\
    \        parent[a] += parent[b];\n        parent[b] = a;\n        sum[a] += sum[b];\n\
    \    }\n    void rollback(std::size_t k) {\n        while (undo.size() > k) {\n\
    \            auto [a,b,pa,pb,s] = undo.back();\n            undo.pop_back();\n\
    \            sum[a] = s;\n            if (b != -1) { parent[a] = pa; parent[b]\
    \ = pb; }\n        }\n    }\n    void answer(int t) const {\n        if (ask[t]\
    \ != -1) std::cout << sum[root(ask[t])] << '\\n';\n    }\n};\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int n,q;\n\
    \    if (!(std::cin >> n >> q)) return 0;\n    std::vector<long long> initial(n);\n\
    \    for (auto& x : initial) std::cin >> x;\n    std::vector<Event> events(q);\n\
    \    std::vector<int> ask(q,-1);\n    std::vector<eez::daily::Lifetime> lives;\n\
    \    lives.reserve(q);\n    std::map<std::pair<int,int>,int> open;\n    for (int\
    \ t=0; t<q; ++t) {\n        int type,u;\n        std::cin >> type >> u;\n    \
    \    if (type == 3) { ask[t] = u; continue; }\n        if (type == 2) {\n    \
    \        long long x;\n            std::cin >> x;\n            events[t] = {u,-1,x};\n\
    \            lives.push_back({t,q,t});\n            continue;\n        }\n   \
    \     int v;\n        std::cin >> v;\n        if (u > v) std::swap(u,v);\n   \
    \     if (type == 0) {\n            open[{u,v}] = t;\n            events[t] =\
    \ {u,v,0};\n        } else {\n            auto it = open.find({u,v});\n      \
    \      lives.push_back({it->second,t,it->second});\n            open.erase(it);\n\
    \        }\n    }\n    for (const auto& [edge,t] : open) lives.push_back({t,q,t});\n\
    \    State state{std::vector<int>(n,-1),std::move(initial),events,ask,{}};\n \
    \   eez::daily::run_lifetimes(q,lives,state);\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum\"\
    \n#include \"../../daily/algorithm/OfflineLifetimes.hpp\"\n\n#include <algorithm>\n\
    #include <iostream>\n#include <map>\n#include <utility>\n\nstruct Event { int\
    \ u, v; long long delta; };\nstruct State {\n    std::vector<int> parent;\n  \
    \  std::vector<long long> sum;\n    const std::vector<Event>& events;\n    const\
    \ std::vector<int>& ask;\n    struct Undo { int a,b,pa,pb; long long old_sum;\
    \ };\n    std::vector<Undo> undo;\n    int root(int v) const {\n        while\
    \ (parent[v] >= 0) v = parent[v];\n        return v;\n    }\n    std::size_t snapshot()\
    \ const { return undo.size(); }\n    void apply(int id) {\n        auto [u,v,d]\
    \ = events[id];\n        int a = root(u);\n        if (v == -1) {\n          \
    \  undo.push_back({a,-1,0,0,sum[a]});\n            sum[a] += d;\n            return;\n\
    \        }\n        int b = root(v);\n        if (a == b) return;\n        if\
    \ (parent[a] > parent[b]) std::swap(a,b);\n        undo.push_back({a,b,parent[a],parent[b],sum[a]});\n\
    \        parent[a] += parent[b];\n        parent[b] = a;\n        sum[a] += sum[b];\n\
    \    }\n    void rollback(std::size_t k) {\n        while (undo.size() > k) {\n\
    \            auto [a,b,pa,pb,s] = undo.back();\n            undo.pop_back();\n\
    \            sum[a] = s;\n            if (b != -1) { parent[a] = pa; parent[b]\
    \ = pb; }\n        }\n    }\n    void answer(int t) const {\n        if (ask[t]\
    \ != -1) std::cout << sum[root(ask[t])] << '\\n';\n    }\n};\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int n,q;\n\
    \    if (!(std::cin >> n >> q)) return 0;\n    std::vector<long long> initial(n);\n\
    \    for (auto& x : initial) std::cin >> x;\n    std::vector<Event> events(q);\n\
    \    std::vector<int> ask(q,-1);\n    std::vector<eez::daily::Lifetime> lives;\n\
    \    lives.reserve(q);\n    std::map<std::pair<int,int>,int> open;\n    for (int\
    \ t=0; t<q; ++t) {\n        int type,u;\n        std::cin >> type >> u;\n    \
    \    if (type == 3) { ask[t] = u; continue; }\n        if (type == 2) {\n    \
    \        long long x;\n            std::cin >> x;\n            events[t] = {u,-1,x};\n\
    \            lives.push_back({t,q,t});\n            continue;\n        }\n   \
    \     int v;\n        std::cin >> v;\n        if (u > v) std::swap(u,v);\n   \
    \     if (type == 0) {\n            open[{u,v}] = t;\n            events[t] =\
    \ {u,v,0};\n        } else {\n            auto it = open.find({u,v});\n      \
    \      lives.push_back({it->second,t,it->second});\n            open.erase(it);\n\
    \        }\n    }\n    for (const auto& [edge,t] : open) lives.push_back({t,q,t});\n\
    \    State state{std::vector<int>(n,-1),std::move(initial),events,ask,{}};\n \
    \   eez::daily::run_lifetimes(q,lives,state);\n}\n"
  dependsOn:
  - daily/algorithm/OfflineLifetimes.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-dynamic-graph-vertex-add-component-sum.test.cpp
---
