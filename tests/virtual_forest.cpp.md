---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':warning:'
    path: daily/tree/VirtualForest.hpp
    title: "\u4EEE\u60F3\u68EE\u3068\u5411\u304D\u4ED8\u304D\u7D4C\u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/virtual_forest.cpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <numeric>\n#include <random>\n#line 2 \"daily/tree/VirtualForest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/VirtualForest.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#line 6 \"daily/tree/HeavyLightDecomposition.hpp\"\n#include\
    \ <limits>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\n\nnamespace eez::daily\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 11 \"daily/tree/VirtualForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct VirtualForest {\n    std::vector<int> vertices,parent,terminal_index,order;\n\
    \n    template<class Emit>\n    void for_each_edge(Emit emit) const {\n      \
    \  for(int child:order)\n            if(const int p=parent[child];p>=0)\n    \
    \            emit(p,child,vertices[p],vertices[child]);\n    }\n};\n\n// The oracle\
    \ uses one preorder and subtree end convention per component.\ntemplate<class\
    \ Component,class Preorder,class SubtreeEnd,class LCA>\nVirtualForest make_virtual_forest(int\
    \ n,std::span<const int> terminals,\n                                  std::span<const\
    \ int> anchors,\n                                  Component component,Preorder\
    \ preorder,SubtreeEnd subtree_end,LCA lca) {\n    if(n<0)throw std::invalid_argument(\"\
    negative virtual forest size\");\n    using Key=std::tuple<int,int,int>; // component,\
    \ preorder, original vertex\n    const auto key=[&](int v) ->Key{\n        if(v<0\
    \ || v>=n)throw std::out_of_range(\"virtual forest vertex\");\n        return\
    \ {component(v),preorder(v),v};\n    };\n    std::vector<Key> nodes,roots;\n \
    \   roots.reserve(anchors.size());\n    for(int v:anchors)roots.push_back(key(v));\n\
    \    const auto unique_sort=[](auto& a){\n        std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    };\n    unique_sort(roots);\n    for(std::size_t i=1;i<roots.size();++i)\n\
    \        if(std::get<0>(roots[i-1])==std::get<0>(roots[i]))\n            throw\
    \ std::invalid_argument(\"multiple reroot anchors in one component\");\n    if(terminals.size()>nodes.max_size()-roots.size())\n\
    \        throw std::length_error(\"too many virtual terminals\");\n    nodes.reserve(terminals.size()+roots.size());\n\
    \    for(int v:terminals)nodes.push_back(key(v));\n    nodes.insert(nodes.end(),roots.begin(),roots.end());\n\
    \    unique_sort(nodes);\n    const auto count=nodes.size();\n    for(std::size_t\
    \ i=1;i<count;++i){\n        const auto [p,pi,u]=nodes[i-1];\n        const auto\
    \ [q,qi,v]=nodes[i];\n        if(p==q) {\n            const auto a=key(lca(u,v));\n\
    \            if(std::get<0>(a)!=p) throw std::invalid_argument(\"invalid virtual\
    \ forest LCA\");\n            nodes.push_back(a);\n        }\n    }\n    unique_sort(nodes);\n\
    \    VirtualForest out;\n    out.vertices.reserve(nodes.size());out.parent.reserve(nodes.size());out.order.reserve(nodes.size());\n\
    \    std::vector<int> stack;\n    std::size_t anchor=0;\n    for(std::size_t l=0;l<nodes.size();){\n\
    \        const auto group=std::get<0>(nodes[l]);\n        const bool reroot=anchor<roots.size()\
    \ && std::get<0>(roots[anchor])==group;\n        std::size_t r=l;\n        stack.clear();\n\
    \        while(r<nodes.size() && std::get<0>(nodes[r])==group){\n            const\
    \ auto [c,pos,v]=nodes[r];\n            while(!stack.empty() && subtree_end(out.vertices[stack.back()])<=pos)stack.pop_back();\n\
    \            out.vertices.push_back(v);\n            out.parent.push_back(stack.empty()?-1:stack.back());\n\
    \            stack.push_back(int(r++));\n        }\n        if(!reroot) {\n  \
    \          for(auto i=l;i<r;++i)out.order.push_back(int(i));\n        }else{\n\
    \            const int root=int(std::lower_bound(nodes.begin()+l,nodes.begin()+r,roots[anchor++])-nodes.begin());\n\
    \            // Reverse just the original root-to-anchor path, then traverse.\n\
    \            int previous=-1;\n            for(int v=root;v>=0;){\n          \
    \      const int next=out.parent[v];out.parent[v]=previous;previous=v;v=next;\n\
    \            }\n            std::vector<std::vector<int>> children(r-l);\n   \
    \         for(auto i=l;i<r;++i)if(out.parent[i]>=0)children[out.parent[i]-l].push_back(int(i));\n\
    \            stack.clear();stack.push_back(root);\n            while(!stack.empty()){\n\
    \                const int x=stack.back();stack.pop_back();out.order.push_back(x);\n\
    \                for(auto i=children[x-l].rbegin();i!=children[x-l].rend();++i)stack.push_back(*i);\n\
    \            }\n        }\n        l=r;\n    }\n    out.terminal_index.reserve(terminals.size());\n\
    \    for(int v:terminals)\n        out.terminal_index.push_back(int(std::lower_bound(nodes.begin(),nodes.end(),key(v))-nodes.begin()));\n\
    \    return out;\n}\n\ninline VirtualForest make_virtual_forest(const HeavyLightDecomposition&\
    \ hld,\n                                         std::span<const int> terminals,\n\
    \                                         std::span<const int> anchors={}) {\n\
    \    return make_virtual_forest(hld.size(),terminals,anchors,[](int){return 0;},\n\
    \        [&](int v){return hld.position(v);},[&](int v){return hld.subtree(v).second;},\n\
    \        [&](int u,int v){return hld.lca(u,v);});\n}\n\n} // namespace eez::daily\n\
    #line 6 \"tests/virtual_forest.cpp\"\nusing namespace eez::daily;\n\nint main(){\n\
    \    std::mt19937 rng(4775);\n    std::uint64_t maps=0,compact_edges=0,paths=0;\n\
    \    for(int t=0;t<4300;++t){\n        const int n=rng()%35;\n        std::vector<int>\
    \ par(n),dep(n),c(n),tin(n),tout(n),roots,anchors,term;\n        std::vector<std::vector<int>>\
    \ g(n),children(n);\n        for(int u=0;u<n;++u){\n            if(!u || rng()%5==0){par[u]=u;c[u]=u;roots.push_back(u);}\n\
    \            else{\n                const int v=rng()%u;\n                par[u]=v;dep[u]=dep[v]+1;c[u]=c[v];\n\
    \                g[u].push_back(v);g[v].push_back(u);children[v].push_back(u);\n\
    \            }\n        }\n        int timer=0;\n        const auto dfs=[&](auto&&\
    \ self,int u)->void{\n            tin[u]=timer++;\n            for(int v:children[u])self(self,v);\n\
    \            tout[u]=timer;\n        };\n        for(int v:roots)dfs(dfs,v);\n\
    \        std::vector<int> pin(n,-1);\n        for(int u=0;u<n;++u)if(pin[c[u]]<0\
    \ && rng()%9==0){anchors.push_back(u);pin[c[u]]=u;}\n        if(n)for(unsigned\
    \ j=0,k=rng()%45;j<k;++j)term.push_back(rng()%n);\n        const auto lca=[&](int\
    \ u,int v){\n            assert(c[u]==c[v]);\n            while(u!=v)if(dep[u]>=dep[v])u=par[u];else\
    \ v=par[v];\n            return u;\n        };\n        const auto path=[](const\
    \ auto& graph,int u,int v){\n            if(u==v)return std::vector<int>{u};\n\
    \            std::vector<int> previous(graph.size(),-1),todo{u};\n           \
    \ previous[u]=u;\n            for(std::size_t j=0;j<todo.size();++j)\n       \
    \         for(int w:graph[todo[j]])if(previous[w]<0){previous[w]=todo[j];todo.push_back(w);}\n\
    \            assert(previous[v]>=0);\n            std::vector<int> p{v};\n   \
    \         while(p.back()!=u)p.push_back(previous[p.back()]);\n            std::reverse(p.begin(),p.end());return\
    \ p;\n        };\n        const auto vl=make_virtual_forest(n,term,anchors,[&](int\
    \ v){return c[v];},\n            [&](int v){return tin[v];},[&](int v){return\
    \ tout[v];},lca);\n        assert(vl.terminal_index.size()==term.size());\n  \
    \      for(std::size_t j=0;j<term.size();++j,++maps)assert(vl.vertices[vl.terminal_index[j]]==term[j]);\n\
    \        const auto k=vl.vertices.size();\n        std::vector<std::vector<int>>\
    \ small(k);\n        std::vector<unsigned> used(n),want(n);\n        std::vector<int>\
    \ first(n,-1);\n        std::vector<bool> seen(k);\n        for(int u:vl.order){\n\
    \            assert(!seen[u]);seen[u]=true;\n            const int v=vl.parent[u],orig=vl.vertices[u];\n\
    \            if(v<0 && pin[c[orig]]>=0)assert(orig==pin[c[orig]]);\n         \
    \   if(v>=0)assert(seen[v]);\n        }\n        vl.for_each_edge([&](int a,int\
    \ b,int u,int v){\n            ++compact_edges;\n            small[a].push_back(b);small[b].push_back(a);\n\
    \            const auto p=path(g,u,v);\n            for(std::size_t i=1;i<p.size();++i)\n\
    \                assert(++used[dep[p[i]]>dep[p[i-1]]?p[i]:p[i-1]]==1);\n     \
    \       if(pin[c[u]]>=0)\n                assert(path(g,pin[c[u]],u).size()<path(g,pin[c[u]],v).size());\n\
    \        });\n        for(int v:anchors)term.push_back(v);\n        for(int v:term){\n\
    \            int& a=first[c[v]];\n            if(a<0)a=v;\n            const auto\
    \ p=path(g,a,v);\n            for(std::size_t i=1;i<p.size();++i)want[dep[p[i]]>dep[p[i-1]]?p[i]:p[i-1]]=1;\n\
    \        }\n        assert(used==want);\n        if(k)for(int j=0;j<40;++j){\n\
    \            const unsigned a=rng()%k,b=rng()%k;\n            const int u=vl.vertices[a],v=vl.vertices[b];\n\
    \            if(c[u]!=c[v])continue;\n            const auto p=path(small,a,b);\n\
    \            std::vector<int> combined{u};\n            for(std::size_t i=1;i<p.size();++i){\n\
    \                const auto segment=path(g,vl.vertices[p[i-1]],vl.vertices[p[i]]);\n\
    \                combined.insert(combined.end(),segment.begin()+1,segment.end());\n\
    \            }\n            assert(combined==path(g,u,v));++paths;\n        }\n\
    \    }\n    std::cout<<maps<<\" maps, \"<<compact_edges<<\" edges, \"<<paths<<\"\
    \ directed paths\\n\";\n    const std::pair<int,int> edges[]={{0,1},{1,2}};\n\
    \    const HeavyLightDecomposition tree(3,edges);\n    const int v[]={0,2}, duplicate[]={1,1};\n\
    \    assert(make_virtual_forest(tree,{},duplicate).vertices==std::vector<int>{1});\n\
    \    try{(void)make_virtual_forest(tree,{},v);assert(false);}catch(const std::invalid_argument&){}\n\
    \    const int bad[]={3};\n    try{(void)make_virtual_forest(tree,bad);assert(false);}catch(const\
    \ std::out_of_range&){}\n}\n"
  code: "#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include \"../daily/tree/VirtualForest.hpp\"\nusing namespace eez::daily;\n\n\
    int main(){\n    std::mt19937 rng(4775);\n    std::uint64_t maps=0,compact_edges=0,paths=0;\n\
    \    for(int t=0;t<4300;++t){\n        const int n=rng()%35;\n        std::vector<int>\
    \ par(n),dep(n),c(n),tin(n),tout(n),roots,anchors,term;\n        std::vector<std::vector<int>>\
    \ g(n),children(n);\n        for(int u=0;u<n;++u){\n            if(!u || rng()%5==0){par[u]=u;c[u]=u;roots.push_back(u);}\n\
    \            else{\n                const int v=rng()%u;\n                par[u]=v;dep[u]=dep[v]+1;c[u]=c[v];\n\
    \                g[u].push_back(v);g[v].push_back(u);children[v].push_back(u);\n\
    \            }\n        }\n        int timer=0;\n        const auto dfs=[&](auto&&\
    \ self,int u)->void{\n            tin[u]=timer++;\n            for(int v:children[u])self(self,v);\n\
    \            tout[u]=timer;\n        };\n        for(int v:roots)dfs(dfs,v);\n\
    \        std::vector<int> pin(n,-1);\n        for(int u=0;u<n;++u)if(pin[c[u]]<0\
    \ && rng()%9==0){anchors.push_back(u);pin[c[u]]=u;}\n        if(n)for(unsigned\
    \ j=0,k=rng()%45;j<k;++j)term.push_back(rng()%n);\n        const auto lca=[&](int\
    \ u,int v){\n            assert(c[u]==c[v]);\n            while(u!=v)if(dep[u]>=dep[v])u=par[u];else\
    \ v=par[v];\n            return u;\n        };\n        const auto path=[](const\
    \ auto& graph,int u,int v){\n            if(u==v)return std::vector<int>{u};\n\
    \            std::vector<int> previous(graph.size(),-1),todo{u};\n           \
    \ previous[u]=u;\n            for(std::size_t j=0;j<todo.size();++j)\n       \
    \         for(int w:graph[todo[j]])if(previous[w]<0){previous[w]=todo[j];todo.push_back(w);}\n\
    \            assert(previous[v]>=0);\n            std::vector<int> p{v};\n   \
    \         while(p.back()!=u)p.push_back(previous[p.back()]);\n            std::reverse(p.begin(),p.end());return\
    \ p;\n        };\n        const auto vl=make_virtual_forest(n,term,anchors,[&](int\
    \ v){return c[v];},\n            [&](int v){return tin[v];},[&](int v){return\
    \ tout[v];},lca);\n        assert(vl.terminal_index.size()==term.size());\n  \
    \      for(std::size_t j=0;j<term.size();++j,++maps)assert(vl.vertices[vl.terminal_index[j]]==term[j]);\n\
    \        const auto k=vl.vertices.size();\n        std::vector<std::vector<int>>\
    \ small(k);\n        std::vector<unsigned> used(n),want(n);\n        std::vector<int>\
    \ first(n,-1);\n        std::vector<bool> seen(k);\n        for(int u:vl.order){\n\
    \            assert(!seen[u]);seen[u]=true;\n            const int v=vl.parent[u],orig=vl.vertices[u];\n\
    \            if(v<0 && pin[c[orig]]>=0)assert(orig==pin[c[orig]]);\n         \
    \   if(v>=0)assert(seen[v]);\n        }\n        vl.for_each_edge([&](int a,int\
    \ b,int u,int v){\n            ++compact_edges;\n            small[a].push_back(b);small[b].push_back(a);\n\
    \            const auto p=path(g,u,v);\n            for(std::size_t i=1;i<p.size();++i)\n\
    \                assert(++used[dep[p[i]]>dep[p[i-1]]?p[i]:p[i-1]]==1);\n     \
    \       if(pin[c[u]]>=0)\n                assert(path(g,pin[c[u]],u).size()<path(g,pin[c[u]],v).size());\n\
    \        });\n        for(int v:anchors)term.push_back(v);\n        for(int v:term){\n\
    \            int& a=first[c[v]];\n            if(a<0)a=v;\n            const auto\
    \ p=path(g,a,v);\n            for(std::size_t i=1;i<p.size();++i)want[dep[p[i]]>dep[p[i-1]]?p[i]:p[i-1]]=1;\n\
    \        }\n        assert(used==want);\n        if(k)for(int j=0;j<40;++j){\n\
    \            const unsigned a=rng()%k,b=rng()%k;\n            const int u=vl.vertices[a],v=vl.vertices[b];\n\
    \            if(c[u]!=c[v])continue;\n            const auto p=path(small,a,b);\n\
    \            std::vector<int> combined{u};\n            for(std::size_t i=1;i<p.size();++i){\n\
    \                const auto segment=path(g,vl.vertices[p[i-1]],vl.vertices[p[i]]);\n\
    \                combined.insert(combined.end(),segment.begin()+1,segment.end());\n\
    \            }\n            assert(combined==path(g,u,v));++paths;\n        }\n\
    \    }\n    std::cout<<maps<<\" maps, \"<<compact_edges<<\" edges, \"<<paths<<\"\
    \ directed paths\\n\";\n    const std::pair<int,int> edges[]={{0,1},{1,2}};\n\
    \    const HeavyLightDecomposition tree(3,edges);\n    const int v[]={0,2}, duplicate[]={1,1};\n\
    \    assert(make_virtual_forest(tree,{},duplicate).vertices==std::vector<int>{1});\n\
    \    try{(void)make_virtual_forest(tree,{},v);assert(false);}catch(const std::invalid_argument&){}\n\
    \    const int bad[]={3};\n    try{(void)make_virtual_forest(tree,bad);assert(false);}catch(const\
    \ std::out_of_range&){}\n}\n"
  dependsOn:
  - daily/tree/VirtualForest.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/virtual_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/virtual_forest.cpp
layout: document
redirect_from:
- /library/tests/virtual_forest.cpp
- /library/tests/virtual_forest.cpp.html
title: tests/virtual_forest.cpp
---
