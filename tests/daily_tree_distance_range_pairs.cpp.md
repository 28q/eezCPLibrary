---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/TreeDistanceRangePairs.hpp
    title: "\u8DDD\u96E2\u533A\u9593\u5185\u306E\u6728\u306E\u9802\u70B9\u5BFE\u6570\
      \ (TreeDistanceRangePairs)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/TreeDistanceRangePairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceRangePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Count unordered\
    \ distinct vertex pairs at an unweighted distance in [lo, hi].\ninline long long\
    \ tree_distance_range_pairs(\n    int n,std::span<const std::pair<int,int>> edges,int\
    \ lo,int hi) {\n    if (n < 0) throw std::invalid_argument(\"negative forest size\"\
    );\n    std::vector<std::vector<int>> graph(n);\n    for (auto [u,v] : edges)\
    \ {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    forest endpoint\");\n        graph[u].push_back(v); graph[v].push_back(u);\n \
    \   }\n    std::vector<int> parent(n,-2), order;\n    order.reserve(n);\n    for\
    \ (int root = 0; root < n; ++root) if (parent[root] == -2) {\n        std::size_t\
    \ i = order.size();\n        parent[root] = -1; order.push_back(root);\n     \
    \   while (i < order.size()) {\n            const int u = order[i++];\n      \
    \      for (int v : graph[u]) if (v != parent[u]) {\n                if (parent[v]\
    \ != -2) throw std::invalid_argument(\"expected a forest\");\n               \
    \ parent[v] = u; order.push_back(v);\n            }\n        }\n    }\n    lo\
    \ = std::max(lo,1);\n    hi = std::min(hi,n-1);\n    if (lo > hi) return 0;\n\
    \    // Reverse suffix sizes: back() is the entire subtree, and the first\n  \
    \  // entry counts vertices at maximum depth. Shift by appending a new total.\n\
    \    std::vector<std::vector<int>> subtree(n);\n    auto suffix = [](const std::vector<int>&\
    \ a,int d) {\n        if (d <= 0) return a.back();\n        if (static_cast<std::size_t>(d)\
    \ >= a.size()) return 0;\n        return a[a.size()-1-d];\n    };\n    auto in_range\
    \ = [&](const std::vector<int>& a,int d) {\n        return suffix(a,lo-d)-suffix(a,hi-d+1);\n\
    \    };\n    long long result = 0;\n    for (auto p = order.rbegin(); p != order.rend();\
    \ ++p) {\n        const int u = *p;\n        int heavy = -1;\n        for (int\
    \ v : graph[u]) if (parent[v] == u &&\n                (heavy < 0 || subtree[v].size()\
    \ > subtree[heavy].size())) heavy = v;\n        auto& a = subtree[u];\n      \
    \  if (heavy < 0) { a.push_back(1); continue; }\n        a = std::move(subtree[heavy]);\n\
    \        a.push_back(a.back()+1);\n        result += in_range(a,0); // u with\
    \ its already merged heavy descendants.\n        for (int v : graph[u]) if (parent[v]\
    \ == u && v != heavy) {\n            auto b = std::move(subtree[v]);\n       \
    \     for (std::size_t i = 0; i < b.size(); ++i) {\n                const int\
    \ d = static_cast<int>(b.size()-i); // depth from u\n                const int\
    \ exact = b[i]-(i ? b[i-1] : 0);\n                result += 1LL*exact*in_range(a,d);\n\
    \            }\n            for (std::size_t i = 0; i < b.size(); ++i)\n     \
    \           a[a.size()-b.size()-1+i] += b[i];\n            a.back() += b.back();\n\
    \        }\n        if (parent[u] == -1) std::vector<int>().swap(a);\n    }\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_tree_distance_range_pairs.cpp\"\
    \n#include <cassert>\n#include <limits>\n#include <random>\n\nusing namespace\
    \ eez::daily;\nint main() {\n    using Edge=std::pair<int,int>;\n    const std::vector<Edge>\
    \ sample{ {0,1}, {1,2}, {2,3}, {2,4} };\n    assert(tree_distance_range_pairs(5,sample,2,3)==6);\n\
    \    std::mt19937 rng(71180);\n    for (int trial=0;trial<4100;++trial) {\n  \
    \      const int n=rng()%57;\n        std::vector<Edge> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int i=1;i<n;++i) if (rng()%4) {\n            const int p=trial%2?static_cast<int>(rng()%i):i-1;\n\
    \            edges.emplace_back(i,p); g[p].push_back(i); g[i].push_back(p);\n\
    \        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n        std::vector<int>\
    \ actual(n);\n        for (int u=0;u<n;++u) {\n            std::vector<int> q{u},\
    \ d(n,-1);\n            d[u]=0;\n            for (std::size_t i=0;i<q.size();++i)\
    \ for (int v:g[q[i]]) if (d[v]<0) {\n                d[v]=d[q[i]]+1; q.push_back(v);\n\
    \            }\n            for (int v=u+1;v<n;++v) if (d[v]>=0) ++actual[d[v]];\n\
    \        }\n        auto check=[&](int l,int r) {\n            long long expected=0;\n\
    \            for (int d=1;d<n;++d) if (l<=d && d<=r) expected+=actual[d];\n  \
    \          assert(tree_distance_range_pairs(n,edges,l,r)==expected);\n       \
    \ };\n        check(std::numeric_limits<int>::min(),std::numeric_limits<int>::max());\n\
    \        check(0,0);\n        for (int i=0;i<12;++i) {\n            int l=static_cast<int>(rng()%(n+4))-2,r=static_cast<int>(rng()%(n+4))-2;\n\
    \            check(l,r); check(l,l);\n        }\n    }\n    constexpr int n=200000;\n\
    \    std::vector<Edge> chain, star, binary;\n    for (int i=1;i<n;++i) {\n   \
    \     chain.emplace_back(i-1,i); star.emplace_back(0,i); binary.emplace_back((i-1)/2,i);\n\
    \    }\n    assert(tree_distance_range_pairs(n,chain,n/2,n)==1LL*(n/2)*(n/2+1)/2);\n\
    \    assert(tree_distance_range_pairs(n,star,2,2)==1LL*(n-1)*(n-2)/2);\n    assert(tree_distance_range_pairs(n,binary,1,35)==1LL*n*(n-1)/2);\n\
    \    for (const auto& bad:std::vector<std::vector<Edge>>{\n            { {0,1},\
    \ {1,0} }, { {0,0} }, { {0,1}, {1,2}, {2,0} } }) {\n        try { (void)tree_distance_range_pairs(3,bad,0,9);\
    \ assert(false); }\n        catch (const std::invalid_argument&) {}\n    }\n}\n"
  code: "#include \"../daily/tree/TreeDistanceRangePairs.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    using Edge=std::pair<int,int>;\n    const std::vector<Edge> sample{ {0,1},\
    \ {1,2}, {2,3}, {2,4} };\n    assert(tree_distance_range_pairs(5,sample,2,3)==6);\n\
    \    std::mt19937 rng(71180);\n    for (int trial=0;trial<4100;++trial) {\n  \
    \      const int n=rng()%57;\n        std::vector<Edge> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int i=1;i<n;++i) if (rng()%4) {\n            const int p=trial%2?static_cast<int>(rng()%i):i-1;\n\
    \            edges.emplace_back(i,p); g[p].push_back(i); g[i].push_back(p);\n\
    \        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n        std::vector<int>\
    \ actual(n);\n        for (int u=0;u<n;++u) {\n            std::vector<int> q{u},\
    \ d(n,-1);\n            d[u]=0;\n            for (std::size_t i=0;i<q.size();++i)\
    \ for (int v:g[q[i]]) if (d[v]<0) {\n                d[v]=d[q[i]]+1; q.push_back(v);\n\
    \            }\n            for (int v=u+1;v<n;++v) if (d[v]>=0) ++actual[d[v]];\n\
    \        }\n        auto check=[&](int l,int r) {\n            long long expected=0;\n\
    \            for (int d=1;d<n;++d) if (l<=d && d<=r) expected+=actual[d];\n  \
    \          assert(tree_distance_range_pairs(n,edges,l,r)==expected);\n       \
    \ };\n        check(std::numeric_limits<int>::min(),std::numeric_limits<int>::max());\n\
    \        check(0,0);\n        for (int i=0;i<12;++i) {\n            int l=static_cast<int>(rng()%(n+4))-2,r=static_cast<int>(rng()%(n+4))-2;\n\
    \            check(l,r); check(l,l);\n        }\n    }\n    constexpr int n=200000;\n\
    \    std::vector<Edge> chain, star, binary;\n    for (int i=1;i<n;++i) {\n   \
    \     chain.emplace_back(i-1,i); star.emplace_back(0,i); binary.emplace_back((i-1)/2,i);\n\
    \    }\n    assert(tree_distance_range_pairs(n,chain,n/2,n)==1LL*(n/2)*(n/2+1)/2);\n\
    \    assert(tree_distance_range_pairs(n,star,2,2)==1LL*(n-1)*(n-2)/2);\n    assert(tree_distance_range_pairs(n,binary,1,35)==1LL*n*(n-1)/2);\n\
    \    for (const auto& bad:std::vector<std::vector<Edge>>{\n            { {0,1},\
    \ {1,0} }, { {0,0} }, { {0,1}, {1,2}, {2,0} } }) {\n        try { (void)tree_distance_range_pairs(3,bad,0,9);\
    \ assert(false); }\n        catch (const std::invalid_argument&) {}\n    }\n}\n"
  dependsOn:
  - daily/tree/TreeDistanceRangePairs.hpp
  isVerificationFile: false
  path: tests/daily_tree_distance_range_pairs.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_tree_distance_range_pairs.cpp
layout: document
redirect_from:
- /library/tests/daily_tree_distance_range_pairs.cpp
- /library/tests/daily_tree_distance_range_pairs.cpp.html
title: tests/daily_tree_distance_range_pairs.cpp
---
