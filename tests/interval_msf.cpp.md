---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/IntervalMSF.hpp
    title: "\u8FBA\u306E\u6709\u52B9\u671F\u9593\u4ED8\u304D\u6700\u5C0F\u5168\u57DF\
      \u68EE\uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\u52D5\u7684 MST\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/IntervalMSF.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::interval_msf\
    \ {\nstruct Edge { int u, v; long long weight; int l, r; };\nstruct Snapshot {\
    \ __int128_t weight; int components; };\nstruct Result {\n    std::vector<Snapshot>\
    \ at;\n    std::vector<std::vector<std::pair<int,int>>> active; // selected, not\
    \ merely present\n};\n\nnamespace detail {\nstruct Dsu {\n    std::vector<int>\
    \ p;\n    explicit Dsu(int n) : p(n,-1) {}\n    int root(int v) {\n        int\
    \ a = v;\n        while (p[a] >= 0) a = p[a];\n        while (v != a) {\n    \
    \        int u = p[v];\n            p[v] = a;\n            v = u;\n        }\n\
    \        return a;\n    }\n    bool join(int u,int v) {\n        u = root(u);\n\
    \        v = root(v);\n        if (u == v) return false;\n        if (p[u] > p[v])\
    \ std::swap(u,v);\n        p[u] += p[v];\n        p[v] = u;\n        return true;\n\
    \    }\n};\nstruct Candidate { int u, v, id, l, r; };\n} // namespace detail\n\
    \n// Offline Kruskal for every integer time 0..times-1. Ties use input order.\n\
    inline Result solve(int n,int times,const std::vector<Edge>& edges) {\n    if\
    \ (n < 0 || times < 0) throw std::invalid_argument(\"negative size\");\n    if\
    \ (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"too many edges\");\n    using Candidates = std::vector<detail::Candidate>;\n\
    \    Candidates all;\n    std::vector<int> events;\n    all.reserve(edges.size());\n\
    \    events.reserve(2*edges.size());\n    for (int i = 0; i < int(edges.size());\
    \ ++i) {\n        auto [u,v,w,l,r] = edges[i];\n        if (u < 0 || v < 0 ||\
    \ u >= n || v >= n) throw std::out_of_range(\"vertex index\");\n        if (l\
    \ < 0 || l > r || r > times) throw std::out_of_range(\"invalid interval\");\n\
    \        if (u == v || l == r) continue;\n        all.push_back({u,v,i,l,r});\n\
    \        if (l > 0) events.push_back(l);\n        if (r < times) events.push_back(r);\n\
    \    }\n    std::sort(all.begin(),all.end(),[&](const auto& a,const auto& b) {\n\
    \        long long x = edges[a.id].weight, y = edges[b.id].weight;\n        return\
    \ x != y ? x < y : a.id < b.id;\n    });\n    std::sort(events.begin(),events.end());\n\
    \    detail::Dsu fixed(n), worst(n), contracted(n);\n    Result out;\n    out.at.resize(times);\n\
    \    out.active.resize(edges.size());\n    using It = std::vector<int>::const_iterator;\n\
    \    auto rec = [&](auto&& self,int l,int r,It first,It last,Candidates list,Snapshot\
    \ base)->void {\n        // Reinitialize touched endpoints only. No ancestor uses\
    \ these DSUs\n        // after descent: each child already receives contracted\
    \ coordinates.\n        for (const auto& e : list) {\n            fixed.p[e.u]\
    \ = fixed.p[e.v] = -1;\n            worst.p[e.u] = worst.p[e.v] = -1;\n      \
    \      contracted.p[e.u] = contracted.p[e.v] = -1;\n        }\n        for (const\
    \ auto& e : list) if (e.l > l || e.r < r) worst.join(e.u,e.v);\n        std::size_t\
    \ keep = 0;\n        for (const auto& e : list) {\n            if (e.l > l ||\
    \ e.r < r) {\n                list[keep++] = e;\n                continue;\n \
    \           }\n            // A fixed edge rejected even in the absence of partial\
    \ edges\n            // never wins. An edge accepted with ALL partial edges first\n\
    \            // must win at every time in this interval.\n            if (!fixed.join(e.u,e.v))\
    \ continue;\n            if (!worst.join(e.u,e.v)) {\n                list[keep++]\
    \ = e;\n                continue;\n            }\n            contracted.join(e.u,e.v);\n\
    \            --base.components;\n            base.weight += edges[e.id].weight;\n\
    \            auto& runs = out.active[e.id];\n            if (!runs.empty() &&\
    \ runs.back().second == l) runs.back().second = r;\n            else runs.emplace_back(l,r);\n\
    \        }\n        if (!keep) {\n            std::fill(out.at.begin()+l,out.at.begin()+r,base);\n\
    \            return;\n        }\n\n        // Split by endpoint multiplicity,\
    \ not by elapsed time. There are\n        // <=2 retained candidates per interior\
    \ endpoint, so even with a\n        // highly skewed timeline outstanding siblings\
    \ occupy linear space.\n        It mid = first+(last-first)/2;\n        const\
    \ int t = *mid;\n        It a = std::lower_bound(first,mid,t), b = std::upper_bound(mid,last,t);\n\
    \        Candidates left,right;\n        left.reserve(keep);\n        right.reserve(keep);\n\
    \        for (std::size_t i = 0; i < keep; ++i) {\n            auto e = list[i];\n\
    \            e.u = contracted.root(e.u);\n            e.v = contracted.root(e.v);\n\
    \            if (e.u == e.v) continue;\n            if (e.l < t) left.push_back(e);\n\
    \            if (e.r > t) right.push_back(e);\n        }\n        Candidates().swap(list);\n\
    \        self(self,l,t,first,a,std::move(left),base);\n        self(self,t,r,b,last,std::move(right),base);\n\
    \    };\n    rec(rec,0,times,events.begin(),events.end(),std::move(all),Snapshot{0,n});\n\
    \    return out;\n}\n} // namespace eez::fast::interval_msf\n#line 2 \"tests/interval_msf.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <numeric>\n\
    #include <random>\n#include <tuple>\n\nusing namespace eez::fast::interval_msf;\n\
    static void exhaustive(int n,int times,const std::vector<Edge>& e) {\n    const\
    \ auto a = solve(n,times,e);\n    assert(int(a.at.size()) == times && a.active.size()\
    \ == e.size());\n    std::vector<int> ids(e.size());\n    std::iota(ids.begin(),ids.end(),0);\n\
    \    std::sort(ids.begin(),ids.end(),[&](int i,int j){\n        return std::tie(e[i].weight,i)\
    \ < std::tie(e[j].weight,j);\n    });\n    std::vector<std::vector<std::pair<int,int>>>\
    \ runs(e.size());\n    for (int t = 0; t < times; ++t) {\n        unsigned live\
    \ = 0, best = 0;\n        std::tuple<int,__int128_t,unsigned> key{0,0,~0u};\n\
    \        for (unsigned i = 0; i < ids.size(); ++i)\n            if (e[ids[i]].l\
    \ <= t && t < e[ids[i]].r) live |= 1u<<i;\n        for (unsigned set = live;;set\
    \ = (set-1)&live) {\n            std::vector<int> label(n);\n            std::iota(label.begin(),label.end(),0);\n\
    \            bool forest = true;\n            __int128_t sum = 0;\n          \
    \  unsigned ordinal = 0;\n            for (unsigned i = 0; i < ids.size(); ++i)\
    \ if (set>>i&1u) {\n                const auto edge = e[ids[i]];\n           \
    \     int x = label[edge.u], y = label[edge.v];\n                if (x == y) {\
    \ forest = false; break; }\n                for (int& z : label) if (z == x) z\
    \ = y;\n                sum += edge.weight;\n                ordinal |= 1u<<(ids.size()-i-1);\n\
    \            }\n            if (forest) {\n                const auto k = std::tuple{-std::popcount(set),sum,~ordinal};\n\
    \                if (k < key) {key = k; best = set;}\n            }\n        \
    \    if (!set) break;\n        }\n        assert(a.at[t].components == n+std::get<0>(key)\
    \ && a.at[t].weight == std::get<1>(key));\n        for (unsigned i = 0; i < ids.size();\
    \ ++i) if (best>>i&1u) {\n            auto& run = runs[ids[i]];\n            if\
    \ (!run.empty() && run.back().second == t) ++run.back().second;\n            else\
    \ run.emplace_back(t,t+1);\n        }\n    }\n    assert(runs == a.active);\n\
    }\n\ntemplate<class Error,class F> static void rejects(F f) {\n    try { f();\
    \ } catch (const Error&) { return; }\n    assert(false);\n}\n\nint main() {\n\
    \    exhaustive(0,0,{});\n    exhaustive(0,6,{});\n    exhaustive(2,0,{{0,1,LLONG_MIN,0,0}});\n\
    \    exhaustive(4,3,{{0,1,LLONG_MIN,0,3},{1,2,LLONG_MIN,0,3},{2,3,LLONG_MAX,0,3}});\n\
    \    exhaustive(3,3,{{0,1,3,0,3},{0,2,1,1,2},{2,1,1,1,2}});\n    std::mt19937\
    \ rng(9919);\n    for (int it = 0; it < 2200; ++it) {\n        int n = int(rng()%6)+1,\
    \ m = int(rng()%10), t = int(rng()%8);\n        std::vector<Edge> e;\n       \
    \ for (int i = 0; i < m; ++i) {\n            int a = int(rng()%(t+1)), b = int(rng()%(t+1));\n\
    \            if (a > b) std::swap(a,b);\n            e.push_back({int(rng()%n),int(rng()%n),int(rng()%9)-4,a,b});\n\
    \        }\n        exhaustive(n,t,e);\n    }\n    std::vector<Edge> skew;\n \
    \   for (int i = 1; i < 50000; ++i) skew.push_back({i-1,i,i,i%3,100000-i%3});\n\
    \    auto a = solve(50000,100000,skew);\n    assert(a.at.front().components >\
    \ 1 && a.at.back().components > 1);\n    assert(a.at[50000].components == 1 &&\
    \ a.at[50000].weight == 49999LL*50000/2);\n    for (std::size_t i = 0; i < skew.size();\
    \ ++i) {\n        assert(a.active[i].size() == 1);\n        assert(a.active[i][0]\
    \ == std::make_pair(skew[i].l,skew[i].r));\n    }\n    rejects<std::invalid_argument>([]{solve(-1,0,{});});\n\
    \    rejects<std::invalid_argument>([]{solve(0,-1,{});});\n    rejects<std::out_of_range>([]{solve(2,1,{{0,2,1,0,1}});});\n\
    \    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,-1,1}});});\n    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,1,0}});});\n\
    \    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,0,2}});});\n}\n"
  code: "#include \"../fast/graph/IntervalMSF.hpp\"\n#include <bit>\n#include <cassert>\n\
    #include <climits>\n#include <numeric>\n#include <random>\n#include <tuple>\n\n\
    using namespace eez::fast::interval_msf;\nstatic void exhaustive(int n,int times,const\
    \ std::vector<Edge>& e) {\n    const auto a = solve(n,times,e);\n    assert(int(a.at.size())\
    \ == times && a.active.size() == e.size());\n    std::vector<int> ids(e.size());\n\
    \    std::iota(ids.begin(),ids.end(),0);\n    std::sort(ids.begin(),ids.end(),[&](int\
    \ i,int j){\n        return std::tie(e[i].weight,i) < std::tie(e[j].weight,j);\n\
    \    });\n    std::vector<std::vector<std::pair<int,int>>> runs(e.size());\n \
    \   for (int t = 0; t < times; ++t) {\n        unsigned live = 0, best = 0;\n\
    \        std::tuple<int,__int128_t,unsigned> key{0,0,~0u};\n        for (unsigned\
    \ i = 0; i < ids.size(); ++i)\n            if (e[ids[i]].l <= t && t < e[ids[i]].r)\
    \ live |= 1u<<i;\n        for (unsigned set = live;;set = (set-1)&live) {\n  \
    \          std::vector<int> label(n);\n            std::iota(label.begin(),label.end(),0);\n\
    \            bool forest = true;\n            __int128_t sum = 0;\n          \
    \  unsigned ordinal = 0;\n            for (unsigned i = 0; i < ids.size(); ++i)\
    \ if (set>>i&1u) {\n                const auto edge = e[ids[i]];\n           \
    \     int x = label[edge.u], y = label[edge.v];\n                if (x == y) {\
    \ forest = false; break; }\n                for (int& z : label) if (z == x) z\
    \ = y;\n                sum += edge.weight;\n                ordinal |= 1u<<(ids.size()-i-1);\n\
    \            }\n            if (forest) {\n                const auto k = std::tuple{-std::popcount(set),sum,~ordinal};\n\
    \                if (k < key) {key = k; best = set;}\n            }\n        \
    \    if (!set) break;\n        }\n        assert(a.at[t].components == n+std::get<0>(key)\
    \ && a.at[t].weight == std::get<1>(key));\n        for (unsigned i = 0; i < ids.size();\
    \ ++i) if (best>>i&1u) {\n            auto& run = runs[ids[i]];\n            if\
    \ (!run.empty() && run.back().second == t) ++run.back().second;\n            else\
    \ run.emplace_back(t,t+1);\n        }\n    }\n    assert(runs == a.active);\n\
    }\n\ntemplate<class Error,class F> static void rejects(F f) {\n    try { f();\
    \ } catch (const Error&) { return; }\n    assert(false);\n}\n\nint main() {\n\
    \    exhaustive(0,0,{});\n    exhaustive(0,6,{});\n    exhaustive(2,0,{{0,1,LLONG_MIN,0,0}});\n\
    \    exhaustive(4,3,{{0,1,LLONG_MIN,0,3},{1,2,LLONG_MIN,0,3},{2,3,LLONG_MAX,0,3}});\n\
    \    exhaustive(3,3,{{0,1,3,0,3},{0,2,1,1,2},{2,1,1,1,2}});\n    std::mt19937\
    \ rng(9919);\n    for (int it = 0; it < 2200; ++it) {\n        int n = int(rng()%6)+1,\
    \ m = int(rng()%10), t = int(rng()%8);\n        std::vector<Edge> e;\n       \
    \ for (int i = 0; i < m; ++i) {\n            int a = int(rng()%(t+1)), b = int(rng()%(t+1));\n\
    \            if (a > b) std::swap(a,b);\n            e.push_back({int(rng()%n),int(rng()%n),int(rng()%9)-4,a,b});\n\
    \        }\n        exhaustive(n,t,e);\n    }\n    std::vector<Edge> skew;\n \
    \   for (int i = 1; i < 50000; ++i) skew.push_back({i-1,i,i,i%3,100000-i%3});\n\
    \    auto a = solve(50000,100000,skew);\n    assert(a.at.front().components >\
    \ 1 && a.at.back().components > 1);\n    assert(a.at[50000].components == 1 &&\
    \ a.at[50000].weight == 49999LL*50000/2);\n    for (std::size_t i = 0; i < skew.size();\
    \ ++i) {\n        assert(a.active[i].size() == 1);\n        assert(a.active[i][0]\
    \ == std::make_pair(skew[i].l,skew[i].r));\n    }\n    rejects<std::invalid_argument>([]{solve(-1,0,{});});\n\
    \    rejects<std::invalid_argument>([]{solve(0,-1,{});});\n    rejects<std::out_of_range>([]{solve(2,1,{{0,2,1,0,1}});});\n\
    \    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,-1,1}});});\n    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,1,0}});});\n\
    \    rejects<std::out_of_range>([]{solve(2,1,{{0,1,1,0,2}});});\n}\n"
  dependsOn:
  - fast/graph/IntervalMSF.hpp
  isVerificationFile: false
  path: tests/interval_msf.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/interval_msf.cpp
layout: document
redirect_from:
- /library/tests/interval_msf.cpp
- /library/tests/interval_msf.cpp.html
title: tests/interval_msf.cpp
---
