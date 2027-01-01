---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/forest_portal_distances.cpp
    title: benchmarks/forest_portal_distances.cpp
  - icon: ':warning:'
    path: tests/fast_forest_portal_distance_index.cpp
    title: tests/fast_forest_portal_distance_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/ForestPortalDistanceIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ForestPortalDistanceIndex.hpp
  bundledCode: "#line 2 \"fast/graph/ForestPortalDistanceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/ForestPortalDistanceIndex.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#line 7 \"daily/tree/HeavyLightDecomposition.hpp\"\n#include\
    \ <span>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass HeavyLightDecomposition {\npublic:\n    struct Segment { int l,r;\
    \ bool reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"fast/graph/ForestPortalDistanceIndex.hpp\"\
    \n#include <algorithm>\n#line 9 \"fast/graph/ForestPortalDistanceIndex.hpp\"\n\
    #include <optional>\n#line 14 \"fast/graph/ForestPortalDistanceIndex.hpp\"\n\n\
    namespace eez::fast {\n\nstruct ForestPortalEdge { int u,v; std::uint64_t weight;\
    \ };\nstruct ForestPortalQuery { int u,v; };\nstruct ForestPortalDistanceOptions\
    \ { std::size_t max_distance_cells=8000000; };\n\nclass ForestPortalDistanceIndex\
    \ {\npublic:\n    using Distance=__uint128_t;\n    using Result=std::optional<Distance>;\n\
    \nprivate:\n    static constexpr Distance inf=Distance{1}<<126;\n    struct Arc\
    \ { int v;std::uint64_t weight; };\n\n    int n_;\n    std::vector<int> portal_,id_,component_;\n\
    \    std::vector<Distance> depth_,raw_,full_,core_;\n    std::optional<eez::daily::HeavyLightDecomposition>\
    \ tree_;\n\n    static Distance sum(Distance a,Distance b) {\n        // Each\
    \ finite operand is below inf, so even the sum cannot wrap.\n        return std::min(inf,a+b);\n\
    \    }\n    static Result get(Distance x) { return x==inf?std::nullopt:Result{x};\
    \ }\n\n    void check_vertex(int v) const {\n        if (v<0||v>=n_) throw std::out_of_range(\"\
    forest portal vertex\");\n    }\n    std::size_t vertices() const { return static_cast<std::size_t>(n_);\
    \ }\n    std::size_t k() const { return portal_.size(); }\n\n    Distance tree_dist(int\
    \ u,int v) const {\n        if (component_[u]<0||component_[u]!=component_[v])\
    \ return inf;\n        const int w=tree_->lca(u,v);\n        return depth_[u]+depth_[v]-2*depth_[w];\n\
    \    }\n\n    static void transport(std::span<Distance> d,std::span<const int>\
    \ order,\n                          std::span<const int> parent,std::span<const\
    \ std::uint64_t> edge) {\n        for (std::size_t i=order.size();i--;) {\n  \
    \          const int u=order[i],p=parent[u];\n            if (p>=0) d[p]=std::min(d[p],sum(d[u],edge[u]));\n\
    \        }\n        for (const int u:order) {\n            const int p=parent[u];\n\
    \            if (p>=0) d[u]=std::min(d[u],sum(d[p],edge[u]));\n        }\n   \
    \ }\n\n    std::vector<Distance> closure(std::span<const unsigned char> blocked)\
    \ const {\n        auto d=core_;\n        const auto width=k();\n        for (std::size_t\
    \ c=0;c<width;++c) {\n            if (!blocked.empty()&&blocked[c]) continue;\n\
    \            const auto* row=d.data()+c*width;\n            for (std::size_t u=0;u<width;++u)\
    \ {\n                const auto through=d[u*width+c];\n                if (through==inf)\
    \ continue;\n                auto* out=d.data()+u*width;\n                for\
    \ (std::size_t v=0;v<width;++v)\n                    out[v]=std::min(out[v],sum(through,row[v]));\n\
    \            }\n        }\n        return d;\n    }\n\n    Distance bare_leg(int\
    \ u,std::size_t p) const {\n        if (id_[u]<0) return raw_[p*vertices()+u];\n\
    \        return static_cast<std::size_t>(id_[u])==p?0:inf;\n    }\n\n    Result\
    \ with_blocks(int u,int v,std::span<const unsigned char> blocked,\n          \
    \             std::span<const Distance> d) const {\n        if ((id_[u]>=0&&blocked[id_[u]])||(id_[v]>=0&&blocked[id_[v]]))\
    \ return std::nullopt;\n        if (u==v) return Distance{0};\n        auto best=tree_dist(u,v);\n\
    \        const auto first=[&](int x){return id_[x]<0?std::size_t{0}:static_cast<std::size_t>(id_[x]);};\n\
    \        const auto last=[&](int x){return id_[x]<0?k():static_cast<std::size_t>(id_[x])+1;};\n\
    \        for (auto a=first(u);a<last(u);++a) {\n            if (blocked[a]) continue;\n\
    \            const auto left=bare_leg(u,a);\n            if (left==inf) continue;\n\
    \            for (auto b=first(v);b<last(v);++b) if (!blocked[b]) {\n        \
    \        const auto path=sum(sum(left,d[a*k()+b]),bare_leg(v,b));\n          \
    \      best=std::min(best,path);\n            }\n        }\n        return get(best);\n\
    \    }\n\npublic:\n    ForestPortalDistanceIndex(int n,std::span<const ForestPortalEdge>\
    \ edges,\n                              std::span<const int> portals,ForestPortalDistanceOptions\
    \ options={})\n        : n_(n) {\n        if (n<0) throw std::invalid_argument(\"\
    negative forest portal vertex count\");\n        if (n==std::numeric_limits<int>::max())\n\
    \            throw std::length_error(\"forest portal synthetic root\");\n    \
    \    id_.assign(n,-1);\n        for (int v:portals) {\n            check_vertex(v);\n\
    \            if (id_[v]>=0) throw std::invalid_argument(\"duplicate forest portal\"\
    );\n            id_[v]=static_cast<int>(portal_.size());\n            portal_.push_back(v);\n\
    \        }\n        const auto width=k(),size=vertices(),cap=options.max_distance_cells;\n\
    \        if (width&&(width>cap/width||width>(cap-width*width)/2/size))\n     \
    \       throw std::length_error(\"forest portal distance-cell budget\");\n   \
    \     core_.assign(width*width,inf);\n        for (std::size_t i=0;i<width;++i)\
    \ core_[i*width+i]=0;\n\n        std::vector<std::vector<Arc>> forest(n),attach(width);\n\
    \        std::vector<std::pair<int,int>> tree_edges;\n        tree_edges.reserve(n);\n\
    \        eez::daily::UnionFind uf(n);\n        for (const auto [u,v,w]:edges)\
    \ {\n            check_vertex(u);check_vertex(v);\n            if (u==v) continue;\
    \ // A nonnegative self-loop cannot improve a walk.\n            const int a=id_[u],b=id_[v];\n\
    \            if (a<0&&b<0) {\n                if (!uf.merge(u,v)) throw std::invalid_argument(\"\
    non-portals must induce a forest\");\n                tree_edges.emplace_back(u,v);\n\
    \                forest[u].push_back({v,w});\n                forest[v].push_back({u,w});\n\
    \            } else if (a<0) attach[b].push_back({u,w});\n            else if\
    \ (b<0) attach[a].push_back({v,w});\n            else {\n                auto&\
    \ x=core_[static_cast<std::size_t>(a)*width+b];\n                x=std::min(x,Distance(w));\n\
    \                core_[static_cast<std::size_t>(b)*width+a]=x;\n            }\n\
    \        }\n        component_.assign(n,-1);\n        depth_.resize(n);\n    \
    \    std::vector<int> order,parent(n,-1);\n        std::vector<std::uint64_t>\
    \ weight(n);\n        order.reserve(n-width);\n        for (int s=0;s<n;++s) {\n\
    \            if (id_[s]>=0) {\n                tree_edges.emplace_back(n,s);\n\
    \                continue;\n            }\n            if (component_[s]>=0) continue;\n\
    \            const auto first=order.size();\n            component_[s]=s;\n  \
    \          order.push_back(s);\n            tree_edges.emplace_back(n,s);\n  \
    \          for (auto i=first;i<order.size();++i) {\n                const int\
    \ u=order[i];\n                for (auto [v,w]:forest[u]) if (component_[v]<0)\
    \ {\n                    component_[v]=s;\n                    parent[v]=u;weight[v]=w;\n\
    \                    depth_[v]=depth_[u]+w;\n                    order.push_back(v);\n\
    \                }\n            }\n        }\n        tree_.emplace(n+1,tree_edges,n);\n\
    \n        raw_.assign(width*size,inf);\n        full_.assign(width*size,inf);\n\
    \        // raw rows reach the forest without another portal. The last\n     \
    \   // attachment into a portal completes one transfer edge.\n        for (std::size_t\
    \ a=0;a<width;++a) {\n            auto row=std::span<Distance>(raw_).subspan(a*size,size);\n\
    \            for (auto [u,w]:attach[a]) row[u]=std::min(row[u],Distance(w));\n\
    \            transport(row,order,parent,weight);\n            for (std::size_t\
    \ b=0;b<width;++b)\n                for (auto [u,w]:attach[b]) core_[a*width+b]=std::min(core_[a*width+b],sum(row[u],w));\n\
    \        }\n        const auto d=closure({});\n        // Choose the last portal\
    \ of a full shortest path as the forest seed.\n        for (std::size_t a=0;a<width;++a)\
    \ {\n            auto row=std::span<Distance>(full_).subspan(a*size,size);\n \
    \           for (std::size_t b=0;b<width;++b) {\n                row[portal_[b]]=d[a*width+b];\n\
    \                for (auto [u,w]:attach[b]) row[u]=std::min(row[u],sum(d[a*width+b],w));\n\
    \            }\n            transport(row,order,parent,weight);\n        }\n \
    \   }\n\n    int size() const { return n_; }\n    std::size_t portal_count() const\
    \ { return k(); }\n\n    Result distance(int u,int v) const {\n        check_vertex(u);check_vertex(v);\n\
    \        if (id_[u]>=0) return get(full_[static_cast<std::size_t>(id_[u])*vertices()+v]);\n\
    \        if (id_[v]>=0) return get(full_[static_cast<std::size_t>(id_[v])*vertices()+u]);\n\
    \        auto best=tree_dist(u,v);\n        for (std::size_t a=0;a<k();++a) {\n\
    \            const auto* row=full_.data()+a*vertices();\n            best=std::min(best,sum(row[u],row[v]));\n\
    \        }\n        return get(best);\n    }\n\n    // Recompute only the portal\
    \ closure. All answers use the same blocked set.\n    // Blocked vertices must\
    \ be portals, and a blocked endpoint is unreachable.\n    std::vector<Result>\
    \ distances_avoiding(std::span<const ForestPortalQuery> queries,\n           \
    \                                std::span<const int> blocked_portals) const {\n\
    \        std::vector<unsigned char> blocked(k());\n        for (int v:blocked_portals)\
    \ {\n            check_vertex(v);\n            if (id_[v]<0) throw std::invalid_argument(\"\
    only portals can be blocked\");\n            blocked[id_[v]]=1;\n        }\n \
    \       std::vector<Result> out;\n        out.reserve(queries.size());\n     \
    \   if (blocked_portals.empty()) {\n            for (auto [u,v]:queries) out.push_back(distance(u,v));\n\
    \        } else {\n            for (auto [u,v]:queries) {check_vertex(u);check_vertex(v);}\n\
    \            if (queries.empty()) return out;\n            const auto d=closure(blocked);\n\
    \            for (auto [u,v]:queries) out.push_back(with_blocks(u,v,blocked,d));\n\
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ForestPortalDistanceIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/ForestPortalDistanceIndex.hpp.html\n\
    #include \"../../daily/data-structure/UnionFind.hpp\"\n#include \"../../daily/tree/HeavyLightDecomposition.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nstruct ForestPortalEdge { int u,v;\
    \ std::uint64_t weight; };\nstruct ForestPortalQuery { int u,v; };\nstruct ForestPortalDistanceOptions\
    \ { std::size_t max_distance_cells=8000000; };\n\nclass ForestPortalDistanceIndex\
    \ {\npublic:\n    using Distance=__uint128_t;\n    using Result=std::optional<Distance>;\n\
    \nprivate:\n    static constexpr Distance inf=Distance{1}<<126;\n    struct Arc\
    \ { int v;std::uint64_t weight; };\n\n    int n_;\n    std::vector<int> portal_,id_,component_;\n\
    \    std::vector<Distance> depth_,raw_,full_,core_;\n    std::optional<eez::daily::HeavyLightDecomposition>\
    \ tree_;\n\n    static Distance sum(Distance a,Distance b) {\n        // Each\
    \ finite operand is below inf, so even the sum cannot wrap.\n        return std::min(inf,a+b);\n\
    \    }\n    static Result get(Distance x) { return x==inf?std::nullopt:Result{x};\
    \ }\n\n    void check_vertex(int v) const {\n        if (v<0||v>=n_) throw std::out_of_range(\"\
    forest portal vertex\");\n    }\n    std::size_t vertices() const { return static_cast<std::size_t>(n_);\
    \ }\n    std::size_t k() const { return portal_.size(); }\n\n    Distance tree_dist(int\
    \ u,int v) const {\n        if (component_[u]<0||component_[u]!=component_[v])\
    \ return inf;\n        const int w=tree_->lca(u,v);\n        return depth_[u]+depth_[v]-2*depth_[w];\n\
    \    }\n\n    static void transport(std::span<Distance> d,std::span<const int>\
    \ order,\n                          std::span<const int> parent,std::span<const\
    \ std::uint64_t> edge) {\n        for (std::size_t i=order.size();i--;) {\n  \
    \          const int u=order[i],p=parent[u];\n            if (p>=0) d[p]=std::min(d[p],sum(d[u],edge[u]));\n\
    \        }\n        for (const int u:order) {\n            const int p=parent[u];\n\
    \            if (p>=0) d[u]=std::min(d[u],sum(d[p],edge[u]));\n        }\n   \
    \ }\n\n    std::vector<Distance> closure(std::span<const unsigned char> blocked)\
    \ const {\n        auto d=core_;\n        const auto width=k();\n        for (std::size_t\
    \ c=0;c<width;++c) {\n            if (!blocked.empty()&&blocked[c]) continue;\n\
    \            const auto* row=d.data()+c*width;\n            for (std::size_t u=0;u<width;++u)\
    \ {\n                const auto through=d[u*width+c];\n                if (through==inf)\
    \ continue;\n                auto* out=d.data()+u*width;\n                for\
    \ (std::size_t v=0;v<width;++v)\n                    out[v]=std::min(out[v],sum(through,row[v]));\n\
    \            }\n        }\n        return d;\n    }\n\n    Distance bare_leg(int\
    \ u,std::size_t p) const {\n        if (id_[u]<0) return raw_[p*vertices()+u];\n\
    \        return static_cast<std::size_t>(id_[u])==p?0:inf;\n    }\n\n    Result\
    \ with_blocks(int u,int v,std::span<const unsigned char> blocked,\n          \
    \             std::span<const Distance> d) const {\n        if ((id_[u]>=0&&blocked[id_[u]])||(id_[v]>=0&&blocked[id_[v]]))\
    \ return std::nullopt;\n        if (u==v) return Distance{0};\n        auto best=tree_dist(u,v);\n\
    \        const auto first=[&](int x){return id_[x]<0?std::size_t{0}:static_cast<std::size_t>(id_[x]);};\n\
    \        const auto last=[&](int x){return id_[x]<0?k():static_cast<std::size_t>(id_[x])+1;};\n\
    \        for (auto a=first(u);a<last(u);++a) {\n            if (blocked[a]) continue;\n\
    \            const auto left=bare_leg(u,a);\n            if (left==inf) continue;\n\
    \            for (auto b=first(v);b<last(v);++b) if (!blocked[b]) {\n        \
    \        const auto path=sum(sum(left,d[a*k()+b]),bare_leg(v,b));\n          \
    \      best=std::min(best,path);\n            }\n        }\n        return get(best);\n\
    \    }\n\npublic:\n    ForestPortalDistanceIndex(int n,std::span<const ForestPortalEdge>\
    \ edges,\n                              std::span<const int> portals,ForestPortalDistanceOptions\
    \ options={})\n        : n_(n) {\n        if (n<0) throw std::invalid_argument(\"\
    negative forest portal vertex count\");\n        if (n==std::numeric_limits<int>::max())\n\
    \            throw std::length_error(\"forest portal synthetic root\");\n    \
    \    id_.assign(n,-1);\n        for (int v:portals) {\n            check_vertex(v);\n\
    \            if (id_[v]>=0) throw std::invalid_argument(\"duplicate forest portal\"\
    );\n            id_[v]=static_cast<int>(portal_.size());\n            portal_.push_back(v);\n\
    \        }\n        const auto width=k(),size=vertices(),cap=options.max_distance_cells;\n\
    \        if (width&&(width>cap/width||width>(cap-width*width)/2/size))\n     \
    \       throw std::length_error(\"forest portal distance-cell budget\");\n   \
    \     core_.assign(width*width,inf);\n        for (std::size_t i=0;i<width;++i)\
    \ core_[i*width+i]=0;\n\n        std::vector<std::vector<Arc>> forest(n),attach(width);\n\
    \        std::vector<std::pair<int,int>> tree_edges;\n        tree_edges.reserve(n);\n\
    \        eez::daily::UnionFind uf(n);\n        for (const auto [u,v,w]:edges)\
    \ {\n            check_vertex(u);check_vertex(v);\n            if (u==v) continue;\
    \ // A nonnegative self-loop cannot improve a walk.\n            const int a=id_[u],b=id_[v];\n\
    \            if (a<0&&b<0) {\n                if (!uf.merge(u,v)) throw std::invalid_argument(\"\
    non-portals must induce a forest\");\n                tree_edges.emplace_back(u,v);\n\
    \                forest[u].push_back({v,w});\n                forest[v].push_back({u,w});\n\
    \            } else if (a<0) attach[b].push_back({u,w});\n            else if\
    \ (b<0) attach[a].push_back({v,w});\n            else {\n                auto&\
    \ x=core_[static_cast<std::size_t>(a)*width+b];\n                x=std::min(x,Distance(w));\n\
    \                core_[static_cast<std::size_t>(b)*width+a]=x;\n            }\n\
    \        }\n        component_.assign(n,-1);\n        depth_.resize(n);\n    \
    \    std::vector<int> order,parent(n,-1);\n        std::vector<std::uint64_t>\
    \ weight(n);\n        order.reserve(n-width);\n        for (int s=0;s<n;++s) {\n\
    \            if (id_[s]>=0) {\n                tree_edges.emplace_back(n,s);\n\
    \                continue;\n            }\n            if (component_[s]>=0) continue;\n\
    \            const auto first=order.size();\n            component_[s]=s;\n  \
    \          order.push_back(s);\n            tree_edges.emplace_back(n,s);\n  \
    \          for (auto i=first;i<order.size();++i) {\n                const int\
    \ u=order[i];\n                for (auto [v,w]:forest[u]) if (component_[v]<0)\
    \ {\n                    component_[v]=s;\n                    parent[v]=u;weight[v]=w;\n\
    \                    depth_[v]=depth_[u]+w;\n                    order.push_back(v);\n\
    \                }\n            }\n        }\n        tree_.emplace(n+1,tree_edges,n);\n\
    \n        raw_.assign(width*size,inf);\n        full_.assign(width*size,inf);\n\
    \        // raw rows reach the forest without another portal. The last\n     \
    \   // attachment into a portal completes one transfer edge.\n        for (std::size_t\
    \ a=0;a<width;++a) {\n            auto row=std::span<Distance>(raw_).subspan(a*size,size);\n\
    \            for (auto [u,w]:attach[a]) row[u]=std::min(row[u],Distance(w));\n\
    \            transport(row,order,parent,weight);\n            for (std::size_t\
    \ b=0;b<width;++b)\n                for (auto [u,w]:attach[b]) core_[a*width+b]=std::min(core_[a*width+b],sum(row[u],w));\n\
    \        }\n        const auto d=closure({});\n        // Choose the last portal\
    \ of a full shortest path as the forest seed.\n        for (std::size_t a=0;a<width;++a)\
    \ {\n            auto row=std::span<Distance>(full_).subspan(a*size,size);\n \
    \           for (std::size_t b=0;b<width;++b) {\n                row[portal_[b]]=d[a*width+b];\n\
    \                for (auto [u,w]:attach[b]) row[u]=std::min(row[u],sum(d[a*width+b],w));\n\
    \            }\n            transport(row,order,parent,weight);\n        }\n \
    \   }\n\n    int size() const { return n_; }\n    std::size_t portal_count() const\
    \ { return k(); }\n\n    Result distance(int u,int v) const {\n        check_vertex(u);check_vertex(v);\n\
    \        if (id_[u]>=0) return get(full_[static_cast<std::size_t>(id_[u])*vertices()+v]);\n\
    \        if (id_[v]>=0) return get(full_[static_cast<std::size_t>(id_[v])*vertices()+u]);\n\
    \        auto best=tree_dist(u,v);\n        for (std::size_t a=0;a<k();++a) {\n\
    \            const auto* row=full_.data()+a*vertices();\n            best=std::min(best,sum(row[u],row[v]));\n\
    \        }\n        return get(best);\n    }\n\n    // Recompute only the portal\
    \ closure. All answers use the same blocked set.\n    // Blocked vertices must\
    \ be portals, and a blocked endpoint is unreachable.\n    std::vector<Result>\
    \ distances_avoiding(std::span<const ForestPortalQuery> queries,\n           \
    \                                std::span<const int> blocked_portals) const {\n\
    \        std::vector<unsigned char> blocked(k());\n        for (int v:blocked_portals)\
    \ {\n            check_vertex(v);\n            if (id_[v]<0) throw std::invalid_argument(\"\
    only portals can be blocked\");\n            blocked[id_[v]]=1;\n        }\n \
    \       std::vector<Result> out;\n        out.reserve(queries.size());\n     \
    \   if (blocked_portals.empty()) {\n            for (auto [u,v]:queries) out.push_back(distance(u,v));\n\
    \        } else {\n            for (auto [u,v]:queries) {check_vertex(u);check_vertex(v);}\n\
    \            if (queries.empty()) return out;\n            const auto d=closure(blocked);\n\
    \            for (auto [u,v]:queries) out.push_back(with_blocks(u,v,blocked,d));\n\
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: fast/graph/ForestPortalDistanceIndex.hpp
  requiredBy:
  - tests/fast_forest_portal_distance_index.cpp
  - benchmarks/forest_portal_distances.cpp
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/ForestPortalDistanceIndex.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u3092\u9664\u304F\u3068\u68EE\u306B\u306A\
  \u308B\u30B0\u30E9\u30D5\u306E\u9802\u70B9\u5BFE\u6700\u77ED\u8DDD\u96E2"
