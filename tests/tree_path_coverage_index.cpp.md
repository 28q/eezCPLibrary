---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':warning:'
    path: daily/tree/TreePathCoverageIndex.hpp
    title: "\u8907\u6570\u306E\u6728\u4E0A\u30D1\u30B9\u306B\u8986\u308F\u308C\u308B\
      \u9802\u70B9\u30FB\u8FBA\u306E\u9806\u4F4D"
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
  bundledCode: "#line 1 \"tests/tree_path_coverage_index.cpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#line 2 \"daily/tree/TreePathCoverageIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathCoverageIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <memory>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n#line 2 \"daily/tree/VirtualForest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/VirtualForest.hpp.html\n#line\
    \ 7 \"daily/tree/VirtualForest.hpp\"\n#include <tuple>\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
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
    #line 14 \"daily/tree/TreePathCoverageIndex.hpp\"\n\nnamespace eez::daily {\n\n\
    class TreePathCoverageIndex {\n    using S=std::size_t;\n    using Wide=__int128_t;\n\
    \    using Label=std::int64_t;\n    struct Node {S left=0,right=0; int count=0;};\n\
    \    struct Hist {\n        std::vector<Label> labels;\n        std::vector<Node>\
    \ nodes{Node{}};\n        S insert(S root,S l,S r,S pos){\n            const S\
    \ id=nodes.size();\n            const Node old=nodes[root];\n            nodes.push_back(old);++nodes[id].count;\n\
    \            if(r-l>1){\n                const S m=l+(r-l)/2;\n              \
    \  if(pos<m)nodes[id].left=insert(old.left,l,m,pos);\n                else nodes[id].right=insert(old.right,m,r,pos);\n\
    \            }\n            return id;\n        }\n    };\n    struct Term {S\
    \ id; int sign;};\npublic:\n    enum class Mode { vertex, edge };\n    struct\
    \ Path {int u,v;std::uint64_t multiplicity=1;};\n\n    class Coverage {\n    \
    \    friend class TreePathCoverageIndex;\n        std::shared_ptr<const Hist>\
    \ hist_;\n        std::vector<Term> terms_;\n        int size_=0;\n\n        Coverage(std::shared_ptr<const\
    \ Hist> hist,std::vector<Term> terms)\n            :hist_(std::move(hist)),terms_(std::move(terms)){\n\
    \            Wide n=0;\n            for(auto [i,s]:terms_)n+=Wide(s)*hist_->nodes[i].count;\n\
    \            size_=int(n);\n        }\n        void go(std::vector<Term>& active,bool\
    \ right)const{\n            for(auto& t:active)t.id=right?hist_->nodes[t.id].right:hist_->nodes[t.id].left;\n\
    \        }\n        int left_count(const std::vector<Term>& active)const{\n  \
    \          Wide n=0;\n            for(auto [i,s]:active)n+=Wide(s)*hist_->nodes[hist_->nodes[i].left].count;\n\
    \            return int(n);\n        }\n        int count_rank(S bound)const{\n\
    \            S lo=0,hi=hist_->labels.size();\n            if(bound==0 || !size_)return\
    \ 0;\n            if(bound>=hi)return size_;\n            auto active=terms_;\n\
    \            int sum=0;\n            while(hi-lo>1){\n                const S\
    \ mid=lo+(hi-lo)/2;\n                if(bound<=mid){go(active,false);hi=mid;}\n\
    \                else{sum+=left_count(active);go(active,true);lo=mid;}\n     \
    \       }\n            if(bound>lo){\n                Wide extra=0;\n        \
    \        for(auto [i,s]:active)extra+=Wide(s)*hist_->nodes[i].count;\n       \
    \         sum+=int(extra);\n            }\n            return sum;\n        }\n\
    \    public:\n        int size()const{return size_;}\n        int count_below(Label\
    \ value)const{\n            const auto& a=hist_->labels;\n            return count_rank(std::lower_bound(a.begin(),a.end(),value)-a.begin());\n\
    \        }\n        int count_range(Label lo,Label hi)const{\n            if(lo>hi)throw\
    \ std::invalid_argument(\"inverted coverage label range\");\n            return\
    \ count_below(hi)-count_below(lo);\n        }\n        std::optional<Label> kth(int\
    \ k)const{\n            if(k<0 || k>=size_)return std::nullopt;\n            S\
    \ lo=0,hi=hist_->labels.size();\n            auto active=terms_;\n           \
    \ while(hi-lo>1){\n                const S mid=lo+(hi-lo)/2;\n               \
    \ const int lhs=left_count(active);\n                if(k<lhs){go(active,false);hi=mid;}\n\
    \                else{k-=lhs;go(active,true);lo=mid;}\n            }\n       \
    \     return hist_->labels[lo];\n        }\n    };\nprivate:\n    HeavyLightDecomposition\
    \ tree_;\n    Mode mode_;\n    std::vector<int> component_;\n    std::vector<S>\
    \ root_;\n    std::shared_ptr<const Hist> hist_;\n\n    static HeavyLightDecomposition\
    \ make_tree(std::span<const int> parent){\n        if(parent.size()>=S(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"coverage forest too large\");\n       \
    \ const int n=int(parent.size());\n        std::vector<std::pair<int,int>> edges;\n\
    \        edges.reserve(n);\n        for(int v=0;v<n;++v){\n            if(parent[v]<-1\
    \ || parent[v]>=n)throw std::out_of_range(\"coverage parent vertex\");\n     \
    \       edges.emplace_back(parent[v]<0?n:parent[v],v);\n        }\n        return\
    \ HeavyLightDecomposition(n+1,edges,n);\n    }\n    void check(int v)const{\n\
    \        if(v<0 || S(v)>=component_.size())throw std::out_of_range(\"coverage\
    \ endpoint\");\n    }\npublic:\n    TreePathCoverageIndex(std::span<const int>\
    \ parent,std::span<const Label> labels,\n                          Mode mode=Mode::vertex):tree_(make_tree(parent)),mode_(mode)\
    \ {\n        if(labels.size()!=parent.size())throw std::invalid_argument(\"coverage\
    \ label count\");\n        const int n=int(parent.size());\n        component_.resize(n);root_.resize(n+1);\n\
    \        auto hist=std::make_shared<Hist>();\n        for(int v=0;v<n;++v)\n \
    \           if(mode==Mode::vertex || parent[v]>=0)hist->labels.push_back(labels[v]);\n\
    \        auto& vals=hist->labels;\n        std::sort(vals.begin(),vals.end());vals.erase(std::unique(vals.begin(),vals.end()),vals.end());\n\
    \        for(int i=1;i<=n;++i){\n            const int v=tree_.vertex_at(i),p=tree_.parent(v);\n\
    \            component_[v]=p==n?v:component_[p];\n            root_[v]=root_[p];\n\
    \            if(mode==Mode::vertex || p!=n){\n                const S pos=std::lower_bound(vals.begin(),vals.end(),labels[v])-vals.begin();\n\
    \                root_[v]=hist->insert(root_[p],0,vals.size(),pos);\n        \
    \    }\n        }\n        hist_=std::move(hist);\n    }\n\n    Coverage prepare(std::span<const\
    \ Path> paths,std::uint64_t threshold=1)const{\n        if(!threshold)throw std::invalid_argument(\"\
    zero coverage threshold\");\n        std::vector<int> ends;\n        if(paths.size()>S(std::numeric_limits<int>::max())\
    \ || paths.size()>ends.max_size()/3)\n            throw std::length_error(\"too\
    \ many coverage paths\");\n        ends.reserve(3*paths.size());\n        for(auto\
    \ [u,v,m]:paths){\n            check(u);check(v);\n            if(component_[u]!=component_[v])throw\
    \ std::invalid_argument(\"cross-component coverage path\");\n            if(m){ends.push_back(u);ends.push_back(v);ends.push_back(tree_.lca(u,v));}\n\
    \        }\n        const auto vf=make_virtual_forest(int(component_.size()),ends,{},\n\
    \            [&](int v){return component_[v];},[&](int v){return tree_.position(v);},\n\
    \            [&](int v){return tree_.subtree(v).second;},[&](int a,int b){return\
    \ tree_.lca(a,b);});\n        std::vector<Wide> delta(vf.vertices.size()),turn(delta.size());\n\
    \        S i=0;\n        for(auto p:paths)if(p.multiplicity){\n            const\
    \ int u=vf.terminal_index[i++],v=vf.terminal_index[i++],a=vf.terminal_index[i++];\n\
    \            delta[u]+=p.multiplicity;delta[v]+=p.multiplicity;\n            delta[a]-=2*Wide(p.multiplicity);turn[a]+=p.multiplicity;\n\
    \        }\n        std::vector<Term> terms;\n        const auto add=[&](int a,int\
    \ b){\n            if(root_[a]!=root_[b]){terms.push_back({root_[a],1});terms.push_back({root_[b],-1});}\n\
    \        };\n        for(auto j=vf.order.rbegin();j!=vf.order.rend();++j){\n \
    \           const int x=*j,v=vf.vertices[x],p=vf.parent[x];\n            if(p>=0)delta[p]+=delta[x];\n\
    \            if(p>=0 && delta[x]>=Wide(threshold))add(v,vf.vertices[p]);\n   \
    \         else if(mode_==Mode::vertex && delta[x]+turn[x]>=Wide(threshold))add(v,tree_.parent(v));\n\
    \        }\n        return Coverage(hist_,std::move(terms));\n    }\n};\n} //\
    \ namespace eez::daily\n#line 5 \"tests/tree_path_coverage_index.cpp\"\nusing\
    \ I=eez::daily::TreePathCoverageIndex;\nusing U=std::uint64_t;\nint main(){\n\
    \    std::mt19937_64 rng(447);\n    std::uint64_t checks=0,total=0;\n    for(int\
    \ z=0;z<1700;++z){\n        const int n=1+rng()%32;\n        std::vector<int>\
    \ p(n),root(n),depth(n);\n        std::vector<std::int64_t> labels(n);\n     \
    \   for(int v=0;v<n;++v){\n            p[v]=!v||rng()%7==0?-1:int(rng()%v);\n\
    \            root[v]=p[v]<0?v:root[p[v]];\n            depth[v]=p[v]<0?0:depth[p[v]]+1;\n\
    \            labels[v]=rng()%5==0?(rng()%2?INT64_MAX:INT64_MIN):int(rng()%13)-6;\n\
    \        }\n        for(auto mode:{I::Mode::vertex,I::Mode::edge}){\n        \
    \    const I index(p,labels,mode);\n            for(int q=0;q<20;++q,++checks){\n\
    \                std::vector<I::Path> paths;\n                std::vector<__uint128_t>\
    \ counts(n);\n                const U level=q%3?q+1:UINT64_MAX;\n            \
    \    for(unsigned j=0,k=rng()%16;j<k;++j){\n                    int u=rng()%n,v=rng()%n;\n\
    \                    if(root[v]!=root[u])v=root[u];\n                    const\
    \ U m=rng()%4?rng()%7:rng();\n                    paths.push_back({u,v,m});\n\
    \                    while(u!=v){\n                        if(depth[u]<depth[v])std::swap(u,v);\n\
    \                        counts[u]+=m;u=p[u];\n                    }\n       \
    \             if(mode==I::Mode::vertex)counts[u]+=m;\n                }\n    \
    \            std::vector<std::int64_t> want;\n                for(int v=0;v<n;++v)if(counts[v]>=level)want.push_back(labels[v]);\n\
    \                std::sort(want.begin(),want.end());\n                const auto\
    \ r=index.prepare(paths,level);\n                assert(r.size()==int(want.size())\
    \ && !r.kth(-1) && !r.kth(r.size()));\n                for(int i=0;i<r.size();++i,++total)assert(r.kth(i)==want[i]);\n\
    \                for(auto x:{INT64_MIN,std::int64_t(0),INT64_MAX})\n         \
    \           assert(r.count_below(x)==std::lower_bound(want.begin(),want.end(),x)-want.begin());\n\
    \                assert(r.count_range(-2,4)==std::lower_bound(want.begin(),want.end(),4)-std::lower_bound(want.begin(),want.end(),-2));\n\
    \            }\n        }\n    }\n    const int p[]={-1,-1};\n    const std::int64_t\
    \ a[]={5,6};\n    const I::Path self[]={{0,0,UINT64_MAX}};\n    const auto retained=I(p,a).prepare(self,UINT64_MAX);\n\
    \    assert(retained.kth(0)==5);\n    const I index(p,a);\n    try{(void)index.prepare({},0);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    const I::Path cross[]={{0,1,0}};\n    try{(void)index.prepare(cross);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    assert(I({},{}).prepare({}).size()==0);\n   \
    \ std::cout<<checks<<\" prepared requests, \"<<total<<\" sorted labels\\n\";\n\
    }\n"
  code: "#include <cassert>\n#include <iostream>\n#include <random>\n#include \"../daily/tree/TreePathCoverageIndex.hpp\"\
    \nusing I=eez::daily::TreePathCoverageIndex;\nusing U=std::uint64_t;\nint main(){\n\
    \    std::mt19937_64 rng(447);\n    std::uint64_t checks=0,total=0;\n    for(int\
    \ z=0;z<1700;++z){\n        const int n=1+rng()%32;\n        std::vector<int>\
    \ p(n),root(n),depth(n);\n        std::vector<std::int64_t> labels(n);\n     \
    \   for(int v=0;v<n;++v){\n            p[v]=!v||rng()%7==0?-1:int(rng()%v);\n\
    \            root[v]=p[v]<0?v:root[p[v]];\n            depth[v]=p[v]<0?0:depth[p[v]]+1;\n\
    \            labels[v]=rng()%5==0?(rng()%2?INT64_MAX:INT64_MIN):int(rng()%13)-6;\n\
    \        }\n        for(auto mode:{I::Mode::vertex,I::Mode::edge}){\n        \
    \    const I index(p,labels,mode);\n            for(int q=0;q<20;++q,++checks){\n\
    \                std::vector<I::Path> paths;\n                std::vector<__uint128_t>\
    \ counts(n);\n                const U level=q%3?q+1:UINT64_MAX;\n            \
    \    for(unsigned j=0,k=rng()%16;j<k;++j){\n                    int u=rng()%n,v=rng()%n;\n\
    \                    if(root[v]!=root[u])v=root[u];\n                    const\
    \ U m=rng()%4?rng()%7:rng();\n                    paths.push_back({u,v,m});\n\
    \                    while(u!=v){\n                        if(depth[u]<depth[v])std::swap(u,v);\n\
    \                        counts[u]+=m;u=p[u];\n                    }\n       \
    \             if(mode==I::Mode::vertex)counts[u]+=m;\n                }\n    \
    \            std::vector<std::int64_t> want;\n                for(int v=0;v<n;++v)if(counts[v]>=level)want.push_back(labels[v]);\n\
    \                std::sort(want.begin(),want.end());\n                const auto\
    \ r=index.prepare(paths,level);\n                assert(r.size()==int(want.size())\
    \ && !r.kth(-1) && !r.kth(r.size()));\n                for(int i=0;i<r.size();++i,++total)assert(r.kth(i)==want[i]);\n\
    \                for(auto x:{INT64_MIN,std::int64_t(0),INT64_MAX})\n         \
    \           assert(r.count_below(x)==std::lower_bound(want.begin(),want.end(),x)-want.begin());\n\
    \                assert(r.count_range(-2,4)==std::lower_bound(want.begin(),want.end(),4)-std::lower_bound(want.begin(),want.end(),-2));\n\
    \            }\n        }\n    }\n    const int p[]={-1,-1};\n    const std::int64_t\
    \ a[]={5,6};\n    const I::Path self[]={{0,0,UINT64_MAX}};\n    const auto retained=I(p,a).prepare(self,UINT64_MAX);\n\
    \    assert(retained.kth(0)==5);\n    const I index(p,a);\n    try{(void)index.prepare({},0);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    const I::Path cross[]={{0,1,0}};\n    try{(void)index.prepare(cross);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    assert(I({},{}).prepare({}).size()==0);\n   \
    \ std::cout<<checks<<\" prepared requests, \"<<total<<\" sorted labels\\n\";\n\
    }\n"
  dependsOn:
  - daily/tree/TreePathCoverageIndex.hpp
  - daily/tree/VirtualForest.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/tree_path_coverage_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/tree_path_coverage_index.cpp
layout: document
redirect_from:
- /library/tests/tree_path_coverage_index.cpp
- /library/tests/tree_path_coverage_index.cpp.html
title: tests/tree_path_coverage_index.cpp
---
