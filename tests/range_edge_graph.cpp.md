---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/RangeEdgeGraph.hpp
    title: "\u533A\u9593\u304B\u3089\u533A\u9593\u3078\u306E\u6709\u5411\u8FBA\u3092\
      \u5727\u7E2E\u3059\u308B (RangeEdgeGraph)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/RangeEdgeGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/RangeEdgeGraph.hpp.html\n\
    \n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Directed Cartesian interval edges. Original vertices\
    \ retain IDs [0,n).\n// Preserves paths' weights between original vertices, not\
    \ arc capacities.\nclass RangeEdgeGraph {\npublic:\n    using Graph = std::vector<std::vector<std::pair<int,long\
    \ long>>>;\n\nprivate:\n    int n;\n    Graph edges;\n\n    int up(int i) const\
    \ { return i >= n ? i-n : n+i-1; }\n    int down(int i) const { return i >= n\
    \ ? i-n : 2*n+i-2; }\n\n    template<class F>\n    void cover(int l, int r, F\
    \ use) const {\n        for (l+=n, r+=n; l<r; l/=2, r/=2) {\n            if (l%2)\
    \ use(l++);\n            if (r%2) use(--r);\n        }\n    }\n\npublic:\n   \
    \ explicit RangeEdgeGraph(int vertices) : n(vertices) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative vertex count\");\n        if (n > std::numeric_limits<int>::max()/3)\n\
    \            throw std::length_error(\"too many vertices\");\n        if (n ==\
    \ 0) return;\n        edges.resize(3*n-2);\n        for (int i=1; i<n; ++i) {\n\
    \            for (int c : {2*i, 2*i+1}) {\n                edges[up(c)].emplace_back(up(i),0);\n\
    \                edges[down(i)].emplace_back(down(c),0);\n            }\n    \
    \    }\n    }\n\n    // Add u -> v of weight w for every u in [l0,r0) and v in\
    \ [l1,r1).\n    // Signed weights are supported by the representation, not by\
    \ Dijkstra.\n    void add(int l0, int r0, int l1, int r1, long long w) {\n   \
    \     if (l0 < 0 || r0 < l0 || r0 > n || l1 < 0 || r1 < l1 || r1 > n)\n      \
    \      throw std::out_of_range(\"invalid range\");\n        if (l0 == r0 || l1\
    \ == r1) return;\n        if (edges.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many auxiliary vertices\");\n     \
    \   const int hub = int(edges.size());\n        edges.emplace_back();\n      \
    \  cover(l0,r0,[&](int i) { edges[up(i)].emplace_back(hub,0); });\n        cover(l1,r1,[&](int\
    \ i) { edges[hub].emplace_back(down(i),w); });\n    }\n\n    int original_vertices()\
    \ const { return n; }\n    const Graph& graph() const { return edges; }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"tests/range_edge_graph.cpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <random>\n\nusing eez::daily::RangeEdgeGraph;\n\
    using Mat = std::vector<std::vector<long long>>;\nconstexpr long long inf = 1000000;\n\
    \nstatic Mat distances(const RangeEdgeGraph::Graph& g) {\n    int n=int(g.size());\n\
    \    Mat d(n,std::vector<long long>(n,inf));\n    for (int u=0;u<n;++u) {\n  \
    \      d[u][u]=0;\n        for (auto [v,w]:g[u]) d[u][v]=std::min(d[u][v],w);\n\
    \    }\n    for (int k=0;k<n;++k)\n        for (int u=0;u<n;++u) if (d[u][k]!=inf)\n\
    \            for (int v=0;v<n;++v) if (d[k][v]!=inf)\n                d[u][v]=std::min(d[u][v],d[u][k]+d[k][v]);\n\
    \    return d;\n}\nint main() {\n    std::mt19937 rng(985314);\n    for (int t=0;t<1800;++t)\
    \ {\n        int n=rng()%13, q=rng()%17;\n        RangeEdgeGraph graph(n);\n \
    \       RangeEdgeGraph::Graph direct(n);\n        for (int j=0;j<q;++j) {\n  \
    \          int a=rng()%(n+1), b=rng()%(n+1), c=rng()%(n+1), d=rng()%(n+1);\n \
    \           if (a>b) std::swap(a,b);\n            if (c>d) std::swap(c,d);\n \
    \           const bool acyclic=t%3==0;\n            if (acyclic && b>c) continue;\n\
    \            long long w=static_cast<long long>(rng()%17)-(acyclic?8:0);\n   \
    \         auto before=graph.graph().size();\n            graph.add(a,b,c,d,w);\n\
    \            assert(graph.graph().size()==before+(a<b && c<d));\n            for\
    \ (int u=a;u<b;++u)\n                for (int v=c;v<d;++v) direct[u].emplace_back(v,w);\n\
    \        }\n        assert(graph.original_vertices()==n);\n        auto a=distances(graph.graph()),\
    \ b=distances(direct);\n        for (int u=0;u<n;++u)\n            for (int v=0;v<n;++v)\
    \ assert(a[u][v]==b[u][v]);\n    }\n    RangeEdgeGraph g(0);\n    bool failed=false;\n\
    \    try { g.add(0,0,0,1,-1); }\n    catch (const std::out_of_range&) { failed=true;\
    \ }\n    assert(failed && g.graph().empty());\n}\n"
  code: "#include \"../daily/graph/RangeEdgeGraph.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n\nusing eez::daily::RangeEdgeGraph;\nusing\
    \ Mat = std::vector<std::vector<long long>>;\nconstexpr long long inf = 1000000;\n\
    \nstatic Mat distances(const RangeEdgeGraph::Graph& g) {\n    int n=int(g.size());\n\
    \    Mat d(n,std::vector<long long>(n,inf));\n    for (int u=0;u<n;++u) {\n  \
    \      d[u][u]=0;\n        for (auto [v,w]:g[u]) d[u][v]=std::min(d[u][v],w);\n\
    \    }\n    for (int k=0;k<n;++k)\n        for (int u=0;u<n;++u) if (d[u][k]!=inf)\n\
    \            for (int v=0;v<n;++v) if (d[k][v]!=inf)\n                d[u][v]=std::min(d[u][v],d[u][k]+d[k][v]);\n\
    \    return d;\n}\nint main() {\n    std::mt19937 rng(985314);\n    for (int t=0;t<1800;++t)\
    \ {\n        int n=rng()%13, q=rng()%17;\n        RangeEdgeGraph graph(n);\n \
    \       RangeEdgeGraph::Graph direct(n);\n        for (int j=0;j<q;++j) {\n  \
    \          int a=rng()%(n+1), b=rng()%(n+1), c=rng()%(n+1), d=rng()%(n+1);\n \
    \           if (a>b) std::swap(a,b);\n            if (c>d) std::swap(c,d);\n \
    \           const bool acyclic=t%3==0;\n            if (acyclic && b>c) continue;\n\
    \            long long w=static_cast<long long>(rng()%17)-(acyclic?8:0);\n   \
    \         auto before=graph.graph().size();\n            graph.add(a,b,c,d,w);\n\
    \            assert(graph.graph().size()==before+(a<b && c<d));\n            for\
    \ (int u=a;u<b;++u)\n                for (int v=c;v<d;++v) direct[u].emplace_back(v,w);\n\
    \        }\n        assert(graph.original_vertices()==n);\n        auto a=distances(graph.graph()),\
    \ b=distances(direct);\n        for (int u=0;u<n;++u)\n            for (int v=0;v<n;++v)\
    \ assert(a[u][v]==b[u][v]);\n    }\n    RangeEdgeGraph g(0);\n    bool failed=false;\n\
    \    try { g.add(0,0,0,1,-1); }\n    catch (const std::out_of_range&) { failed=true;\
    \ }\n    assert(failed && g.graph().empty());\n}\n"
  dependsOn:
  - daily/graph/RangeEdgeGraph.hpp
  isVerificationFile: false
  path: tests/range_edge_graph.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/range_edge_graph.cpp
layout: document
redirect_from:
- /library/tests/range_edge_graph.cpp
- /library/tests/range_edge_graph.cpp.html
title: tests/range_edge_graph.cpp
---
