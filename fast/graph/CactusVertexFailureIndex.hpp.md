---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/cactus_vertex_failures.cpp
    title: benchmarks/cactus_vertex_failures.cpp
  - icon: ':warning:'
    path: tests/fast_cactus_vertex_failure_index.cpp
    title: tests/fast_cactus_vertex_failure_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/CactusVertexFailureIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CactusVertexFailureIndex.hpp
  bundledCode: "#line 2 \"fast/graph/CactusVertexFailureIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/CactusVertexFailureIndex.hpp.html\n\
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
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/graph/BlockCutForest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html\n\
    #include <algorithm>\n#line 6 \"daily/graph/BlockCutForest.hpp\"\n#include <span>\n\
    #line 10 \"daily/graph/BlockCutForest.hpp\"\n\nnamespace eez::daily {\n\nclass\
    \ BlockCutForest {\n    std::vector<std::vector<int>> blocks_, cuts_;\n    std::vector<std::size_t>\
    \ edge_block_;\n    std::vector<int> tin_, tout_, component_;\n    int components_\
    \ = 0;\n\n    void check(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= tin_.size())\n            throw std::out_of_range(\"block-cut forest vertex\
    \ outside graph\");\n    }\n\n    int part(int v, int x) const {\n        const\
    \ auto& children = cuts_[x];\n        auto it = std::upper_bound(children.begin(),\
    \ children.end(), tin_[v],\n                                   [&](int time, int\
    \ child) { return time < tin_[child]; });\n        if (it != children.begin()\
    \ && tin_[v] < tout_[*--it]) return *it;\n        return -1;\n    }\n\n    int\
    \ local_parts(int x) const {\n        return static_cast<int>(cuts_[x].size())\
    \ + (component_[x] != x);\n    }\n\npublic:\n    BlockCutForest(int n, std::span<const\
    \ std::pair<int, int>> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative block-cut forest size\");\n        if (edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many block-cut forest edges\");\n \
    \       tin_.assign(n, -1);\n        tout_.resize(n);\n        component_.resize(n);\n\
    \        cuts_.resize(n);\n        edge_block_.resize(edges.size());\n\n     \
    \   std::vector<std::vector<int>> adjacency(n);\n        for (int i = 0; i < static_cast<int>(edges.size());\
    \ ++i) {\n            const auto [u, v] = edges[i];\n            check(u); check(v);\n\
    \            if (u == v) throw std::invalid_argument(\"block-cut forest does not\
    \ accept self-loops\");\n            adjacency[u].push_back(i);\n            adjacency[v].push_back(i);\n\
    \        }\n        // An edge stack stores exactly the discovered edges not yet\
    \ assigned to a block.\n        struct Frame { int v, parent_edge; std::size_t\
    \ next = 0; };\n        std::vector<Frame> dfs;\n        std::vector<int> pending,\
    \ low(n), stamp(n, -1);\n        int timer = 0;\n        for (int root = 0; root\
    \ < n; ++root) {\n            if (tin_[root] != -1) continue;\n            ++components_;\n\
    \            tin_[root] = low[root] = timer++;\n            component_[root] =\
    \ root;\n            if (adjacency[root].empty()) {\n                blocks_.push_back({root});\n\
    \                tout_[root] = timer;\n                continue;\n           \
    \ }\n            dfs.push_back({root, -1});\n            while (!dfs.empty())\
    \ {\n                const int v = dfs.back().v, parent_edge = dfs.back().parent_edge;\n\
    \                if (dfs.back().next < adjacency[v].size()) {\n              \
    \      const int e = adjacency[v][dfs.back().next++];\n                    if\
    \ (e == parent_edge) continue;\n                    const auto [a, b] = edges[e];\n\
    \                    const int w = a == v ? b : a;\n                    if (tin_[w]\
    \ == -1) {\n                        pending.push_back(e);\n                  \
    \      tin_[w] = low[w] = timer++;\n                        component_[w] = root;\n\
    \                        dfs.push_back({w, e});\n                    } else if\
    \ (tin_[w] < tin_[v]) {\n                        pending.push_back(e);\n     \
    \                   low[v] = std::min(low[v], tin_[w]);\n                    }\n\
    \                    continue;\n                }\n\n                tout_[v]\
    \ = timer;\n                dfs.pop_back();\n                if (parent_edge ==\
    \ -1) continue;\n                const int parent = dfs.back().v;\n          \
    \      low[parent] = std::min(low[parent], low[v]);\n                if (low[v]\
    \ < tin_[parent]) continue;\n                cuts_[parent].push_back(v);\n   \
    \             // Use the triggering edge ID as a unique stamp, even with singleton\
    \ blocks.\n                const auto id = blocks_.size();\n                blocks_.emplace_back();\n\
    \                auto& block = blocks_.back();\n                for (int e = -1;\
    \ e != parent_edge;) {\n                    e = pending.back();\n            \
    \        pending.pop_back();\n                    edge_block_[e] = id;\n     \
    \               const auto [a, b] = edges[e];\n                    for (int x\
    \ : {a, b})\n                        if (stamp[x] != parent_edge) {\n        \
    \                    stamp[x] = parent_edge;\n                            block.push_back(x);\n\
    \                        }\n                }\n            }\n        }\n    }\n\
    \n    const std::vector<std::vector<int>>& blocks() const { return blocks_; }\n\
    \    const std::vector<std::size_t>& edge_blocks() const { return edge_block_;\
    \ }\n    int components() const { return components_; }\n\n    bool is_articulation(int\
    \ v) const { check(v); return local_parts(v) > 1; }\n\n    int components_without(int\
    \ v) const { check(v); return components_ - 1 + local_parts(v); }\n\n    bool\
    \ connected_without(int u, int v, int removed) const {\n        check(u); check(v);\
    \ check(removed);\n        if (u == removed || v == removed || component_[u] !=\
    \ component_[v]) return false;\n        return component_[u] != component_[removed]\
    \ || part(u, removed) == part(v, removed);\n    }\n\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> incidence_edges() const {\n        std::vector<std::pair<std::size_t,\
    \ std::size_t>> out;\n        for (std::size_t i = 0; i < blocks_.size(); ++i)\n\
    \            for (int v : blocks_[i]) out.emplace_back(v, tin_.size() + i);\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"fast/graph/CactusVertexFailureIndex.hpp\"\
    \n#include <cassert>\n#line 11 \"fast/graph/CactusVertexFailureIndex.hpp\"\n#include\
    \ <optional>\n#line 16 \"fast/graph/CactusVertexFailureIndex.hpp\"\n\nnamespace\
    \ eez::fast {\n\nstruct CactusVertexFailureAnswer {\n    bool connected;\n   \
    \ int components,size_u,size_v;\n    friend bool operator==(const CactusVertexFailureAnswer&,const\
    \ CactusVertexFailureAnswer&)=default;\n};\n\nclass CactusVertexFailureIndex {\n\
    \    struct Cycle { std::size_t prefix=0; int length=0,parent_position=-1; };\n\
    \    struct Failures {\n        int a=-1,b=-1,cycle=-1,lo=-1,hi=-1,joined_edges=0;\n\
    \    };\n    struct Loss {\n        int l=0,r=0,count=0;\n        bool complement=false;\n\
    \        bool contains(int position) const {\n            return count&&((l<=position&&position<r)!=complement);\n\
    \        }\n    };\n    struct Component {\n        int size=0,side=-1;\n    \
    \    Loss a,b;\n    };\n\n    int n_,edge_count_=0,cycle_count_=0;\n    std::vector<int>\
    \ root_,subtree_,degrees_,cycle_degrees_,child_position_,prefix_;\n    std::vector<Cycle>\
    \ cycles_;\n    std::optional<eez::daily::HeavyLightDecomposition> tree_;\n\n\
    \    [[noreturn]] static void not_cactus() {\n        throw std::invalid_argument(\"\
    vertex-failure graph is not a cactus forest\");\n    }\n    void check(int v)\
    \ const {\n        if (v<0||v>=n_) throw std::out_of_range(\"cactus vertex-failure\
    \ vertex\");\n    }\n\n    int cycle_position(int b,int v) const {\n        return\
    \ tree_->parent(b)==v?cycles_[b-n_].parent_position:child_position_[v];\n    }\n\
    \n    Failures prepare(std::optional<int> first,std::optional<int> second) const\
    \ {\n        if (first) check(*first);\n        if (second) check(*second);\n\
    \        Failures f;\n        f.a=first.value_or(second.value_or(-1));\n     \
    \   if (first&&second&&*first!=*second) f.b=*second;\n        if (f.b<0||root_[f.a]!=root_[f.b])\
    \ return f;\n        const int p=tree_->lca(f.a,f.b),dep=tree_->depth(p);\n  \
    \      if (tree_->depth(f.a)-dep+tree_->depth(f.b)-dep!=2) return f;\n       \
    \ const int block=p==f.a?tree_->parent(f.b):(p==f.b?tree_->parent(f.a):p);\n \
    \       const int width=cycles_[block-n_].length;\n        if (!width) {\n   \
    \         f.joined_edges=1; // Shared bridge block.\n        } else {\n      \
    \      f.cycle=block;\n            f.lo=cycle_position(block,f.a);\n         \
    \   f.hi=cycle_position(block,f.b);\n            if (f.lo>f.hi) std::swap(f.lo,f.hi);\n\
    \            if (width==2) f.joined_edges=2; // Two parallel edges form a cycle.\n\
    \            else if (f.hi-f.lo==1||f.hi-f.lo==width-1) f.joined_edges=1;\n  \
    \      }\n        return f;\n    }\n\n    int count_components(const Failures&\
    \ f) const {\n        std::int64_t remaining_n=n_,remaining_m=edge_count_,remaining_cycles=cycle_count_;\n\
    \        for (int vertex:{f.a,f.b}) if (vertex>=0) {\n            --remaining_n;\n\
    \            remaining_m-=degrees_[vertex];\n            remaining_cycles-=cycle_degrees_[vertex];\n\
    \        }\n        remaining_m+=f.joined_edges;\n        remaining_cycles+=f.cycle>=0;\n\
    \        // Each remaining simple/parallel cycle contributes one to cycle rank.\n\
    \        return static_cast<int>(remaining_n-remaining_m+remaining_cycles);\n\
    \    }\n\n    Loss loss_for(int u,int f) const {\n        if (f<0||root_[u]!=root_[f])\
    \ return {};\n        const auto [l,r]=tree_->subtree(f);\n        const int p=tree_->position(u);\n\
    \        if (p<l||p>=r) return {l,r,subtree_[f],false};\n        const int child=tree_->ancestor(u,tree_->depth(u)-tree_->depth(f)-1);\n\
    \        const auto [a,b]=tree_->subtree(child);\n        return {a,b,subtree_[root_[u]]-subtree_[child],true};\n\
    \    }\n\n    Component component(int u,const Failures& f) const {\n        if\
    \ (u==f.a||u==f.b) return {};\n        if (f.cycle>=0&&root_[u]==root_[f.a]) {\n\
    \            const int block=f.cycle;\n            const auto [l,r]=tree_->subtree(block);\n\
    \            const int p=tree_->position(u);\n            const int v=l<=p&&p<r\n\
    \                ?tree_->ancestor(u,tree_->depth(u)-tree_->depth(block)-1):tree_->parent(block);\n\
    \            if (v!=f.a&&v!=f.b) {\n                // The tree can reach this\
    \ cycle. Only the open arc between\n                // its failed endpoints containing\
    \ v belongs to u.\n                const auto c=cycles_[block-n_];\n         \
    \       const int pos=cycle_position(block,v);\n                const bool middle=f.lo<pos&&pos<f.hi;\n\
    \                const auto* pref=prefix_.data()+c.prefix;\n                const\
    \ int count=middle?pref[f.hi]-pref[f.lo+1]:pref[c.length]-pref[f.hi+1]+pref[f.lo];\n\
    \                return {count,int(middle),{},{}};\n            }\n        }\n\
    \        const auto a=loss_for(u,f.a),b=loss_for(u,f.b);\n        int count=subtree_[root_[u]];\n\
    \        // Root the incidence tree conceptually at u. The two lost branches\n\
    \        // are either disjoint, or the first failure hides the second.\n    \
    \    if (a.count&&b.count&&a.contains(tree_->position(f.b))) count-=a.count;\n\
    \        else if (a.count&&b.count&&b.contains(tree_->position(f.a))) count-=b.count;\n\
    \        else count-=a.count+b.count;\n        return {count,-1,a,b};\n    }\n\
    \npublic:\n    CactusVertexFailureIndex(int n,std::span<const std::pair<int,int>>\
    \ edges):n_(n) {\n        if (n<0) throw std::invalid_argument(\"negative cactus\
    \ vertex-failure size\");\n        if (n==std::numeric_limits<int>::max())\n \
    \           throw std::length_error(\"cactus vertex-failure synthetic root\");\n\
    \        const eez::daily::BlockCutForest bct(n,edges);\n        const auto& blocks=bct.blocks();\n\
    \        const auto room=static_cast<std::size_t>(std::numeric_limits<int>::max()-n);\n\
    \        if (blocks.size()>=room) throw std::length_error(\"cactus vertex-failure\
    \ incidence tree size\");\n        const int block_end=n+static_cast<int>(blocks.size());\n\
    \        const int synthetic=block_end;\n        edge_count_=static_cast<int>(edges.size());\n\
    \        eez::daily::UnionFind uf(n);\n        degrees_.resize(n);cycle_degrees_.resize(n);child_position_.assign(n,-1);\n\
    \        std::vector<std::vector<std::pair<int,int>>> by_block(blocks.size());\n\
    \        for (std::size_t i=0;i<edges.size();++i) {\n            const auto [u,v]=edges[i];\n\
    \            ++degrees_[u];++degrees_[v];\n            uf.merge(u,v);\n      \
    \      by_block[bct.edge_blocks()[i]].push_back({u,v});\n        }\n        std::vector<std::pair<int,int>>\
    \ incidence;\n        incidence.reserve(block_end);\n        for (int b=n;b<block_end;++b)\n\
    \            for (int v:blocks[b-n]) incidence.emplace_back(b,v);\n        root_.resize(n);\n\
    \        for (int v=0;v<n;++v) {\n            root_[v]=uf.leader(v);\n       \
    \     if (root_[v]==v) incidence.emplace_back(synthetic,v);\n        }\n     \
    \   tree_.emplace(block_end+1,incidence,synthetic);\n        subtree_.resize(block_end+1);\n\
    \        std::fill_n(subtree_.begin(),n,1);\n        for (auto i=block_end+1;i--;)\
    \ {\n            const int v=tree_->vertex_at(i),p=tree_->parent(v);\n       \
    \     if (p>=0) subtree_[p]+=subtree_[v];\n        }\n\n        cycles_.resize(blocks.size());\n\
    \        std::vector<int> degree(n),neighbor0(n),neighbor1(n);\n        for (int\
    \ b=n;b<block_end;++b) {\n            const auto& vs=blocks[b-n];\n          \
    \  const auto& e=by_block[b-n];\n            if (vs.size()==1&&e.empty()) continue;\n\
    \            if (vs.size()==2&&e.size()==1) continue;\n            if (vs.size()<2||vs.size()!=e.size())\
    \ not_cactus();\n            for (int v:vs) degree[v]=0;\n            const auto\
    \ add=[&](int v,int u) {\n                if (degree[v]==0) neighbor0[v]=u;\n\
    \                else if (degree[v]==1) neighbor1[v]=u;\n                else\
    \ not_cactus();\n                ++degree[v];\n            };\n            for\
    \ (const auto& [u,v]:e) {add(u,v);add(v,u);}\n            for (int v:vs) if (degree[v]!=2)\
    \ not_cactus();\n            ++cycle_count_;\n            auto& c=cycles_[b-n];\n\
    \            c.prefix=prefix_.size();\n            c.length=static_cast<int>(vs.size());\n\
    \            prefix_.push_back(0);\n            int prev=-1,v=vs.front();\n  \
    \          for (int i=0;i<c.length;++i) {\n                if (i&&v==vs.front())\
    \ not_cactus();\n                ++cycle_degrees_[v];\n                const bool\
    \ up=tree_->parent(b)==v;\n                if (up) c.parent_position=i;\n    \
    \            else child_position_[v]=i;\n                const int branch=up?subtree_[root_[v]]-subtree_[b]:subtree_[v];\n\
    \                prefix_.push_back(prefix_.back()+branch);\n                const\
    \ int next=neighbor0[v]==prev?neighbor1[v]:neighbor0[v];\n                prev=v;v=next;\n\
    \            }\n            if (v!=vs.front()) not_cactus();\n            assert(c.parent_position>=0&&prefix_.back()==subtree_[root_[v]]);\n\
    \        }\n    }\n\n    int size() const { return n_; }\n\n    int components_after(std::optional<int>\
    \ first={},std::optional<int> second={}) const {\n        return count_components(prepare(first,second));\n\
    \    }\n    int component_size_after(int u,std::optional<int> first={},std::optional<int>\
    \ second={}) const {\n        check(u);\n        return component(u,prepare(first,second)).size;\n\
    \    }\n    CactusVertexFailureAnswer query(int u,int v,std::optional<int> first={},\n\
    \                                   std::optional<int> second={}) const {\n  \
    \      check(u);check(v);\n        const auto f=prepare(first,second);\n     \
    \   const auto a=component(u,f),b=component(v,f);\n        bool joined=false;\n\
    \        if (a.size&&b.size&&root_[u]==root_[v]) {\n            if (a.side>=0||b.side>=0)\
    \ joined=a.side==b.side;\n            else {\n                const auto p=tree_->position(v);\n\
    \                joined=!a.a.contains(p)&&!a.b.contains(p);\n            }\n \
    \       }\n        return {joined,count_components(f),a.size,b.size};\n    }\n\
    };\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CactusVertexFailureIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/CactusVertexFailureIndex.hpp.html\n\
    #include \"../../daily/data-structure/UnionFind.hpp\"\n#include \"../../daily/graph/BlockCutForest.hpp\"\
    \n#include \"../../daily/tree/HeavyLightDecomposition.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nstruct CactusVertexFailureAnswer\
    \ {\n    bool connected;\n    int components,size_u,size_v;\n    friend bool operator==(const\
    \ CactusVertexFailureAnswer&,const CactusVertexFailureAnswer&)=default;\n};\n\n\
    class CactusVertexFailureIndex {\n    struct Cycle { std::size_t prefix=0; int\
    \ length=0,parent_position=-1; };\n    struct Failures {\n        int a=-1,b=-1,cycle=-1,lo=-1,hi=-1,joined_edges=0;\n\
    \    };\n    struct Loss {\n        int l=0,r=0,count=0;\n        bool complement=false;\n\
    \        bool contains(int position) const {\n            return count&&((l<=position&&position<r)!=complement);\n\
    \        }\n    };\n    struct Component {\n        int size=0,side=-1;\n    \
    \    Loss a,b;\n    };\n\n    int n_,edge_count_=0,cycle_count_=0;\n    std::vector<int>\
    \ root_,subtree_,degrees_,cycle_degrees_,child_position_,prefix_;\n    std::vector<Cycle>\
    \ cycles_;\n    std::optional<eez::daily::HeavyLightDecomposition> tree_;\n\n\
    \    [[noreturn]] static void not_cactus() {\n        throw std::invalid_argument(\"\
    vertex-failure graph is not a cactus forest\");\n    }\n    void check(int v)\
    \ const {\n        if (v<0||v>=n_) throw std::out_of_range(\"cactus vertex-failure\
    \ vertex\");\n    }\n\n    int cycle_position(int b,int v) const {\n        return\
    \ tree_->parent(b)==v?cycles_[b-n_].parent_position:child_position_[v];\n    }\n\
    \n    Failures prepare(std::optional<int> first,std::optional<int> second) const\
    \ {\n        if (first) check(*first);\n        if (second) check(*second);\n\
    \        Failures f;\n        f.a=first.value_or(second.value_or(-1));\n     \
    \   if (first&&second&&*first!=*second) f.b=*second;\n        if (f.b<0||root_[f.a]!=root_[f.b])\
    \ return f;\n        const int p=tree_->lca(f.a,f.b),dep=tree_->depth(p);\n  \
    \      if (tree_->depth(f.a)-dep+tree_->depth(f.b)-dep!=2) return f;\n       \
    \ const int block=p==f.a?tree_->parent(f.b):(p==f.b?tree_->parent(f.a):p);\n \
    \       const int width=cycles_[block-n_].length;\n        if (!width) {\n   \
    \         f.joined_edges=1; // Shared bridge block.\n        } else {\n      \
    \      f.cycle=block;\n            f.lo=cycle_position(block,f.a);\n         \
    \   f.hi=cycle_position(block,f.b);\n            if (f.lo>f.hi) std::swap(f.lo,f.hi);\n\
    \            if (width==2) f.joined_edges=2; // Two parallel edges form a cycle.\n\
    \            else if (f.hi-f.lo==1||f.hi-f.lo==width-1) f.joined_edges=1;\n  \
    \      }\n        return f;\n    }\n\n    int count_components(const Failures&\
    \ f) const {\n        std::int64_t remaining_n=n_,remaining_m=edge_count_,remaining_cycles=cycle_count_;\n\
    \        for (int vertex:{f.a,f.b}) if (vertex>=0) {\n            --remaining_n;\n\
    \            remaining_m-=degrees_[vertex];\n            remaining_cycles-=cycle_degrees_[vertex];\n\
    \        }\n        remaining_m+=f.joined_edges;\n        remaining_cycles+=f.cycle>=0;\n\
    \        // Each remaining simple/parallel cycle contributes one to cycle rank.\n\
    \        return static_cast<int>(remaining_n-remaining_m+remaining_cycles);\n\
    \    }\n\n    Loss loss_for(int u,int f) const {\n        if (f<0||root_[u]!=root_[f])\
    \ return {};\n        const auto [l,r]=tree_->subtree(f);\n        const int p=tree_->position(u);\n\
    \        if (p<l||p>=r) return {l,r,subtree_[f],false};\n        const int child=tree_->ancestor(u,tree_->depth(u)-tree_->depth(f)-1);\n\
    \        const auto [a,b]=tree_->subtree(child);\n        return {a,b,subtree_[root_[u]]-subtree_[child],true};\n\
    \    }\n\n    Component component(int u,const Failures& f) const {\n        if\
    \ (u==f.a||u==f.b) return {};\n        if (f.cycle>=0&&root_[u]==root_[f.a]) {\n\
    \            const int block=f.cycle;\n            const auto [l,r]=tree_->subtree(block);\n\
    \            const int p=tree_->position(u);\n            const int v=l<=p&&p<r\n\
    \                ?tree_->ancestor(u,tree_->depth(u)-tree_->depth(block)-1):tree_->parent(block);\n\
    \            if (v!=f.a&&v!=f.b) {\n                // The tree can reach this\
    \ cycle. Only the open arc between\n                // its failed endpoints containing\
    \ v belongs to u.\n                const auto c=cycles_[block-n_];\n         \
    \       const int pos=cycle_position(block,v);\n                const bool middle=f.lo<pos&&pos<f.hi;\n\
    \                const auto* pref=prefix_.data()+c.prefix;\n                const\
    \ int count=middle?pref[f.hi]-pref[f.lo+1]:pref[c.length]-pref[f.hi+1]+pref[f.lo];\n\
    \                return {count,int(middle),{},{}};\n            }\n        }\n\
    \        const auto a=loss_for(u,f.a),b=loss_for(u,f.b);\n        int count=subtree_[root_[u]];\n\
    \        // Root the incidence tree conceptually at u. The two lost branches\n\
    \        // are either disjoint, or the first failure hides the second.\n    \
    \    if (a.count&&b.count&&a.contains(tree_->position(f.b))) count-=a.count;\n\
    \        else if (a.count&&b.count&&b.contains(tree_->position(f.a))) count-=b.count;\n\
    \        else count-=a.count+b.count;\n        return {count,-1,a,b};\n    }\n\
    \npublic:\n    CactusVertexFailureIndex(int n,std::span<const std::pair<int,int>>\
    \ edges):n_(n) {\n        if (n<0) throw std::invalid_argument(\"negative cactus\
    \ vertex-failure size\");\n        if (n==std::numeric_limits<int>::max())\n \
    \           throw std::length_error(\"cactus vertex-failure synthetic root\");\n\
    \        const eez::daily::BlockCutForest bct(n,edges);\n        const auto& blocks=bct.blocks();\n\
    \        const auto room=static_cast<std::size_t>(std::numeric_limits<int>::max()-n);\n\
    \        if (blocks.size()>=room) throw std::length_error(\"cactus vertex-failure\
    \ incidence tree size\");\n        const int block_end=n+static_cast<int>(blocks.size());\n\
    \        const int synthetic=block_end;\n        edge_count_=static_cast<int>(edges.size());\n\
    \        eez::daily::UnionFind uf(n);\n        degrees_.resize(n);cycle_degrees_.resize(n);child_position_.assign(n,-1);\n\
    \        std::vector<std::vector<std::pair<int,int>>> by_block(blocks.size());\n\
    \        for (std::size_t i=0;i<edges.size();++i) {\n            const auto [u,v]=edges[i];\n\
    \            ++degrees_[u];++degrees_[v];\n            uf.merge(u,v);\n      \
    \      by_block[bct.edge_blocks()[i]].push_back({u,v});\n        }\n        std::vector<std::pair<int,int>>\
    \ incidence;\n        incidence.reserve(block_end);\n        for (int b=n;b<block_end;++b)\n\
    \            for (int v:blocks[b-n]) incidence.emplace_back(b,v);\n        root_.resize(n);\n\
    \        for (int v=0;v<n;++v) {\n            root_[v]=uf.leader(v);\n       \
    \     if (root_[v]==v) incidence.emplace_back(synthetic,v);\n        }\n     \
    \   tree_.emplace(block_end+1,incidence,synthetic);\n        subtree_.resize(block_end+1);\n\
    \        std::fill_n(subtree_.begin(),n,1);\n        for (auto i=block_end+1;i--;)\
    \ {\n            const int v=tree_->vertex_at(i),p=tree_->parent(v);\n       \
    \     if (p>=0) subtree_[p]+=subtree_[v];\n        }\n\n        cycles_.resize(blocks.size());\n\
    \        std::vector<int> degree(n),neighbor0(n),neighbor1(n);\n        for (int\
    \ b=n;b<block_end;++b) {\n            const auto& vs=blocks[b-n];\n          \
    \  const auto& e=by_block[b-n];\n            if (vs.size()==1&&e.empty()) continue;\n\
    \            if (vs.size()==2&&e.size()==1) continue;\n            if (vs.size()<2||vs.size()!=e.size())\
    \ not_cactus();\n            for (int v:vs) degree[v]=0;\n            const auto\
    \ add=[&](int v,int u) {\n                if (degree[v]==0) neighbor0[v]=u;\n\
    \                else if (degree[v]==1) neighbor1[v]=u;\n                else\
    \ not_cactus();\n                ++degree[v];\n            };\n            for\
    \ (const auto& [u,v]:e) {add(u,v);add(v,u);}\n            for (int v:vs) if (degree[v]!=2)\
    \ not_cactus();\n            ++cycle_count_;\n            auto& c=cycles_[b-n];\n\
    \            c.prefix=prefix_.size();\n            c.length=static_cast<int>(vs.size());\n\
    \            prefix_.push_back(0);\n            int prev=-1,v=vs.front();\n  \
    \          for (int i=0;i<c.length;++i) {\n                if (i&&v==vs.front())\
    \ not_cactus();\n                ++cycle_degrees_[v];\n                const bool\
    \ up=tree_->parent(b)==v;\n                if (up) c.parent_position=i;\n    \
    \            else child_position_[v]=i;\n                const int branch=up?subtree_[root_[v]]-subtree_[b]:subtree_[v];\n\
    \                prefix_.push_back(prefix_.back()+branch);\n                const\
    \ int next=neighbor0[v]==prev?neighbor1[v]:neighbor0[v];\n                prev=v;v=next;\n\
    \            }\n            if (v!=vs.front()) not_cactus();\n            assert(c.parent_position>=0&&prefix_.back()==subtree_[root_[v]]);\n\
    \        }\n    }\n\n    int size() const { return n_; }\n\n    int components_after(std::optional<int>\
    \ first={},std::optional<int> second={}) const {\n        return count_components(prepare(first,second));\n\
    \    }\n    int component_size_after(int u,std::optional<int> first={},std::optional<int>\
    \ second={}) const {\n        check(u);\n        return component(u,prepare(first,second)).size;\n\
    \    }\n    CactusVertexFailureAnswer query(int u,int v,std::optional<int> first={},\n\
    \                                   std::optional<int> second={}) const {\n  \
    \      check(u);check(v);\n        const auto f=prepare(first,second);\n     \
    \   const auto a=component(u,f),b=component(v,f);\n        bool joined=false;\n\
    \        if (a.size&&b.size&&root_[u]==root_[v]) {\n            if (a.side>=0||b.side>=0)\
    \ joined=a.side==b.side;\n            else {\n                const auto p=tree_->position(v);\n\
    \                joined=!a.a.contains(p)&&!a.b.contains(p);\n            }\n \
    \       }\n        return {joined,count_components(f),a.size,b.size};\n    }\n\
    };\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  - daily/graph/BlockCutForest.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: fast/graph/CactusVertexFailureIndex.hpp
  requiredBy:
  - tests/fast_cactus_vertex_failure_index.cpp
  - benchmarks/cactus_vertex_failures.cpp
  timestamp: '2026-12-22 14:58:09+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/CactusVertexFailureIndex.hpp
layout: document
title: "\u30AB\u30AF\u30BF\u30B9\u30B0\u30E9\u30D5\u306E\u9AD8\u30052\u9802\u70B9\u524A\
  \u9664\u5F8C\u306E\u9023\u7D50\u6027\u30FB\u6210\u5206\u30B5\u30A4\u30BA"
---

## 問題

無向カクタスグラフが与えられる。各問い合わせで高々 2 頂点を取り除き、
残ったグラフの成分数、指定した 2 頂点が属する成分の大きさと連結性を求める。
削除は各問い合わせにだけ適用され、次の問い合わせには引き継がない。

2 頂点が同じ閉路上なら、削除後に閉路の両側が分離することがある。
木、非連結グラフ、孤立点も扱う。

## API

`#include "fast/graph/CactusVertexFailureIndex.hpp"`、名前空間は `eez::fast`。頂点は $0$ 始まり。

- `CactusVertexFailureIndex(n, edges)`：
  各二重連結成分が橋または単純な閉路であるグラフを構築する。
  平行辺 2 本は長さ 2 の閉路とみなす。自己ループ、平行辺 3 本以上、弦のある閉路などは受け付けない。
- `query(u,v,a,b)`：頂点 $a,b$ を削除し、`{connected,components,size_u,size_v}` を返す。
- `components_after(a,b)`、`component_size_after(u,a,b)` は個別の値を返す。
  `a,b` はそれぞれ省略または `nullopt` で削除なし。同じ頂点を指定したら 1 回だけ削除する。
- 削除された照会頂点の成分サイズは 0。削除された頂点自身とは連結でない。

範囲外の頂点は `out_of_range`、カクタスの条件を満たさない場合や負の頂点数は `invalid_argument`。
補助木の頂点数が内部の整数範囲を超えた場合は `length_error`。
構築後は元の辺列を借用しない。

~~~cpp
#include "fast/graph/CactusVertexFailureIndex.hpp"
#include <cassert>
#include <utility>

int main() {
    const std::pair<int,int> edges[]{ {0,1}, {1,2}, {2,3}, {3,0}, {0,4}, {2,5} };
    const eez::fast::CactusVertexFailureIndex index(6,edges);
    const auto a=index.query(1,3,0);
    assert(a.connected && a.components==2 && a.size_u==4);
    const auto b=index.query(1,3,0,2);
    assert(!b.connected && b.components==4 && b.size_u==1 && b.size_v==1);
    assert(index.component_size_after(0,0,2)==0);
}
~~~

## 仕組み

ブロックカット木で、照会頂点から見た削除頂点の向こう側を取り除く。
2 つの除去範囲は互いに素か、一方が他方を含むため、部分木サイズでその合併を数えられる。

ただし、削除頂点が同じ閉路にある場合だけ、ブロックカット木では表せない分断が起きる。
元の閉路を 2 本の開いた弧に分け、各閉路頂点から外につながる枝のサイズを累積和で数える。
照会頂点から閉路への入口が削除された頂点なら、その照会頂点は既に閉路から切り離されており、
弧による補正は不要。そうでなければ、入口が属する弧の頂点数を返す。

壊れていない閉路の個数を $$C'$$ とすると、成分数は $$\lvert V'\rvert-\lvert E'\rvert+C'$$。
削除頂点同士を結ぶ辺と、2 頂点が共有する閉路を二重に引かないよう補正する。

## 計算量

頂点数 $N$、辺数 $M$。Union-Find とブロックカット木、重軽分解で
構築 $O((N+M)\alpha(N))$、領域 $O(N+M)$、各照会 $O(\log N)$。
$\alpha$ は逆 Ackermann 関数。頂点 1 個だけの削除後の連結性なら、
一般の無向グラフにも使える
[BlockCutForest](https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html) が別にある。

## 実測

`benchmarks/cactus_vertex_failures.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）。比較先は、削除頂点に接する辺を列挙して
[BatchEdgeFailureConnectivity](https://28q.github.io/eezCPLibrary/daily/graph/BatchEdgeFailureConnectivity.hpp.html)
に一括で渡す方法。削除頂点として残る孤立点を除外し、同じ答えを返すことを確認した。

| 頂点数・照会数・条件 | 構築 | 照会 | 合計 | 辺削除に変換 | 照会ごとの BFS |
| --- | ---: | ---: | ---: | ---: | ---: |
| 85,000・60,000、閉路をつないだグラフ | 56.33 | 17.92 | 75.63 | 522 | 未計測 |
| 26,000・6,400、高次数の頂点を繰り返し削除 | 7.89 | 0.82 | 8.67 | 811 | 未計測 |
| 85,000・8、閉路をつないだグラフ | 30.03 | 0.01 | 30.04 | 8.12 | 12.93 |

問い合わせが少なければ前処理の分だけ遅い場合がある。
構築後は問い合わせをまとめて用意する必要がなく、高次数の削除でも入射辺を列挙しない。

検索例：カクタス、二頂点削除、成分数、閉路上の分断、vertex failure connectivity。
