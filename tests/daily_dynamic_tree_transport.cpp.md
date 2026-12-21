---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/DynamicTreeTransport.hpp
    title: "\u4F9B\u7D66\u91CF\u3092\u66F4\u65B0\u3067\u304D\u308B\u6728\u306E\u6700\
      \u5C0F\u8F38\u9001\u8CBB (DynamicTreeTransport)"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/DynamicTreeTransport.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeTransport.hpp.html\n\
    #line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass HeavyLightDecomposition {\npublic:\n    struct Segment { int l,r; bool\
    \ reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
    \    void check(int v) const {\n        if(v<0 || v>=size()) throw std::out_of_range(\"\
    tree vertex\");\n    }\n\npublic:\n    HeavyLightDecomposition(int n,std::span<const\
    \ std::pair<int,int>> edges,int root=0) {\n        if(n<0 || edges.size()!=(n==0?0:std::size_t(n-1))\
    \ ||\n           root<0 || (n ? root>=n : root!=0))\n            throw std::invalid_argument(\"\
    invalid tree size or root\");\n        if(!n) return;\n        std::vector<std::vector<int>>\
    \ graph(n);\n        for(auto [u,v]:edges) {\n            if(u<0 || u>=n || v<0\
    \ || v>=n || u==v)\n                throw std::invalid_argument(\"invalid tree\
    \ edge\");\n            graph[u].push_back(v); graph[v].push_back(u);\n      \
    \  }\n        par.assign(n,-2);\n        dep.resize(n);\n        par[root]=-1;\n\
    \        std::vector<int> order{root};\n        for(std::size_t i=0;i<order.size();++i)\
    \ {\n            int u=order[i];\n            for(int v:graph[u]) if(v!=par[u])\
    \ {\n                if(par[v]!=-2) throw std::invalid_argument(\"tree has a cycle\"\
    );\n                par[v]=u;\n                dep[v]=dep[u]+1;\n            \
    \    order.push_back(v);\n            }\n        }\n        if(int(order.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n        sub.assign(n,1);\n\
    \        std::vector<int> heavy(n,-1);\n        for(int i=n;i-- > 0;) {\n    \
    \        int u=order[i],p=par[u];\n            if(p==-1) continue;\n         \
    \   sub[p]+=sub[u];\n            if(heavy[p]==-1 || sub[heavy[p]]<sub[u]) heavy[p]=u;\n\
    \        }\n        head.resize(n); pos.resize(n);\n        vertex.reserve(n);\n\
    \        std::vector<int> pending{root};\n        while(!pending.empty()) {\n\
    \            int h=pending.back();\n            pending.pop_back();\n        \
    \    for(int u=h;u!=-1;u=heavy[u]) {\n                head[u]=h;\n           \
    \     pos[u]=int(vertex.size());\n                vertex.push_back(u);\n     \
    \           // LIFO: deeper light subtrees must precede higher siblings.\n   \
    \             for(int v:graph[u]) if(par[v]==u && v!=heavy[u]) pending.push_back(v);\n\
    \            }\n        }\n    }\n\n    int size() const { return int(vertex.size());\
    \ }\n    int position(int v) const { check(v); return pos[v]; }\n    int vertex_at(int\
    \ i) const { return vertex.at(i); }\n    int parent(int v) const { check(v); return\
    \ par[v]; }\n    int depth(int v) const { check(v); return dep[v]; }\n\n    int\
    \ lca(int u,int v) const {\n        check(u); check(v);\n        while(head[u]!=head[v])\
    \ {\n            if(dep[head[u]]<dep[head[v]]) std::swap(u,v);\n            u=par[head[u]];\n\
    \        }\n        return dep[u]<dep[v]?u:v;\n    }\n    // k = 0 gives v; -1\
    \ if the requested ancestor doesn't exist.\n    int ancestor(int v,int k) const\
    \ {\n        check(v);\n        if(k<0) throw std::out_of_range(\"negative ancestor\
    \ level\");\n        if(k>dep[v]) return -1;\n        while(k>dep[v]-dep[head[v]])\
    \ {\n            k-=dep[v]-dep[head[v]]+1;\n            v=par[head[v]];\n    \
    \    }\n        return vertex[pos[v]-k];\n    }\n    // k = 0 gives u, -1 when\
    \ beyond v along the directed path u -> v.\n    int kth_on_path(int u,int v,int\
    \ k) const {\n        if(k<0) throw std::out_of_range(\"negative path index\"\
    );\n        const int a=lca(u,v),left=dep[u]-dep[a],right=dep[v]-dep[a];\n   \
    \     if(k>left+right) return -1;\n        return k<=left ? ancestor(u,k) : ancestor(v,left+right-k);\n\
    \    }\n    std::pair<int,int> subtree(int v) const {\n        check(v);\n   \
    \     return {pos[v],pos[v]+sub[v]};\n    }\n\n    // Emit disjoint pieces in\
    \ u -> v order. If edges=true, each position\n    // refers to the edge joining\
    \ a vertex to its canonical parent.\n    template<class Emit>\n    void for_each_path(int\
    \ u,int v,Emit emit,bool edges=false) const {\n        check(u); check(v);\n \
    \       std::array<Segment,std::numeric_limits<unsigned>::digits> tail;\n    \
    \    std::size_t count=0;\n        while(head[u]!=head[v]) {\n            if(dep[head[u]]>=dep[head[v]])\
    \ {\n                emit(Segment{pos[head[u]],pos[u]+1,true});\n            \
    \    u=par[head[u]];\n            } else {\n                tail[count++]={pos[head[v]],pos[v]+1,false};\n\
    \                v=par[head[v]];\n            }\n        }\n        if(pos[u]<=pos[v])\
    \ {\n            int l=pos[u]+int(edges);\n            if(l<=pos[v]) emit(Segment{l,pos[v]+1,false});\n\
    \        } else {\n            int l=pos[v]+int(edges);\n            if(l<=pos[u])\
    \ emit(Segment{l,pos[u]+1,true});\n        }\n        while(count) emit(tail[--count]);\n\
    \    }\n\n    // Emit at most two disjoint half-open intervals in canonical positions.\n\
    \    template<class Emit>\n    void for_each_rerooted_subtree(int v,int root,Emit\
    \ emit) const {\n        check(v); check(root);\n        auto [l,r]=subtree(v);\n\
    \        if(v==root) emit(0,size());\n        else if(pos[root]<l || pos[root]>=r)\
    \ emit(l,r);\n        else {\n            auto [a,b]=subtree(ancestor(root,dep[root]-dep[v]-1));\n\
    \            if(a>0) emit(0,a);\n            if(b<size()) emit(b,size());\n  \
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/tree/TreeDiameter.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n#include\
    \ <algorithm>\n#include <cstdint>\n#line 10 \"daily/tree/TreeDiameter.hpp\"\n\n\
    namespace eez::daily {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length\
    \ = 1; };\nstruct TreeDiameter {\n    std::int64_t length = 0, radius = 0;\n \
    \   std::vector<int> path, centers;\n    std::vector<std::int64_t> eccentricity;\n\
    };\n\n// Nonnegative lengths. A zero-edge path is allowed; centers are vertices.\n\
    inline TreeDiameter tree_diameter(int n, std::span<const TreeLengthEdge> edges)\
    \ {\n    if (n < 0 || edges.size() != (n ? std::size_t(n - 1) : 0))\n        throw\
    \ std::invalid_argument(\"expected a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 12 \"daily/tree/DynamicTreeTransport.hpp\"\
    \n\nnamespace eez::daily {\n\n// Positive balances are outbound supply. Each edge\
    \ carries the unique net flow.\nclass DynamicTreeTransport {\n    using I = long\
    \ long;\n    using U = unsigned long long;\n    struct Block {\n        I lazy\
    \ = 0, value = 0;\n        std::vector<I> sorted, mass, moment;\n    };\n    HeavyLightDecomposition\
    \ tree;\n    std::vector<I> balance, flow, length;\n    std::vector<int> edge_position;\n\
    \    std::vector<bool> edge_up;\n    std::vector<Block> blocks;\n    std::size_t\
    \ stride;\n    I score = 0;\n    U bound = 0, used = 0;\n\n    static U magnitude(I\
    \ a) { return a >= 0 ? static_cast<U>(a) : U{0}-static_cast<U>(a); }\n    static\
    \ int checked_size(std::size_t n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"dynamic tree transport size\");\n     \
    \   return static_cast<int>(n);\n    }\n    static std::vector<std::pair<int,int>>\
    \ endpoints(std::span<const TreeLengthEdge> edges) {\n        std::vector<std::pair<int,int>>\
    \ ans;\n        ans.reserve(edges.size());\n        for (auto [u,v,w] : edges)\
    \ ans.emplace_back(u,v);\n        return ans;\n    }\n    I evaluate(const Block&\
    \ b) const {\n        const auto i = std::lower_bound(b.sorted.begin(),b.sorted.end(),-b.lazy)-b.sorted.begin();\n\
    \        const I left = b.moment[i]+b.lazy*b.mass[i];\n        const I all = b.moment.back()+b.lazy*b.mass.back();\n\
    \        return all-2*left;\n    }\n    void rebuild(std::size_t id) {\n     \
    \   auto& b = blocks[id];\n        const std::size_t l = id*stride,r = std::min(flow.size(),l+stride);\n\
    \        std::vector<std::pair<I,I>> entries;\n        entries.reserve(r-l);\n\
    \        for (auto p = l; p < r; ++p) entries.emplace_back(flow[p],length[p]);\n\
    \        std::sort(entries.begin(),entries.end());\n        b.sorted.clear();\
    \ b.mass.assign(1,0); b.moment.assign(1,0);\n        for (auto [x,w] : entries)\
    \ {\n            b.sorted.push_back(x);\n            b.mass.push_back(b.mass.back()+w);\n\
    \            b.moment.push_back(b.moment.back()+w*x);\n        }\n        b.value\
    \ = evaluate(b);\n    }\n    void range_add(std::size_t l,std::size_t r,I x) {\n\
    \        for (auto p = l; p < r;) {\n            const auto id = p/stride, start\
    \ = id*stride, end = std::min(flow.size(),start+stride);\n            auto& b\
    \ = blocks[id];\n            score -= b.value;\n            if (p == start &&\
    \ r >= end) {\n                b.lazy += x;\n                b.value = evaluate(b);\n\
    \            } else {\n                for (auto i = start; i < end; ++i) flow[i]\
    \ += b.lazy;\n                b.lazy = 0;\n                for (auto i = p; i\
    \ < std::min(r,end); ++i) flow[i] += x;\n                rebuild(id);\n      \
    \      }\n            score += b.value;\n            p = end;\n        }\n   \
    \ }\n\npublic:\n    DynamicTreeTransport(std::span<const I> supply,std::span<const\
    \ TreeLengthEdge> edges,\n                         int root = 0,int block_size\
    \ = 0)\n        : tree(checked_size(supply.size()),endpoints(edges),root),balance(supply.begin(),supply.end()),\n\
    \          flow(supply.size()),length(supply.size()),edge_position(edges.size()),\n\
    \          edge_up(edges.size()),stride(1) {\n        if (block_size < 0) throw\
    \ std::invalid_argument(\"negative transport block size\");\n        if (block_size)\
    \ stride = static_cast<std::size_t>(block_size);\n        else while (stride*stride\
    \ < flow.size()) ++stride;\n        constexpr I limit = std::numeric_limits<I>::max()/8;\n\
    \        I edge_length = 0;\n        for (std::size_t i = 0; i < edges.size();\
    \ ++i) {\n            auto [u,v,w] = edges[i];\n            if (w < 0) throw std::invalid_argument(\"\
    negative transport edge length\");\n            if (w > limit-edge_length) throw\
    \ std::overflow_error(\"sum of transport edge lengths\");\n            edge_length\
    \ += w;\n            const bool up = tree.parent(u) == v;\n            edge_up[i]\
    \ = up;\n            const int p = tree.position(up ? u : v);\n            edge_position[i]\
    \ = p; length[p] = w;\n        }\n        bound = static_cast<U>(limit/std::max<I>(1,edge_length));\n\
    \        for (int v = 0; v < tree.size(); ++v) {\n            if (magnitude(balance[v])\
    \ > bound-used) throw std::overflow_error(\"total absolute transport supply\"\
    );\n            used += magnitude(balance[v]);\n            flow[tree.position(v)]\
    \ = balance[v];\n        }\n        for (int p = tree.size(); p-- > 1;) {\n  \
    \          const int v = tree.vertex_at(p);\n            flow[tree.position(tree.parent(v))]\
    \ += flow[p];\n        }\n        if (!flow.empty() && flow[0] != 0) throw std::invalid_argument(\"\
    unbalanced transport supply\");\n        blocks.resize(flow.size()/stride+(flow.size()%stride\
    \ != 0));\n        for (std::size_t b = 0; b < blocks.size(); ++b) {\n       \
    \     rebuild(b);\n            score += blocks[b].value;\n        }\n    }\n\n\
    \    U supply_budget() const { return bound; }\n    I cost() const { return score;\
    \ }\n    I edge_flow(std::size_t id) const {\n        const auto p = static_cast<std::size_t>(edge_position.at(id));\n\
    \        const I x = flow[p]+blocks[p/stride].lazy;\n        return edge_up[id]\
    \ ? x : -x;\n    }\n    void transfer(int u,int v,I delta) {\n        const int\
    \ a = tree.lca(u,v);\n        if (!delta || u == v) return;\n        if (magnitude(delta)\
    \ > 2*bound) throw std::overflow_error(\"transport transfer too large\");\n  \
    \      const I nu = balance[u]+delta, nv = balance[v]-delta;\n        const U\
    \ rest = used-magnitude(balance[u])-magnitude(balance[v]);\n        if (magnitude(nu)\
    \ > bound-rest || magnitude(nv) > bound-rest-magnitude(nu))\n            throw\
    \ std::overflow_error(\"total absolute transport supply\");\n        used = rest+magnitude(nu)+magnitude(nv);\n\
    \        balance[u] = nu; balance[v] = nv;\n        tree.for_each_path(u,a,[&](auto\
    \ s) { range_add(s.l,s.r,delta); },true);\n        tree.for_each_path(v,a,[&](auto\
    \ s) { range_add(s.l,s.r,-delta); },true);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_dynamic_tree_transport.cpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nusing I=long long;\nint main() {\n\
    \    assert(DynamicTreeTransport({},{}).cost()==0);\n    std::mt19937 rng(797201);\n\
    \    for(int trial=0;trial<2900;++trial) {\n        const int n=1+rng()%65;\n\
    \        std::vector<I> supply(n);\n        std::vector<TreeLengthEdge> edges;\n\
    \        std::vector<std::vector<std::pair<int,int>>> graph(n);\n        I sum=0;\n\
    \        for(int v=1;v<n;++v) {\n            int p=trial%3?static_cast<int>(rng()%v):v-1,w=rng()%16;\n\
    \            if(rng()%2) edges.push_back({v,p,w}); else edges.push_back({p,v,w});\n\
    \            graph[p].emplace_back(v,v-1); graph[v].emplace_back(p,v-1);\n   \
    \         supply[v]=static_cast<int>(rng()%41)-20;sum+=supply[v];\n        }\n\
    \        supply[0]=-sum;\n        DynamicTreeTransport a(supply,edges,rng()%n,rng()%23);\n\
    \        std::vector<int> parent(n,-1), incoming(n,-1), q{0};\n        parent[0]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i)for(auto [v,e]:graph[q[i]])if(parent[v]<0)\
    \ {\n            parent[v]=q[i];incoming[v]=e;q.push_back(v);\n        }\n   \
    \     auto check=[&] {\n            auto subtree=supply;\n            I cost=0;\n\
    \            for(int i=n;i-->1;) {\n                int v=q[i],e=incoming[v];\n\
    \                I f=subtree[v];\n                cost+=(f<0?-f:f)*edges[e].length;\n\
    \                assert(a.edge_flow(e)==(edges[e].u==v?f:-f));\n             \
    \   subtree[parent[v]]+=f;\n            }\n            assert(a.cost()==cost &&\
    \ subtree[0]==0);\n        };\n        check();\n        for(int z=0;z<60;++z)\
    \ {\n            const int u=rng()%n,v=rng()%n;\n            const I d=static_cast<int>(rng()%33)-16;\n\
    \            supply[u]+=d;supply[v]-=d;\n            a.transfer(u,v,d);check();\n\
    \        }\n    }\n    constexpr int n=110000;\n    std::vector<TreeLengthEdge>\
    \ line;\n    for(int v=1;v<n;++v)line.push_back({v-1,v,1});\n    DynamicTreeTransport\
    \ a(std::vector<I>(n,0),line,n/4);\n    for(int q=0;q<2600;++q)a.transfer(17,n-7,1);\n\
    \    assert(a.cost()==2600LL*(n-24) && a.edge_flow(17)==2600);\n    a.transfer(17,n-7,-3900);\n\
    \    assert(a.cost()==1300LL*(n-24) && a.edge_flow(17)==-1300);\n    const std::vector<TreeLengthEdge>\
    \ edge{ {0,1,3} };\n    DynamicTreeTransport b(std::vector<I>{0,0},edge);\n  \
    \  const auto half=static_cast<I>(b.supply_budget()/2);\n    b.transfer(0,1,half);\n\
    \    assert(b.cost()==3*half);\n    try {b.transfer(0,1,2);assert(false);} catch(const\
    \ std::overflow_error&) {}\n    assert(b.cost()==3*half && b.edge_flow(0)==half);\n\
    }\n"
  code: "#include \"../daily/tree/DynamicTreeTransport.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing I=long long;\nint main()\
    \ {\n    assert(DynamicTreeTransport({},{}).cost()==0);\n    std::mt19937 rng(797201);\n\
    \    for(int trial=0;trial<2900;++trial) {\n        const int n=1+rng()%65;\n\
    \        std::vector<I> supply(n);\n        std::vector<TreeLengthEdge> edges;\n\
    \        std::vector<std::vector<std::pair<int,int>>> graph(n);\n        I sum=0;\n\
    \        for(int v=1;v<n;++v) {\n            int p=trial%3?static_cast<int>(rng()%v):v-1,w=rng()%16;\n\
    \            if(rng()%2) edges.push_back({v,p,w}); else edges.push_back({p,v,w});\n\
    \            graph[p].emplace_back(v,v-1); graph[v].emplace_back(p,v-1);\n   \
    \         supply[v]=static_cast<int>(rng()%41)-20;sum+=supply[v];\n        }\n\
    \        supply[0]=-sum;\n        DynamicTreeTransport a(supply,edges,rng()%n,rng()%23);\n\
    \        std::vector<int> parent(n,-1), incoming(n,-1), q{0};\n        parent[0]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i)for(auto [v,e]:graph[q[i]])if(parent[v]<0)\
    \ {\n            parent[v]=q[i];incoming[v]=e;q.push_back(v);\n        }\n   \
    \     auto check=[&] {\n            auto subtree=supply;\n            I cost=0;\n\
    \            for(int i=n;i-->1;) {\n                int v=q[i],e=incoming[v];\n\
    \                I f=subtree[v];\n                cost+=(f<0?-f:f)*edges[e].length;\n\
    \                assert(a.edge_flow(e)==(edges[e].u==v?f:-f));\n             \
    \   subtree[parent[v]]+=f;\n            }\n            assert(a.cost()==cost &&\
    \ subtree[0]==0);\n        };\n        check();\n        for(int z=0;z<60;++z)\
    \ {\n            const int u=rng()%n,v=rng()%n;\n            const I d=static_cast<int>(rng()%33)-16;\n\
    \            supply[u]+=d;supply[v]-=d;\n            a.transfer(u,v,d);check();\n\
    \        }\n    }\n    constexpr int n=110000;\n    std::vector<TreeLengthEdge>\
    \ line;\n    for(int v=1;v<n;++v)line.push_back({v-1,v,1});\n    DynamicTreeTransport\
    \ a(std::vector<I>(n,0),line,n/4);\n    for(int q=0;q<2600;++q)a.transfer(17,n-7,1);\n\
    \    assert(a.cost()==2600LL*(n-24) && a.edge_flow(17)==2600);\n    a.transfer(17,n-7,-3900);\n\
    \    assert(a.cost()==1300LL*(n-24) && a.edge_flow(17)==-1300);\n    const std::vector<TreeLengthEdge>\
    \ edge{ {0,1,3} };\n    DynamicTreeTransport b(std::vector<I>{0,0},edge);\n  \
    \  const auto half=static_cast<I>(b.supply_budget()/2);\n    b.transfer(0,1,half);\n\
    \    assert(b.cost()==3*half);\n    try {b.transfer(0,1,2);assert(false);} catch(const\
    \ std::overflow_error&) {}\n    assert(b.cost()==3*half && b.edge_flow(0)==half);\n\
    }\n"
  dependsOn:
  - daily/tree/DynamicTreeTransport.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_tree_transport.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_tree_transport.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_tree_transport.cpp
- /library/tests/daily_dynamic_tree_transport.cpp.html
title: tests/daily_dynamic_tree_transport.cpp
---
