---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/cograph_cotree.cpp
    title: benchmarks/cograph_cotree.cpp
  - icon: ':warning:'
    path: tests/cograph_cotree.cpp
    title: tests/cograph_cotree.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/CographCotree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CographCotree.hpp
  bundledCode: "#line 2 \"fast/graph/CographCotree.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/CographCotree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Leaves 0..n-1\
    \ are original vertices. Every internal node combines earlier\n// nodes by disjoint\
    \ union (join=false) or by joining every cross pair.\nclass CographCotree {\n\
    public:\n    struct Node { int left=-1,right=-1; bool join=false; };\n    struct\
    \ WeightedChoice { std::int64_t weight=0; std::vector<int> vertices; };\n    struct\
    \ Coloring { int color_count=0; std::vector<int> color; };\nprivate:\n    int\
    \ n_,root_;\n    std::vector<Node> nodes_;\n    CographCotree(int n,int root,std::vector<Node>\
    \ nodes)\n        :n_(n),root_(root),nodes_(std::move(nodes)) {}\n    friend std::optional<CographCotree>\
    \ cograph_cotree(int,std::span<const std::pair<int,int>>);\n\n    WeightedChoice\
    \ weighted(std::span<const std::int64_t> weights,bool clique) const {\n      \
    \  if(weights.size()!=static_cast<std::size_t>(n_))\n            throw std::invalid_argument(\"\
    cotree vertex weight count\");\n        if(root_<0) return {};\n        std::vector<std::int64_t>\
    \ dp(nodes_.size());\n        for(int u=0;u<n_;++u) dp[u]=std::max<std::int64_t>(0,weights[u]);\n\
    \        for(std::size_t u=n_;u<nodes_.size();++u) {\n            const auto [a,b,join]=nodes_[u];\n\
    \            if(join!=clique) dp[u]=std::max(dp[a],dp[b]);\n            else {\n\
    \                if(dp[a]>std::numeric_limits<std::int64_t>::max()-dp[b])\n  \
    \                  throw std::overflow_error(\"cotree optimum exceeds INT64_MAX\"\
    );\n                dp[u]=dp[a]+dp[b];\n            }\n        }\n        WeightedChoice\
    \ ans{dp[root_],{}};\n        std::vector<int> stack{root_};\n        while(!stack.empty())\
    \ {\n            const int u=stack.back();stack.pop_back();\n            if(!dp[u])\
    \ continue;\n            if(u<n_) {ans.vertices.push_back(u);continue;}\n    \
    \        const auto [a,b,join]=nodes_[u];\n            if(join==clique) {stack.push_back(b);stack.push_back(a);}\n\
    \            else stack.push_back(dp[a]>=dp[b]?a:b);\n        }\n        return\
    \ ans;\n    }\npublic:\n    int root() const noexcept {return root_;}\n    int\
    \ vertex_count() const noexcept {return n_;}\n    std::span<const Node> nodes()\
    \ const noexcept {return nodes_;}\n    WeightedChoice maximum_weight_clique(std::span<const\
    \ std::int64_t> w) const {return weighted(w,true);}\n    WeightedChoice maximum_weight_independent_set(std::span<const\
    \ std::int64_t> w) const {return weighted(w,false);}\n    Coloring coloring()\
    \ const {\n        if(root_<0) return {};\n        std::vector<int> dp(nodes_.size(),1);\n\
    \        for(std::size_t u=n_;u<nodes_.size();++u) {\n            const auto [a,b,join]=nodes_[u];\n\
    \            dp[u]=join?dp[a]+dp[b]:std::max(dp[a],dp[b]);\n        }\n      \
    \  Coloring ans{dp[root_],std::vector<int>(n_)};\n        std::vector<std::pair<int,int>>\
    \ stack{{root_,0}};\n        while(!stack.empty()) {\n            const auto [u,first]=stack.back();stack.pop_back();\n\
    \            if(u<n_) {ans.color[u]=first;continue;}\n            const auto [a,b,join]=nodes_[u];\n\
    \            stack.emplace_back(a,first);stack.emplace_back(b,first+(join?dp[a]:0));\n\
    \        }\n        return ans;\n    }\n};\n\nnamespace cograph_detail {\nusing\
    \ Graph=std::vector<std::vector<int>>;\nstruct Sweep {std::vector<int> order,size;};\n\
    \n// Stable ordered partition refinement. In the complemented sweep move\n// original\
    \ neighbors to the right: this avoids enumerating any nonedges.\ninline Sweep\
    \ sweep(const Graph& g,const std::vector<int>& priority,bool complement) {\n \
    \   const int n=static_cast<int>(g.size());\n    struct Block {\n        int head=-1,tail=-1,prev=-1,next=-1,size=0,last=-1,dst=-1,moves=0;\n\
    \    };\n    std::vector<Block> blocks(1);\n    blocks.reserve(n); // each split\
    \ spends one unit of sum(size-1) over live blocks\n    blocks[0].head=priority.front();blocks[0].tail=priority.back();blocks[0].size=n;\n\
    \    std::vector<int> prev(n,-1),next(n,-1),group(n);\n    for(int i=1;i<n;++i)\
    \ {prev[priority[i]]=priority[i-1];next[priority[i-1]]=priority[i];}\n    Graph\
    \ reordered;\n    if(complement) {\n        reordered.resize(n);\n        for(int\
    \ u=0;u<n;++u) reordered[u].reserve(g[u].size());\n        for(int v:priority)\
    \ for(int u:g[v]) reordered[u].push_back(v);\n    }\n    const Graph& ordered=complement?reordered:g;\n\
    \    int front=0;\n    const auto erase=[&](int k,int v) {\n        auto& b=blocks[k];\n\
    \        if(prev[v]==-1) b.head=next[v];else next[prev[v]]=next[v];\n        if(next[v]==-1)\
    \ b.tail=prev[v];else prev[next[v]]=prev[v];\n        --b.size;\n    };\n    const\
    \ auto append=[&](int k,int v) {\n        auto& b=blocks[k];\n        if(b.tail==-1)\
    \ b.head=v;else next[b.tail]=v;\n        prev[v]=b.tail;next[v]=-1;b.tail=v;++b.size;\n\
    \    };\n    Sweep r; r.order.reserve(n);r.size.reserve(n);\n    std::vector<int>\
    \ touched;\n    for(int step=0;step<n;++step) {\n        const int k=front,u=blocks[k].head;\n\
    \        r.order.push_back(u);r.size.push_back(blocks[k].size);\n        erase(k,u);group[u]=-1;\n\
    \        if(!blocks[k].size) {\n            front=blocks[k].next;\n          \
    \  if(front!=-1) blocks[front].prev=-1;\n        }\n        touched.clear();\n\
    \        for(int v:ordered[u]) {\n            const int j=group[v];\n        \
    \    if(j==-1) continue;\n            auto& b=blocks[j];\n            if(b.last!=step)\
    \ {b.last=step;b.moves=0;b.dst=-1;touched.push_back(j);}\n            ++b.moves;\n\
    \        }\n        for(int j:touched) {\n            auto& b=blocks[j];\n   \
    \         if(b.size==b.moves) continue;\n            const int z=b.dst=static_cast<int>(blocks.size());\n\
    \            const int l=complement?j:b.prev, rgt=complement?b.next:j;\n     \
    \       blocks.emplace_back();blocks[z].prev=l;blocks[z].next=rgt;\n         \
    \   if(l==-1) front=z;else blocks[l].next=z;\n            if(rgt!=-1) blocks[rgt].prev=z;\n\
    \        }\n        for(int v:ordered[u]) {\n            const int j=group[v];\n\
    \            if(j==-1 || blocks[j].dst==-1) continue;\n            const int z=blocks[j].dst;\n\
    \            erase(j,v);append(z,v);group[v]=z;\n        }\n    }\n    return\
    \ r;\n}\n\ninline bool represents(const Graph& g,std::size_t m,int root,\n   \
    \                    const std::vector<CographCotree::Node>& tree) {\n    const\
    \ int n=static_cast<int>(g.size());\n    const auto size=tree.size();\n    std::vector<int>\
    \ parent(size,-1),sub(size,1),heavy(size,-1),depth(size),head(size);\n    std::uint64_t\
    \ implied=0;\n    for(std::size_t u=n;u<size;++u) {\n        const auto [a,b,join]=tree[u];\n\
    \        parent[a]=parent[b]=static_cast<int>(u);\n        sub[u]=sub[a]+sub[b];heavy[u]=sub[a]>sub[b]?a:b;\n\
    \        if(join) implied+=static_cast<std::uint64_t>(sub[a])*static_cast<std::uint64_t>(sub[b]);\n\
    \    }\n    if(implied!=m) return false;\n    head[root]=root;\n    for(int u=root;u>=n;--u)\
    \ {\n        const auto [a,b,join]=tree[u];\n        head[a]=heavy[u]==a?head[u]:a;head[b]=heavy[u]==b?head[u]:b;\n\
    \        depth[a]=depth[b]=depth[u]+1;\n    }\n    const auto lca=[&](int a,int\
    \ b) {\n        while(head[a]!=head[b]) {\n            if(depth[head[a]]<depth[head[b]])\
    \ std::swap(a,b);\n            a=parent[head[a]];\n        }\n        return depth[a]<depth[b]?a:b;\n\
    \    };\n    for(int u=0;u<n;++u) for(int v:g[u])\n        if(u<v && !tree[lca(u,v)].join)\
    \ return false;\n    return true;\n}\n} // namespace cograph_detail\n\n// Nullopt\
    \ means a non-cograph, not malformed input. No induced P4 witness is returned.\n\
    inline std::optional<CographCotree> cograph_cotree(int n,std::span<const std::pair<int,int>>\
    \ edges) {\n    if(n<0) throw std::invalid_argument(\"negative cograph vertex\
    \ count\");\n    if(n>std::numeric_limits<int>::max()/2)\n        throw std::length_error(\"\
    too many cograph vertices for signed node ids\");\n    cograph_detail::Graph g(n);\n\
    \    {\n        cograph_detail::Graph unsorted(n);\n        for(auto [u,v]:edges)\
    \ {\n            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"cograph\
    \ endpoint\");\n            if(u==v) throw std::invalid_argument(\"cograph requires\
    \ a simple graph\");\n            unsorted[u].push_back(v);unsorted[v].push_back(u);\n\
    \        }\n        for(int u=0;u<n;++u) g[u].reserve(unsorted[u].size());\n \
    \       // Order adjacency by scanning vertex IDs rather than sorting each list.\n\
    \        for(int v=0;v<n;++v) for(int u:unsorted[v]) {\n            if(!g[u].empty()\
    \ && g[u].back()==v)\n                throw std::invalid_argument(\"parallel cograph\
    \ edge\");\n            g[u].push_back(v);\n        }\n    }\n    if(!n) return\
    \ CographCotree(0,-1,{});\n    std::vector<int> id(n);std::iota(id.begin(),id.end(),0);\n\
    \    auto f=cograph_detail::sweep(g,id,false);\n    auto r=cograph_detail::sweep(g,f.order,true);\n\
    \    const auto adj=[&](int u,int v) {return std::binary_search(g[u].begin(),g[u].end(),v);};\n\
    \    cograph_detail::Graph x(n),y(n),children(n);\n    // Maximal child slices\
    \ of each search prefix; omit the eligible\n    // first child according to the\
    \ sweep's adjacency rule.\n    const auto sub_slices=[&](const cograph_detail::Sweep&\
    \ s,bool reverse,cograph_detail::Graph& out) {\n        for(int i=0;i<n;++i) {\n\
    \            const int u=s.order[i],end=i+s.size[i];\n            int j=i+1;\n\
    \            if(j<end && adj(u,s.order[j])!=reverse) j+=s.size[j];\n         \
    \   for(;j<end;j+=s.size[j]) out[u].push_back(s.order[j]);\n            if(j!=end)\
    \ return false;\n        }\n        return true;\n    };\n    if(!sub_slices(f,false,x)\
    \ || !sub_slices(r,true,y)) return std::nullopt;\n    std::vector<int> order{f.order.front()};\n\
    \    std::vector<bool> seen(n),first_join(n);\n    seen[order.front()]=true;\n\
    \    for(std::size_t i=0;i<order.size();++i) {\n        const int u=order[i];\n\
    \        const auto a=x[u].size(),b=y[u].size();\n        if(!a && !b) continue;\n\
    \        const bool join=!a || (b && !adj(x[u].front(),y[u].front()));\n     \
    \   if(join ? (b!=a && b!=a+1) : (a!=b && a!=b+1)) return std::nullopt;\n    \
    \    first_join[u]=join;\n        std::size_t k[2]{};\n        for(std::size_t\
    \ j=0;j<a+b;++j) {\n            const bool mode=join^bool(j&1);\n            const\
    \ auto& list=mode?y[u]:x[u];\n            if(k[mode]>=list.size()) return std::nullopt;\n\
    \            const int v=list[k[mode]++];\n            if(seen[v]) return std::nullopt;\n\
    \            seen[v]=true;order.push_back(v);children[u].push_back(v);\n     \
    \   }\n    }\n    if(order.size()!=static_cast<std::size_t>(n)) return std::nullopt;\n\
    \    std::vector<CographCotree::Node> nodes(n);\n    nodes.reserve(static_cast<std::size_t>(2*n-1));\n\
    \    for(auto it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n\
    \        int p=u;bool join=first_join[u];\n        for(int v:children[u]) {\n\
    \            nodes.push_back({p,id[v],join});\n            p=static_cast<int>(nodes.size())-1;join=!join;\n\
    \        }\n        id[u]=p;\n    }\n    const int root=id[order.front()];\n \
    \   // Candidate leaves each appear once. Check every supplied edge and that\n\
    \    // the tree implies no additional edges; never trust the two sweeps alone.\n\
    \    if(!cograph_detail::represents(g,edges.size(),root,nodes)) return std::nullopt;\n\
    \    return CographCotree(n,root,std::move(nodes));\n}\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CographCotree.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/CographCotree.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Leaves 0..n-1 are\
    \ original vertices. Every internal node combines earlier\n// nodes by disjoint\
    \ union (join=false) or by joining every cross pair.\nclass CographCotree {\n\
    public:\n    struct Node { int left=-1,right=-1; bool join=false; };\n    struct\
    \ WeightedChoice { std::int64_t weight=0; std::vector<int> vertices; };\n    struct\
    \ Coloring { int color_count=0; std::vector<int> color; };\nprivate:\n    int\
    \ n_,root_;\n    std::vector<Node> nodes_;\n    CographCotree(int n,int root,std::vector<Node>\
    \ nodes)\n        :n_(n),root_(root),nodes_(std::move(nodes)) {}\n    friend std::optional<CographCotree>\
    \ cograph_cotree(int,std::span<const std::pair<int,int>>);\n\n    WeightedChoice\
    \ weighted(std::span<const std::int64_t> weights,bool clique) const {\n      \
    \  if(weights.size()!=static_cast<std::size_t>(n_))\n            throw std::invalid_argument(\"\
    cotree vertex weight count\");\n        if(root_<0) return {};\n        std::vector<std::int64_t>\
    \ dp(nodes_.size());\n        for(int u=0;u<n_;++u) dp[u]=std::max<std::int64_t>(0,weights[u]);\n\
    \        for(std::size_t u=n_;u<nodes_.size();++u) {\n            const auto [a,b,join]=nodes_[u];\n\
    \            if(join!=clique) dp[u]=std::max(dp[a],dp[b]);\n            else {\n\
    \                if(dp[a]>std::numeric_limits<std::int64_t>::max()-dp[b])\n  \
    \                  throw std::overflow_error(\"cotree optimum exceeds INT64_MAX\"\
    );\n                dp[u]=dp[a]+dp[b];\n            }\n        }\n        WeightedChoice\
    \ ans{dp[root_],{}};\n        std::vector<int> stack{root_};\n        while(!stack.empty())\
    \ {\n            const int u=stack.back();stack.pop_back();\n            if(!dp[u])\
    \ continue;\n            if(u<n_) {ans.vertices.push_back(u);continue;}\n    \
    \        const auto [a,b,join]=nodes_[u];\n            if(join==clique) {stack.push_back(b);stack.push_back(a);}\n\
    \            else stack.push_back(dp[a]>=dp[b]?a:b);\n        }\n        return\
    \ ans;\n    }\npublic:\n    int root() const noexcept {return root_;}\n    int\
    \ vertex_count() const noexcept {return n_;}\n    std::span<const Node> nodes()\
    \ const noexcept {return nodes_;}\n    WeightedChoice maximum_weight_clique(std::span<const\
    \ std::int64_t> w) const {return weighted(w,true);}\n    WeightedChoice maximum_weight_independent_set(std::span<const\
    \ std::int64_t> w) const {return weighted(w,false);}\n    Coloring coloring()\
    \ const {\n        if(root_<0) return {};\n        std::vector<int> dp(nodes_.size(),1);\n\
    \        for(std::size_t u=n_;u<nodes_.size();++u) {\n            const auto [a,b,join]=nodes_[u];\n\
    \            dp[u]=join?dp[a]+dp[b]:std::max(dp[a],dp[b]);\n        }\n      \
    \  Coloring ans{dp[root_],std::vector<int>(n_)};\n        std::vector<std::pair<int,int>>\
    \ stack{{root_,0}};\n        while(!stack.empty()) {\n            const auto [u,first]=stack.back();stack.pop_back();\n\
    \            if(u<n_) {ans.color[u]=first;continue;}\n            const auto [a,b,join]=nodes_[u];\n\
    \            stack.emplace_back(a,first);stack.emplace_back(b,first+(join?dp[a]:0));\n\
    \        }\n        return ans;\n    }\n};\n\nnamespace cograph_detail {\nusing\
    \ Graph=std::vector<std::vector<int>>;\nstruct Sweep {std::vector<int> order,size;};\n\
    \n// Stable ordered partition refinement. In the complemented sweep move\n// original\
    \ neighbors to the right: this avoids enumerating any nonedges.\ninline Sweep\
    \ sweep(const Graph& g,const std::vector<int>& priority,bool complement) {\n \
    \   const int n=static_cast<int>(g.size());\n    struct Block {\n        int head=-1,tail=-1,prev=-1,next=-1,size=0,last=-1,dst=-1,moves=0;\n\
    \    };\n    std::vector<Block> blocks(1);\n    blocks.reserve(n); // each split\
    \ spends one unit of sum(size-1) over live blocks\n    blocks[0].head=priority.front();blocks[0].tail=priority.back();blocks[0].size=n;\n\
    \    std::vector<int> prev(n,-1),next(n,-1),group(n);\n    for(int i=1;i<n;++i)\
    \ {prev[priority[i]]=priority[i-1];next[priority[i-1]]=priority[i];}\n    Graph\
    \ reordered;\n    if(complement) {\n        reordered.resize(n);\n        for(int\
    \ u=0;u<n;++u) reordered[u].reserve(g[u].size());\n        for(int v:priority)\
    \ for(int u:g[v]) reordered[u].push_back(v);\n    }\n    const Graph& ordered=complement?reordered:g;\n\
    \    int front=0;\n    const auto erase=[&](int k,int v) {\n        auto& b=blocks[k];\n\
    \        if(prev[v]==-1) b.head=next[v];else next[prev[v]]=next[v];\n        if(next[v]==-1)\
    \ b.tail=prev[v];else prev[next[v]]=prev[v];\n        --b.size;\n    };\n    const\
    \ auto append=[&](int k,int v) {\n        auto& b=blocks[k];\n        if(b.tail==-1)\
    \ b.head=v;else next[b.tail]=v;\n        prev[v]=b.tail;next[v]=-1;b.tail=v;++b.size;\n\
    \    };\n    Sweep r; r.order.reserve(n);r.size.reserve(n);\n    std::vector<int>\
    \ touched;\n    for(int step=0;step<n;++step) {\n        const int k=front,u=blocks[k].head;\n\
    \        r.order.push_back(u);r.size.push_back(blocks[k].size);\n        erase(k,u);group[u]=-1;\n\
    \        if(!blocks[k].size) {\n            front=blocks[k].next;\n          \
    \  if(front!=-1) blocks[front].prev=-1;\n        }\n        touched.clear();\n\
    \        for(int v:ordered[u]) {\n            const int j=group[v];\n        \
    \    if(j==-1) continue;\n            auto& b=blocks[j];\n            if(b.last!=step)\
    \ {b.last=step;b.moves=0;b.dst=-1;touched.push_back(j);}\n            ++b.moves;\n\
    \        }\n        for(int j:touched) {\n            auto& b=blocks[j];\n   \
    \         if(b.size==b.moves) continue;\n            const int z=b.dst=static_cast<int>(blocks.size());\n\
    \            const int l=complement?j:b.prev, rgt=complement?b.next:j;\n     \
    \       blocks.emplace_back();blocks[z].prev=l;blocks[z].next=rgt;\n         \
    \   if(l==-1) front=z;else blocks[l].next=z;\n            if(rgt!=-1) blocks[rgt].prev=z;\n\
    \        }\n        for(int v:ordered[u]) {\n            const int j=group[v];\n\
    \            if(j==-1 || blocks[j].dst==-1) continue;\n            const int z=blocks[j].dst;\n\
    \            erase(j,v);append(z,v);group[v]=z;\n        }\n    }\n    return\
    \ r;\n}\n\ninline bool represents(const Graph& g,std::size_t m,int root,\n   \
    \                    const std::vector<CographCotree::Node>& tree) {\n    const\
    \ int n=static_cast<int>(g.size());\n    const auto size=tree.size();\n    std::vector<int>\
    \ parent(size,-1),sub(size,1),heavy(size,-1),depth(size),head(size);\n    std::uint64_t\
    \ implied=0;\n    for(std::size_t u=n;u<size;++u) {\n        const auto [a,b,join]=tree[u];\n\
    \        parent[a]=parent[b]=static_cast<int>(u);\n        sub[u]=sub[a]+sub[b];heavy[u]=sub[a]>sub[b]?a:b;\n\
    \        if(join) implied+=static_cast<std::uint64_t>(sub[a])*static_cast<std::uint64_t>(sub[b]);\n\
    \    }\n    if(implied!=m) return false;\n    head[root]=root;\n    for(int u=root;u>=n;--u)\
    \ {\n        const auto [a,b,join]=tree[u];\n        head[a]=heavy[u]==a?head[u]:a;head[b]=heavy[u]==b?head[u]:b;\n\
    \        depth[a]=depth[b]=depth[u]+1;\n    }\n    const auto lca=[&](int a,int\
    \ b) {\n        while(head[a]!=head[b]) {\n            if(depth[head[a]]<depth[head[b]])\
    \ std::swap(a,b);\n            a=parent[head[a]];\n        }\n        return depth[a]<depth[b]?a:b;\n\
    \    };\n    for(int u=0;u<n;++u) for(int v:g[u])\n        if(u<v && !tree[lca(u,v)].join)\
    \ return false;\n    return true;\n}\n} // namespace cograph_detail\n\n// Nullopt\
    \ means a non-cograph, not malformed input. No induced P4 witness is returned.\n\
    inline std::optional<CographCotree> cograph_cotree(int n,std::span<const std::pair<int,int>>\
    \ edges) {\n    if(n<0) throw std::invalid_argument(\"negative cograph vertex\
    \ count\");\n    if(n>std::numeric_limits<int>::max()/2)\n        throw std::length_error(\"\
    too many cograph vertices for signed node ids\");\n    cograph_detail::Graph g(n);\n\
    \    {\n        cograph_detail::Graph unsorted(n);\n        for(auto [u,v]:edges)\
    \ {\n            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"cograph\
    \ endpoint\");\n            if(u==v) throw std::invalid_argument(\"cograph requires\
    \ a simple graph\");\n            unsorted[u].push_back(v);unsorted[v].push_back(u);\n\
    \        }\n        for(int u=0;u<n;++u) g[u].reserve(unsorted[u].size());\n \
    \       // Order adjacency by scanning vertex IDs rather than sorting each list.\n\
    \        for(int v=0;v<n;++v) for(int u:unsorted[v]) {\n            if(!g[u].empty()\
    \ && g[u].back()==v)\n                throw std::invalid_argument(\"parallel cograph\
    \ edge\");\n            g[u].push_back(v);\n        }\n    }\n    if(!n) return\
    \ CographCotree(0,-1,{});\n    std::vector<int> id(n);std::iota(id.begin(),id.end(),0);\n\
    \    auto f=cograph_detail::sweep(g,id,false);\n    auto r=cograph_detail::sweep(g,f.order,true);\n\
    \    const auto adj=[&](int u,int v) {return std::binary_search(g[u].begin(),g[u].end(),v);};\n\
    \    cograph_detail::Graph x(n),y(n),children(n);\n    // Maximal child slices\
    \ of each search prefix; omit the eligible\n    // first child according to the\
    \ sweep's adjacency rule.\n    const auto sub_slices=[&](const cograph_detail::Sweep&\
    \ s,bool reverse,cograph_detail::Graph& out) {\n        for(int i=0;i<n;++i) {\n\
    \            const int u=s.order[i],end=i+s.size[i];\n            int j=i+1;\n\
    \            if(j<end && adj(u,s.order[j])!=reverse) j+=s.size[j];\n         \
    \   for(;j<end;j+=s.size[j]) out[u].push_back(s.order[j]);\n            if(j!=end)\
    \ return false;\n        }\n        return true;\n    };\n    if(!sub_slices(f,false,x)\
    \ || !sub_slices(r,true,y)) return std::nullopt;\n    std::vector<int> order{f.order.front()};\n\
    \    std::vector<bool> seen(n),first_join(n);\n    seen[order.front()]=true;\n\
    \    for(std::size_t i=0;i<order.size();++i) {\n        const int u=order[i];\n\
    \        const auto a=x[u].size(),b=y[u].size();\n        if(!a && !b) continue;\n\
    \        const bool join=!a || (b && !adj(x[u].front(),y[u].front()));\n     \
    \   if(join ? (b!=a && b!=a+1) : (a!=b && a!=b+1)) return std::nullopt;\n    \
    \    first_join[u]=join;\n        std::size_t k[2]{};\n        for(std::size_t\
    \ j=0;j<a+b;++j) {\n            const bool mode=join^bool(j&1);\n            const\
    \ auto& list=mode?y[u]:x[u];\n            if(k[mode]>=list.size()) return std::nullopt;\n\
    \            const int v=list[k[mode]++];\n            if(seen[v]) return std::nullopt;\n\
    \            seen[v]=true;order.push_back(v);children[u].push_back(v);\n     \
    \   }\n    }\n    if(order.size()!=static_cast<std::size_t>(n)) return std::nullopt;\n\
    \    std::vector<CographCotree::Node> nodes(n);\n    nodes.reserve(static_cast<std::size_t>(2*n-1));\n\
    \    for(auto it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n\
    \        int p=u;bool join=first_join[u];\n        for(int v:children[u]) {\n\
    \            nodes.push_back({p,id[v],join});\n            p=static_cast<int>(nodes.size())-1;join=!join;\n\
    \        }\n        id[u]=p;\n    }\n    const int root=id[order.front()];\n \
    \   // Candidate leaves each appear once. Check every supplied edge and that\n\
    \    // the tree implies no additional edges; never trust the two sweeps alone.\n\
    \    if(!cograph_detail::represents(g,edges.size(),root,nodes)) return std::nullopt;\n\
    \    return CographCotree(n,root,std::move(nodes));\n}\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/CographCotree.hpp
  requiredBy:
  - benchmarks/cograph_cotree.cpp
  - tests/cograph_cotree.cpp
  timestamp: '2026-12-22 12:44:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/CographCotree.hpp
