---
data:
  _extendedDependsOn:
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
    path: tests/cactus_path_fold.cpp
    title: tests/cactus_path_fold.cpp
  - icon: ':warning:'
    path: verify/custom/cactus_path_fold.cpp
    title: verify/custom/cactus_path_fold.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/CactusPathFold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusPathFold.hpp
  bundledCode: "#line 2 \"daily/graph/CactusPathFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CactusPathFold.hpp.html\n\
    // Sum of ordered path products in a static cactus multigraph.\n\n#include <cstddef>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/BlockCutForest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html\n\
    #include <algorithm>\n#line 10 \"daily/graph/BlockCutForest.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass BlockCutForest {\n    std::vector<std::vector<int>> blocks_,\
    \ cuts_;\n    std::vector<std::size_t> edge_block_;\n    std::vector<int> tin_,\
    \ tout_, component_;\n    int components_ = 0;\n\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<std::size_t>(v) >= tin_.size())\n      \
    \      throw std::out_of_range(\"block-cut forest vertex outside graph\");\n \
    \   }\n\n    int part(int v, int x) const {\n        const auto& children = cuts_[x];\n\
    \        auto it = std::upper_bound(children.begin(), children.end(), tin_[v],\n\
    \                                   [&](int time, int child) { return time < tin_[child];\
    \ });\n        if (it != children.begin() && tin_[v] < tout_[*--it]) return *it;\n\
    \        return -1;\n    }\n\n    int local_parts(int x) const {\n        return\
    \ static_cast<int>(cuts_[x].size()) + (component_[x] != x);\n    }\n\npublic:\n\
    \    BlockCutForest(int n, std::span<const std::pair<int, int>> edges) {\n   \
    \     if (n < 0) throw std::invalid_argument(\"negative block-cut forest size\"\
    );\n        if (edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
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
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 14 \"daily/graph/CactusPathFold.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T, class Add, class Multiply>\nclass\
    \ CactusPathFold {\npublic:\n    struct Edge { int u, v; T uv, vu; };\n\n    CactusPathFold(int\
    \ n, std::span<const Edge> edges, T one, Add add, Multiply multiply)\n       \
    \ : one_(std::move(one)), add_(std::move(add)), mul_(std::move(multiply)) {\n\
    \        if (n < 0 || n == std::numeric_limits<int>::max())\n            throw\
    \ std::invalid_argument(\"invalid cactus vertex count\");\n        if (edges.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    too many cactus edges\");\n        std::vector<std::pair<int, int>> ends;\n  \
    \      ends.reserve(edges.size());\n        for (const auto& e : edges) ends.emplace_back(e.u,\
    \ e.v);\n        const BlockCutForest cut(n, ends);\n        const auto& blocks\
    \ = cut.blocks();\n        const auto& ids = cut.edge_blocks();\n        std::vector<std::vector<int>>\
    \ block_edges(blocks.size());\n        std::vector<std::vector<std::size_t>> incident(n);\n\
    \        for (std::size_t i = 0; i < edges.size(); ++i) block_edges[ids[i]].push_back(int(i));\n\
    \        for (std::size_t b = 0; b < blocks.size(); ++b)\n            for (int\
    \ v : blocks[b]) incident[v].push_back(b);\n        cycle_bounds_.resize(blocks.size());\n\
    \        component_.assign(n, -1);\n        parent_block_.assign(n, blocks.size());\n\
    \        cycle_position_.resize(n);\n        std::vector<bool> done(blocks.size(),\
    \ false);\n        std::vector<std::pair<int, int>> tree;\n        std::vector<Both>\
    \ spoke(n + 1, identity()), cycle_weights;\n        std::vector<std::pair<int,\
    \ int>> local(n);\n        std::vector<int> order, vertices;\n        std::vector<Both>\
    \ suffix;\n        tree.reserve(n);\n        order.reserve(n);\n\n        for\
    \ (int root = 0; root < n; ++root) {\n            if (component_[root] != -1)\
    \ continue;\n            component_[root] = root;\n            tree.emplace_back(n,\
    \ root);\n            std::size_t next = order.size();\n            order.push_back(root);\n\
    \            while (next < order.size()) {\n                const int anchor =\
    \ order[next++];\n                const auto link = [&](int v, std::size_t id,\
    \ Both weight) {\n                    component_[v] = root;\n                \
    \    parent_block_[v] = id;\n                    order.push_back(v);\n       \
    \             tree.emplace_back(anchor, v);\n                    spoke[v] = std::move(weight);\n\
    \                };\n                for (const auto b : incident[anchor]) {\n\
    \                    if (done[b]) continue;\n                    done[b] = true;\n\
    \                    const auto& es = block_edges[b];\n                    if\
    \ (es.empty()) continue; // Isolated singleton.\n                    if (es.size()\
    \ == 1) {\n                        const auto& e = edges[es.front()];\n      \
    \                  const int v = e.u == anchor ? e.v : e.u;\n                \
    \        link(v, b, oriented(e, anchor));\n                        continue;\n\
    \                    }\n                    if (es.size() != blocks[b].size())\
    \ bad();\n                    for (int v : blocks[b]) local[v] = {-1, -1};\n \
    \                   const auto add_edge = [&](int v, int id) {\n             \
    \           auto& [first, second] = local[v];\n                        if (first\
    \ == -1) first = id;\n                        else if (second == -1) second =\
    \ id;\n                        else bad();\n                    };\n         \
    \           for (int id : es) {\n                        add_edge(edges[id].u,\
    \ id);\n                        add_edge(edges[id].v, id);\n                 \
    \   }\n\n                    const auto start = cycle_weights.size();\n      \
    \              vertices.clear();\n                    int v = anchor, prev = -1;\n\
    \                    do {\n                        if (vertices.size() == es.size()\
    \ || local[v].second == -1) bad();\n                        const auto [a, z]\
    \ = local[v];\n                        const int id = a != prev ? a : z;\n   \
    \                     vertices.push_back(v);\n                        const auto&\
    \ e = edges[id];\n                        cycle_weights.push_back(oriented(e,\
    \ v));\n                        v = e.u == v ? e.v : e.u;\n                  \
    \      prev = id;\n                    } while (v != anchor);\n              \
    \      if (vertices.size() != es.size()) bad();\n\n                    const auto\
    \ end = cycle_weights.size();\n                    cycle_bounds_[b] = {start,\
    \ end};\n                    const auto k = vertices.size();\n               \
    \     suffix.assign(k + 1, identity());\n                    for (auto i = k;\
    \ i-- > 0;)\n                        suffix[i] = join(cycle_weights[start + i],\
    \ suffix[i + 1]);\n                    Both prefix = identity();\n           \
    \         for (std::size_t i = 1; i < k; ++i) {\n                        prefix\
    \ = join(prefix, cycle_weights[start + i - 1]);\n                        const\
    \ int u = vertices[i];\n                        cycle_position_[u] = start + i;\n\
    \                        link(u, b, Both{add_(prefix.f, suffix[i].r),\n      \
    \                                  add_(prefix.r, suffix[i].f)});\n          \
    \          }\n                }\n            }\n        }\n        hld_.emplace(n\
    \ + 1, tree, n);\n        std::vector<Both> flat;\n        flat.reserve(spoke.size());\n\
    \        for (int i = 0; i <= n; ++i) flat.push_back(std::move(spoke[hld_->vertex_at(i)]));\n\
    \        tree_fold_ = build(flat);\n        cycle_fold_ = build(cycle_weights);\n\
    \    }\n\n    [[nodiscard]] std::optional<T> fold(int u, int v) const {\n    \
    \    check(u);\n        check(v);\n        if (component_[u] != component_[v])\
    \ return std::nullopt;\n        const int w = hld_->lca(u, v);\n        if (w\
    \ != u && w != v) {\n            const int a = hld_->ancestor(u, hld_->depth(u)\
    \ - hld_->depth(w) - 1);\n            const int b = hld_->ancestor(v, hld_->depth(v)\
    \ - hld_->depth(w) - 1);\n            if (parent_block_[a] == parent_block_[b])\
    \ {\n                const T center = around(a, b);\n                return mul_(mul_(tree_path(u,\
    \ a), center), tree_path(b, v));\n            }\n        }\n        return tree_path(u,\
    \ v);\n    }\n\nprivate:\n    struct Both { T f, r; };\n    T one_;\n    Add add_;\n\
    \    Multiply mul_;\n    std::optional<HeavyLightDecomposition> hld_;\n    std::vector<int>\
    \ component_;\n    std::vector<std::size_t> parent_block_, cycle_position_;\n\
    \    std::vector<std::pair<std::size_t, std::size_t>> cycle_bounds_;\n    std::vector<Both>\
    \ tree_fold_, cycle_fold_;\n\n    [[noreturn]] static void bad() { throw std::invalid_argument(\"\
    graph is not a cactus\"); }\n\n    void check(int v) const {\n        if (v <\
    \ 0 || std::size_t(v) >= component_.size())\n            throw std::out_of_range(\"\
    cactus vertex\");\n    }\n\n    Both identity() const { return {one_, one_}; }\n\
    \    static Both oriented(const Edge& e, int from) {\n        return from == e.u\
    \ ? Both{e.uv, e.vu} : Both{e.vu, e.uv};\n    }\n    Both join(const Both& a,\
    \ const Both& b) const {\n        return {mul_(a.f, b.f), mul_(b.r, a.r)};\n \
    \   }\n\n    std::vector<Both> build(const std::vector<Both>& values) const {\n\
    \        std::size_t base = 1;\n        const auto limit = std::vector<Both>().max_size()\
    \ / 2;\n        while (base < values.size() && base <= limit) base *= 2;\n   \
    \     if (base > limit) throw std::length_error(\"cactus fold table too large\"\
    );\n        std::vector<Both> t(base * 2, identity());\n        for (std::size_t\
    \ i = 0; i < values.size(); ++i) t[base + i] = values[i];\n        for (auto i\
    \ = base; --i != 0;) t[i] = join(t[i * 2], t[i * 2 + 1]);\n        return t;\n\
    \    }\n\n    Both range(const std::vector<Both>& t, std::size_t l, std::size_t\
    \ r) const {\n        Both a = identity(), b = identity();\n        for (l +=\
    \ t.size() / 2, r += t.size() / 2; l < r; l /= 2, r /= 2) {\n            if (l\
    \ % 2) a = join(a, t[l++]);\n            if (r % 2) b = join(t[--r], b);\n   \
    \     }\n        return join(a, b);\n    }\n\n    T tree_path(int u, int v) const\
    \ {\n        T answer = one_;\n        hld_->for_each_path(u, v, [&](auto s) {\n\
    \            const Both x = range(tree_fold_, s.l, s.r);\n            answer =\
    \ mul_(answer, s.reversed ? x.r : x.f);\n        }, true);\n        return answer;\n\
    \    }\n\n    T around(int a, int b) const {\n        const auto [start, end]\
    \ = cycle_bounds_[parent_block_[a]];\n        const auto x = cycle_position_[a],\
    \ y = cycle_position_[b];\n        if (x < y) {\n            const auto middle\
    \ = range(cycle_fold_, x, y);\n            const auto before = range(cycle_fold_,\
    \ start, x);\n            const auto after = range(cycle_fold_, y, end);\n   \
    \         return add_(middle.f, mul_(before.r, after.r));\n        }\n       \
    \ const auto middle = range(cycle_fold_, y, x);\n        const auto before = range(cycle_fold_,\
    \ start, y);\n        const auto after = range(cycle_fold_, x, end);\n       \
    \ return add_(middle.r, mul_(after.f, before.f));\n    }\n};\n\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusPathFold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/CactusPathFold.hpp.html\n//\
    \ Sum of ordered path products in a static cactus multigraph.\n\n#include <cstddef>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n#include \"../tree/HeavyLightDecomposition.hpp\"\
    \n#include \"BlockCutForest.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T, class Add, class Multiply>\nclass CactusPathFold {\npublic:\n    struct Edge\
    \ { int u, v; T uv, vu; };\n\n    CactusPathFold(int n, std::span<const Edge>\
    \ edges, T one, Add add, Multiply multiply)\n        : one_(std::move(one)), add_(std::move(add)),\
    \ mul_(std::move(multiply)) {\n        if (n < 0 || n == std::numeric_limits<int>::max())\n\
    \            throw std::invalid_argument(\"invalid cactus vertex count\");\n \
    \       if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n   \
    \         throw std::length_error(\"too many cactus edges\");\n        std::vector<std::pair<int,\
    \ int>> ends;\n        ends.reserve(edges.size());\n        for (const auto& e\
    \ : edges) ends.emplace_back(e.u, e.v);\n        const BlockCutForest cut(n, ends);\n\
    \        const auto& blocks = cut.blocks();\n        const auto& ids = cut.edge_blocks();\n\
    \        std::vector<std::vector<int>> block_edges(blocks.size());\n        std::vector<std::vector<std::size_t>>\
    \ incident(n);\n        for (std::size_t i = 0; i < edges.size(); ++i) block_edges[ids[i]].push_back(int(i));\n\
    \        for (std::size_t b = 0; b < blocks.size(); ++b)\n            for (int\
    \ v : blocks[b]) incident[v].push_back(b);\n        cycle_bounds_.resize(blocks.size());\n\
    \        component_.assign(n, -1);\n        parent_block_.assign(n, blocks.size());\n\
    \        cycle_position_.resize(n);\n        std::vector<bool> done(blocks.size(),\
    \ false);\n        std::vector<std::pair<int, int>> tree;\n        std::vector<Both>\
    \ spoke(n + 1, identity()), cycle_weights;\n        std::vector<std::pair<int,\
    \ int>> local(n);\n        std::vector<int> order, vertices;\n        std::vector<Both>\
    \ suffix;\n        tree.reserve(n);\n        order.reserve(n);\n\n        for\
    \ (int root = 0; root < n; ++root) {\n            if (component_[root] != -1)\
    \ continue;\n            component_[root] = root;\n            tree.emplace_back(n,\
    \ root);\n            std::size_t next = order.size();\n            order.push_back(root);\n\
    \            while (next < order.size()) {\n                const int anchor =\
    \ order[next++];\n                const auto link = [&](int v, std::size_t id,\
    \ Both weight) {\n                    component_[v] = root;\n                \
    \    parent_block_[v] = id;\n                    order.push_back(v);\n       \
    \             tree.emplace_back(anchor, v);\n                    spoke[v] = std::move(weight);\n\
    \                };\n                for (const auto b : incident[anchor]) {\n\
    \                    if (done[b]) continue;\n                    done[b] = true;\n\
    \                    const auto& es = block_edges[b];\n                    if\
    \ (es.empty()) continue; // Isolated singleton.\n                    if (es.size()\
    \ == 1) {\n                        const auto& e = edges[es.front()];\n      \
    \                  const int v = e.u == anchor ? e.v : e.u;\n                \
    \        link(v, b, oriented(e, anchor));\n                        continue;\n\
    \                    }\n                    if (es.size() != blocks[b].size())\
    \ bad();\n                    for (int v : blocks[b]) local[v] = {-1, -1};\n \
    \                   const auto add_edge = [&](int v, int id) {\n             \
    \           auto& [first, second] = local[v];\n                        if (first\
    \ == -1) first = id;\n                        else if (second == -1) second =\
    \ id;\n                        else bad();\n                    };\n         \
    \           for (int id : es) {\n                        add_edge(edges[id].u,\
    \ id);\n                        add_edge(edges[id].v, id);\n                 \
    \   }\n\n                    const auto start = cycle_weights.size();\n      \
    \              vertices.clear();\n                    int v = anchor, prev = -1;\n\
    \                    do {\n                        if (vertices.size() == es.size()\
    \ || local[v].second == -1) bad();\n                        const auto [a, z]\
    \ = local[v];\n                        const int id = a != prev ? a : z;\n   \
    \                     vertices.push_back(v);\n                        const auto&\
    \ e = edges[id];\n                        cycle_weights.push_back(oriented(e,\
    \ v));\n                        v = e.u == v ? e.v : e.u;\n                  \
    \      prev = id;\n                    } while (v != anchor);\n              \
    \      if (vertices.size() != es.size()) bad();\n\n                    const auto\
    \ end = cycle_weights.size();\n                    cycle_bounds_[b] = {start,\
    \ end};\n                    const auto k = vertices.size();\n               \
    \     suffix.assign(k + 1, identity());\n                    for (auto i = k;\
    \ i-- > 0;)\n                        suffix[i] = join(cycle_weights[start + i],\
    \ suffix[i + 1]);\n                    Both prefix = identity();\n           \
    \         for (std::size_t i = 1; i < k; ++i) {\n                        prefix\
    \ = join(prefix, cycle_weights[start + i - 1]);\n                        const\
    \ int u = vertices[i];\n                        cycle_position_[u] = start + i;\n\
    \                        link(u, b, Both{add_(prefix.f, suffix[i].r),\n      \
    \                                  add_(prefix.r, suffix[i].f)});\n          \
    \          }\n                }\n            }\n        }\n        hld_.emplace(n\
    \ + 1, tree, n);\n        std::vector<Both> flat;\n        flat.reserve(spoke.size());\n\
    \        for (int i = 0; i <= n; ++i) flat.push_back(std::move(spoke[hld_->vertex_at(i)]));\n\
    \        tree_fold_ = build(flat);\n        cycle_fold_ = build(cycle_weights);\n\
    \    }\n\n    [[nodiscard]] std::optional<T> fold(int u, int v) const {\n    \
    \    check(u);\n        check(v);\n        if (component_[u] != component_[v])\
    \ return std::nullopt;\n        const int w = hld_->lca(u, v);\n        if (w\
    \ != u && w != v) {\n            const int a = hld_->ancestor(u, hld_->depth(u)\
    \ - hld_->depth(w) - 1);\n            const int b = hld_->ancestor(v, hld_->depth(v)\
    \ - hld_->depth(w) - 1);\n            if (parent_block_[a] == parent_block_[b])\
    \ {\n                const T center = around(a, b);\n                return mul_(mul_(tree_path(u,\
    \ a), center), tree_path(b, v));\n            }\n        }\n        return tree_path(u,\
    \ v);\n    }\n\nprivate:\n    struct Both { T f, r; };\n    T one_;\n    Add add_;\n\
    \    Multiply mul_;\n    std::optional<HeavyLightDecomposition> hld_;\n    std::vector<int>\
    \ component_;\n    std::vector<std::size_t> parent_block_, cycle_position_;\n\
    \    std::vector<std::pair<std::size_t, std::size_t>> cycle_bounds_;\n    std::vector<Both>\
    \ tree_fold_, cycle_fold_;\n\n    [[noreturn]] static void bad() { throw std::invalid_argument(\"\
    graph is not a cactus\"); }\n\n    void check(int v) const {\n        if (v <\
    \ 0 || std::size_t(v) >= component_.size())\n            throw std::out_of_range(\"\
    cactus vertex\");\n    }\n\n    Both identity() const { return {one_, one_}; }\n\
    \    static Both oriented(const Edge& e, int from) {\n        return from == e.u\
    \ ? Both{e.uv, e.vu} : Both{e.vu, e.uv};\n    }\n    Both join(const Both& a,\
    \ const Both& b) const {\n        return {mul_(a.f, b.f), mul_(b.r, a.r)};\n \
    \   }\n\n    std::vector<Both> build(const std::vector<Both>& values) const {\n\
    \        std::size_t base = 1;\n        const auto limit = std::vector<Both>().max_size()\
    \ / 2;\n        while (base < values.size() && base <= limit) base *= 2;\n   \
    \     if (base > limit) throw std::length_error(\"cactus fold table too large\"\
    );\n        std::vector<Both> t(base * 2, identity());\n        for (std::size_t\
    \ i = 0; i < values.size(); ++i) t[base + i] = values[i];\n        for (auto i\
    \ = base; --i != 0;) t[i] = join(t[i * 2], t[i * 2 + 1]);\n        return t;\n\
    \    }\n\n    Both range(const std::vector<Both>& t, std::size_t l, std::size_t\
    \ r) const {\n        Both a = identity(), b = identity();\n        for (l +=\
    \ t.size() / 2, r += t.size() / 2; l < r; l /= 2, r /= 2) {\n            if (l\
    \ % 2) a = join(a, t[l++]);\n            if (r % 2) b = join(t[--r], b);\n   \
    \     }\n        return join(a, b);\n    }\n\n    T tree_path(int u, int v) const\
    \ {\n        T answer = one_;\n        hld_->for_each_path(u, v, [&](auto s) {\n\
    \            const Both x = range(tree_fold_, s.l, s.r);\n            answer =\
    \ mul_(answer, s.reversed ? x.r : x.f);\n        }, true);\n        return answer;\n\
    \    }\n\n    T around(int a, int b) const {\n        const auto [start, end]\
    \ = cycle_bounds_[parent_block_[a]];\n        const auto x = cycle_position_[a],\
    \ y = cycle_position_[b];\n        if (x < y) {\n            const auto middle\
    \ = range(cycle_fold_, x, y);\n            const auto before = range(cycle_fold_,\
    \ start, x);\n            const auto after = range(cycle_fold_, y, end);\n   \
    \         return add_(middle.f, mul_(before.r, after.r));\n        }\n       \
    \ const auto middle = range(cycle_fold_, y, x);\n        const auto before = range(cycle_fold_,\
    \ start, y);\n        const auto after = range(cycle_fold_, x, end);\n       \
    \ return add_(middle.r, mul_(after.f, before.f));\n    }\n};\n\n}  // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: false
  path: daily/graph/CactusPathFold.hpp
  requiredBy:
  - tests/cactus_path_fold.cpp
  - verify/custom/cactus_path_fold.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/CactusPathFold.hpp
