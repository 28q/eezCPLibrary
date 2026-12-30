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
  - icon: ':warning:'
    path: fast/graph/ForestPortalDistanceIndex.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u3092\u9664\u304F\u3068\u68EE\u306B\
      \u306A\u308B\u30B0\u30E9\u30D5\u306E\u9802\u70B9\u5BFE\u6700\u77ED\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::fast\n#line\
    \ 3 \"tests/fast_forest_portal_distance_index.cpp\"\n#include <cassert>\n#line\
    \ 6 \"tests/fast_forest_portal_distance_index.cpp\"\n#include <cstdlib>\n#include\
    \ <iostream>\n#line 10 \"tests/fast_forest_portal_distance_index.cpp\"\n#include\
    \ <random>\n#line 14 \"tests/fast_forest_portal_distance_index.cpp\"\n\nusing\
    \ namespace eez::fast;\n\nnamespace {\n\nusing Dist=ForestPortalDistanceIndex::Distance;\n\
    using Result=ForestPortalDistanceIndex::Result;\nconstexpr Dist infinite=Dist{1}<<120;\n\
    constexpr auto max_weight=std::numeric_limits<std::uint64_t>::max();\n\nstd::vector<Result>\
    \ brute(int n,const std::vector<ForestPortalEdge>& edges,\n                  \
    \        const std::vector<int>& disabled) {\n    std::vector<bool> blocked(n);\n\
    \    for (int v:disabled) blocked[v]=true;\n    std::vector<Dist> d(static_cast<std::size_t>(n)*n,infinite);\n\
    \    const auto at=[&](int u,int v)->Dist& {return d[static_cast<std::size_t>(u)*n+v];};\n\
    \    for (int u=0;u<n;++u) if (!blocked[u]) at(u,u)=0;\n    for (auto [u,v,w]:edges)\
    \ if (!blocked[u]&&!blocked[v])\n        at(u,v)=at(v,u)=std::min(at(u,v),Dist(w));\n\
    \    for (int t=0;t<n;++t) for (int u=0;u<n;++u) for (int v=0;v<n;++v)\n     \
    \   at(u,v)=std::min(at(u,v),at(u,t)+at(t,v));\n    std::vector<Result> out;\n\
    \    for (auto x:d) out.push_back(x==infinite?std::nullopt:Result{x});\n    return\
    \ out;\n}\n\ntemplate<class Error,class F>\nvoid throws(F f) {\n    try { f();assert(false);\
    \ }\n    catch (const Error&) {}\n}\n\nstd::size_t check(int n,const std::vector<ForestPortalEdge>&\
    \ edges,\n                  const std::vector<int>& portals,const std::vector<std::vector<int>>&\
    \ masks) {\n    const ForestPortalDistanceIndex x(n,edges,portals);\n    assert(x.size()==n&&x.portal_count()==portals.size());\n\
    \    const auto no_mask=brute(n,edges,{});\n    std::vector<ForestPortalQuery>\
    \ all;\n    for (int u=0;u<n;++u) for (int v=0;v<n;++v) {\n        assert(x.distance(u,v)==no_mask[static_cast<std::size_t>(u)*n+v]);\n\
    \        all.push_back({u,v});\n    }\n    assert(x.distances_avoiding(all,{})==no_mask);\n\
    \    for (const auto& disabled:masks) assert(x.distances_avoiding(all,disabled)==brute(n,edges,disabled));\n\
    \    return all.size()*(masks.size()+2);\n}\n\nvoid boundaries() {\n    const\
    \ ForestPortalDistanceIndex empty(0,{},{},{0});\n    assert(empty.size()==0&&empty.portal_count()==0);\n\
    \    assert(empty.distances_avoiding({},{}).empty());\n    throws<std::out_of_range>([&]{(void)empty.distance(0,0);});\n\
    \    const std::vector<ForestPortalEdge> edges{\n        {0,1,max_weight},{1,2,max_weight},{2,3,42},{2,2,0}\n\
    \    };\n    const std::vector<int> portals{2};\n    const ForestPortalDistanceIndex\
    \ wide(5,edges,portals);\n    const Dist d=2*Dist(max_weight)+42;\n    assert(wide.distance(0,3)==d&&d>max_weight);\n\
    \    assert(wide.distance(0,1)==max_weight);\n    assert(!wide.distance(0,4)&&wide.distance(4,4)==0);\n\
    \    const ForestPortalQuery queries[]{ {0,3},{0,1},{2,2},{1,2},{4,4},{0,0} };\n\
    \    const int blocked[]{2,2};\n    assert((wide.distances_avoiding(queries,blocked)==\n\
    \        std::vector<Result>{std::nullopt,Result{max_weight},std::nullopt,std::nullopt,Result{0},Result{0}}));\n\
    \    const ForestPortalQuery bad_q[]{ {0,5} };\n    const int bad_portal[]{5},ordinary_vertex[]{1};\n\
    \    const ForestPortalEdge bad_edge[]{ {0,5,7} };\n    throws<std::out_of_range>([&]{(void)wide.distance(-1,0);});\n\
    \    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(bad_q,blocked);});\n\
    \    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(bad_q,{});});\n\
    \    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(queries,bad_portal);});\n\
    \    throws<std::invalid_argument>([&]{(void)wide.distances_avoiding(queries,ordinary_vertex);});\n\
    \    throws<std::out_of_range>([&]{const ForestPortalDistanceIndex x(5,bad_edge,portals);});\n\
    \    throws<std::out_of_range>([&]{const ForestPortalDistanceIndex x(5,edges,bad_portal);});\n\
    \    throws<std::invalid_argument>([&]{const ForestPortalDistanceIndex x(5,edges,blocked);});\n\
    \    throws<std::invalid_argument>([]{const ForestPortalDistanceIndex x(-1,{},{});});\n\
    \    throws<std::length_error>([]{const ForestPortalDistanceIndex x(std::numeric_limits<int>::max(),{},{});});\n\
    \    throws<std::length_error>([&]{const ForestPortalDistanceIndex x(5,edges,portals,{10});});\n\
    \    const ForestPortalDistanceIndex exact_size(5,edges,portals,{11});\n    assert(exact_size.distance(0,3)==d);\n\
    \n    // Parallel portal edges/attachment edges and disconnected forest components.\n\
    \    const std::vector<ForestPortalEdge> mult{\n        {0,1,50},{2,3,5},{0,4,6},{1,4,100},{1,4,1},{3,5,1},\n\
    \        {4,5,15},{5,4,3},{5,4,21},{4,4,100}\n    };\n    const ForestPortalDistanceIndex\
    \ a(7,mult,std::vector<int>{4,5});\n    assert(a.distance(0,3)==10&&a.distance(1,3)==5&&a.distance(4,5)==3);\n\
    \    assert(!a.distance(6,0));\n    (void)check(7,mult,{4,5},{{4},{5},{4,5},{5,4,5}});\n\
    \    const ForestPortalEdge cyclic[]{ {0,1,1},{1,2,2},{2,0,3} },\n           \
    \                duplicate[]{ {0,1,1},{1,0,7} };\n    throws<std::invalid_argument>([&]{const\
    \ ForestPortalDistanceIndex x(3,cyclic,{});});\n    throws<std::invalid_argument>([&]{const\
    \ ForestPortalDistanceIndex x(2,duplicate,{});});\n    const int all_p[]{0,1,2};\n\
    \    const ForestPortalDistanceIndex all(3,cyclic,all_p);\n    assert(all.distance(0,2)==3);\n\
    \    (void)check(3,{std::begin(cyclic),std::end(cyclic)},{0,1,2},{{0,1},{1,2},{0,1,2}});\n\
    }\n\nstd::size_t wide_path() {\n    constexpr int n=121000;\n    // Portal-to-portal\
    \ unit edges span a long chain of enormous weights.\n    const std::vector<int>\
    \ portals{0,30000,60000,90000,120000};\n    std::vector<ForestPortalEdge> e;\n\
    \    for (int u=1;u<n;++u) e.push_back({u-1,u,max_weight});\n    for (std::size_t\
    \ i=1;i<portals.size();++i) e.push_back({portals[i-1],portals[i],1});\n    const\
    \ ForestPortalDistanceIndex g(n,e,portals);\n    assert(g.distance(0,120000)==4);\n\
    \    assert(g.distance(0,n-1)==Dist(4)+Dist(n-1-120000)*max_weight);\n    assert(g.distance(1,2)==max_weight);\n\
    \    const ForestPortalQuery q[]{{0,120000},{120001,120999},{120001,30001},{1,2},{1,60001},{5,5}};\n\
    \    const auto a=g.distances_avoiding(q,portals);\n    assert(!a[0]&&a[1]==Dist(998)*max_weight&&!a[2]&&a[3]==max_weight&&!a[4]&&a[5]==0);\n\
    \    const int block[]{60000};\n    assert(!g.distances_avoiding(q,block)[0]);\
    \ // The removed hub is the only vertex crossing the split.\n    std::mt19937_64\
    \ rng(222110);\n    std::size_t count=0;\n    for (int i=0;i<5500;++i) {\n   \
    \     int u=static_cast<int>(rng()%n),v=static_cast<int>(rng()%n);\n        if\
    \ (u>v) std::swap(u,v);\n        auto best=Dist(v-u)*max_weight;\n        for\
    \ (std::size_t j=0;j<portals.size();++j) for (std::size_t k=0;k<portals.size();++k)\
    \ {\n            const auto legs=std::abs(u-portals[j])+std::abs(v-portals[k]);\n\
    \            const auto transfers=j>k?j-k:k-j;\n            best=std::min(best,Dist(legs)*max_weight+transfers);\n\
    \        }\n        assert(g.distance(u,v)==best);\n        ++count;\n    }\n\
    \    return count;\n}\n\n} // namespace\n\nint main() {\n    boundaries();\n \
    \   std::size_t checks=wide_path();\n    std::mt19937_64 rng(222122);\n    for\
    \ (int rep=0;rep<2500;++rep) {\n        const int n=1+static_cast<int>(rng()%15);\n\
    \        std::vector<int> tree,portal;\n        for (int i=0;i<n;++i) (rng()%4==0?portal:tree).push_back(i);\n\
    \        if (rep%15==0) {portal.insert(portal.end(),tree.begin(),tree.end());tree.clear();}\n\
    \        if (rep%12==0) {tree.insert(tree.end(),portal.begin(),portal.end());portal.clear();}\n\
    \        std::shuffle(portal.begin(),portal.end(),rng);\n        std::vector<bool>\
    \ is_portal(n);\n        for (int v:portal) is_portal[v]=true;\n        std::vector<ForestPortalEdge>\
    \ e;\n        auto weight=[&]() -> std::uint64_t {\n            switch (rng()%5)\
    \ {\n            case 0: return 0;\n            case 1: return max_weight;\n \
    \           case 2: return rng();\n            default:return rng()%10;\n    \
    \        }\n        };\n        for (std::size_t i=1;i<tree.size();++i)\n    \
    \        if (rng()%4) e.push_back({tree[i],tree[rng()%i],weight()});\n       \
    \ for (int u=0;u<n;++u) {\n            if (rng()%3==0) e.push_back({u,u,weight()});\n\
    \            for (int v=u+1;v<n;++v) if ((is_portal[u]||is_portal[v])&&rng()%3)\
    \ {\n                e.push_back({u,v,weight()});\n                if (rng()%8==0)\
    \ e.push_back({v,u,weight()});\n            }\n        }\n        std::vector<std::vector<int>>\
    \ masks{portal};\n        for (int z=0;z<4;++z) {\n            std::vector<int>\
    \ mask;\n            for (int p:portal) if (rng()%2) mask.push_back(p);\n    \
    \        if (z==1&&!mask.empty()) mask.push_back(mask.back());\n            masks.push_back(std::move(mask));\n\
    \        }\n        checks+=check(n,e,portal,masks);\n    }\n    std::cout<<checks<<\"\
    \ exact near-tree distances with and without portal exclusions\\n\";\n}\n"
  code: "#include \"../fast/graph/ForestPortalDistanceIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <iostream>\n#include <limits>\n#include <optional>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nusing namespace eez::fast;\n\
    \nnamespace {\n\nusing Dist=ForestPortalDistanceIndex::Distance;\nusing Result=ForestPortalDistanceIndex::Result;\n\
    constexpr Dist infinite=Dist{1}<<120;\nconstexpr auto max_weight=std::numeric_limits<std::uint64_t>::max();\n\
    \nstd::vector<Result> brute(int n,const std::vector<ForestPortalEdge>& edges,\n\
    \                          const std::vector<int>& disabled) {\n    std::vector<bool>\
    \ blocked(n);\n    for (int v:disabled) blocked[v]=true;\n    std::vector<Dist>\
    \ d(static_cast<std::size_t>(n)*n,infinite);\n    const auto at=[&](int u,int\
    \ v)->Dist& {return d[static_cast<std::size_t>(u)*n+v];};\n    for (int u=0;u<n;++u)\
    \ if (!blocked[u]) at(u,u)=0;\n    for (auto [u,v,w]:edges) if (!blocked[u]&&!blocked[v])\n\
    \        at(u,v)=at(v,u)=std::min(at(u,v),Dist(w));\n    for (int t=0;t<n;++t)\
    \ for (int u=0;u<n;++u) for (int v=0;v<n;++v)\n        at(u,v)=std::min(at(u,v),at(u,t)+at(t,v));\n\
    \    std::vector<Result> out;\n    for (auto x:d) out.push_back(x==infinite?std::nullopt:Result{x});\n\
    \    return out;\n}\n\ntemplate<class Error,class F>\nvoid throws(F f) {\n   \
    \ try { f();assert(false); }\n    catch (const Error&) {}\n}\n\nstd::size_t check(int\
    \ n,const std::vector<ForestPortalEdge>& edges,\n                  const std::vector<int>&\
    \ portals,const std::vector<std::vector<int>>& masks) {\n    const ForestPortalDistanceIndex\
    \ x(n,edges,portals);\n    assert(x.size()==n&&x.portal_count()==portals.size());\n\
    \    const auto no_mask=brute(n,edges,{});\n    std::vector<ForestPortalQuery>\
    \ all;\n    for (int u=0;u<n;++u) for (int v=0;v<n;++v) {\n        assert(x.distance(u,v)==no_mask[static_cast<std::size_t>(u)*n+v]);\n\
    \        all.push_back({u,v});\n    }\n    assert(x.distances_avoiding(all,{})==no_mask);\n\
    \    for (const auto& disabled:masks) assert(x.distances_avoiding(all,disabled)==brute(n,edges,disabled));\n\
    \    return all.size()*(masks.size()+2);\n}\n\nvoid boundaries() {\n    const\
    \ ForestPortalDistanceIndex empty(0,{},{},{0});\n    assert(empty.size()==0&&empty.portal_count()==0);\n\
    \    assert(empty.distances_avoiding({},{}).empty());\n    throws<std::out_of_range>([&]{(void)empty.distance(0,0);});\n\
    \    const std::vector<ForestPortalEdge> edges{\n        {0,1,max_weight},{1,2,max_weight},{2,3,42},{2,2,0}\n\
    \    };\n    const std::vector<int> portals{2};\n    const ForestPortalDistanceIndex\
    \ wide(5,edges,portals);\n    const Dist d=2*Dist(max_weight)+42;\n    assert(wide.distance(0,3)==d&&d>max_weight);\n\
    \    assert(wide.distance(0,1)==max_weight);\n    assert(!wide.distance(0,4)&&wide.distance(4,4)==0);\n\
    \    const ForestPortalQuery queries[]{ {0,3},{0,1},{2,2},{1,2},{4,4},{0,0} };\n\
    \    const int blocked[]{2,2};\n    assert((wide.distances_avoiding(queries,blocked)==\n\
    \        std::vector<Result>{std::nullopt,Result{max_weight},std::nullopt,std::nullopt,Result{0},Result{0}}));\n\
    \    const ForestPortalQuery bad_q[]{ {0,5} };\n    const int bad_portal[]{5},ordinary_vertex[]{1};\n\
    \    const ForestPortalEdge bad_edge[]{ {0,5,7} };\n    throws<std::out_of_range>([&]{(void)wide.distance(-1,0);});\n\
    \    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(bad_q,blocked);});\n\
    \    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(bad_q,{});});\n\
    \    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(queries,bad_portal);});\n\
    \    throws<std::invalid_argument>([&]{(void)wide.distances_avoiding(queries,ordinary_vertex);});\n\
    \    throws<std::out_of_range>([&]{const ForestPortalDistanceIndex x(5,bad_edge,portals);});\n\
    \    throws<std::out_of_range>([&]{const ForestPortalDistanceIndex x(5,edges,bad_portal);});\n\
    \    throws<std::invalid_argument>([&]{const ForestPortalDistanceIndex x(5,edges,blocked);});\n\
    \    throws<std::invalid_argument>([]{const ForestPortalDistanceIndex x(-1,{},{});});\n\
    \    throws<std::length_error>([]{const ForestPortalDistanceIndex x(std::numeric_limits<int>::max(),{},{});});\n\
    \    throws<std::length_error>([&]{const ForestPortalDistanceIndex x(5,edges,portals,{10});});\n\
    \    const ForestPortalDistanceIndex exact_size(5,edges,portals,{11});\n    assert(exact_size.distance(0,3)==d);\n\
    \n    // Parallel portal edges/attachment edges and disconnected forest components.\n\
    \    const std::vector<ForestPortalEdge> mult{\n        {0,1,50},{2,3,5},{0,4,6},{1,4,100},{1,4,1},{3,5,1},\n\
    \        {4,5,15},{5,4,3},{5,4,21},{4,4,100}\n    };\n    const ForestPortalDistanceIndex\
    \ a(7,mult,std::vector<int>{4,5});\n    assert(a.distance(0,3)==10&&a.distance(1,3)==5&&a.distance(4,5)==3);\n\
    \    assert(!a.distance(6,0));\n    (void)check(7,mult,{4,5},{{4},{5},{4,5},{5,4,5}});\n\
    \    const ForestPortalEdge cyclic[]{ {0,1,1},{1,2,2},{2,0,3} },\n           \
    \                duplicate[]{ {0,1,1},{1,0,7} };\n    throws<std::invalid_argument>([&]{const\
    \ ForestPortalDistanceIndex x(3,cyclic,{});});\n    throws<std::invalid_argument>([&]{const\
    \ ForestPortalDistanceIndex x(2,duplicate,{});});\n    const int all_p[]{0,1,2};\n\
    \    const ForestPortalDistanceIndex all(3,cyclic,all_p);\n    assert(all.distance(0,2)==3);\n\
    \    (void)check(3,{std::begin(cyclic),std::end(cyclic)},{0,1,2},{{0,1},{1,2},{0,1,2}});\n\
    }\n\nstd::size_t wide_path() {\n    constexpr int n=121000;\n    // Portal-to-portal\
    \ unit edges span a long chain of enormous weights.\n    const std::vector<int>\
    \ portals{0,30000,60000,90000,120000};\n    std::vector<ForestPortalEdge> e;\n\
    \    for (int u=1;u<n;++u) e.push_back({u-1,u,max_weight});\n    for (std::size_t\
    \ i=1;i<portals.size();++i) e.push_back({portals[i-1],portals[i],1});\n    const\
    \ ForestPortalDistanceIndex g(n,e,portals);\n    assert(g.distance(0,120000)==4);\n\
    \    assert(g.distance(0,n-1)==Dist(4)+Dist(n-1-120000)*max_weight);\n    assert(g.distance(1,2)==max_weight);\n\
    \    const ForestPortalQuery q[]{{0,120000},{120001,120999},{120001,30001},{1,2},{1,60001},{5,5}};\n\
    \    const auto a=g.distances_avoiding(q,portals);\n    assert(!a[0]&&a[1]==Dist(998)*max_weight&&!a[2]&&a[3]==max_weight&&!a[4]&&a[5]==0);\n\
    \    const int block[]{60000};\n    assert(!g.distances_avoiding(q,block)[0]);\
    \ // The removed hub is the only vertex crossing the split.\n    std::mt19937_64\
    \ rng(222110);\n    std::size_t count=0;\n    for (int i=0;i<5500;++i) {\n   \
    \     int u=static_cast<int>(rng()%n),v=static_cast<int>(rng()%n);\n        if\
    \ (u>v) std::swap(u,v);\n        auto best=Dist(v-u)*max_weight;\n        for\
    \ (std::size_t j=0;j<portals.size();++j) for (std::size_t k=0;k<portals.size();++k)\
    \ {\n            const auto legs=std::abs(u-portals[j])+std::abs(v-portals[k]);\n\
    \            const auto transfers=j>k?j-k:k-j;\n            best=std::min(best,Dist(legs)*max_weight+transfers);\n\
    \        }\n        assert(g.distance(u,v)==best);\n        ++count;\n    }\n\
    \    return count;\n}\n\n} // namespace\n\nint main() {\n    boundaries();\n \
    \   std::size_t checks=wide_path();\n    std::mt19937_64 rng(222122);\n    for\
    \ (int rep=0;rep<2500;++rep) {\n        const int n=1+static_cast<int>(rng()%15);\n\
    \        std::vector<int> tree,portal;\n        for (int i=0;i<n;++i) (rng()%4==0?portal:tree).push_back(i);\n\
    \        if (rep%15==0) {portal.insert(portal.end(),tree.begin(),tree.end());tree.clear();}\n\
    \        if (rep%12==0) {tree.insert(tree.end(),portal.begin(),portal.end());portal.clear();}\n\
    \        std::shuffle(portal.begin(),portal.end(),rng);\n        std::vector<bool>\
    \ is_portal(n);\n        for (int v:portal) is_portal[v]=true;\n        std::vector<ForestPortalEdge>\
    \ e;\n        auto weight=[&]() -> std::uint64_t {\n            switch (rng()%5)\
    \ {\n            case 0: return 0;\n            case 1: return max_weight;\n \
    \           case 2: return rng();\n            default:return rng()%10;\n    \
    \        }\n        };\n        for (std::size_t i=1;i<tree.size();++i)\n    \
    \        if (rng()%4) e.push_back({tree[i],tree[rng()%i],weight()});\n       \
    \ for (int u=0;u<n;++u) {\n            if (rng()%3==0) e.push_back({u,u,weight()});\n\
    \            for (int v=u+1;v<n;++v) if ((is_portal[u]||is_portal[v])&&rng()%3)\
    \ {\n                e.push_back({u,v,weight()});\n                if (rng()%8==0)\
    \ e.push_back({v,u,weight()});\n            }\n        }\n        std::vector<std::vector<int>>\
    \ masks{portal};\n        for (int z=0;z<4;++z) {\n            std::vector<int>\
    \ mask;\n            for (int p:portal) if (rng()%2) mask.push_back(p);\n    \
    \        if (z==1&&!mask.empty()) mask.push_back(mask.back());\n            masks.push_back(std::move(mask));\n\
    \        }\n        checks+=check(n,e,portal,masks);\n    }\n    std::cout<<checks<<\"\
    \ exact near-tree distances with and without portal exclusions\\n\";\n}\n"
  dependsOn:
  - fast/graph/ForestPortalDistanceIndex.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/fast_forest_portal_distance_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_forest_portal_distance_index.cpp
layout: document
redirect_from:
- /library/tests/fast_forest_portal_distance_index.cpp
- /library/tests/fast_forest_portal_distance_index.cpp.html
title: tests/fast_forest_portal_distance_index.cpp
---