---

## 問題

非負重み付き無向グラフと、除くと残りが森になる特別頂点の集合が与えられる。
各頂点対の最短距離を求める。特別頂点の一部を通行禁止にした問い合わせも、
同じ禁止集合ごとにまとめて処理できる。

例えば木に少数の辺を追加したグラフなら、追加辺ごとに片方の端点を選ぶと条件を満たす。
特別頂点を見つける処理はこのライブラリには含まない。

## API

`#include "fast/graph/ForestPortalDistanceIndex.hpp"`、名前空間は `eez::fast`。

- `ForestPortalDistanceIndex(n, edges, portals, options)`：
  頂点は $0$ 始まり、辺は `ForestPortalEdge{u,v,weight}`。`weight` は `uint64_t`。
  `portals` は相異なる特別頂点の番号。非負の自己ループは無視する。
  特別頂点に接続する平行辺は許すが、残りの森に平行辺を含めることはできない。
- `distance(u,v)`：全頂点が通行可能なときの最短距離。到達不能は `nullopt`。
- `distances_avoiding(queries, blocked_portals)`：
  `ForestPortalQuery{u,v}` を入力順に処理する。禁止集合は特別頂点の番号からなる（重複可）。
  禁止された頂点が始点・終点なら、同じ頂点への照会でも `nullopt`。
  禁止されていない頂点自身への距離は 0。
