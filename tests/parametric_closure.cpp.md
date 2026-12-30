---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/optimization/ParametricClosure.hpp
    title: "\u30D1\u30E9\u30E1\u30FC\u30BF\u4ED8\u304D\u6700\u5927\u91CD\u307F\u9589\
      \u96C6\u5408\u306E\u5404\u9802\u70B9\u306E\u95BE\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/ParametricClosure.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ParametricClosure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::closure {\nstruct Item { long long profit, cost; };\nstruct\
    \ Penalty { int from, to; long long cost; };\n\nstruct Threshold {\n    long long\
    \ num, den;\n    // At an exact breakpoint choose the minimum or maximum optimal\
    \ set.\n    bool selected(long long p, long long q = 1, bool include_ties = false)\
    \ const {\n        if (q <= 0) throw std::invalid_argument(\"positive denominator\
    \ required\");\n        const auto a = __int128_t(p) * den, b = __int128_t(num)\
    \ * q;\n        return include_ties ? a <= b : a < b;\n    }\n};\n\nnamespace\
    \ detail {\nusing Z = __int128_t;\nstruct Link { int from, to; long long cost;\
    \ }; // -1 for a hard implication\nstruct Part { std::vector<int> ids; std::vector<Link>\
    \ edges; };\n\n// Dinic with an explicit path stack, including the last residual\
    \ BFS.\nclass Flow {\n    struct Arc { int to; std::size_t rev; Z cap; };\n  \
    \  std::vector<std::vector<Arc>> g;\n    std::vector<std::size_t> next;\n    std::vector<int>\
    \ level, path;\n\n    bool bfs(int s, int t) {\n        std::fill(level.begin(),level.end(),-1);\n\
    \        path.assign(1,s);\n        level[s] = 0;\n        for (std::size_t i\
    \ = 0; i < path.size(); ++i) {\n            const int u = path[i];\n         \
    \   for (const auto& e : g[u]) if (e.cap && level[e.to] < 0) {\n             \
    \   level[e.to] = level[u] + 1;\n                path.push_back(e.to);\n     \
    \       }\n        }\n        return level[t] >= 0;\n    }\n\npublic:\n    explicit\
    \ Flow(int n) : g(n), next(n), level(n) {}\n    void add(int a, int b, Z cap)\
    \ {\n        if (a == b || !cap) return;\n        const auto i = g[a].size(),\
    \ j = g[b].size();\n        g[a].push_back({b,j,cap});\n        g[b].push_back({a,i,0});\n\
    \    }\n\n    void cut(int s, int t) {\n        while (bfs(s,t)) {\n         \
    \   std::fill(next.begin(),next.end(),0);\n            path.assign(1,s);\n   \
    \         while (!path.empty()) {\n                const int u = path.back();\n\
    \                if (u == t) {\n                    Z d = g[s][next[s]].cap;\n\
    \                    for (int v : path) if (v != t) d = std::min(d,g[v][next[v]].cap);\n\
    \                    std::size_t keep = path.size();\n                    for\
    \ (std::size_t j = 0; j+1 < path.size(); ++j) {\n                        const\
    \ int v = path[j];\n                        auto& e = g[v][next[v]];\n       \
    \                 e.cap -= d;\n                        g[e.to][e.rev].cap += d;\n\
    \                        if (!e.cap) keep = std::min(keep,j+1);\n            \
    \        }\n                    path.resize(keep);\n                    continue;\n\
    \                }\n                auto& j = next[u];\n                while\
    \ (j < g[u].size() && (!g[u][j].cap || level[g[u][j].to] != level[u]+1)) ++j;\n\
    \                if (j == g[u].size()) {\n                    level[u] = -1;\n\
    \                    path.pop_back();\n                } else path.push_back(g[u][j].to);\n\
    \            }\n        }\n    }\n    bool inside(int v) const { return level[v]\
    \ >= 0; }\n};\n} // namespace detail\n\n// Maximize profit - lambda * cost - outgoing\
    \ penalties subject to hard arcs.\n// All costs of items are positive. Every vertex\
    \ leaves the optimal set once.\ninline std::vector<Threshold> solve(\n    const\
    \ std::vector<Item>& items, const std::vector<Penalty>& soft = {},\n    const\
    \ std::vector<std::pair<int,int>>& hard = {}) {\n    using detail::Z;\n    constexpr\
    \ Z limit = std::numeric_limits<long long>::max();\n    if (items.size() > std::size_t(std::numeric_limits<int>::max()-2))\n\
    \        throw std::length_error(\"too many items\");\n    const int n = static_cast<int>(items.size());\n\
    \    std::vector<Threshold> answer(n);\n    if (!n && soft.empty() && hard.empty())\
    \ return answer;\n    Z budget = 0, cost = 0;\n    std::vector<long long> a;\n\
    \    detail::Part all;\n    for (int i = 0; i < n; ++i) {\n        const auto\
    \ [x,y] = items[i];\n        if (y <= 0) throw std::invalid_argument(\"positive\
    \ item cost required\");\n        budget += x < 0 ? -Z(x) : Z(x);\n        cost\
    \ += y;\n        a.push_back(x);\n        all.ids.push_back(i);\n    }\n    auto\
    \ check = [n](int u, int v) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\
    \ throw std::out_of_range(\"invalid item\");\n    };\n    for (auto [u,v,c] :\
    \ soft) {\n        check(u,v);\n        if (c < 0) throw std::invalid_argument(\"\
    negative penalty\");\n        budget += c;\n        if (u != v && c) all.edges.push_back({u,v,c});\n\
    \    }\n    if (budget > limit || cost > limit) throw std::overflow_error(\"closure\
    \ numeric budget exceeded\");\n    for (auto [u,v] : hard) {\n        check(u,v);\n\
    \        if (u != v) all.edges.push_back({u,v,-1});\n    }\n\n    std::vector<detail::Part>\
    \ todo;\n    todo.push_back(std::move(all));\n    std::vector<int> pos(n);\n \
    \   std::vector<unsigned char> selected(n);\n    while (!todo.empty()) {\n   \
    \     auto part = std::move(todo.back());\n        todo.pop_back();\n        const\
    \ int m = static_cast<int>(part.ids.size());\n        long long p = 0, q = 0;\n\
    \        for (int i = 0; i < m; ++i) {\n            const int v = part.ids[i];\n\
    \            pos[v] = i;\n            p += a[v];\n            q += items[v].cost;\n\
    \        }\n        // At lambda = p/q, choosing all and choosing none are tied.\n\
    \        const auto d = std::gcd(p,q);\n        p /= d;\n        q /= d;\n   \
    \     if (m == 1) {\n            answer[part.ids[0]] = {p,q};\n            continue;\n\
    \        }\n        const int s = m, t = m+1;\n        detail::Flow network(m+2);\n\
    \        Z inf = 1;\n        for (int v : part.ids) {\n            const Z w =\
    \ Z(q)*a[v] - Z(p)*items[v].cost;\n            if (w > 0) {\n                network.add(s,pos[v],w);\n\
    \                inf += w;\n            } else network.add(pos[v],t,-w);\n   \
    \     }\n        for (auto [u,v,c] : part.edges) network.add(pos[u],pos[v], c\
    \ < 0 ? inf : Z(q)*c);\n        network.cut(s,t);\n        detail::Part below,\
    \ above;\n        for (int v : part.ids) {\n            selected[v] = network.inside(pos[v]);\n\
    \            (selected[v] ? above : below).ids.push_back(v);\n        }\n    \
    \    if (above.ids.empty()) {\n            for (int v : part.ids) answer[v] =\
    \ {p,q};\n            continue;\n        }\n        if (below.ids.empty()) throw\
    \ std::logic_error(\"non-minimal minimum cut\");\n        for (const auto& e :\
    \ part.edges) {\n            const int u = e.from, v = e.to;\n            if (selected[u]\
    \ == selected[v]) {\n                (selected[u] ? above : below).edges.push_back(e);\n\
    \            } else if (selected[u]) {\n                // Below p/q, u is fixed\
    \ in; above, v is fixed out.\n                // Each child uses at most one endpoint\
    \ adjustment per edge.\n                if (e.cost < 0) throw std::logic_error(\"\
    implication crossed\");\n                a[u] -= e.cost;\n                a[v]\
    \ += e.cost;\n            }\n        }\n        todo.push_back(std::move(below));\n\
    \        todo.push_back(std::move(above));\n    }\n    return answer;\n}\n} //\
    \ namespace eez::fast::closure\n#line 2 \"tests/parametric_closure.cpp\"\n#include\
    \ <cassert>\n#include <random>\n\nusing namespace eez::fast::closure;\nusing Z\
    \ = __int128_t;\nusing Hard = std::vector<std::pair<int,int>>;\nconstexpr long\
    \ long large = std::numeric_limits<long long>::max();\n\n// Enumerate all feasible\
    \ sets, without using a cut formulation or thresholds.\nvoid check(const std::vector<Item>&\
    \ items, const std::vector<Penalty>& soft, const Hard& hard) {\n    struct Candidate\
    \ { int set; Z profit, cost; };\n    const int n = items.size();\n    const auto\
    \ result = solve(items, soft, hard);\n    assert(static_cast<int>(result.size())\
    \ == n);\n    std::vector<Candidate> candidates;\n    for (int set = 0; set <\
    \ (1 << n); ++set) {\n        auto contains = [&](int v) { return (set >> v) &\
    \ 1; };\n        bool feasible = true;\n        for (auto [u,v] : hard) if (contains(u)\
    \ && !contains(v)) feasible = false;\n        if (!feasible) continue;\n     \
    \   Candidate c{set, 0, 0};\n        for (int i = 0; i < n; ++i) if (contains(i))\
    \ {\n            c.profit += items[i].profit;\n            c.cost += items[i].cost;\n\
    \        }\n        for (auto [u,v,w] : soft) if (contains(u) && !contains(v))\
    \ c.profit -= w;\n        candidates.push_back(c);\n    }\n    auto query = [&](long\
    \ long p, long long q) {\n        Z best = -(Z(1) << 126);\n        int every\
    \ = 0, some = 0;\n        bool first = true;\n        for (auto [set,profit,cost]\
    \ : candidates) {\n            const auto value = profit*q - cost*p;\n       \
    \     if (first || value > best) {\n                best = value;\n          \
    \      every = some = set;\n                first = false;\n            } else\
    \ if (value == best) {\n                every &= set;\n                some |=\
    \ set;\n            }\n        }\n        for (int v = 0; v < n; ++v) {\n    \
    \        assert(result[v].selected(p,q) == bool((every >> v)&1));\n          \
    \  assert(result[v].selected(p,q,true) == bool((some >> v)&1));\n        }\n \
    \   };\n    for (const auto& x : result) {\n        assert(x.den > 0 && std::gcd(x.num,x.den)\
    \ == 1);\n        query(x.num,x.den);\n        if (x.num > std::numeric_limits<long\
    \ long>::min()) query(x.num-1,x.den);\n        if (x.num < large) query(x.num+1,x.den);\n\
    \    }\n    for (long long p : {-91,-12,-1,0,1,6,45,103}) for (long long q : {1,3,7})\n\
    \        query(p,q);\n}\n\nint main() {\n    check({}, {}, {});\n    check({{-24,12}},\
    \ {}, {});\n    check({{6,4},{15,10},{3,2},{0,1}}, {}, {{0,1},{1,2},{2,0},{2,1},{0,0}});\n\
    \    check({{8,3},{-15,2},{2,1},{20,1}},\n          {{0,1,7},{0,1,2},{1,2,0},{2,1,3},{3,3,4}},\
    \ {{0,2},{2,0}});\n    check({{large/2+1,large-1},{-large/2,1}}, {}, {{0,1}});\n\
    \    check({{1,1},{0,large-1}}, {{0,1,large-1}}, {});\n    check({{large,large}},\
    \ {}, {});\n    check({{-large,large}}, {}, {});\n    check({{large-20,large-2},{-3,1},{3,1}},\
    \ {{0,1,10},{1,2,2}}, {});\n\n    std::mt19937 rng(223783);\n    for (int t=0;t<1800;++t)\
    \ {\n        const int n=1+rng()%9;\n        std::vector<Item> items(n);\n   \
    \     for(auto& x:items)x={int(rng()%71)-35,int(rng()%11)+1};\n        std::vector<Penalty>\
    \ soft;\n        Hard hard;\n        for(int i=rng()%(3*n+1);i>0;--i)\n      \
    \      soft.push_back({int(rng()%n),int(rng()%n),int(rng()%13)});\n        for(int\
    \ i=rng()%(n+1);i>0;--i)\n            hard.emplace_back(rng()%n,rng()%n);\n  \
    \      if(t%7==0) {\n            for(auto& x:items)x.profit=x.cost*2;\n      \
    \      if(t%2)soft.clear();\n        }\n        check(items,soft,hard);\n    }\n\
    \n    constexpr int n=100000;\n    std::vector<Item> chain(n,{0,1});\n    Hard\
    \ arcs;\n    for(int i=1;i<n;++i)arcs.emplace_back(i-1,i);\n    chain.front().profit=1;\n\
    \    chain.back().profit=-1;\n    auto tied=solve(chain,{},arcs);\n    for(auto\
    \ x:tied) {\n        assert(x.num==0 && x.den==1 && !x.selected(0) && x.selected(0,1,true));\n\
    \        assert(x.selected(-1) && !x.selected(1,1,true));\n    }\n\n    auto invalid=[](auto\
    \ fn) {\n        try {fn();} catch(const std::invalid_argument&) {return;}\n \
    \       assert(false);\n    };\n    auto overflow=[](auto fn) {\n        try {fn();}\
    \ catch(const std::overflow_error&) {return;}\n        assert(false);\n    };\n\
    \    auto range=[](auto fn) {\n        try {fn();} catch(const std::out_of_range&)\
    \ {return;}\n        assert(false);\n    };\n    invalid([] { solve({{2,0}});\
    \ });\n    invalid([] { solve({{2,-2}}); });\n    invalid([] { solve({{2,3}},{{0,0,-1}});\
    \ });\n    invalid([] { Threshold{1,2}.selected(2,0); });\n    invalid([] { Threshold{1,2}.selected(2,-1);\
    \ });\n    overflow([] { solve({{std::numeric_limits<long long>::min(),1}}); });\n\
    \    overflow([] { solve({{large,1},{1,1}}); });\n    overflow([] { solve({{0,large},{0,1}});\
    \ });\n    overflow([] { solve({{large,1}},{{0,0,1}}); });\n    range([] { solve({},{{0,0,0}});\
    \ });\n    range([] { solve({{0,1}}, {}, {{0,1}}); });\n    range([] { solve({{0,1}},\
    \ {{-1,0,3}}); });\n}\n"
  code: "#include \"../fast/optimization/ParametricClosure.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::fast::closure;\nusing Z = __int128_t;\n\
    using Hard = std::vector<std::pair<int,int>>;\nconstexpr long long large = std::numeric_limits<long\
    \ long>::max();\n\n// Enumerate all feasible sets, without using a cut formulation\
    \ or thresholds.\nvoid check(const std::vector<Item>& items, const std::vector<Penalty>&\
    \ soft, const Hard& hard) {\n    struct Candidate { int set; Z profit, cost; };\n\
    \    const int n = items.size();\n    const auto result = solve(items, soft, hard);\n\
    \    assert(static_cast<int>(result.size()) == n);\n    std::vector<Candidate>\
    \ candidates;\n    for (int set = 0; set < (1 << n); ++set) {\n        auto contains\
    \ = [&](int v) { return (set >> v) & 1; };\n        bool feasible = true;\n  \
    \      for (auto [u,v] : hard) if (contains(u) && !contains(v)) feasible = false;\n\
    \        if (!feasible) continue;\n        Candidate c{set, 0, 0};\n        for\
    \ (int i = 0; i < n; ++i) if (contains(i)) {\n            c.profit += items[i].profit;\n\
    \            c.cost += items[i].cost;\n        }\n        for (auto [u,v,w] :\
    \ soft) if (contains(u) && !contains(v)) c.profit -= w;\n        candidates.push_back(c);\n\
    \    }\n    auto query = [&](long long p, long long q) {\n        Z best = -(Z(1)\
    \ << 126);\n        int every = 0, some = 0;\n        bool first = true;\n   \
    \     for (auto [set,profit,cost] : candidates) {\n            const auto value\
    \ = profit*q - cost*p;\n            if (first || value > best) {\n           \
    \     best = value;\n                every = some = set;\n                first\
    \ = false;\n            } else if (value == best) {\n                every &=\
    \ set;\n                some |= set;\n            }\n        }\n        for (int\
    \ v = 0; v < n; ++v) {\n            assert(result[v].selected(p,q) == bool((every\
    \ >> v)&1));\n            assert(result[v].selected(p,q,true) == bool((some >>\
    \ v)&1));\n        }\n    };\n    for (const auto& x : result) {\n        assert(x.den\
    \ > 0 && std::gcd(x.num,x.den) == 1);\n        query(x.num,x.den);\n        if\
    \ (x.num > std::numeric_limits<long long>::min()) query(x.num-1,x.den);\n    \
    \    if (x.num < large) query(x.num+1,x.den);\n    }\n    for (long long p : {-91,-12,-1,0,1,6,45,103})\
    \ for (long long q : {1,3,7})\n        query(p,q);\n}\n\nint main() {\n    check({},\
    \ {}, {});\n    check({{-24,12}}, {}, {});\n    check({{6,4},{15,10},{3,2},{0,1}},\
    \ {}, {{0,1},{1,2},{2,0},{2,1},{0,0}});\n    check({{8,3},{-15,2},{2,1},{20,1}},\n\
    \          {{0,1,7},{0,1,2},{1,2,0},{2,1,3},{3,3,4}}, {{0,2},{2,0}});\n    check({{large/2+1,large-1},{-large/2,1}},\
    \ {}, {{0,1}});\n    check({{1,1},{0,large-1}}, {{0,1,large-1}}, {});\n    check({{large,large}},\
    \ {}, {});\n    check({{-large,large}}, {}, {});\n    check({{large-20,large-2},{-3,1},{3,1}},\
    \ {{0,1,10},{1,2,2}}, {});\n\n    std::mt19937 rng(223783);\n    for (int t=0;t<1800;++t)\
    \ {\n        const int n=1+rng()%9;\n        std::vector<Item> items(n);\n   \
    \     for(auto& x:items)x={int(rng()%71)-35,int(rng()%11)+1};\n        std::vector<Penalty>\
    \ soft;\n        Hard hard;\n        for(int i=rng()%(3*n+1);i>0;--i)\n      \
    \      soft.push_back({int(rng()%n),int(rng()%n),int(rng()%13)});\n        for(int\
    \ i=rng()%(n+1);i>0;--i)\n            hard.emplace_back(rng()%n,rng()%n);\n  \
    \      if(t%7==0) {\n            for(auto& x:items)x.profit=x.cost*2;\n      \
    \      if(t%2)soft.clear();\n        }\n        check(items,soft,hard);\n    }\n\
    \n    constexpr int n=100000;\n    std::vector<Item> chain(n,{0,1});\n    Hard\
    \ arcs;\n    for(int i=1;i<n;++i)arcs.emplace_back(i-1,i);\n    chain.front().profit=1;\n\
    \    chain.back().profit=-1;\n    auto tied=solve(chain,{},arcs);\n    for(auto\
    \ x:tied) {\n        assert(x.num==0 && x.den==1 && !x.selected(0) && x.selected(0,1,true));\n\
    \        assert(x.selected(-1) && !x.selected(1,1,true));\n    }\n\n    auto invalid=[](auto\
    \ fn) {\n        try {fn();} catch(const std::invalid_argument&) {return;}\n \
    \       assert(false);\n    };\n    auto overflow=[](auto fn) {\n        try {fn();}\
    \ catch(const std::overflow_error&) {return;}\n        assert(false);\n    };\n\
    \    auto range=[](auto fn) {\n        try {fn();} catch(const std::out_of_range&)\
    \ {return;}\n        assert(false);\n    };\n    invalid([] { solve({{2,0}});\
    \ });\n    invalid([] { solve({{2,-2}}); });\n    invalid([] { solve({{2,3}},{{0,0,-1}});\
    \ });\n    invalid([] { Threshold{1,2}.selected(2,0); });\n    invalid([] { Threshold{1,2}.selected(2,-1);\
    \ });\n    overflow([] { solve({{std::numeric_limits<long long>::min(),1}}); });\n\
    \    overflow([] { solve({{large,1},{1,1}}); });\n    overflow([] { solve({{0,large},{0,1}});\
    \ });\n    overflow([] { solve({{large,1}},{{0,0,1}}); });\n    range([] { solve({},{{0,0,0}});\
    \ });\n    range([] { solve({{0,1}}, {}, {{0,1}}); });\n    range([] { solve({{0,1}},\
    \ {{-1,0,3}}); });\n}\n"
  dependsOn:
  - fast/optimization/ParametricClosure.hpp
  isVerificationFile: false
  path: tests/parametric_closure.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/parametric_closure.cpp
layout: document
redirect_from:
- /library/tests/parametric_closure.cpp
- /library/tests/parametric_closure.cpp.html
title: tests/parametric_closure.cpp
---