layout: document
title: "\u30AB\u30AF\u30BF\u30B9\u4E0A\u306E\u5358\u7D14\u8DEF\u7A4D\u548C"
---

両向きに辺ラベルを持つ無向カクタス森と二頂点の照会に対し、各単純路で始点から終点へ順にラベルを掛け、その積を全単純路について足し合わせる。
グラフは各二重頂点連結成分が橋1本・単純な閉路・孤立点のいずれかとなる
無向カクタス森です。辺IDが異なれば別の辺とし、平行2辺の閉路も扱います。

## API

- `CactusPathFold<T, Add, Multiply>(n, edges, one, add, multiply)`：
  頂点は `[0,n)`、`Edge{u,v,uv,vu}` は両向きのラベルを持ちます。
  自己ループ、カクタスでないグラフ、範囲外の辺端点は例外です。
  `one` は積の単位元、`add` は可換、`multiply` は非可換でも構いません。
  加法と乗法は結合的で、乗法は加法の両側に分配するものとします。
  ラベルはコピー構築・コピー代入でき、関数は `const` 呼び出しできること。加法単位元の指定は不要で、単純路が存在しない場合は `nullopt` と区別する。
- `fold(u,v)`：単純路の積和。同じ頂点では空路1本の `one`、
  非連結なら `nullopt`。範囲外の頂点は例外です。

