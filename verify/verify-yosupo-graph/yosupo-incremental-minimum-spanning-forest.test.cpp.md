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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest
    links:
    - https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest\"\
    \n#line 2 \"fast/graph/IntervalMSF.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html\n\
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
    \    return out;\n}\n} // namespace eez::fast::interval_msf\n#line 3 \"verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp\"\
    \n#include <iostream>\n#include <cassert>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ int n,m;if(!(std::cin>>n>>m))return 0;\n std::vector<eez::fast::interval_msf::Edge>\
    \ a(m);\n for(int i=0;i<m;i++){auto& e=a[i];std::cin>>e.u>>e.v>>e.weight;e.l=i;e.r=m;}\n\
    \ auto f=eez::fast::interval_msf::solve(n,m,a);\n std::vector<int> removed(m,-1);\n\
    \ for(int i=0;i<m;i++){\n  const auto& v=f.active[i];\n  if(v.empty()){assert(removed[i]==-1);removed[i]=i;}\n\
    \  else {\n   assert(v.size()==1&&v.front().first==i);\n   const int j=v.front().second;\n\
    \   if(j<m){assert(removed[j]==-1);removed[j]=i;}\n  }\n }\n for(int i=0;i<m;i++)std::cout<<removed[i]<<(i+1==m?'\\\
    n':' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest\"\
    \n#include \"../../fast/graph/IntervalMSF.hpp\"\n#include <iostream>\n#include\
    \ <cassert>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ int n,m;if(!(std::cin>>n>>m))return 0;\n std::vector<eez::fast::interval_msf::Edge>\
    \ a(m);\n for(int i=0;i<m;i++){auto& e=a[i];std::cin>>e.u>>e.v>>e.weight;e.l=i;e.r=m;}\n\
    \ auto f=eez::fast::interval_msf::solve(n,m,a);\n std::vector<int> removed(m,-1);\n\
    \ for(int i=0;i<m;i++){\n  const auto& v=f.active[i];\n  if(v.empty()){assert(removed[i]==-1);removed[i]=i;}\n\
    \  else {\n   assert(v.size()==1&&v.front().first==i);\n   const int j=v.front().second;\n\
    \   if(j<m){assert(removed[j]==-1);removed[j]=i;}\n  }\n }\n for(int i=0;i<m;i++)std::cout<<removed[i]<<(i+1==m?'\\\
    n':' ');\n}\n"
  dependsOn:
  - fast/graph/IntervalMSF.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-incremental-minimum-spanning-forest.test.cpp
---
