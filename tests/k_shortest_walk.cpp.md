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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/KShortestWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KShortestWalk.hpp.html\n\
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
    \ const && = delete;\n};\n\n} // namespace eez::daily\n#line 2 \"tests/k_shortest_walk.cpp\"\
    \n\n#include <cassert>\n#line 5 \"tests/k_shortest_walk.cpp\"\n#include <random>\n\
    #include <set>\n\nusing eez::daily::KShortestWalk;\nusing E=KShortestWalk::Edge;\n\
    using C=KShortestWalk::Cost;\nstatic constexpr C max=std::numeric_limits<C>::max();\n\
    \nstatic std::vector<C> oracle(int n,const std::vector<E>& edges,int s,int t,int\
    \ k) {\n    std::vector<std::vector<E>> g(n);\n    for(auto e:edges) g[e.from].push_back(e);\n\
    \    std::vector<int> pops(n);\n    std::vector<C> result;\n    using Item=std::pair<C,int>;\n\
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n    q.emplace(0,s);\n\
    \    while(!q.empty() && int(result.size())<k) {\n        auto [cost,v]=q.top();\
    \ q.pop();\n        if(pops[v]++>=k) continue;\n        if(v==t) result.push_back(cost);\n\
    \        for(auto e:g[v]) if(cost<=max-e.weight) q.emplace(cost+e.weight,e.to);\n\
    \    }\n    return result;\n}\nstatic void check(const KShortestWalk& index,int\
    \ n,const std::vector<E>& edges,int s,int t,int k) {\n    auto wanted=oracle(n,edges,s,t,k);\n\
    \    auto enumerator=index.enumerate(s);\n    std::set<std::vector<int>> different;\n\
    \    std::vector<std::size_t> handles;\n    for(C expected:wanted) {\n       \
    \ auto walk=enumerator.next();\n        assert(walk && walk->cost==expected);\n\
    \        handles.push_back(walk->handle);\n    }\n    if(int(wanted.size())<k)\
    \ assert(!enumerator.next() && !enumerator.next());\n    for(std::size_t j=handles.size();j--\
    \ > 0;) {\n        auto path=enumerator.edge_ids(handles[j]);\n        assert(different.insert(path).second);\n\
    \        int v=s;\n        C cost=0;\n        for(int i:path) {\n            assert(0<=i\
    \ && i<int(edges.size()));\n            auto e=edges[i];\n            assert(v==e.from\
    \ && cost<=max-e.weight);\n            v=e.to;\n            cost+=e.weight;\n\
    \        }\n        assert(cost==wanted[j] && v==t);\n    }\n}\n\nint main() {\n\
    \    for(std::vector<E> edge: {\n        std::vector<E>{{0,1,max},{0,1,max},{0,2,max},{2,1,1},{1,1,0},{1,2,1},{2,2,0}},\n\
    \        std::vector<E>{{0,1,0},{1,0,0},{1,2,0},{2,1,0},{2,2,0},{2,2,1},{0,0,1}},\n\
    \        std::vector<E>{{0,2,max},{2,1,1}},std::vector<E>{{1,0,1},{1,0,1},{0,2,0}},std::vector<E>{}\n\
    \    }) {\n        for(int t=0;t<3;++t) {\n            KShortestWalk index(3,edge,t);\n\
    \            for(int s=0;s<3;++s) check(index,3,edge,s,t,120);\n        }\n  \
    \  }\n    std::mt19937 rng(6132026);\n    for(int test=0;test<4200;++test) {\n\
    \        int n=1+rng()%10,m=rng()%55,t=rng()%n;\n        std::vector<E> edge;\n\
    \        for(int i=0;i<m;++i) {\n            int u=rng()%n,v=rng()%n;\n      \
    \      if(test%5==0 && u>=v) continue;\n            C w=i%9==0&&test%3==0 ? max-rng()%25\
    \ : C(rng()%13);\n            edge.push_back({u,v,w});\n        }\n        KShortestWalk\
    \ index(n,edge,t);\n        for(int i=0;i<3;++i) check(index,n,edge,rng()%n,t,46);\n\
    \    }\n    {\n        std::vector<E> dense;\n        for(int u=0;u<90;++u) for(int\
    \ v=u+1;v<90;++v)\n            dense.push_back({u,v,C((u*v+v)%13)});\n       \
    \ KShortestWalk index(90,dense,89);\n        check(index,90,dense,0,89,350);\n\
    \        check(index,90,dense,73,89,350);\n    }\n    const int n=200000;\n  \
    \  std::vector<E> path;\n    for(int v=0;v+1<n;++v) path.push_back({v,v+1,0});\n\
    \    KShortestWalk deep(n,path,n-1);\n    auto a=deep.enumerate(0),b=deep.enumerate(n-1);\n\
    \    const auto first=a.next(),empty=b.next();\n    assert(first && first->cost==0\
    \ && empty && empty->cost==0);\n    assert(a.edge_ids(first->handle).size()==size_t(n-1));\n\
    \    assert(b.edge_ids(empty->handle).empty());\n    assert(!a.next() && !b.next());\n\
    \    bool rejected=false;\n    try { a.edge_ids(120); } catch(const std::out_of_range&)\
    \ {rejected=true;}\n    assert(rejected);\n}\n"
  code: "#include \"../daily/graph/KShortestWalk.hpp\"\n\n#include <cassert>\n#include\
    \ <functional>\n#include <random>\n#include <set>\n\nusing eez::daily::KShortestWalk;\n\
    using E=KShortestWalk::Edge;\nusing C=KShortestWalk::Cost;\nstatic constexpr C\
    \ max=std::numeric_limits<C>::max();\n\nstatic std::vector<C> oracle(int n,const\
    \ std::vector<E>& edges,int s,int t,int k) {\n    std::vector<std::vector<E>>\
    \ g(n);\n    for(auto e:edges) g[e.from].push_back(e);\n    std::vector<int> pops(n);\n\
    \    std::vector<C> result;\n    using Item=std::pair<C,int>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    q.emplace(0,s);\n    while(!q.empty() && int(result.size())<k) {\n \
    \       auto [cost,v]=q.top(); q.pop();\n        if(pops[v]++>=k) continue;\n\
    \        if(v==t) result.push_back(cost);\n        for(auto e:g[v]) if(cost<=max-e.weight)\
    \ q.emplace(cost+e.weight,e.to);\n    }\n    return result;\n}\nstatic void check(const\
    \ KShortestWalk& index,int n,const std::vector<E>& edges,int s,int t,int k) {\n\
    \    auto wanted=oracle(n,edges,s,t,k);\n    auto enumerator=index.enumerate(s);\n\
    \    std::set<std::vector<int>> different;\n    std::vector<std::size_t> handles;\n\
    \    for(C expected:wanted) {\n        auto walk=enumerator.next();\n        assert(walk\
    \ && walk->cost==expected);\n        handles.push_back(walk->handle);\n    }\n\
    \    if(int(wanted.size())<k) assert(!enumerator.next() && !enumerator.next());\n\
    \    for(std::size_t j=handles.size();j-- > 0;) {\n        auto path=enumerator.edge_ids(handles[j]);\n\
    \        assert(different.insert(path).second);\n        int v=s;\n        C cost=0;\n\
    \        for(int i:path) {\n            assert(0<=i && i<int(edges.size()));\n\
    \            auto e=edges[i];\n            assert(v==e.from && cost<=max-e.weight);\n\
    \            v=e.to;\n            cost+=e.weight;\n        }\n        assert(cost==wanted[j]\
    \ && v==t);\n    }\n}\n\nint main() {\n    for(std::vector<E> edge: {\n      \
    \  std::vector<E>{{0,1,max},{0,1,max},{0,2,max},{2,1,1},{1,1,0},{1,2,1},{2,2,0}},\n\
    \        std::vector<E>{{0,1,0},{1,0,0},{1,2,0},{2,1,0},{2,2,0},{2,2,1},{0,0,1}},\n\
    \        std::vector<E>{{0,2,max},{2,1,1}},std::vector<E>{{1,0,1},{1,0,1},{0,2,0}},std::vector<E>{}\n\
    \    }) {\n        for(int t=0;t<3;++t) {\n            KShortestWalk index(3,edge,t);\n\
    \            for(int s=0;s<3;++s) check(index,3,edge,s,t,120);\n        }\n  \
    \  }\n    std::mt19937 rng(6132026);\n    for(int test=0;test<4200;++test) {\n\
    \        int n=1+rng()%10,m=rng()%55,t=rng()%n;\n        std::vector<E> edge;\n\
    \        for(int i=0;i<m;++i) {\n            int u=rng()%n,v=rng()%n;\n      \
    \      if(test%5==0 && u>=v) continue;\n            C w=i%9==0&&test%3==0 ? max-rng()%25\
    \ : C(rng()%13);\n            edge.push_back({u,v,w});\n        }\n        KShortestWalk\
    \ index(n,edge,t);\n        for(int i=0;i<3;++i) check(index,n,edge,rng()%n,t,46);\n\
    \    }\n    {\n        std::vector<E> dense;\n        for(int u=0;u<90;++u) for(int\
    \ v=u+1;v<90;++v)\n            dense.push_back({u,v,C((u*v+v)%13)});\n       \
    \ KShortestWalk index(90,dense,89);\n        check(index,90,dense,0,89,350);\n\
    \        check(index,90,dense,73,89,350);\n    }\n    const int n=200000;\n  \
    \  std::vector<E> path;\n    for(int v=0;v+1<n;++v) path.push_back({v,v+1,0});\n\
    \    KShortestWalk deep(n,path,n-1);\n    auto a=deep.enumerate(0),b=deep.enumerate(n-1);\n\
    \    const auto first=a.next(),empty=b.next();\n    assert(first && first->cost==0\
    \ && empty && empty->cost==0);\n    assert(a.edge_ids(first->handle).size()==size_t(n-1));\n\
    \    assert(b.edge_ids(empty->handle).empty());\n    assert(!a.next() && !b.next());\n\
    \    bool rejected=false;\n    try { a.edge_ids(120); } catch(const std::out_of_range&)\
    \ {rejected=true;}\n    assert(rejected);\n}\n"
  dependsOn:
  - daily/graph/KShortestWalk.hpp
  isVerificationFile: false
  path: tests/k_shortest_walk.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/k_shortest_walk.cpp
layout: document
redirect_from:
- /library/tests/k_shortest_walk.cpp
- /library/tests/k_shortest_walk.cpp.html
title: tests/k_shortest_walk.cpp
---
