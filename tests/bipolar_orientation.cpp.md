---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipolarOrientation.hpp
    title: "\u53CC\u6975\u5411\u304D\u4ED8\u3051\u30FBst \u756A\u53F7\u4ED8\u3051"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BipolarOrientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipolarOrientation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct BipolarFailure {\n    enum class Kind { unreachable,\
    \ articulation };\n    Kind kind;\n    int cut, first, second;\n};\n\nstruct BipolarOrientation\
    \ {\n    std::vector<int> rank, order;\n    std::vector<std::optional<std::size_t>>\
    \ lower_edge, higher_edge;\n    std::optional<BipolarFailure> failure;\n};\n\n\
    inline BipolarOrientation bipolar_orientation(\n    int n, std::span<const std::pair<int,\
    \ int>> edges, int s, int t) {\n    using Size = std::size_t;\n    if (n < 0)\
    \ throw std::invalid_argument(\"negative bipolar graph size\");\n    const auto\
    \ check = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    bipolar vertex outside graph\");\n    };\n    check(s); check(t);\n    if (s ==\
    \ t) throw std::invalid_argument(\"bipolar source and sink must differ\");\n \
    \   const auto fail = [](BipolarFailure::Kind kind, int cut, int a, int b) {\n\
    \        BipolarOrientation r;\n        r.failure = BipolarFailure{kind, cut,\
    \ a, b};\n        return r;\n    };\n    if (edges.empty()) return fail(BipolarFailure::Kind::unreachable,\
    \ -1, s, t);\n\n    const Size virtual_st = edges.size();\n    struct Arc { int\
    \ to; Size id; };\n    std::vector<std::vector<Arc>> adj(n);\n    adj[s].push_back({t,\
    \ virtual_st});\n    adj[t].push_back({s, virtual_st});\n    for (Size i = 0;\
    \ i < edges.size(); ++i) {\n        const auto [u, v] = edges[i];\n        check(u);\
    \ check(v);\n        if (u == v) throw std::invalid_argument(\"bipolar orientation\
    \ does not accept self-loops\");\n        adj[u].push_back({v, i});\n        adj[v].push_back({u,\
    \ i});\n    }\n    constexpr Size none = std::numeric_limits<Size>::max();\n \
    \   std::vector<int> pre(n, -1), low(n), parent(n, -1), preorder, dfs;\n    std::vector<Size>\
    \ cursor(n), parent_edge(n, none);\n    const auto discover = [&](int v) {\n \
    \       pre[v] = low[v] = static_cast<int>(preorder.size());\n        preorder.push_back(v);\n\
    \        dfs.push_back(v);\n    };\n    discover(s);\n    while (!dfs.empty())\
    \ {\n        const int v = dfs.back();\n        if (cursor[v] == adj[v].size())\
    \ {\n            dfs.pop_back();\n            if (parent[v] >= 0) low[parent[v]]\
    \ = std::min(low[parent[v]], low[v]);\n            continue;\n        }\n    \
    \    const auto [w, id] = adj[v][cursor[v]++];\n        if (id == parent_edge[v])\
    \ continue;\n        if (pre[w] >= 0) low[v] = std::min(low[v], pre[w]);\n   \
    \     else {\n            parent[w] = v;\n            parent_edge[w] = id;\n \
    \           discover(w);\n        }\n    }\n    for (int v = 0; v < n; ++v)\n\
    \        if (pre[v] < 0) return fail(BipolarFailure::Kind::unreachable, -1, s,\
    \ v);\n    for (int v : preorder) {\n        if (v == s || v == t) continue;\n\
    \        const int p = parent[v];\n        if (low[v] >= pre[p])\n           \
    \ return fail(BipolarFailure::Kind::articulation, p, v, p == s ? t : s);\n   \
    \ }\n\n    // Tarjan's signed list insertion, with low indexed through the DFS\
    \ preorder.\n    std::vector<bool> positive(n);\n    std::vector<int> prev(n,\
    \ -1), next(n, -1);\n    next[s] = t;\n    prev[t] = s;\n    for (int v : preorder)\
    \ {\n        if (v == s || v == t) continue;\n        const int p = parent[v];\n\
    \        if (!positive[preorder[low[v]]]) {\n            prev[v] = prev[p]; next[v]\
    \ = p;\n            if (prev[v] >= 0) next[prev[v]] = v;\n            prev[p]\
    \ = v;\n            positive[p] = true;\n        } else {\n            next[v]\
    \ = next[p]; prev[v] = p;\n            if (next[v] >= 0) prev[next[v]] = v;\n\
    \            next[p] = v;\n            positive[p] = false;\n        }\n    }\n\
    \    BipolarOrientation result;\n    result.rank.resize(n);\n    result.order.reserve(n);\n\
    \    for (int v = s; v >= 0; v = next[v]) {\n        result.rank[v] = static_cast<int>(result.order.size());\n\
    \        result.order.push_back(v);\n    }\n    result.lower_edge.resize(n);\n\
    \    result.higher_edge.resize(n);\n    for (Size i = 0; i < edges.size(); ++i)\
    \ {\n        auto [u, v] = edges[i];\n        if (result.rank[u] > result.rank[v])\
    \ std::swap(u, v);\n        if (!result.higher_edge[u]) result.higher_edge[u]\
    \ = i;\n        if (!result.lower_edge[v]) result.lower_edge[v] = i;\n    }\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/bipolar_orientation.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/bipolar_orientation.cpp\"\n#include <iostream>\n\
    #include <random>\n#line 10 \"tests/bipolar_orientation.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing Edge = std::pair<int, int>;\n\nstatic bool brute(int n, const\
    \ std::vector<Edge>& edges, int s, int t) {\n    std::vector<int> mid, rank(n);\n\
    \    for (int v = 0; v < n; ++v) if (v != s && v != t) mid.push_back(v);\n   \
    \ rank[s] = 0; rank[t] = n-1;\n    do {\n        for (int i = 0; i < n-2; ++i)\
    \ rank[mid[i]] = i+1;\n        std::vector<bool> before(n), after(n);\n      \
    \  for (auto [u, v] : edges) {\n            if (rank[u] > rank[v]) std::swap(u,v);\n\
    \            before[v] = after[u] = true;\n        }\n        bool okay = n >\
    \ 1;\n        for (int v = 0; v < n; ++v)\n            if ((v != s && !before[v])\
    \ || (v != t && !after[v])) okay = false;\n        if (okay) return true;\n  \
    \  } while (std::next_permutation(mid.begin(), mid.end()));\n    return false;\n\
    }\n\nstatic void certify(int n, const std::vector<Edge>& edges, int s, int t,\n\
    \                    const BipolarOrientation& a) {\n    if (a.failure) {\n  \
    \      assert(a.rank.empty() && a.order.empty());\n        const auto f = *a.failure;\n\
    \        assert(f.first >= 0 && f.first < n && f.second >= 0 && f.second < n &&\
    \ f.first != f.second);\n        std::vector<std::vector<int>> adj(n);\n     \
    \   const auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u);\
    \ };\n        for (auto [u,v] : edges) add(u,v);\n        if (f.kind == BipolarFailure::Kind::articulation)\
    \ {\n            assert(f.cut >= 0 && f.cut < n && f.cut != f.first && f.cut !=\
    \ f.second);\n            add(s,t);\n        } else assert(f.first == s && f.cut\
    \ == -1);\n        std::vector<bool> seen(n);\n        std::vector<int> q{f.first};\n\
    \        seen[f.first] = true;\n        for (std::size_t i = 0; i < q.size();\
    \ ++i)\n            for (int w : adj[q[i]])\n                if (w != f.cut &&\
    \ !seen[w]) { seen[w] = true; q.push_back(w); }\n        assert(!seen[f.second]);\n\
    \        return;\n    }\n    assert(a.rank.size() == static_cast<std::size_t>(n)\
    \ && a.order.size() == a.rank.size());\n    assert(a.lower_edge.size() == a.rank.size()\
    \ && a.higher_edge.size() == a.rank.size());\n    assert(a.rank[s] == 0 && a.rank[t]\
    \ == n-1);\n    for (int v = 0; v < n; ++v) {\n        assert(a.rank[v] >= 0 &&\
    \ a.rank[v] < n && a.order[a.rank[v]] == v);\n        for (bool higher : {false,\
    \ true}) {\n            const auto id = higher ? a.higher_edge[v] : a.lower_edge[v];\n\
    \            if (v == (higher ? t : s)) {\n                assert(!id);\n    \
    \        } else {\n                assert(id && *id < edges.size());\n       \
    \         const auto [u,w] = edges[*id];\n                assert(u == v || w ==\
    \ v);\n                const int target = u == v ? w : u;\n                assert(higher\
    \ ? a.rank[target] > a.rank[v] : a.rank[target] < a.rank[v]);\n            }\n\
    \        }\n    }\n}\n\nint main() {\n    std::size_t cases = 0, rank = 0, cut\
    \ = 0, disconnect = 0;\n    const auto check = [&](int n, const std::vector<Edge>&\
    \ e, int s, int t) {\n        const auto result = bipolar_orientation(n, e, s,\
    \ t);\n        assert(!result.failure == brute(n,e,s,t));\n        certify(n,e,s,t,result);\n\
    \        ++cases;\n        if (!result.failure) ++rank;\n        else if (result.failure->kind\
    \ == BipolarFailure::Kind::articulation) ++cut;\n        else ++disconnect;\n\
    \    };\n    for (int n = 2; n <= 5; ++n) {\n        std::vector<Edge> all;\n\
    \        for (int i = 0; i < n; ++i) for (int j = i+1; j < n; ++j) all.emplace_back(i,j);\n\
    \        for (unsigned mask = 0; mask < (1U << all.size()); ++mask) {\n      \
    \      std::vector<Edge> e;\n            for (unsigned j = 0; j < all.size();\
    \ ++j) if ((mask >> j) & 1) e.push_back(all[j]);\n            for (int s = 0;\
    \ s < n; ++s)\n                for (int t = 0; t < n; ++t) if (t != s) check(n,e,s,t);\n\
    \        }\n    }\n    std::mt19937 rng(419977);\n    for (int i = 0; i < 4200;\
    \ ++i) {\n        const int n = 2 + rng() % 7;\n        const int m = rng() %\
    \ 27;\n        std::vector<Edge> e;\n        for (int j = 0; j < m; ++j) {\n \
    \           const int u = rng() % n;\n            int v = rng() % (n-1);\n   \
    \         if (v >= u) ++v;\n            e.emplace_back(u,v);\n        }\n    \
    \    const int s = rng() % n;\n        int t = rng() % (n-1);\n        if (t >=\
    \ s) ++t;\n        check(n,e,s,t);\n    }\n    constexpr int n = 200000;\n   \
    \ std::vector<Edge> e;\n    for (int i = 1; i < n; ++i) e.emplace_back(i-1,i);\n\
    \    {\n        const auto a = bipolar_orientation(n,e,n-1,0);\n        assert(!a.failure\
    \ && a.rank[1] == n-2);\n        certify(n,e,n-1,0,a);\n    }\n    {\n       \
    \ const auto a = bipolar_orientation(n,e,1,n-1);\n        assert(a.failure &&\
    \ a.failure->kind == BipolarFailure::Kind::articulation);\n        certify(n,e,1,n-1,a);\n\
    \    }\n    e.push_back({0,n-1});\n    {\n        const auto a = bipolar_orientation(n,e,0,n/2);\n\
    \        assert(!a.failure);\n        certify(n,e,0,n/2,a);\n    }\n    bool bad\
    \ = false;\n    try { (void)bipolar_orientation(2, std::vector<Edge>{{0,0}}, 0,\
    \ 1); }\n    catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \    bad = false;\n    try { (void)bipolar_orientation(2, {}, 0, 2); }\n    catch\
    \ (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    std::cout\
    \ << cases << \" permutation oracles: \" << rank << \" ranks, \" << cut << \"\
    \ cut and \"\n              << disconnect << \" disconnect certificates\\n\";\n\
    }\n"
  code: "#include \"../daily/graph/BipolarOrientation.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <iostream>\n#include <random>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nusing namespace\
    \ eez::daily;\nusing Edge = std::pair<int, int>;\n\nstatic bool brute(int n, const\
    \ std::vector<Edge>& edges, int s, int t) {\n    std::vector<int> mid, rank(n);\n\
    \    for (int v = 0; v < n; ++v) if (v != s && v != t) mid.push_back(v);\n   \
    \ rank[s] = 0; rank[t] = n-1;\n    do {\n        for (int i = 0; i < n-2; ++i)\
    \ rank[mid[i]] = i+1;\n        std::vector<bool> before(n), after(n);\n      \
    \  for (auto [u, v] : edges) {\n            if (rank[u] > rank[v]) std::swap(u,v);\n\
    \            before[v] = after[u] = true;\n        }\n        bool okay = n >\
    \ 1;\n        for (int v = 0; v < n; ++v)\n            if ((v != s && !before[v])\
    \ || (v != t && !after[v])) okay = false;\n        if (okay) return true;\n  \
    \  } while (std::next_permutation(mid.begin(), mid.end()));\n    return false;\n\
    }\n\nstatic void certify(int n, const std::vector<Edge>& edges, int s, int t,\n\
    \                    const BipolarOrientation& a) {\n    if (a.failure) {\n  \
    \      assert(a.rank.empty() && a.order.empty());\n        const auto f = *a.failure;\n\
    \        assert(f.first >= 0 && f.first < n && f.second >= 0 && f.second < n &&\
    \ f.first != f.second);\n        std::vector<std::vector<int>> adj(n);\n     \
    \   const auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u);\
    \ };\n        for (auto [u,v] : edges) add(u,v);\n        if (f.kind == BipolarFailure::Kind::articulation)\
    \ {\n            assert(f.cut >= 0 && f.cut < n && f.cut != f.first && f.cut !=\
    \ f.second);\n            add(s,t);\n        } else assert(f.first == s && f.cut\
    \ == -1);\n        std::vector<bool> seen(n);\n        std::vector<int> q{f.first};\n\
    \        seen[f.first] = true;\n        for (std::size_t i = 0; i < q.size();\
    \ ++i)\n            for (int w : adj[q[i]])\n                if (w != f.cut &&\
    \ !seen[w]) { seen[w] = true; q.push_back(w); }\n        assert(!seen[f.second]);\n\
    \        return;\n    }\n    assert(a.rank.size() == static_cast<std::size_t>(n)\
    \ && a.order.size() == a.rank.size());\n    assert(a.lower_edge.size() == a.rank.size()\
    \ && a.higher_edge.size() == a.rank.size());\n    assert(a.rank[s] == 0 && a.rank[t]\
    \ == n-1);\n    for (int v = 0; v < n; ++v) {\n        assert(a.rank[v] >= 0 &&\
    \ a.rank[v] < n && a.order[a.rank[v]] == v);\n        for (bool higher : {false,\
    \ true}) {\n            const auto id = higher ? a.higher_edge[v] : a.lower_edge[v];\n\
    \            if (v == (higher ? t : s)) {\n                assert(!id);\n    \
    \        } else {\n                assert(id && *id < edges.size());\n       \
    \         const auto [u,w] = edges[*id];\n                assert(u == v || w ==\
    \ v);\n                const int target = u == v ? w : u;\n                assert(higher\
    \ ? a.rank[target] > a.rank[v] : a.rank[target] < a.rank[v]);\n            }\n\
    \        }\n    }\n}\n\nint main() {\n    std::size_t cases = 0, rank = 0, cut\
    \ = 0, disconnect = 0;\n    const auto check = [&](int n, const std::vector<Edge>&\
    \ e, int s, int t) {\n        const auto result = bipolar_orientation(n, e, s,\
    \ t);\n        assert(!result.failure == brute(n,e,s,t));\n        certify(n,e,s,t,result);\n\
    \        ++cases;\n        if (!result.failure) ++rank;\n        else if (result.failure->kind\
    \ == BipolarFailure::Kind::articulation) ++cut;\n        else ++disconnect;\n\
    \    };\n    for (int n = 2; n <= 5; ++n) {\n        std::vector<Edge> all;\n\
    \        for (int i = 0; i < n; ++i) for (int j = i+1; j < n; ++j) all.emplace_back(i,j);\n\
    \        for (unsigned mask = 0; mask < (1U << all.size()); ++mask) {\n      \
    \      std::vector<Edge> e;\n            for (unsigned j = 0; j < all.size();\
    \ ++j) if ((mask >> j) & 1) e.push_back(all[j]);\n            for (int s = 0;\
    \ s < n; ++s)\n                for (int t = 0; t < n; ++t) if (t != s) check(n,e,s,t);\n\
    \        }\n    }\n    std::mt19937 rng(419977);\n    for (int i = 0; i < 4200;\
    \ ++i) {\n        const int n = 2 + rng() % 7;\n        const int m = rng() %\
    \ 27;\n        std::vector<Edge> e;\n        for (int j = 0; j < m; ++j) {\n \
    \           const int u = rng() % n;\n            int v = rng() % (n-1);\n   \
    \         if (v >= u) ++v;\n            e.emplace_back(u,v);\n        }\n    \
    \    const int s = rng() % n;\n        int t = rng() % (n-1);\n        if (t >=\
    \ s) ++t;\n        check(n,e,s,t);\n    }\n    constexpr int n = 200000;\n   \
    \ std::vector<Edge> e;\n    for (int i = 1; i < n; ++i) e.emplace_back(i-1,i);\n\
    \    {\n        const auto a = bipolar_orientation(n,e,n-1,0);\n        assert(!a.failure\
    \ && a.rank[1] == n-2);\n        certify(n,e,n-1,0,a);\n    }\n    {\n       \
    \ const auto a = bipolar_orientation(n,e,1,n-1);\n        assert(a.failure &&\
    \ a.failure->kind == BipolarFailure::Kind::articulation);\n        certify(n,e,1,n-1,a);\n\
    \    }\n    e.push_back({0,n-1});\n    {\n        const auto a = bipolar_orientation(n,e,0,n/2);\n\
    \        assert(!a.failure);\n        certify(n,e,0,n/2,a);\n    }\n    bool bad\
    \ = false;\n    try { (void)bipolar_orientation(2, std::vector<Edge>{{0,0}}, 0,\
    \ 1); }\n    catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \    bad = false;\n    try { (void)bipolar_orientation(2, {}, 0, 2); }\n    catch\
    \ (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    std::cout\
    \ << cases << \" permutation oracles: \" << rank << \" ranks, \" << cut << \"\
    \ cut and \"\n              << disconnect << \" disconnect certificates\\n\";\n\
    }\n"
  dependsOn:
  - daily/graph/BipolarOrientation.hpp
  isVerificationFile: false
  path: tests/bipolar_orientation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bipolar_orientation.cpp
layout: document
redirect_from:
- /library/tests/bipolar_orientation.cpp
- /library/tests/bipolar_orientation.cpp.html
title: tests/bipolar_orientation.cpp
---