- `size()` は頂点数、`portal_count()` は特別頂点数。
  `ForestPortalDistanceOptions{max_distance_cells}` で恒久的な距離表のセル数を制限できる。
  既定は 800 万セル。

戻り値の距離は `ForestPortalDistanceIndex::Distance`（符号なし 128 ビット）。
64 ビットを超える最短距離も失われない。頂点番号の範囲外は `out_of_range`、
負の頂点数・重複特別頂点・非特別頂点を禁止する指定・森の条件違反は `invalid_argument`。
内部用の根を追加できない頂点数またはセル上限を超えた場合は `length_error`。
グラフは静的で、構築後は入力を借用しない。

~~~cpp
#include "fast/graph/ForestPortalDistanceIndex.hpp"
#include <cassert>

int main() {
    using namespace eez::fast;
    const ForestPortalEdge e[]{ {0,1,9}, {1,4,1}, {4,3,2}, {2,3,1} };
    const int portal[]{4};
    const ForestPortalDistanceIndex index(5,e,portal);
    assert(index.distance(0,2)==13);
    const ForestPortalQuery q[]{ {0,2}, {0,1}, {4,4} };
    const auto blocked=index.distances_avoiding(q,portal);
    assert(!blocked[0] && blocked[1]==9 && !blocked[2]);
}
~~~

