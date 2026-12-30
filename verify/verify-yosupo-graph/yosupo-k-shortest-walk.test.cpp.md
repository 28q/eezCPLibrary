---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/KShortestWalk.hpp
    title: "\u59CB\u70B9\u304B\u3089\u7D42\u70B9\u3078\u306E\u77ED\u3044\u30A6\u30A9\
      \u30FC\u30AF K \u672C\u306E\u5217\u6319\uFF08\u518D\u8A2A\u53EF\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/k_shortest_walk
    links:
    - https://judge.yosupo.jp/problem/k_shortest_walk
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/k_shortest_walk\"\n#line 2\
    \ \"daily/graph/KShortestWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KShortestWalk.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Eppstein\
    \ sidetracks, with lazy sorted enumeration for any source.\nclass KShortestWalk\
    \ {\npublic:\n    using Cost=std::uint64_t;\n    struct Edge { int from,to; Cost\
    \ weight; };\n    struct Walk { Cost cost; std::size_t handle; };\n\nprivate:\n\
    \    struct Node { Cost extra; int edge,left,right,rank; };\n    std::vector<Edge>\
    \ edges;\n    int target;\n    std::vector<Cost> dist;\n    std::vector<bool>\
    \ reached;\n    std::vector<int> successor,root;\n    std::vector<Node> arena{{0,-1,0,0,0}};\n\
    \n    static bool fits(Cost a,Cost b) {\n        return a<=std::numeric_limits<Cost>::max()-b;\n\
    \    }\n    int new_node(Node h) {\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sidetrack heap exceeds int index\");\n\
    \        const int i=int(arena.size());\n        arena.push_back(h);\n       \
    \ return i;\n    }\n    int meld(int a,int b,bool persistent) {\n        if (!a\
    \ || !b) return a?a:b;\n        if (std::pair{arena[b].extra,arena[b].edge}<std::pair{arena[a].extra,arena[a].edge})\n\
    \            std::swap(a,b);\n        Node h=arena[a]; // recursive meld may grow\
    \ the arena\n        h.right=meld(h.right,b,persistent);\n        if (arena[h.left].rank<arena[h.right].rank)\
    \ std::swap(h.left,h.right);\n        h.rank=arena[h.right].rank+1;\n        if\
    \ (persistent) return new_node(h);\n        arena[a]=h;\n        return a;\n \
    \   }\n\npublic:\n    KShortestWalk(int n,std::vector<Edge> input,int t)\n   \
    \     : edges(std::move(input)),target(t) {\n        if (t<0 || t>=n) throw std::invalid_argument(\"\
    invalid walk target\");\n        if (edges.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many walk edges\");\n        dist.resize(n);\n\
    \        reached.resize(n);\n        successor.assign(n,-1);\n        root.resize(n);\n\
    \        std::vector<int> order;\n        {\n            std::vector<std::vector<int>>\
    \ incoming(n);\n            for(int i=0;i<int(edges.size());++i) {\n         \
    \       auto [u,v,w]=edges[i];\n                if(u<0 || u>=n || v<0 || v>=n)\n\
    \                    throw std::out_of_range(\"invalid edge endpoint\");\n   \
    \             incoming[v].push_back(i);\n            }\n            using Item=std::pair<Cost,int>;\n\
    \            std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n\
    \            q.emplace(0,t);\n            reached[t]=true;\n            while(!q.empty())\
    \ {\n                auto [d,v]=q.top(); q.pop();\n                if(d!=dist[v])\
    \ continue;\n                order.push_back(v);\n                for(int id:incoming[v])\
    \ {\n                    auto [u,unused,w]=edges[id];\n                    if(!fits(d,w))\
    \ continue;\n                    const Cost nd=d+w;\n                    if(reached[u]\
    \ && nd>=dist[u]) continue;\n                    reached[u]=true;\n          \
    \          dist[u]=nd;\n                    successor[u]=id; // the head finalized\
    \ strictly before u\n                    q.emplace(nd,u);\n                }\n\
    \            }\n        }\n        arena.reserve(edges.size()+1);\n        for(int\
    \ id=0;id<int(edges.size());++id) {\n            auto [u,v,w]=edges[id];\n   \
    \         if(!reached[u] || !reached[v] || successor[u]==id || !fits(w,dist[v]))\n\
    \                continue;\n            int p=new_node({w+dist[v]-dist[u],id,0,0,1});\n\
    \            root[u]=meld(root[u],p,false);\n        }\n        for(int u:order)\
    \ if(successor[u]!=-1)\n            root[u]=meld(root[u],root[edges[successor[u]].to],true);\n\
    \    }\n\n    class Enumerator {\n        friend class KShortestWalk;\n      \
    \  const KShortestWalk* index;\n        int source;\n        bool started=false;\n\
    \        struct Path { std::size_t previous; int edge; };\n        std::vector<Path>\
    \ emitted;\n        // order breaks equal-cost ties without imposing a path-length\
    \ bound.\n        using Item=std::tuple<Cost,std::size_t,int,std::size_t>;\n \
    \       std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;\n\
    \        std::size_t order=0;\n\n        Enumerator(const KShortestWalk& graph,int\
    \ s) : index(&graph),source(s) {}\n        void offer(Cost base,int node,std::size_t\
    \ previous,Cost subtract=0) {\n            if(node && fits(base-subtract,index->arena[node].extra))\n\
    \                pending.emplace(base-subtract+index->arena[node].extra,\n   \
    \                             order++,node,previous);\n        }\n\n    public:\n\
    \        std::optional<Walk> next() {\n            if(!index->reached[source])\
    \ return std::nullopt;\n            if(!started) {\n                started=true;\n\
    \                emitted.push_back({0,-1});\n                Cost shortest=index->dist[source];\n\
    \                offer(shortest,index->root[source],0);\n                return\
    \ Walk{shortest,0};\n            }\n            if(pending.empty()) return std::nullopt;\n\
    \            auto [cost,unused,node,previous]=pending.top();\n            pending.pop();\n\
    \            auto h=index->arena[node];\n            const std::size_t handle=emitted.size();\n\
    \            emitted.push_back({previous,h.edge});\n            offer(cost,h.left,previous,h.extra);\n\
    \            offer(cost,h.right,previous,h.extra);\n            offer(cost,index->root[index->edges[h.edge].to],handle);\n\
    \            return Walk{cost,handle};\n        }\n\n        // A handle belongs\
    \ to this enumerator; witness storage is allocated\n        // only for this call,\
    \ not for every emitted walk.\n        std::vector<int> edge_ids(std::size_t handle)\
    \ const {\n            if(handle>=emitted.size()) throw std::out_of_range(\"invalid\
    \ walk handle\");\n            std::vector<int> detours,answer;\n            for(std::size_t\
    \ h=handle;h;h=emitted[h].previous)\n                detours.push_back(emitted[h].edge);\n\
    \            int u=source;\n            auto follow=[&](int v) {\n           \
    \     while(u!=v) {\n                    int id=index->successor[u];\n       \
    \             answer.push_back(id);\n                    u=index->edges[id].to;\n\
    \                }\n            };\n            for(auto i=detours.rbegin();i!=detours.rend();++i)\
    \ {\n                auto edge=index->edges[*i];\n                follow(edge.from);\n\
    \                answer.push_back(*i);\n                u=edge.to;\n         \
    \   }\n            follow(index->target);\n            return answer;\n      \
    \  }\n    };\n\n    Enumerator enumerate(int source) const & {\n        if(source<0\
    \ || source>=int(dist.size())) throw std::out_of_range(\"invalid walk source\"\
    );\n        return Enumerator(*this,source);\n    }\n    Enumerator enumerate(int)\
    \ const && = delete;\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp\"\
    \n\n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m,s,t,k;\n    if (!(std::cin>>n>>m>>s>>t>>k))\
    \ return 0;\n    std::vector<eez::daily::KShortestWalk::Edge> edges(m);\n    for(auto&\
    \ e:edges) std::cin>>e.from>>e.to>>e.weight;\n    eez::daily::KShortestWalk index(n,std::move(edges),t);\n\
    \    auto walks=index.enumerate(s);\n    for(int i=0;i<k;++i) {\n        auto\
    \ w=walks.next();\n        if(w) std::cout<<w->cost<<'\\n';\n        else std::cout<<\"\
    -1\\n\";\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/k_shortest_walk\"\n#include\
    \ \"../../daily/graph/KShortestWalk.hpp\"\n\n#include <iostream>\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int\
    \ n,m,s,t,k;\n    if (!(std::cin>>n>>m>>s>>t>>k)) return 0;\n    std::vector<eez::daily::KShortestWalk::Edge>\
    \ edges(m);\n    for(auto& e:edges) std::cin>>e.from>>e.to>>e.weight;\n    eez::daily::KShortestWalk\
    \ index(n,std::move(edges),t);\n    auto walks=index.enumerate(s);\n    for(int\
    \ i=0;i<k;++i) {\n        auto w=walks.next();\n        if(w) std::cout<<w->cost<<'\\\
    n';\n        else std::cout<<\"-1\\n\";\n    }\n}\n"
  dependsOn:
  - daily/graph/KShortestWalk.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-k-shortest-walk.test.cpp
---
