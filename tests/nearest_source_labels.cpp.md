---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/NearestSourceLabels.hpp
    title: "\u6700\u8FD1\u508D\u306E\u7570\u306A\u308B\u30E9\u30D9\u30EB\u3092 k \u500B\
      \u6C42\u3081\u308B (NearestSourceLabels)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/NearestSourceLabels.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/NearestSourceLabels.hpp.html\n\
    \n#include <cassert>\n#include <functional>\n#include <limits>\n#include <queue>\n\
    #include <set>\n#include <span>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct LabelledSource {\n    int vertex,\
    \ label;\n    long long distance = 0;\n};\n\n// graph[u] contains (destination,\
    \ nonnegative weight).\n// Return up to k distinct labels per vertex, sorted by\
    \ (distance, label).\n// Distances above LLONG_MAX are omitted. Initial distances\
    \ are nonnegative.\ninline std::vector<std::vector<std::pair<long long,int>>>\
    \ nearest_source_labels(\n    const std::vector<std::vector<std::pair<int,long\
    \ long>>>& graph,\n    std::span<const LabelledSource> sources, int k) {\n   \
    \ assert(k >= 0);\n    const int n = int(graph.size());\n    std::vector<std::vector<std::pair<long\
    \ long,int>>> result(n);\n    if (k <= 0) return result;\n    using Item = std::tuple<long\
    \ long,int,int>; // distance, label, vertex\n    std::vector<Item> initial;\n\
    \    initial.reserve(sources.size());\n    for (auto [v, label, d] : sources)\
    \ {\n        assert(0 <= v && v < n && d >= 0);\n        initial.emplace_back(d,\
    \ label, v);\n    }\n    std::priority_queue<Item, std::vector<Item>, std::greater<Item>>\n\
    \        heap(std::greater<Item>{}, std::move(initial));\n    std::set<std::pair<int,int>>\
    \ accepted;\n    while (!heap.empty()) {\n        auto [d, label, v] = heap.top();\n\
    \        heap.pop();\n        if (int(result[v].size()) >= k || !accepted.emplace(v,\
    \ label).second)\n            continue;\n        result[v].emplace_back(d, label);\n\
    \        for (auto [u,w] : graph[v]) {\n            assert(0 <= u && u < n &&\
    \ w >= 0);\n            if (w <= std::numeric_limits<long long>::max() - d &&\n\
    \                int(result[u].size()) < k)\n                heap.emplace(d+w,\
    \ label, u);\n        }\n    }\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"tests/nearest_source_labels.cpp\"\n\n#include <algorithm>\n#line 5 \"\
    tests/nearest_source_labels.cpp\"\n#include <climits>\n#include <map>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nusing Graph = std::vector<std::vector<std::pair<int,long\
    \ long>>>;\n\nint main() {\n    Graph overflow(4);\n    overflow[0] = {{1,0},{2,1}};\n\
    \    overflow[2] = {{3,1}};\n    const std::vector<LabelledSource> seeds{{0, INT_MIN,\
    \ LLONG_MAX},\n                                          {2, INT_MAX, LLONG_MAX-1}};\n\
    \    auto x = nearest_source_labels(overflow, seeds, 3);\n    assert((x[1] ==\
    \ std::vector<std::pair<long long,int>>{{LLONG_MAX,INT_MIN}}));\n    assert((x[2]\
    \ == std::vector<std::pair<long long,int>>{{LLONG_MAX-1,INT_MAX}}));\n    assert((x[3]\
    \ == std::vector<std::pair<long long,int>>{{LLONG_MAX,INT_MAX}}));\n\n    std::mt19937\
    \ rng(420999);\n    constexpr long long inf = 100000;\n    for (int trial = 0;\
    \ trial < 3500; ++trial) {\n        int n = rng()%10;\n        Graph g(n);\n \
    \       std::vector<std::vector<long long>> d(n, std::vector<long long>(n,inf));\n\
    \        for (int v=0; v<n; ++v) d[v][v] = 0;\n        for (int i=0,m=rng()%55;\
    \ n && i<m; ++i) {\n            int u=rng()%n, v=rng()%n;\n            long long\
    \ w=rng()%8;\n            g[u].emplace_back(v,w);\n            d[u][v] = std::min(d[u][v],w);\n\
    \        }\n        std::vector<LabelledSource> sources;\n        for (int i=0,s=rng()%23;\
    \ n && i<s; ++i)\n            sources.push_back({int(rng()%n),int(rng()%8)-4,static_cast<long\
    \ long>(rng()%9)});\n        for (int k=0; k<n; ++k)\n            for (int i=0;\
    \ i<n; ++i)\n                for (int j=0; j<n; ++j)\n                    d[i][j]\
    \ = std::min(d[i][j],d[i][k]+d[k][j]);\n        int k = rng()%12;\n        auto\
    \ got = nearest_source_labels(g,sources,k);\n        assert(int(got.size()) ==\
    \ n);\n        for (int v=0; v<n; ++v) {\n            std::map<int,long long>\
    \ labels;\n            for (auto [u,l,start] : sources) if (d[u][v] < inf) {\n\
    \                auto [it, inserted] = labels.emplace(l,start+d[u][v]);\n    \
    \            if (!inserted) it->second = std::min(it->second,start+d[u][v]);\n\
    \            }\n            std::vector<std::pair<long long,int>> want;\n    \
    \        for (auto [l,w] : labels) want.emplace_back(w,l);\n            std::sort(want.begin(),want.end());\n\
    \            if (int(want.size()) > k) want.resize(k);\n            assert(got[v]\
    \ == want);\n        }\n    }\n}\n"
  code: "#include \"../daily/graph/NearestSourceLabels.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <climits>\n#include <map>\n#include <random>\n\n\
    using namespace eez::daily;\nusing Graph = std::vector<std::vector<std::pair<int,long\
    \ long>>>;\n\nint main() {\n    Graph overflow(4);\n    overflow[0] = {{1,0},{2,1}};\n\
    \    overflow[2] = {{3,1}};\n    const std::vector<LabelledSource> seeds{{0, INT_MIN,\
    \ LLONG_MAX},\n                                          {2, INT_MAX, LLONG_MAX-1}};\n\
    \    auto x = nearest_source_labels(overflow, seeds, 3);\n    assert((x[1] ==\
    \ std::vector<std::pair<long long,int>>{{LLONG_MAX,INT_MIN}}));\n    assert((x[2]\
    \ == std::vector<std::pair<long long,int>>{{LLONG_MAX-1,INT_MAX}}));\n    assert((x[3]\
    \ == std::vector<std::pair<long long,int>>{{LLONG_MAX,INT_MAX}}));\n\n    std::mt19937\
    \ rng(420999);\n    constexpr long long inf = 100000;\n    for (int trial = 0;\
    \ trial < 3500; ++trial) {\n        int n = rng()%10;\n        Graph g(n);\n \
    \       std::vector<std::vector<long long>> d(n, std::vector<long long>(n,inf));\n\
    \        for (int v=0; v<n; ++v) d[v][v] = 0;\n        for (int i=0,m=rng()%55;\
    \ n && i<m; ++i) {\n            int u=rng()%n, v=rng()%n;\n            long long\
    \ w=rng()%8;\n            g[u].emplace_back(v,w);\n            d[u][v] = std::min(d[u][v],w);\n\
    \        }\n        std::vector<LabelledSource> sources;\n        for (int i=0,s=rng()%23;\
    \ n && i<s; ++i)\n            sources.push_back({int(rng()%n),int(rng()%8)-4,static_cast<long\
    \ long>(rng()%9)});\n        for (int k=0; k<n; ++k)\n            for (int i=0;\
    \ i<n; ++i)\n                for (int j=0; j<n; ++j)\n                    d[i][j]\
    \ = std::min(d[i][j],d[i][k]+d[k][j]);\n        int k = rng()%12;\n        auto\
    \ got = nearest_source_labels(g,sources,k);\n        assert(int(got.size()) ==\
    \ n);\n        for (int v=0; v<n; ++v) {\n            std::map<int,long long>\
    \ labels;\n            for (auto [u,l,start] : sources) if (d[u][v] < inf) {\n\
    \                auto [it, inserted] = labels.emplace(l,start+d[u][v]);\n    \
    \            if (!inserted) it->second = std::min(it->second,start+d[u][v]);\n\
    \            }\n            std::vector<std::pair<long long,int>> want;\n    \
    \        for (auto [l,w] : labels) want.emplace_back(w,l);\n            std::sort(want.begin(),want.end());\n\
    \            if (int(want.size()) > k) want.resize(k);\n            assert(got[v]\
    \ == want);\n        }\n    }\n}\n"
  dependsOn:
  - daily/graph/NearestSourceLabels.hpp
  isVerificationFile: false
  path: tests/nearest_source_labels.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/nearest_source_labels.cpp
layout: document
redirect_from:
- /library/tests/nearest_source_labels.cpp
- /library/tests/nearest_source_labels.cpp.html
title: tests/nearest_source_labels.cpp
---