頂点数 $N$、辺数 $M$ とすると、前処理・領域は $O(N+M)$、照会は $O(\log^2(N+M))$。コピー・演算を定数時間とする。同じ頂点の照会と別成分の照会は定数時間。

$N+M≤1$ でも有効な照会は定数時間。
各閉路を根側の頂点から出る星に置き換え、通常は重軽分解で星の値を畳み込みます。
折り返すところで同じ閉路を通る左右の星辺は、閉路上の直接の2経路で置き換えます。
これにより、同じ閉路を通り直す組を数えずに済みます。

```cpp
#include <cassert>
#include "daily/graph/CactusPathFold.hpp"

int main() {
    const auto add = [](int x, int y) { return x + y; };
    const auto mul = [](int x, int y) { return x * y; };
    using Fold = eez::daily::CactusPathFold<int, decltype(add), decltype(mul)>;
    const Fold::Edge es[] = { {0,1,2,3}, {1,2,5,7}, {2,0,11,13} };
    const Fold fold(4, es, 1, add, mul);
    assert(fold.fold(1,2) == 5 + 3*13);
    assert(!fold.fold(0,3));
}
```

全辺の重みを1にすると経路数になります。
[ABC266 F](https://atcoder.jp/contests/abc266/tasks/abc266_f) の一意性判定はその特殊例です。
