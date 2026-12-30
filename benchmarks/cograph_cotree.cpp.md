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
    #line 3 \"benchmarks/cograph_cotree.cpp\"\n#include <bit>\n#include <chrono>\n\
    #include <cstdlib>\n#include <iostream>\n#line 8 \"benchmarks/cograph_cotree.cpp\"\
    \n#include <random>\n#include <string_view>\n#line 12 \"benchmarks/cograph_cotree.cpp\"\
    \nusing C=eez::fast::CographCotree;\nusing Edge=std::pair<int,int>;\nusing G=std::vector<std::vector<int>>;\n\
    using Clock=std::chrono::steady_clock;\nstruct Result {int root=-1;std::vector<C::Node>\
    \ nodes;};\n\n// Independent decomposition into (co-)connected components. The\
    \ sparse\n// complement traversal accounts for failed tests via original edges.\n\
    static Result decompose(int n,const std::vector<Edge>& es,bool matrix) {\n   \
    \ G g;\n    std::vector<std::vector<bool>> dense;\n    if(matrix) {\n        dense.assign(n,std::vector<bool>(n));for(auto\
    \ [u,v]:es) dense[u][v]=dense[v][u]=true;\n    } else {\n        g.resize(n);for(auto\
    \ [u,v]:es) {g[u].push_back(v);g[v].push_back(u);}\n    }\n    std::vector<int>\
    \ member(n,-1),seen(n,-1),neighbor(n,-1),prev(n),next(n);\n    int epoch=0,tag=0;\n\
    \    const auto split=[&](const std::vector<int>& set,bool inv) {\n        G parts;++epoch;\n\
    \        if(matrix) {\n            auto pool=set;\n            while(!pool.empty())\
    \ {\n                auto& part=parts.emplace_back(1,pool.back());pool.pop_back();\n\
    \                for(std::size_t i=0;i<part.size();++i) for(std::size_t j=0;j<pool.size();)\
    \ {\n                    if(dense[part[i]][pool[j]]==inv) {++j;continue;}\n  \
    \                  part.push_back(pool[j]);pool[j]=pool.back();pool.pop_back();\n\
    \                }\n            }\n            return parts;\n        }\n    \
    \    for(int v:set) member[v]=epoch;\n        if(inv) {\n            for(std::size_t\
    \ i=0;i<set.size();++i) {\n                prev[set[i]]=i?set[i-1]:-1;next[set[i]]=i+1<set.size()?set[i+1]:-1;\n\
    \            }\n            int head=set.front();\n            const auto unlink=[&](int\
    \ v) {\n                if(prev[v]<0)head=next[v];else next[prev[v]]=next[v];\n\
    \                if(next[v]>=0)prev[next[v]]=prev[v];\n            };\n      \
    \      while(head>=0) {\n                auto& part=parts.emplace_back(1,head);unlink(head);\n\
    \                for(std::size_t i=0;i<part.size();++i) {\n                  \
    \  ++tag;\n                    for(int v:g[part[i]]) if(member[v]==epoch) neighbor[v]=tag;\n\
    \                    for(int v=head;v>=0;) {\n                        const int\
    \ after=next[v];\n                        if(neighbor[v]!=tag) {part.push_back(v);unlink(v);}\n\
    \                        v=after;\n                    }\n                }\n\
    \            }\n        } else for(int v:set) if(seen[v]!=epoch) {\n         \
    \   auto& part=parts.emplace_back(1,v);seen[v]=epoch;\n            for(std::size_t\
    \ i=0;i<part.size();++i) for(int w:g[part[i]])\n                if(member[w]==epoch\
    \ && seen[w]!=epoch) {part.push_back(w);seen[w]=epoch;}\n        }\n        return\
    \ parts;\n    };\n    Result r{-1,std::vector<C::Node>(n)};\n    r.nodes.reserve(static_cast<std::size_t>(2*n-1));\n\
    \    const auto visit=[&](auto&& self,const std::vector<int>& set)->int {\n  \
    \      if(set.size()==1) return set[0];\n        auto p=split(set,false);const\
    \ bool join=p.size()==1;\n        if(join) p=split(set,true);\n        if(p.size()==1)\
    \ return -1;\n        int x=-1;\n        for(const auto& part:p) {\n         \
    \   int y=self(self,part);\n            if(y<0) return -1;\n            if(x<0)\
    \ x=y;\n            else {r.nodes.push_back({x,y,join});x=static_cast<int>(r.nodes.size())-1;}\n\
    \        }\n        return x;\n    };\n    std::vector<int> all(n);std::iota(all.begin(),all.end(),0);\n\
    \    r.root=visit(visit,all);return r;\n}\nstatic std::uint64_t edge_count(int\
    \ n,std::span<const C::Node> nodes) {\n    std::vector<std::uint64_t> size(nodes.size(),1);std::uint64_t\
    \ ans=0;\n    for(std::size_t u=n;u<nodes.size();++u) {\n        auto [a,b,join]=nodes[u];size[u]=size[a]+size[b];\n\
    \        if(join) ans+=size[a]*size[b];\n    }\n    return ans;\n}\nint main()\
    \ {\n    using Job=std::pair<int,std::string_view>;\n    std::mt19937 rng(1024572);\n\
    \    for(auto [n,kind]:std::initializer_list<Job>{{16,\"threshold\"},{800,\"threshold\"\
    },{800,\"balanced\"},\n               {10000,\"matching\"},{800,\"clique\"},{16000,\"\
    random\"}}) {\n        std::vector<int> order(n);std::iota(order.begin(),order.end(),0);std::shuffle(order.begin(),order.end(),rng);\n\
    \        std::vector<Edge> es;\n        const auto ins=[&](int u,int v) {if(u==v)return;if(u>v)std::swap(u,v);es.emplace_back(u,v);};\n\
    \        if(kind==\"matching\") for(int j=1;j<n;j+=2) ins(order[j-1],order[j]);\n\
    \        else if(kind==\"random\") for(int j=0;j<n;++j) for(int k=0;k<6;++k) ins(order[j],order[rng()%n]);\n\
    \        else for(int j=0;j<n;++j) for(int k=0;k<j;++k) {\n            const bool\
    \ edge=kind==\"clique\" || (kind==\"threshold\"?j&1:std::bit_width(static_cast<unsigned>(j^k))&1);\n\
    \            if(edge) ins(order[j],order[k]);\n        }\n        std::sort(es.begin(),es.end());es.erase(std::unique(es.begin(),es.end()),es.end());std::shuffle(es.begin(),es.end(),rng);\n\
    \        std::vector<double> times[3];\n        for(int rep=0;rep<5;++rep) for(int\
    \ j=0;j<3;++j) {\n            const int ty=(rep+j)%3;\n            if(ty==2 &&\
    \ n>800) continue;\n            const auto start=Clock::now();\n            auto\
    \ check=[&](bool ok,std::span<const C::Node> tree) {\n                const auto\
    \ stop=Clock::now();\n                if(ok!=(kind!=\"random\") ||\n         \
    \          (ok && (tree.size()!=static_cast<std::size_t>(2*n-1) || edge_count(n,tree)!=es.size())))\
    \ std::abort();\n                times[ty].push_back(std::chrono::duration<double,std::milli>(stop-start).count());\n\
    \            };\n            if(ty==0) {\n                auto r=eez::fast::cograph_cotree(n,es);\n\
    \                check(bool(r),r?r->nodes():std::span<const C::Node>{});\n   \
    \         } else {\n                auto r=decompose(n,es,ty==2);\n          \
    \      check(r.root>=0,r.nodes);\n            }\n        }\n        std::cout<<kind<<\"\
    \ n=\"<<n<<\" m=\"<<es.size()<<\" cotree/sparse/matrix (ms):\";\n        for(auto&\
    \ v:times) {std::sort(v.begin(),v.end());std::cout<<' '<<(v.empty()?-1:v[2]);}\n\
    \        std::cout<<std::endl;\n    }\n}\n"
  code: "#include \"../fast/graph/CographCotree.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <chrono>\n#include <cstdlib>\n#include <iostream>\n#include\
    \ <numeric>\n#include <random>\n#include <string_view>\n#include <utility>\n#include\
    \ <vector>\nusing C=eez::fast::CographCotree;\nusing Edge=std::pair<int,int>;\n\
    using G=std::vector<std::vector<int>>;\nusing Clock=std::chrono::steady_clock;\n\
    struct Result {int root=-1;std::vector<C::Node> nodes;};\n\n// Independent decomposition\
    \ into (co-)connected components. The sparse\n// complement traversal accounts\
    \ for failed tests via original edges.\nstatic Result decompose(int n,const std::vector<Edge>&\
    \ es,bool matrix) {\n    G g;\n    std::vector<std::vector<bool>> dense;\n   \
    \ if(matrix) {\n        dense.assign(n,std::vector<bool>(n));for(auto [u,v]:es)\
    \ dense[u][v]=dense[v][u]=true;\n    } else {\n        g.resize(n);for(auto [u,v]:es)\
    \ {g[u].push_back(v);g[v].push_back(u);}\n    }\n    std::vector<int> member(n,-1),seen(n,-1),neighbor(n,-1),prev(n),next(n);\n\
    \    int epoch=0,tag=0;\n    const auto split=[&](const std::vector<int>& set,bool\
    \ inv) {\n        G parts;++epoch;\n        if(matrix) {\n            auto pool=set;\n\
    \            while(!pool.empty()) {\n                auto& part=parts.emplace_back(1,pool.back());pool.pop_back();\n\
    \                for(std::size_t i=0;i<part.size();++i) for(std::size_t j=0;j<pool.size();)\
    \ {\n                    if(dense[part[i]][pool[j]]==inv) {++j;continue;}\n  \
    \                  part.push_back(pool[j]);pool[j]=pool.back();pool.pop_back();\n\
    \                }\n            }\n            return parts;\n        }\n    \
    \    for(int v:set) member[v]=epoch;\n        if(inv) {\n            for(std::size_t\
    \ i=0;i<set.size();++i) {\n                prev[set[i]]=i?set[i-1]:-1;next[set[i]]=i+1<set.size()?set[i+1]:-1;\n\
    \            }\n            int head=set.front();\n            const auto unlink=[&](int\
    \ v) {\n                if(prev[v]<0)head=next[v];else next[prev[v]]=next[v];\n\
    \                if(next[v]>=0)prev[next[v]]=prev[v];\n            };\n      \
    \      while(head>=0) {\n                auto& part=parts.emplace_back(1,head);unlink(head);\n\
    \                for(std::size_t i=0;i<part.size();++i) {\n                  \
    \  ++tag;\n                    for(int v:g[part[i]]) if(member[v]==epoch) neighbor[v]=tag;\n\
    \                    for(int v=head;v>=0;) {\n                        const int\
    \ after=next[v];\n                        if(neighbor[v]!=tag) {part.push_back(v);unlink(v);}\n\
    \                        v=after;\n                    }\n                }\n\
    \            }\n        } else for(int v:set) if(seen[v]!=epoch) {\n         \
    \   auto& part=parts.emplace_back(1,v);seen[v]=epoch;\n            for(std::size_t\
    \ i=0;i<part.size();++i) for(int w:g[part[i]])\n                if(member[w]==epoch\
    \ && seen[w]!=epoch) {part.push_back(w);seen[w]=epoch;}\n        }\n        return\
    \ parts;\n    };\n    Result r{-1,std::vector<C::Node>(n)};\n    r.nodes.reserve(static_cast<std::size_t>(2*n-1));\n\
    \    const auto visit=[&](auto&& self,const std::vector<int>& set)->int {\n  \
    \      if(set.size()==1) return set[0];\n        auto p=split(set,false);const\
    \ bool join=p.size()==1;\n        if(join) p=split(set,true);\n        if(p.size()==1)\
    \ return -1;\n        int x=-1;\n        for(const auto& part:p) {\n         \
    \   int y=self(self,part);\n            if(y<0) return -1;\n            if(x<0)\
    \ x=y;\n            else {r.nodes.push_back({x,y,join});x=static_cast<int>(r.nodes.size())-1;}\n\
    \        }\n        return x;\n    };\n    std::vector<int> all(n);std::iota(all.begin(),all.end(),0);\n\
    \    r.root=visit(visit,all);return r;\n}\nstatic std::uint64_t edge_count(int\
    \ n,std::span<const C::Node> nodes) {\n    std::vector<std::uint64_t> size(nodes.size(),1);std::uint64_t\
    \ ans=0;\n    for(std::size_t u=n;u<nodes.size();++u) {\n        auto [a,b,join]=nodes[u];size[u]=size[a]+size[b];\n\
    \        if(join) ans+=size[a]*size[b];\n    }\n    return ans;\n}\nint main()\
    \ {\n    using Job=std::pair<int,std::string_view>;\n    std::mt19937 rng(1024572);\n\
    \    for(auto [n,kind]:std::initializer_list<Job>{{16,\"threshold\"},{800,\"threshold\"\
    },{800,\"balanced\"},\n               {10000,\"matching\"},{800,\"clique\"},{16000,\"\
    random\"}}) {\n        std::vector<int> order(n);std::iota(order.begin(),order.end(),0);std::shuffle(order.begin(),order.end(),rng);\n\
    \        std::vector<Edge> es;\n        const auto ins=[&](int u,int v) {if(u==v)return;if(u>v)std::swap(u,v);es.emplace_back(u,v);};\n\
    \        if(kind==\"matching\") for(int j=1;j<n;j+=2) ins(order[j-1],order[j]);\n\
    \        else if(kind==\"random\") for(int j=0;j<n;++j) for(int k=0;k<6;++k) ins(order[j],order[rng()%n]);\n\
    \        else for(int j=0;j<n;++j) for(int k=0;k<j;++k) {\n            const bool\
    \ edge=kind==\"clique\" || (kind==\"threshold\"?j&1:std::bit_width(static_cast<unsigned>(j^k))&1);\n\
    \            if(edge) ins(order[j],order[k]);\n        }\n        std::sort(es.begin(),es.end());es.erase(std::unique(es.begin(),es.end()),es.end());std::shuffle(es.begin(),es.end(),rng);\n\
    \        std::vector<double> times[3];\n        for(int rep=0;rep<5;++rep) for(int\
    \ j=0;j<3;++j) {\n            const int ty=(rep+j)%3;\n            if(ty==2 &&\
    \ n>800) continue;\n            const auto start=Clock::now();\n            auto\
    \ check=[&](bool ok,std::span<const C::Node> tree) {\n                const auto\
    \ stop=Clock::now();\n                if(ok!=(kind!=\"random\") ||\n         \
    \          (ok && (tree.size()!=static_cast<std::size_t>(2*n-1) || edge_count(n,tree)!=es.size())))\
    \ std::abort();\n                times[ty].push_back(std::chrono::duration<double,std::milli>(stop-start).count());\n\
    \            };\n            if(ty==0) {\n                auto r=eez::fast::cograph_cotree(n,es);\n\
    \                check(bool(r),r?r->nodes():std::span<const C::Node>{});\n   \
    \         } else {\n                auto r=decompose(n,es,ty==2);\n          \
    \      check(r.root>=0,r.nodes);\n            }\n        }\n        std::cout<<kind<<\"\
    \ n=\"<<n<<\" m=\"<<es.size()<<\" cotree/sparse/matrix (ms):\";\n        for(auto&\
    \ v:times) {std::sort(v.begin(),v.end());std::cout<<' '<<(v.empty()?-1:v[2]);}\n\
    \        std::cout<<std::endl;\n    }\n}\n"
  dependsOn:
  - fast/graph/CographCotree.hpp
  isVerificationFile: false
  path: benchmarks/cograph_cotree.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:44:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/cograph_cotree.cpp
layout: document
redirect_from:
- /library/benchmarks/cograph_cotree.cpp
- /library/benchmarks/cograph_cotree.cpp.html
title: benchmarks/cograph_cotree.cpp
---