layout: document
title: "\u30B3\u30B0\u30E9\u30D5\u306E\u5224\u5B9A\u30FB\u975E\u4EA4\u548C\u3068\u7D50\
  \u5408\u306E\u5206\u89E3\u6728\uFF08cotree\uFF09"
---

## 問題

単純無向グラフが与えられる。どの 4 頂点を選んでも、その誘導部分グラフが長さ 3 の道 $P_4$ にならないかを判定する。該当するグラフ（カグラフ）は、1 頂点から次の 2 操作だけで構成できる。

- **非交和**：左右の間に辺を張らない。
- **結合**：左の全頂点と右の全頂点の間に辺を張る。

この分解を一度求めると、重みを変えながら最大クリーク・最大独立集合を解いたり、最小色数の彩色を構成したりできる。

## API

- `eez::fast::cograph_cotree(n, edges)`：頂点番号は $0,\ldots,n-1$。辺の順序・端点順は任意。カグラフなら `optional<CographCotree>` に分解木、そうでなければ `nullopt`。失敗時の $P_4$ の頂点は返さない。
- `vertex_count()` は入力頂点数。`root()` と `nodes()`：空グラフの根は −1。葉の番号は元の頂点番号と同じで `left=right=-1`。他のノードは自分より小さい番号の `left,right` を合成する。`join` が真なら結合、偽なら非交和。同種の操作は二分木上で連続してもよく、正規形ではない。
- `maximum_weight_clique(weights)`、`maximum_weight_independent_set(weights)`：頂点ごとの符号付き 64 bit 重みを渡し、`weight`（最大和）と `vertices`（選んだ入力頂点）を得る。空集合を許す。最適値が `INT64_MAX` を超える場合は `overflow_error`。
- `coloring()`：`color_count` と、頂点ごとの 0 始まりの色 `color`。空グラフは 0 色。
- 負の頂点数、自己ループ、重複辺、重み配列の長さ違いは `invalid_argument`。不正な端点は `out_of_range`。内部番号に `int` を使うため $$n>\texttt{INT\_MAX}/2$$ は `length_error`。

