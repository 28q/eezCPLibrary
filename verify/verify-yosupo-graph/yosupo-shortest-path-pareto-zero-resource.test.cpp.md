---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/ParetoShortestPaths.hpp
    title: "\u8CC7\u6E90\u5236\u7D04\u4ED8\u304D\u7D4C\u8DEF\u306E\u30D1\u30EC\u30FC\
      \u30C8\u6700\u77ED\u8DEF"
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
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/shortest_path\"\n#line 2 \"\
    daily/graph/ParetoShortestPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ParetoShortestPaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ParetoPathEdge { int from,to; std::uint64_t\
    \ resource,cost; };\nstruct ParetoPathChoice { std::uint64_t resource,cost; std::size_t\
    \ handle; };\nstruct ParetoRoute {\n    std::uint64_t resource,cost;\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edges;\n};\n\nclass ParetoShortestPaths\
    \ {\n    using Id=std::size_t;\n    using W=std::uint64_t;\n    static constexpr\
    \ Id nil=std::numeric_limits<Id>::max();\n    struct Label { W resource,cost;\
    \ int vertex; Id prev,edge; };\n    std::vector<Label> labels_;\n    std::vector<std::map<W,Id>>\
    \ front_;\n    void check(int v) const {\n        if (v<0 || static_cast<Id>(v)>=front_.size())\
    \ throw std::out_of_range(\"Pareto path vertex\");\n    }\n    ParetoPathChoice\
    \ choice(Id id) const { return {labels_[id].resource,labels_[id].cost,id}; }\n\
    \npublic:\n    ParetoShortestPaths(int n,std::span<const ParetoPathEdge> edges,int\
    \ source,W resource_limit) {\n        if (n<0) throw std::invalid_argument(\"\
    negative Pareto path size\");\n        front_.resize(n); check(source);\n    \
    \    std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            check(edges[i].from); check(edges[i].to); adj[edges[i].from].push_back(i);\n\
    \        }\n        using Item=std::tuple<W,W,Id>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        auto offer=[&](int v,W a,W b,Id parent,Id e) {\n           \
    \ auto& f=front_[v];\n            auto where=f.lower_bound(a);\n            if\
    \ (where!=f.begin() && labels_[std::prev(where)->second].cost<=b) return;\n  \
    \          if (where!=f.end() && where->first==a && labels_[where->second].cost<=b)\
    \ return;\n            while (where!=f.end() && labels_[where->second].cost>=b)\
    \ where=f.erase(where);\n            const Id id=labels_.size();\n           \
    \ labels_.push_back({a,b,v,parent,e}); f.emplace_hint(where,a,id); queue.emplace(b,a,id);\n\
    \        };\n        offer(source,0,0,nil,nil);\n        while (!queue.empty())\
    \ {\n            auto [b,a,id]=queue.top(); queue.pop();\n            const int\
    \ u=labels_[id].vertex;\n            const auto current=front_[u].find(a);\n \
    \           if (current==front_[u].end() || current->second!=id) continue;\n \
    \           for (Id e:adj[u]) {\n                const auto& x=edges[e];\n   \
    \             if (x.resource<=resource_limit-a && x.cost<=std::numeric_limits<W>::max()-b)\n\
    \                    offer(x.to,a+x.resource,b+x.cost,id,e);\n            }\n\
    \        }\n    }\n    std::vector<ParetoPathChoice> frontier(int vertex) const\
    \ {\n        check(vertex);\n        std::vector<ParetoPathChoice> result;\n \
    \       for (auto [a,id]:front_[vertex]) { (void)a; result.push_back(choice(id));\
    \ }\n        return result;\n    }\n    std::optional<ParetoPathChoice> best_with_budget(int\
    \ vertex,W budget) const {\n        check(vertex);\n        auto it=front_[vertex].upper_bound(budget);\n\
    \        if (it==front_[vertex].begin()) return std::nullopt;\n        return\
    \ choice(std::prev(it)->second);\n    }\n    ParetoRoute route(Id handle) const\
    \ {\n        const auto& last=labels_.at(handle);\n        ParetoRoute result{last.resource,last.cost,{},{}};\n\
    \        for (Id i=handle;i!=nil;i=labels_[i].prev) {\n            result.vertices.push_back(labels_[i].vertex);\n\
    \            if (labels_[i].edge!=nil) result.edges.push_back(labels_[i].edge);\n\
    \        }\n        std::reverse(result.vertices.begin(),result.vertices.end());\n\
    \        std::reverse(result.edges.begin(),result.edges.end());\n        return\
    \ result;\n    }\n};\n}  // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m,s,t;\n    if (!(std::cin>>n>>m>>s>>t))\
    \ return 0;\n    std::vector<eez::daily::ParetoPathEdge> e(m);\n    for (auto&\
    \ a:e) { std::cin>>a.from>>a.to>>a.cost; a.resource=0; }\n    const eez::daily::ParetoShortestPaths\
    \ index(n,e,s,0);\n    const auto best=index.best_with_budget(t,0);\n    if (!best)\
    \ { std::cout<<-1<<'\\n'; return 0; }\n    const auto path=index.route(best->handle);\n\
    \    std::cout<<path.cost<<' '<<path.edges.size()<<'\\n';\n    for (auto id:path.edges)\
    \ std::cout<<e[id].from<<' '<<e[id].to<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/shortest_path\"\n#include\
    \ \"../../daily/graph/ParetoShortestPaths.hpp\"\n#include <iostream>\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int\
    \ n,m,s,t;\n    if (!(std::cin>>n>>m>>s>>t)) return 0;\n    std::vector<eez::daily::ParetoPathEdge>\
    \ e(m);\n    for (auto& a:e) { std::cin>>a.from>>a.to>>a.cost; a.resource=0; }\n\
    \    const eez::daily::ParetoShortestPaths index(n,e,s,0);\n    const auto best=index.best_with_budget(t,0);\n\
    \    if (!best) { std::cout<<-1<<'\\n'; return 0; }\n    const auto path=index.route(best->handle);\n\
    \    std::cout<<path.cost<<' '<<path.edges.size()<<'\\n';\n    for (auto id:path.edges)\
    \ std::cout<<e[id].from<<' '<<e[id].to<<'\\n';\n}\n"
  dependsOn:
  - daily/graph/ParetoShortestPaths.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp
---