## 仕組み

特別頂点 $p$ と隣接した森の各頂点を、その接続辺の長さで初期化する。
森を子から親・親から子の 2 順に走査すれば、別の特別頂点を通らない $p$ から各頂点への距離が求まる。
ここから、途中で他の特別頂点を通らずに特別頂点同士を結ぶ距離も得られる。

特別頂点だけの小さいグラフに Floyd–Warshall 法を適用する。
全頂点が通行可能な場合は、特別頂点間の最短距離を初期値として森をもう一度 2 順に走査する。
すると任意の照会を「森だけの経路」または「どれか 1 個の特別頂点を経由する経路」で答えられる。

禁止集合がある場合は、その特別頂点を中継点に含めずに小さいグラフの最短距離を更新する。
始点から最初の特別頂点・最後の特別頂点から終点には、他の特別頂点を通らない距離を使う。

## 計算量

頂点数 $N$、辺数 $M$、特別頂点数 $K$、特別頂点と森を結ぶ辺数 $A$ とする。

- 構築 $O(M+N\alpha(N)+K(N+A)+K^3)$。$\alpha$ は森の検証に使う Union-Find の逆 Ackermann 関数。
  構築中の領域は $O(N+M+KN+K^2)$、保持する領域は $O(N+KN+K^2)$。