~~~cpp
#include "fast/graph/CographCotree.hpp"
#include <cassert>
int main() {
    using E=std::pair<int,int>;
    const E edges[]{ {0,2}, {0,3}, {1,2}, {1,3} };
    const auto tree=eez::fast::cograph_cotree(4,edges);
    assert(tree && tree->nodes().size()==7);
    const std::int64_t weights[]{ 2,5,6,-1 };
    assert(tree->maximum_weight_clique(weights).weight==11);
    assert(tree->maximum_weight_independent_set(weights).weight==7);
    assert(tree->coloring().color_count==2);
}
~~~

## 計算量

頂点数 $N$、辺数 $M$。構築は $O((N+M)\log N)$ 時間、$O(N+M)$ 空間（$N\le1$ は定数時間）。補グラフの辺一覧や隣接行列は作らない。構築後に残す分解木と、各最適化 API の時間・作業領域は $O(N)$。

## 仕組み

LexBFS は、処理済み頂点へのつながり方を辞書順で比較する探索。1 回目を元のグラフ、2 回目を補グラフで行い、2 回目の同順位では 1 回目で早かったものを選ぶ。未処理頂点のグループを分けるとき、元の隣接頂点を右側へ動かせば、補グラフを列挙せずに 2 回目の探索ができる。この 2 つの探索で生じたグループの入れ子から、非交和・結合を交互に組み合わせて木の候補を作る。

