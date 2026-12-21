---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/SpanningForestSensitivity.hpp
    title: "\u6700\u5C0F\u5168\u57DF\u68EE\u306E\u611F\u5EA6\u5206\u6790"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/spanning_forest_sensitivity.cpp\"\n#include <cassert>\n\
    #include <bit>\n#include <limits>\n#include <random>\n#include <vector>\n#line\
    \ 2 \"daily/graph/SpanningForestSensitivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SpanningForestSensitivity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#line 7 \"daily/graph/SpanningForestSensitivity.hpp\"\
    \n#include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass HeavyLightDecomposition {\npublic:\n    struct Segment\
    \ { int l,r; bool reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 15 \"daily/graph/SpanningForestSensitivity.hpp\"\
    \n\nnamespace eez::daily {\nclass SpanningForestSensitivity {\npublic:\n    using\
    \ Wide=__int128_t;\n    struct Edge{int u,v; std::int64_t weight;};\n    // Relative\
    \ to forest(); -1,-1 means retain it unchanged.\n    struct Change{Wide cost;\
    \ int add,remove;};\nprivate:\n    struct DSU {\n        std::vector<int> parent,size,top;\n\
    \        explicit DSU(int n):parent(n),size(n,1),top(n) {\n            std::iota(parent.begin(),parent.end(),0);\n\
    \            std::iota(top.begin(),top.end(),0);\n        }\n        int find(int\
    \ v) {\n            while(v!=parent[v]) {parent[v]=parent[parent[v]];v=parent[v];}\n\
    \            return v;\n        }\n        bool merge(int a,int b) {\n       \
    \     a=find(a);b=find(b);\n            if(a==b) return false;\n            const\
    \ int t=top[b];\n            if(size[a]<size[b]) std::swap(a,b);\n           \
    \ parent[b]=a;size[a]+=size[b];top[a]=t;\n            return true;\n        }\n\
    \    };\n    struct Pair{int first=-1,second=-1;};\n    std::vector<Edge> edges_;\n\
    \    std::vector<int> forest_,replacement_,path_max_;\n    std::vector<bool> selected_;\n\
    \    Wide cost_=0;\n    std::optional<Change> strict_;\n\n    void check(int i)\
    \ const {\n        if(i<0 || std::size_t(i)>=edges_.size()) throw std::out_of_range(\"\
    forest edge ID\");\n    }\n    void offer(Pair& r,int e) const {\n        if(e<0)\
    \ return;\n        const auto w=edges_[e].weight;\n        if(r.first<0 || w>edges_[r.first].weight)\
    \ {r.second=r.first;r.first=e;}\n        else if(w==edges_[r.first].weight) r.first=std::min(r.first,e);\n\
    \        else if(r.second<0 || w>edges_[r.second].weight) r.second=e;\n      \
    \  else if(w==edges_[r.second].weight) r.second=std::min(r.second,e);\n    }\n\
    \    Pair combine(Pair a,Pair b) const {offer(a,b.first);offer(a,b.second);return\
    \ a;}\n    static bool before(Change a,Change b) {\n        return std::tie(a.cost,a.add,a.remove)<std::tie(b.cost,b.add,b.remove);\n\
    \    }\n    Change exchange(int a,int b) const {\n        return {cost_+Wide(edges_[a].weight)-edges_[b].weight,a,b};\n\
    \    }\npublic:\n    SpanningForestSensitivity(int n,std::span<const Edge> edges)\
    \ {\n        if(n<0) throw std::invalid_argument(\"negative forest vertex count\"\
    );\n        if(n==std::numeric_limits<int>::max() ||\n           edges.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"forest sensitivity graph too large\");\n\
    \        edges_.assign(edges.begin(),edges.end());\n        const auto m=edges.size();\n\
    \        replacement_.assign(m,-1);path_max_.assign(m,-1);selected_.assign(m,false);\n\
    \        std::vector<int> ids(m);\n        std::iota(ids.begin(),ids.end(),0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b){\n            return\
    \ std::tie(edges[a].weight,a)<std::tie(edges[b].weight,b);\n        });\n    \
    \    DSU dsu(n);\n        std::vector<std::pair<int,int>> tree;\n        tree.reserve(n);\n\
    \        for(int e:ids) {\n            const auto [u,v,w]=edges[e];\n        \
    \    if(u<0 || v<0 || u>=n || v>=n) throw std::out_of_range(\"forest endpoint\"\
    );\n            if(dsu.merge(u,v)) {\n                selected_[e]=true;forest_.push_back(e);cost_+=w;tree.emplace_back(u,v);\n\
    \            }\n        }\n        for(int v=0;v<n;++v) if(dsu.find(v)==v) tree.emplace_back(n,v);\n\
    \        const HeavyLightDecomposition hld(n+1,tree,n);\n        std::vector<int>\
    \ incoming(n+1,-1);\n        const std::size_t count=std::size_t(n)+1;\n     \
    \   if(count>std::vector<Pair>().max_size()/2) throw std::length_error(\"forest\
    \ fold too large\");\n        std::vector<Pair> seg(2*count);\n        for(int\
    \ e:forest_) {\n            const auto [u,v,w]=edges[e];\n            const int\
    \ child=hld.parent(u)==v?u:v;\n            incoming[child]=e;\n            seg[count+hld.position(child)].first=e;\n\
    \        }\n        for(std::size_t i=count;--i;) seg[i]=combine(seg[i*2],seg[i*2+1]);\n\
    \        DSU skip(n+1);\n        for(int e:ids) if(!selected_[e]) {\n        \
    \    const auto [u,v,w]=edges[e];\n            if(u==v) continue;\n          \
    \  Pair path;\n            hld.for_each_path(u,v,[&](auto s){\n              \
    \  for(std::size_t l=count+s.l,r=count+s.r;l<r;l/=2,r/=2) {\n                \
    \    if(l%2) path=combine(path,seg[l++]);\n                    if(r%2) path=combine(path,seg[--r]);\n\
    \                }\n            },true);\n            path_max_[e]=path.first;\n\
    \            const int lower=edges_[path.first].weight<w?path.first:path.second;\n\
    \            if(lower>=0) {\n                const auto c=exchange(e,lower);\n\
    \                if(!strict_ || before(c,*strict_)) strict_=c;\n            }\n\
    \            const int stop=hld.lca(u,v), depth=hld.depth(stop);\n           \
    \ for(int x:{u,v}) {\n                for(int a=skip.top[skip.find(x)];hld.depth(a)>depth;a=skip.top[skip.find(x)])\
    \ {\n                    replacement_[incoming[a]]=e;\n                    skip.merge(a,hld.parent(a));\n\
    \                }\n            }\n        }\n    }\n    Wide cost() const {return\
    \ cost_;}\n    std::span<const int> forest() const {return forest_;}\n    std::optional<Change>\
    \ strict_second() const {return strict_;}\n    std::optional<Change> forced(int\
    \ e) const {\n        check(e);\n        if(selected_[e]) return Change{cost_,-1,-1};\n\
    \        if(path_max_[e]<0) return std::nullopt;\n        return exchange(e,path_max_[e]);\n\
    \    }\n    std::optional<Change> forbidden(int e) const {\n        check(e);\n\
    \        if(!selected_[e]) return Change{cost_,-1,-1};\n        if(replacement_[e]<0)\
    \ return std::nullopt;\n        return exchange(replacement_[e],e);\n    }\n \
    \   Change reweighted(int e,std::int64_t w) const {\n        auto a=forced(e),b=forbidden(e);\n\
    \        if(!a) return *b;\n        a->cost+=Wide(w)-edges_[e].weight;\n     \
    \   return !b || before(*a,*b)?*a:*b;\n    }\n};\n} // namespace eez::daily\n\
    #line 7 \"tests/spanning_forest_sensitivity.cpp\"\nusing F=eez::daily::SpanningForestSensitivity;\n\
    using W=F::Wide;\n\nint main(){\n    std::mt19937 rng(89031);\n    for(int t=0;t<4800;++t){\n\
    \        const int n=1+rng()%7,m=rng()%11;\n        std::vector<F::Edge> es;\n\
    \        for(int j=0;j<m;++j) es.push_back({int(rng()%n),int(rng()%n),int(rng()%13)-6});\n\
    \        const F f(n,es);\n        unsigned base=0;\n        for(int e:f.forest())\
    \ base|=1U<<e;\n        std::vector<std::pair<unsigned,W>> bases;\n        for(unsigned\
    \ s=0;s<(1U<<m);++s){\n            if(std::popcount(s)!=std::popcount(base)) continue;\n\
    \            std::vector<int> cc(n);\n            std::iota(cc.begin(),cc.end(),0);\n\
    \            W z=0;\n            bool ok=true;\n            for(int j=0;j<m;++j)if(s>>j&1){\n\
    \                const auto[u,v,w]=es[j];\n                if(cc[u]==cc[v]){ok=false;break;}\n\
    \                const int from=cc[u],to=cc[v];\n                for(int& x:cc)if(x==from)x=to;\n\
    \                z+=w;\n            }\n            if(ok) {\n                for(auto\
    \ [u,v,w]:es) assert(cc[u]==cc[v]);\n                bases.emplace_back(s,z);\n\
    \            }\n        }\n        auto query=[&](int e,int mode,int w){\n   \
    \         std::optional<W> best;\n            for(auto [s,c]:bases) {\n      \
    \          if(mode==0 && c<=f.cost()) continue;\n                if(mode==1 &&\
    \ !(s>>e&1)) continue;\n                if(mode==2 && (s>>e&1)) continue;\n  \
    \              if(mode==3 && (s>>e&1)) c+=w-es[e].weight;\n                if(!best\
    \ || c<*best) best=c;\n            }\n            const auto r=mode==0?f.strict_second():mode==1?f.forced(e):mode==2?f.forbidden(e):\n\
    \                std::optional<F::Change>(f.reweighted(e,w));\n            assert(bool(best)==bool(r));\n\
    \            if(!r)return;\n            assert(*best==r->cost);\n            unsigned\
    \ witness=base;\n            if(r->remove>=0){assert(witness>>r->remove&1);witness^=1U<<r->remove;}\n\
    \            if(r->add>=0){assert(!(witness>>r->add&1));witness|=1U<<r->add;}\n\
    \            bool ok=false;\n            for(auto [s,c]:bases)if(s==witness){\n\
    \                if(mode==1) assert(s>>e&1);\n                if(mode==2) assert(!(s>>e&1));\n\
    \                if(mode==3 && (s>>e&1)) c+=w-es[e].weight;\n                ok=c==*best;\n\
    \            }\n            assert(ok);\n        };\n        for(auto [s,c]:bases)\
    \ assert(c>=f.cost());\n        query(0,0,0);\n        for(int j=0;j<m;++j) {\n\
    \            query(j,1,0);query(j,2,0);\n            for(int w:{-8,-1,0,3,9})query(j,3,w);\n\
    \        }\n    }\n    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const F::Edge wide[]={{0,1,lo},{1,2,lo},{0,2,hi}};\n    const F f(3,wide);\n\
    \    assert(f.cost()==W(lo)*2 && f.strict_second()->cost==W(lo)+hi);\n    assert(f.reweighted(2,lo).cost==W(lo)*2);\n\
    \    assert(F(0,{}).forest().empty());\n    try{(void)f.forced(3);assert(false);}catch(const\
    \ std::out_of_range&){}\n    constexpr int n=510000;\n    std::vector<F::Edge>\
    \ es;\n    es.reserve(n+1);\n    for(int i=1;i<n;++i) es.push_back({i-1,i,-1});\n\
    \    es.push_back({0,n-1,1});es.push_back({0,0,-2});\n    const F large(n,es);\n\
    \    assert(large.cost()==1-n && large.forbidden(n/2)->cost==3-n &&\n        \
    \   large.strict_second()->cost==3-n && !large.forced(n));\n}\n"
  code: "#include <cassert>\n#include <bit>\n#include <limits>\n#include <random>\n\
    #include <vector>\n#include \"../daily/graph/SpanningForestSensitivity.hpp\"\n\
    using F=eez::daily::SpanningForestSensitivity;\nusing W=F::Wide;\n\nint main(){\n\
    \    std::mt19937 rng(89031);\n    for(int t=0;t<4800;++t){\n        const int\
    \ n=1+rng()%7,m=rng()%11;\n        std::vector<F::Edge> es;\n        for(int j=0;j<m;++j)\
    \ es.push_back({int(rng()%n),int(rng()%n),int(rng()%13)-6});\n        const F\
    \ f(n,es);\n        unsigned base=0;\n        for(int e:f.forest()) base|=1U<<e;\n\
    \        std::vector<std::pair<unsigned,W>> bases;\n        for(unsigned s=0;s<(1U<<m);++s){\n\
    \            if(std::popcount(s)!=std::popcount(base)) continue;\n           \
    \ std::vector<int> cc(n);\n            std::iota(cc.begin(),cc.end(),0);\n   \
    \         W z=0;\n            bool ok=true;\n            for(int j=0;j<m;++j)if(s>>j&1){\n\
    \                const auto[u,v,w]=es[j];\n                if(cc[u]==cc[v]){ok=false;break;}\n\
    \                const int from=cc[u],to=cc[v];\n                for(int& x:cc)if(x==from)x=to;\n\
    \                z+=w;\n            }\n            if(ok) {\n                for(auto\
    \ [u,v,w]:es) assert(cc[u]==cc[v]);\n                bases.emplace_back(s,z);\n\
    \            }\n        }\n        auto query=[&](int e,int mode,int w){\n   \
    \         std::optional<W> best;\n            for(auto [s,c]:bases) {\n      \
    \          if(mode==0 && c<=f.cost()) continue;\n                if(mode==1 &&\
    \ !(s>>e&1)) continue;\n                if(mode==2 && (s>>e&1)) continue;\n  \
    \              if(mode==3 && (s>>e&1)) c+=w-es[e].weight;\n                if(!best\
    \ || c<*best) best=c;\n            }\n            const auto r=mode==0?f.strict_second():mode==1?f.forced(e):mode==2?f.forbidden(e):\n\
    \                std::optional<F::Change>(f.reweighted(e,w));\n            assert(bool(best)==bool(r));\n\
    \            if(!r)return;\n            assert(*best==r->cost);\n            unsigned\
    \ witness=base;\n            if(r->remove>=0){assert(witness>>r->remove&1);witness^=1U<<r->remove;}\n\
    \            if(r->add>=0){assert(!(witness>>r->add&1));witness|=1U<<r->add;}\n\
    \            bool ok=false;\n            for(auto [s,c]:bases)if(s==witness){\n\
    \                if(mode==1) assert(s>>e&1);\n                if(mode==2) assert(!(s>>e&1));\n\
    \                if(mode==3 && (s>>e&1)) c+=w-es[e].weight;\n                ok=c==*best;\n\
    \            }\n            assert(ok);\n        };\n        for(auto [s,c]:bases)\
    \ assert(c>=f.cost());\n        query(0,0,0);\n        for(int j=0;j<m;++j) {\n\
    \            query(j,1,0);query(j,2,0);\n            for(int w:{-8,-1,0,3,9})query(j,3,w);\n\
    \        }\n    }\n    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const F::Edge wide[]={{0,1,lo},{1,2,lo},{0,2,hi}};\n    const F f(3,wide);\n\
    \    assert(f.cost()==W(lo)*2 && f.strict_second()->cost==W(lo)+hi);\n    assert(f.reweighted(2,lo).cost==W(lo)*2);\n\
    \    assert(F(0,{}).forest().empty());\n    try{(void)f.forced(3);assert(false);}catch(const\
    \ std::out_of_range&){}\n    constexpr int n=510000;\n    std::vector<F::Edge>\
    \ es;\n    es.reserve(n+1);\n    for(int i=1;i<n;++i) es.push_back({i-1,i,-1});\n\
    \    es.push_back({0,n-1,1});es.push_back({0,0,-2});\n    const F large(n,es);\n\
    \    assert(large.cost()==1-n && large.forbidden(n/2)->cost==3-n &&\n        \
    \   large.strict_second()->cost==3-n && !large.forced(n));\n}\n"
  dependsOn:
  - daily/graph/SpanningForestSensitivity.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/spanning_forest_sensitivity.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/spanning_forest_sensitivity.cpp
layout: document
redirect_from:
- /library/tests/spanning_forest_sensitivity.cpp
- /library/tests/spanning_forest_sensitivity.cpp.html
title: tests/spanning_forest_sensitivity.cpp
---
