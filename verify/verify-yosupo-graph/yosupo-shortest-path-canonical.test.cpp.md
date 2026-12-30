---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/CanonicalShortestRoutes.hpp
    title: "\u56FA\u5B9A\u7D42\u70B9\u6700\u77ED\u8DEF\uFF08\u8DDD\u96E2\u30FB\u8FBA\
      \u6570\u30FB\u9802\u70B9\u5217\u30FB\u8FBA ID \u5217\u306E\u8F9E\u66F8\u9806\
      \uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/shortest_path
    links:
    - https://judge.yosupo.jp/problem/shortest_path
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/shortest_path\"\n#line 2 \"\
    daily/graph/CanonicalShortestRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CanonicalShortestRoutes.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CanonicalRouteArc { int from,to; std::uint64_t weight; };\nstruct\
    \ CanonicalRouteMetric { std::uint64_t weight; int hops; };\nstruct CanonicalRoute\
    \ { CanonicalRouteMetric metric; std::vector<int> vertices; std::vector<std::size_t>\
    \ edges; };\n\nclass CanonicalShortestRoutes {\n    using Size=std::size_t;\n\
    \    using W=std::uint64_t;\n    using Pair=std::pair<W,int>;\n    static constexpr\
    \ Size nil=std::numeric_limits<Size>::max();\n    int target_;\n    std::vector<std::optional<Pair>>\
    \ dist_;\n    std::vector<Size> next_edge_;\n    std::vector<int> next_;\n   \
    \ void check(int v) const {\n        if (v<0 || static_cast<Size>(v)>=dist_.size())\
    \ throw std::out_of_range(\"route vertex\");\n    }\n\npublic:\n    CanonicalShortestRoutes(int\
    \ n,std::span<const CanonicalRouteArc> edges,int target):target_(target) {\n \
    \       if (n<0) throw std::invalid_argument(\"negative route size\");\n     \
    \   dist_.resize(n); next_edge_.assign(n,nil); next_.assign(n,-1);\n        check(target);\n\
    \        std::vector<std::vector<Size>> rev(n);\n        for (Size i=0;i<edges.size();++i)\
    \ {\n            check(edges[i].from); check(edges[i].to); rev[edges[i].to].push_back(i);\n\
    \        }\n        using Item=std::tuple<W,int,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        dist_[target]=Pair{0,0}; queue.emplace(0,0,target);\n      \
    \  while (!queue.empty()) {\n            const auto [d,k,v]=queue.top(); queue.pop();\n\
    \            if (*dist_[v]!=Pair{d,k}) continue;\n            for (Size i:rev[v])\
    \ {\n                const auto [u,w,c]=edges[i]; (void)w;\n                if\
    \ (c>std::numeric_limits<W>::max()-d) continue;\n                const Pair p{d+c,k+1};\n\
    \                if (!dist_[u] || p<*dist_[u]) { dist_[u]=p; queue.emplace(p.first,p.second,u);\
    \ }\n            }\n        }\n        for (Size i=0;i<edges.size();++i) {\n \
    \           const auto [u,v,w]=edges[i];\n            if (!dist_[u] || !dist_[v])\
    \ continue;\n            const auto [a,h]=*dist_[u]; const auto [b,k]=*dist_[v];\n\
    \            if (h!=k+1 || a<b || a-b!=w) continue;\n            if (next_[u]<0\
    \ || std::pair{v,i}<std::pair{next_[u],next_edge_[u]}) {\n                next_[u]=v;\
    \ next_edge_[u]=i;\n            }\n        }\n    }\n    std::optional<CanonicalRouteMetric>\
    \ metric(int source) const {\n        check(source);\n        if (!dist_[source])\
    \ return std::nullopt;\n        return CanonicalRouteMetric{dist_[source]->first,dist_[source]->second};\n\
    \    }\n    std::optional<CanonicalRoute> route(int source) const {\n        const\
    \ auto d=metric(source);\n        if (!d) return std::nullopt;\n        CanonicalRoute\
    \ result{*d,{source},{}};\n        while (source!=target_) {\n            result.edges.push_back(next_edge_[source]);\n\
    \            source=next_[source]; result.vertices.push_back(source);\n      \
    \  }\n        return result;\n    }\n};\n}  // namespace eez::daily\n#line 3 \"\
    verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp\"\n#include\
    \ <iostream>\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,m,s,t;\n    if (!(std::cin>>n>>m>>s>>t)) return 0;\n    std::vector<eez::daily::CanonicalRouteArc>\
    \ e(m);\n    for (auto& x:e) std::cin>>x.from>>x.to>>x.weight;\n    const eez::daily::CanonicalShortestRoutes\
    \ index(n,e,t);\n    const auto a=index.route(s);\n    if (!a) { std::cout<<-1<<'\\\
    n';return 0; }\n    std::cout<<a->metric.weight<<' '<<a->metric.hops<<'\\n';\n\
    \    for (auto i:a->edges) std::cout<<e[i].from<<' '<<e[i].to<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/shortest_path\"\n#include\
    \ \"../../daily/graph/CanonicalShortestRoutes.hpp\"\n#include <iostream>\nint\
    \ main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,m,s,t;\n    if (!(std::cin>>n>>m>>s>>t)) return 0;\n    std::vector<eez::daily::CanonicalRouteArc>\
    \ e(m);\n    for (auto& x:e) std::cin>>x.from>>x.to>>x.weight;\n    const eez::daily::CanonicalShortestRoutes\
    \ index(n,e,t);\n    const auto a=index.route(s);\n    if (!a) { std::cout<<-1<<'\\\
    n';return 0; }\n    std::cout<<a->metric.weight<<' '<<a->metric.hops<<'\\n';\n\
    \    for (auto i:a->edges) std::cout<<e[i].from<<' '<<e[i].to<<'\\n';\n}\n"
  dependsOn:
  - daily/graph/CanonicalShortestRoutes.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-shortest-path-canonical.test.cpp
---