作った木は別に検証する。どの頂点対も、それらの最小共通祖先が結合なら辺を持つ。入力全辺でこれを確かめ、さらに結合ノードごとの「左の葉数 × 右の葉数」の総和が $M$ と一致することを確認する。入力辺を全部含み、余分な辺が 1 本もない場合だけ採用する。最小共通祖先には Heavy-Light 分解を使う。

最大重みクリークでは非交和なら片側の良い方、結合なら左右を足す。独立集合ではこの役割が逆。彩色では非交和なら色を再利用し、結合なら左右で別の色を使う。

参考：[Bretscher–Corneil–Habib–Paul, A Simple Linear Time LexBFS Cograph Recognition Algorithm](https://doi.org/10.1137/060664690)。本実装は論文の COTREE 構築と別に、入力辺・辺数の照合を行うため、論文と同じ線形時間は主張しない。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回の中央値。入力辺の生成を除き、同じ辺リストから判定と分解木の構築まで測定した。比較実装は連結成分と補グラフの連結成分による再帰分解で、疎な隣接リスト版と隣接行列版を用意した。

| 入力 | 再帰・隣接リスト | 再帰・隣接行列 | 本実装 |
|---|---:|---:|---:|
| 深い閾値グラフ、800 頂点・16 万辺 | 1,000 ms | 5.62 ms | 7.76 ms |
| 均衡した分解、800 頂点・106,704 辺 | 8.27 ms | 1.41 ms | 12.31 ms |
| 完全グラフ、800 頂点 | 4.53 ms | 1.84 ms | 14.77 ms |
| マッチング、10,000 頂点 | 2.79 ms | 未計測 | 5.83 ms |
| カグラフでない乱択疎グラフ、16,000 頂点 | 7.18 ms | 未計測 | 20.16 ms |

再帰・隣接リスト版は深い分解で同じ辺を何度も調べる。それを抑え、隣接行列を持たずに分解木を構築できる点がこの実装の利点。均衡した分解や、この規模の密グラフでは速い方が別にある。[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/cograph_cotree.cpp)。
