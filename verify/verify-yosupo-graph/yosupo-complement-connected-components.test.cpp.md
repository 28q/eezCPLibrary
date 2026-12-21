---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/ComplementGraph.hpp
    title: "\u88DC\u30B0\u30E9\u30D5\u306E BFS\u30FB\u9023\u7D50\u6210\u5206"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/connected_components_of_complement_graph
    links:
    - https://judge.yosupo.jp/problem/connected_components_of_complement_graph
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/connected_components_of_complement_graph\"\
    \n#line 2 \"daily/graph/ComplementGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ComplementGraph.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// The input\
    \ describes the original graph, not its potentially dense complement.\nclass ComplementGraph\
    \ {\n    std::vector<std::vector<int>> adj_;\n    void check(int v) const {\n\
    \        if (v < 0 || std::size_t(v) >= adj_.size()) throw std::out_of_range(\"\
    complement graph vertex\");\n    }\n\n    std::vector<int> remaining() const {\n\
    \        std::vector<int> rest(adj_.size());\n        std::iota(rest.begin(),\
    \ rest.end(), 0);\n        return rest;\n    }\n\n    template<class Discover>\n\
    \    void scan(std::vector<int>& queue, std::vector<int>& rest,\n            \
    \  std::vector<int>& stamp, Discover discover) const {\n        for (std::size_t\
    \ j = 0; j < queue.size(); ++j) {\n            int u = queue[j];\n           \
    \ for (int v : adj_[u]) stamp[v] = u;\n            for (std::size_t i = 0; i <\
    \ rest.size();) {\n                int v = rest[i];\n                if (stamp[v]\
    \ == u) { ++i; continue; }\n                rest[i] = rest.back(); rest.pop_back();\n\
    \                discover(u,v);\n                queue.push_back(v);\n       \
    \     }\n        }\n    }\n\npublic:\n    struct Components {\n        std::vector<int>\
    \ component;\n        std::vector<std::vector<int>> groups;\n    };\n    struct\
    \ BFS {\n        std::vector<int> distance, parent;\n    };\n\n    ComplementGraph(int\
    \ n, std::span<const std::pair<int,int>> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n        for (auto [u,v] : edges)\
    \ {\n            check(u); check(v);\n            if (u != v) { adj_[u].push_back(v);\
    \ adj_[v].push_back(u); }\n        }\n    }\n\n    Components components() const\
    \ {\n        auto rest = remaining();\n        std::vector<int> stamp(adj_.size(),-1),\
    \ component(adj_.size());\n        Components c{std::move(component), {}};\n \
    \       while (!rest.empty()) {\n            int root = rest.back(); rest.pop_back();\n\
    \            int id = int(c.groups.size());\n            c.component[root] = id;\n\
    \            c.groups.push_back({root});\n            scan(c.groups.back(), rest,\
    \ stamp, [&](int, int v) { c.component[v] = id; });\n        }\n        return\
    \ c;\n    }\n\n    BFS bfs(int s) const {\n        check(s);\n        auto rest\
    \ = remaining();\n        rest[s] = rest.back(); rest.pop_back();\n        std::vector<int>\
    \ stamp(adj_.size(),-1), queue{s};\n        BFS b{std::vector<int>(adj_.size(),-1),\
    \ std::vector<int>(adj_.size(),-1)};\n        b.distance[s] = 0;\n        scan(queue,\
    \ rest, stamp, [&](int u, int v) {\n            b.distance[v] = b.distance[u]\
    \ + 1;\n            b.parent[v] = u;\n        });\n        return b;\n    }\n\
    };\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<std::pair<int,int>> edges(m);\n    for (auto& [u,v]:edges) std::cin>>u>>v;\n\
    \    auto c=eez::daily::ComplementGraph(n,edges).components();\n    std::cout<<c.groups.size()<<'\\\
    n';\n    for (const auto& group:c.groups) {\n        std::cout<<group.size();\n\
    \        for (int v:group) std::cout<<' '<<v;\n        std::cout<<'\\n';\n   \
    \ }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/connected_components_of_complement_graph\"\
    \n#include \"../../daily/graph/ComplementGraph.hpp\"\n#include <iostream>\n\n\
    int main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n    std::vector<std::pair<int,int>>\
    \ edges(m);\n    for (auto& [u,v]:edges) std::cin>>u>>v;\n    auto c=eez::daily::ComplementGraph(n,edges).components();\n\
    \    std::cout<<c.groups.size()<<'\\n';\n    for (const auto& group:c.groups)\
    \ {\n        std::cout<<group.size();\n        for (int v:group) std::cout<<'\
    \ '<<v;\n        std::cout<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/graph/ComplementGraph.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-complement-connected-components.test.cpp
---
