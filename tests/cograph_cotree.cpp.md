---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/graph/CographCotree.hpp
    title: "\u30B3\u30B0\u30E9\u30D5\u306E\u5224\u5B9A\u30FB\u975E\u4EA4\u548C\u3068\
      \u7D50\u5408\u306E\u5206\u89E3\u6728\uFF08cotree\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    return CographCotree(n,root,std::move(nodes));\n}\n\n} // namespace eez::fast\n\
    #line 3 \"tests/cograph_cotree.cpp\"\n#include <array>\n#include <cassert>\n#line\
    \ 8 \"tests/cograph_cotree.cpp\"\n#include <random>\n#line 11 \"tests/cograph_cotree.cpp\"\
    \nusing E=std::pair<int,int>;\nusing Edges=std::vector<E>;\nusing M=std::vector<std::vector<bool>>;\n\
    using W=std::int64_t;\nusing Tree=eez::fast::CographCotree;\nusing eez::fast::cograph_cotree;\n\
    \ntemplate<class Error,class F> static void rejects(F f) {\n    bool pass=false;try\
    \ {f();} catch(const Error&){pass=true;}assert(pass);\n}\nstatic bool p4free(const\
    \ M& g) {\n    const int n=static_cast<int>(g.size());\n    for(int a=0;a<n;++a)\
    \ for(int b=0;b<a;++b)\n        for(int c=0;c<b;++c) for(int d=0;d<c;++d) {\n\
    \            std::array<int,4> v{a,b,c,d},degree{};\n            for(int i=0;i<4;++i)\
    \ for(int j=0;j<i;++j)\n                if(g[v[i]][v[j]]) {++degree[i];++degree[j];}\n\
    \            std::sort(degree.begin(),degree.end());\n            if(degree==std::array<int,4>{1,1,2,2})\
    \ return false;\n        }\n    return true;\n}\nstatic int colors(const M& g)\
    \ {\n    const int n=static_cast<int>(g.size());\n    std::vector<int> mark(n);\n\
    \    const auto visit=[&](auto&& self,int i,int k)->bool {\n        if(i==n) return\
    \ true;\n        for(int c=0;c<k;++c) {\n            bool ok=true;\n         \
    \   for(int j=0;j<i;++j) if(g[i][j] && mark[j]==c) {ok=false;break;}\n       \
    \     if(ok) {mark[i]=c;if(self(self,i+1,k)) return true;}\n        }\n      \
    \  return false;\n    };\n    for(int k=0;k<n;++k) if(visit(visit,0,k)) return\
    \ k;\n    return n;\n}\nstatic void cover(int n,const Edges& edges,bool exhaustive)\
    \ {\n    M expected(n,std::vector<bool>(n));\n    for(auto [u,v]:edges) expected[u][v]=expected[v][u]=true;\n\
    \    const auto t=cograph_cotree(n,edges);\n    assert(bool(t)==p4free(expected));\n\
    \    if(!t) return;\n    assert(t->vertex_count()==n);\n    if(!n) {\n       \
    \ assert(t->root()==-1 && t->nodes().empty() && t->coloring().color_count==0);\n\
    \        assert(t->maximum_weight_clique({}).vertices.empty());\n        return;\n\
    \    }\n    assert(t->root()==2*n-2 && t->nodes().size()==static_cast<std::size_t>(2*n-1));\n\
    \    const auto ns=t->nodes();\n    std::vector<std::vector<int>> leaves(ns.size());\n\
    \    M implied(n,std::vector<bool>(n));\n    for(int u=0;u<n;++u) {assert(ns[u].left==-1\
    \ && ns[u].right==-1);leaves[u]={u};}\n    for(int u=n;u<=t->root();++u) {\n \
    \       const auto [a,b,join]=ns[u];\n        assert(0<=a && a<u && 0<=b && b<u);\n\
    \        for(int x:leaves[a]) for(int y:leaves[b]) {\n            assert(x!=y\
    \ && !implied[x][y]);\n            implied[x][y]=implied[y][x]=join;\n       \
    \ }\n        leaves[u]=leaves[a];leaves[u].insert(leaves[u].end(),leaves[b].begin(),leaves[b].end());\n\
    \    }\n    assert(expected==implied && leaves.back().size()==static_cast<std::size_t>(n));\n\
    \    const auto col=t->coloring();\n    assert(col.color.size()==static_cast<std::size_t>(n));\n\
    \    for(int u=0;u<n;++u) {\n        assert(0<=col.color[u] && col.color[u]<col.color_count);\n\
    \        for(int v=0;v<u;++v) if(expected[u][v]) assert(col.color[u]!=col.color[v]);\n\
    \    }\n    if(!exhaustive) return;\n    assert(col.color_count==colors(expected));\n\
    \    std::vector<W> weights(n);\n    for(int i=0;i<n;++i) weights[i]=(int(edges.size())+i*13)%25-12;\n\
    \    for(bool clique:{false,true}) {\n        const auto got=clique?t->maximum_weight_clique(weights):t->maximum_weight_independent_set(weights);\n\
    \        W best=0;\n        for(unsigned s=0;s<(1u<<n);++s) {\n            W w=0;bool\
    \ ok=true;\n            for(int u=0;u<n;++u) if(s>>u&1) {\n                w+=weights[u];\n\
    \                for(int v=0;v<u;++v) if((s>>v&1) && expected[u][v]!=clique) ok=false;\n\
    \            }\n            if(ok) best=std::max(best,w);\n        }\n       \
    \ W actual=0;std::vector<bool> used(n);\n        for(int u:got.vertices) {\n \
    \           assert(0<=u && u<n && !used[u]);\n            actual+=weights[u];\n\
    \            for(int v=0;v<n;++v) if(used[v]) assert(expected[u][v]==clique);\n\
    \            used[u]=true;\n        }\n        assert(actual==got.weight && got.weight==best);\n\
    \    }\n}\nint main() {\n    rejects<std::invalid_argument>([]{cograph_cotree(-1,{});});\n\
    \    rejects<std::length_error>([]{cograph_cotree(std::numeric_limits<int>::max(),{});});\n\
    \    rejects<std::out_of_range>([]{cograph_cotree(2,Edges{{0,2}});});\n    rejects<std::invalid_argument>([]{cograph_cotree(2,Edges{{1,1}});});\n\
    \    rejects<std::invalid_argument>([]{cograph_cotree(3,Edges{{1,2},{2,1}});});\n\
    \    assert(!cograph_cotree(4,Edges{{0,1},{1,2},{2,3}}));\n    const auto pair=cograph_cotree(2,Edges{{0,1}}),independent=cograph_cotree(2,{});\n\
    \    constexpr W mx=std::numeric_limits<W>::max(),mn=std::numeric_limits<W>::min();\n\
    \    const W over[]{mx,1},extreme[]{mx,mn},negative[]{mn,-1};\n    rejects<std::invalid_argument>([&]{pair->maximum_weight_clique({});});\n\
    \    rejects<std::overflow_error>([&]{pair->maximum_weight_clique(over);});\n\
    \    rejects<std::overflow_error>([&]{independent->maximum_weight_independent_set(over);});\n\
    \    assert(pair->maximum_weight_clique(extreme).weight==mx);\n    assert(independent->maximum_weight_independent_set(extreme).weight==mx);\n\
    \    assert(pair->maximum_weight_independent_set(negative).vertices.empty());\n\
    \    for(int n=0;n<=6;++n) {\n        for(unsigned mask=0;mask<(1u<<(n*(n-1)/2));++mask)\
    \ {\n            Edges e;unsigned j=0;\n            for(int u=0;u<n;++u) for(int\
    \ v=0;v<u;++v,++j)\n                if(mask>>j&1) e.emplace_back(u,v);\n     \
    \       cover(n,e,true);\n        }\n    }\n    std::mt19937 rng(871507);\n  \
    \  for(int trial=0;trial<400;++trial) {\n        const int n=7+static_cast<int>(rng()%19);\n\
    \        Edges e;\n        std::vector<int> perm(n);std::iota(perm.begin(),perm.end(),0);\n\
    \        std::shuffle(perm.begin(),perm.end(),rng);\n        for(int u=0;u<n;++u)\
    \ for(int v=0;v<u;++v)\n            if(trial%3==0 ? (u&1)!=0 : rng()%5<static_cast<unsigned>(trial%5))\n\
    \                e.emplace_back(perm[u],perm[v]);\n        std::shuffle(e.begin(),e.end(),rng);cover(n,e,false);\n\
    \    }\n    const int n=120000;\n    Edges matching;\n    for(int u=n-2;u>=0;u-=2)\
    \ matching.emplace_back(u+1,u);\n    const auto q=cograph_cotree(n,matching);\n\
    \    assert(q && q->coloring().color_count==2);\n    const std::vector<W> all(n,1);\n\
    \    assert(q->maximum_weight_clique(all).weight==2);\n    assert(q->maximum_weight_independent_set(all).weight==n/2);\n\
    \    Edges deep;\n    for(int u=1;u<1200;u+=2) for(int v=0;v<u;++v) deep.emplace_back(u,v);\n\
    \    const auto r=cograph_cotree(1200,deep);\n    assert(r && r->coloring().color_count==601);\n\
    }\n"
  code: "#include \"../fast/graph/CographCotree.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <random>\n#include <stdexcept>\n#include <vector>\nusing\
    \ E=std::pair<int,int>;\nusing Edges=std::vector<E>;\nusing M=std::vector<std::vector<bool>>;\n\
    using W=std::int64_t;\nusing Tree=eez::fast::CographCotree;\nusing eez::fast::cograph_cotree;\n\
    \ntemplate<class Error,class F> static void rejects(F f) {\n    bool pass=false;try\
    \ {f();} catch(const Error&){pass=true;}assert(pass);\n}\nstatic bool p4free(const\
    \ M& g) {\n    const int n=static_cast<int>(g.size());\n    for(int a=0;a<n;++a)\
    \ for(int b=0;b<a;++b)\n        for(int c=0;c<b;++c) for(int d=0;d<c;++d) {\n\
    \            std::array<int,4> v{a,b,c,d},degree{};\n            for(int i=0;i<4;++i)\
    \ for(int j=0;j<i;++j)\n                if(g[v[i]][v[j]]) {++degree[i];++degree[j];}\n\
    \            std::sort(degree.begin(),degree.end());\n            if(degree==std::array<int,4>{1,1,2,2})\
    \ return false;\n        }\n    return true;\n}\nstatic int colors(const M& g)\
    \ {\n    const int n=static_cast<int>(g.size());\n    std::vector<int> mark(n);\n\
    \    const auto visit=[&](auto&& self,int i,int k)->bool {\n        if(i==n) return\
    \ true;\n        for(int c=0;c<k;++c) {\n            bool ok=true;\n         \
    \   for(int j=0;j<i;++j) if(g[i][j] && mark[j]==c) {ok=false;break;}\n       \
    \     if(ok) {mark[i]=c;if(self(self,i+1,k)) return true;}\n        }\n      \
    \  return false;\n    };\n    for(int k=0;k<n;++k) if(visit(visit,0,k)) return\
    \ k;\n    return n;\n}\nstatic void cover(int n,const Edges& edges,bool exhaustive)\
    \ {\n    M expected(n,std::vector<bool>(n));\n    for(auto [u,v]:edges) expected[u][v]=expected[v][u]=true;\n\
    \    const auto t=cograph_cotree(n,edges);\n    assert(bool(t)==p4free(expected));\n\
    \    if(!t) return;\n    assert(t->vertex_count()==n);\n    if(!n) {\n       \
    \ assert(t->root()==-1 && t->nodes().empty() && t->coloring().color_count==0);\n\
    \        assert(t->maximum_weight_clique({}).vertices.empty());\n        return;\n\
    \    }\n    assert(t->root()==2*n-2 && t->nodes().size()==static_cast<std::size_t>(2*n-1));\n\
    \    const auto ns=t->nodes();\n    std::vector<std::vector<int>> leaves(ns.size());\n\
    \    M implied(n,std::vector<bool>(n));\n    for(int u=0;u<n;++u) {assert(ns[u].left==-1\
    \ && ns[u].right==-1);leaves[u]={u};}\n    for(int u=n;u<=t->root();++u) {\n \
    \       const auto [a,b,join]=ns[u];\n        assert(0<=a && a<u && 0<=b && b<u);\n\
    \        for(int x:leaves[a]) for(int y:leaves[b]) {\n            assert(x!=y\
    \ && !implied[x][y]);\n            implied[x][y]=implied[y][x]=join;\n       \
    \ }\n        leaves[u]=leaves[a];leaves[u].insert(leaves[u].end(),leaves[b].begin(),leaves[b].end());\n\
    \    }\n    assert(expected==implied && leaves.back().size()==static_cast<std::size_t>(n));\n\
    \    const auto col=t->coloring();\n    assert(col.color.size()==static_cast<std::size_t>(n));\n\
    \    for(int u=0;u<n;++u) {\n        assert(0<=col.color[u] && col.color[u]<col.color_count);\n\
    \        for(int v=0;v<u;++v) if(expected[u][v]) assert(col.color[u]!=col.color[v]);\n\
    \    }\n    if(!exhaustive) return;\n    assert(col.color_count==colors(expected));\n\
    \    std::vector<W> weights(n);\n    for(int i=0;i<n;++i) weights[i]=(int(edges.size())+i*13)%25-12;\n\
    \    for(bool clique:{false,true}) {\n        const auto got=clique?t->maximum_weight_clique(weights):t->maximum_weight_independent_set(weights);\n\
    \        W best=0;\n        for(unsigned s=0;s<(1u<<n);++s) {\n            W w=0;bool\
    \ ok=true;\n            for(int u=0;u<n;++u) if(s>>u&1) {\n                w+=weights[u];\n\
    \                for(int v=0;v<u;++v) if((s>>v&1) && expected[u][v]!=clique) ok=false;\n\
    \            }\n            if(ok) best=std::max(best,w);\n        }\n       \
    \ W actual=0;std::vector<bool> used(n);\n        for(int u:got.vertices) {\n \
    \           assert(0<=u && u<n && !used[u]);\n            actual+=weights[u];\n\
    \            for(int v=0;v<n;++v) if(used[v]) assert(expected[u][v]==clique);\n\
    \            used[u]=true;\n        }\n        assert(actual==got.weight && got.weight==best);\n\
    \    }\n}\nint main() {\n    rejects<std::invalid_argument>([]{cograph_cotree(-1,{});});\n\
    \    rejects<std::length_error>([]{cograph_cotree(std::numeric_limits<int>::max(),{});});\n\
    \    rejects<std::out_of_range>([]{cograph_cotree(2,Edges{{0,2}});});\n    rejects<std::invalid_argument>([]{cograph_cotree(2,Edges{{1,1}});});\n\
    \    rejects<std::invalid_argument>([]{cograph_cotree(3,Edges{{1,2},{2,1}});});\n\
    \    assert(!cograph_cotree(4,Edges{{0,1},{1,2},{2,3}}));\n    const auto pair=cograph_cotree(2,Edges{{0,1}}),independent=cograph_cotree(2,{});\n\
    \    constexpr W mx=std::numeric_limits<W>::max(),mn=std::numeric_limits<W>::min();\n\
    \    const W over[]{mx,1},extreme[]{mx,mn},negative[]{mn,-1};\n    rejects<std::invalid_argument>([&]{pair->maximum_weight_clique({});});\n\
    \    rejects<std::overflow_error>([&]{pair->maximum_weight_clique(over);});\n\
    \    rejects<std::overflow_error>([&]{independent->maximum_weight_independent_set(over);});\n\
    \    assert(pair->maximum_weight_clique(extreme).weight==mx);\n    assert(independent->maximum_weight_independent_set(extreme).weight==mx);\n\
    \    assert(pair->maximum_weight_independent_set(negative).vertices.empty());\n\
    \    for(int n=0;n<=6;++n) {\n        for(unsigned mask=0;mask<(1u<<(n*(n-1)/2));++mask)\
    \ {\n            Edges e;unsigned j=0;\n            for(int u=0;u<n;++u) for(int\
    \ v=0;v<u;++v,++j)\n                if(mask>>j&1) e.emplace_back(u,v);\n     \
    \       cover(n,e,true);\n        }\n    }\n    std::mt19937 rng(871507);\n  \
    \  for(int trial=0;trial<400;++trial) {\n        const int n=7+static_cast<int>(rng()%19);\n\
    \        Edges e;\n        std::vector<int> perm(n);std::iota(perm.begin(),perm.end(),0);\n\
    \        std::shuffle(perm.begin(),perm.end(),rng);\n        for(int u=0;u<n;++u)\
    \ for(int v=0;v<u;++v)\n            if(trial%3==0 ? (u&1)!=0 : rng()%5<static_cast<unsigned>(trial%5))\n\
    \                e.emplace_back(perm[u],perm[v]);\n        std::shuffle(e.begin(),e.end(),rng);cover(n,e,false);\n\
    \    }\n    const int n=120000;\n    Edges matching;\n    for(int u=n-2;u>=0;u-=2)\
    \ matching.emplace_back(u+1,u);\n    const auto q=cograph_cotree(n,matching);\n\
    \    assert(q && q->coloring().color_count==2);\n    const std::vector<W> all(n,1);\n\
    \    assert(q->maximum_weight_clique(all).weight==2);\n    assert(q->maximum_weight_independent_set(all).weight==n/2);\n\
    \    Edges deep;\n    for(int u=1;u<1200;u+=2) for(int v=0;v<u;++v) deep.emplace_back(u,v);\n\
    \    const auto r=cograph_cotree(1200,deep);\n    assert(r && r->coloring().color_count==601);\n\
    }\n"
  dependsOn:
  - fast/graph/CographCotree.hpp
  isVerificationFile: false
  path: tests/cograph_cotree.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:44:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/cograph_cotree.cpp
layout: document
redirect_from:
- /library/tests/cograph_cotree.cpp
- /library/tests/cograph_cotree.cpp.html
title: tests/cograph_cotree.cpp
---