- 全頂点が使える照会は $O(K+\log N)$。片端が特別頂点なら $O(1)$。
- 禁止集合を固定した一括照会は、小さいグラフの再計算 $O(D+K^3)$ と、1 件あたり $O(K^2+\log N)$。
  $D$ は重複を含む禁止頂点リストの長さ。$Q$ 件の答えを含め、追加領域は $O(K^2+Q)$。

## 実測

`benchmarks/forest_portal_distances.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）。比較先も特別頂点を用い、各特別頂点からの距離だけを
Dijkstra 法で前処理して同じ照会に答える。禁止集合付きでは集合ごとにその前処理をやり直す。

| 頂点数・特別頂点数・照会数・条件 | 本実装 | 特別頂点ごとの Dijkstra | 照会ごとの Dijkstra |
| --- | ---: | ---: | ---: |
| 100,000・14・120,000、接続辺が少ない | 96.0 | 242 | 未計測 |
| 100,000・18・120,000、接続辺が多い | 134 | 538 | 未計測 |
| 100,000・18・6、接続辺が多い | 98.3 | 516 | 80.4 |
| 45,000・14・81,000、3 種類の禁止集合 | 97.3 | 241 | 未計測 |

最初の行の構築は 68.7 ms 対 209 ms、照会は 27.5 ms 対 32.7 ms。
禁止集合の行では本実装の構築は 26.2 ms、3 集合での再計算と照会は合計 68.3 ms。
照会が少ない場合は、全体を前処理せず終点到達で止める Dijkstra の方が速いことがある。

検索例：木に少数の辺、フィードバック頂点集合、特別頂点を避ける最短経路、near-tree distance。
