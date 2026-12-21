---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_equal_distance_tree_vertices.cpp
    title: tests/daily_equal_distance_tree_vertices.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/EqualDistanceTreeVertices.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/EqualDistanceTreeVertices.hpp
  bundledCode: "#line 2 \"daily/tree/EqualDistanceTreeVertices.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/EqualDistanceTreeVertices.hpp.html\n\
    #line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass HeavyLightDecomposition {\npublic:\n    struct Segment { int l,r; bool\
    \ reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/tree/TreeDiameter.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n#include\
    \ <algorithm>\n#include <cstdint>\n#line 10 \"daily/tree/TreeDiameter.hpp\"\n\n\
    namespace eez::daily {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length\
    \ = 1; };\nstruct TreeDiameter {\n    std::int64_t length = 0, radius = 0;\n \
    \   std::vector<int> path, centers;\n    std::vector<std::int64_t> eccentricity;\n\
    };\n\n// Nonnegative lengths. A zero-edge path is allowed; centers are vertices.\n\
    inline TreeDiameter tree_diameter(int n, std::span<const TreeLengthEdge> edges)\
    \ {\n    if (n < 0 || edges.size() != (n ? std::size_t(n - 1) : 0))\n        throw\
    \ std::invalid_argument(\"expected a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 10 \"daily/tree/EqualDistanceTreeVertices.hpp\"\
    \n#include <optional>\n#line 15 \"daily/tree/EqualDistanceTreeVertices.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct EquidistantTreeResult { int count; std::uint64_t\
    \ mass; std::optional<int> midpoint; };\n\nclass EqualDistanceTreeVertices {\n\
    \    using D = std::int64_t;\n    using W = std::uint64_t;\n    struct Compressed\
    \ {\n        std::vector<int> component, representative;\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<D> lengths;\n    };\n    static Compressed compress(int\
    \ n,std::span<const TreeLengthEdge> input) {\n        if (n < 0 || input.size()\
    \ != static_cast<std::size_t>(n ? n-1 : 0))\n            throw std::invalid_argument(\"\
    expected a tree for equidistance\");\n        UnionFind validate(n), zero(n);\n\
    \        D sum = 0;\n        for (auto [u,v,w] : input) {\n            if (u <\
    \ 0 || u >= n || v < 0 || v >= n)\n                throw std::out_of_range(\"\
    equidistant tree endpoint\");\n            if (w < 0 || !validate.merge(u,v))\n\
    \                throw std::invalid_argument(\"expected a tree with nonnegative\
    \ lengths\");\n            if (w > std::numeric_limits<D>::max()-sum) throw std::overflow_error(\"\
    sum of tree lengths\");\n            sum += w;\n            if (!w) zero.merge(u,v);\n\
    \        }\n        Compressed c;\n        std::vector<int> id(n,-1);\n      \
    \  c.component.resize(n);\n        for (int v = 0; v < n; ++v) {\n           \
    \ auto& i = id[zero.leader(v)];\n            if (i < 0) { i = static_cast<int>(c.representative.size());\
    \ c.representative.push_back(v); }\n            c.component[v] = i;\n        }\n\
    \        for (auto [u,v,w] : input) if (w) {\n            c.edges.emplace_back(c.component[u],c.component[v]);\
    \ c.lengths.push_back(w);\n        }\n        return c;\n    }\n\n    HeavyLightDecomposition\
    \ tree;\n    std::vector<int> component, representative, count;\n    std::vector<D>\
    \ depth;\n    std::vector<W> mass;\n    FenwickTree<W> fenwick;\n    W total =\
    \ 0;\n\n    EqualDistanceTreeVertices(Compressed c,std::span<const W> initial)\n\
    \        : tree(static_cast<int>(c.representative.size()),c.edges),component(std::move(c.component)),\n\
    \          representative(std::move(c.representative)),count(tree.size()),depth(tree.size()),\n\
    \          mass(component.size(),1),fenwick(0) {\n        if (!initial.empty()\
    \ && initial.size() != component.size())\n            throw std::invalid_argument(\"\
    equidistant tree mass size\");\n        if (!initial.empty()) mass.assign(initial.begin(),initial.end());\n\
    \        std::vector<W> ordered(tree.size());\n        std::vector<D> above(tree.size());\n\
    \        for (std::size_t e = 0; e < c.edges.size(); ++e) {\n            const\
    \ auto [u,v] = c.edges[e];\n            above[tree.parent(u) == v ? u : v] = c.lengths[e];\n\
    \        }\n        for (int i = 1; i < tree.size(); ++i) {\n            const\
    \ int v = tree.vertex_at(i);\n            depth[v] = depth[tree.parent(v)]+above[v];\n\
    \        }\n        for (std::size_t v = 0; v < mass.size(); ++v) {\n        \
    \    if (mass[v] > std::numeric_limits<W>::max()-total)\n                throw\
    \ std::overflow_error(\"sum of equidistant tree masses\");\n            total\
    \ += mass[v];\n            const int a = component[v];\n            ++count[a];\
    \ ordered[tree.position(a)] += mass[v];\n        }\n        for (int i = tree.size();\
    \ i-- > 1;) {\n            const int v = tree.vertex_at(i);\n            count[tree.parent(v)]\
    \ += count[v];\n        }\n        fenwick = FenwickTree<W>(std::move(ordered));\n\
    \    }\n    std::pair<int,W> side(int center,int toward) const {\n        const\
    \ int next = tree.kth_on_path(center,toward,1);\n        const bool down = tree.parent(next)\
    \ == center;\n        const int x = down ? next : center;\n        const auto\
    \ [l,r] = tree.subtree(x);\n        const W w = fenwick.sum(l,r);\n        return\
    \ down ? std::pair{count[x],w} :\n                      std::pair{static_cast<int>(component.size())-count[x],total-w};\n\
    \    }\n\npublic:\n    EqualDistanceTreeVertices(int n,std::span<const TreeLengthEdge>\
    \ edges,\n                              std::span<const W> initial = {})\n   \
    \     : EqualDistanceTreeVertices(compress(n,edges),initial) {}\n\n    void set_mass(int\
    \ v,W w) {\n        const int a = component.at(v);\n        const W rest = total-mass[v];\n\
    \        if (w > std::numeric_limits<W>::max()-rest)\n            throw std::overflow_error(\"\
    sum of equidistant tree masses\");\n        fenwick.add(tree.position(a),w-mass[v]);\n\
    \        mass[v] = w; total = rest+w;\n    }\n\n    EquidistantTreeResult query(int\
    \ u,int v) const {\n        u = component.at(u); v = component.at(v);\n      \
    \  const int n = static_cast<int>(component.size());\n        if (u == v) return\
    \ {n,total,std::nullopt};\n        const int a = tree.lca(u,v);\n        const\
    \ D length = (depth[u]-depth[a])+(depth[v]-depth[a]);\n        if (length%2) return\
    \ {0,0,std::nullopt};\n        const D half = length/2;\n        const int x =\
    \ depth[u]-depth[a] >= half ? u : v;\n        const D target = depth[x]-half;\n\
    \        int l = 0,r = tree.depth(x)-tree.depth(a);\n        while (l < r) {\n\
    \            const int mid = l+(r-l)/2;\n            if (depth[tree.ancestor(x,mid)]\
    \ <= target) r = mid;\n            else l = mid+1;\n        }\n        const int\
    \ m = tree.ancestor(x,l);\n        if (depth[m] != target) return {0,0,std::nullopt};\n\
    \        const auto [c,w] = side(m,u);\n        const auto [d,z] = side(m,v);\n\
    \        return {n-c-d,total-w-z,representative[m]};\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/EqualDistanceTreeVertices.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/EqualDistanceTreeVertices.hpp.html\n\
    #include \"HeavyLightDecomposition.hpp\"\n#include \"TreeDiameter.hpp\"\n#include\
    \ \"../data-structure/FenwickTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct EquidistantTreeResult { int count; std::uint64_t\
    \ mass; std::optional<int> midpoint; };\n\nclass EqualDistanceTreeVertices {\n\
    \    using D = std::int64_t;\n    using W = std::uint64_t;\n    struct Compressed\
    \ {\n        std::vector<int> component, representative;\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<D> lengths;\n    };\n    static Compressed compress(int\
    \ n,std::span<const TreeLengthEdge> input) {\n        if (n < 0 || input.size()\
    \ != static_cast<std::size_t>(n ? n-1 : 0))\n            throw std::invalid_argument(\"\
    expected a tree for equidistance\");\n        UnionFind validate(n), zero(n);\n\
    \        D sum = 0;\n        for (auto [u,v,w] : input) {\n            if (u <\
    \ 0 || u >= n || v < 0 || v >= n)\n                throw std::out_of_range(\"\
    equidistant tree endpoint\");\n            if (w < 0 || !validate.merge(u,v))\n\
    \                throw std::invalid_argument(\"expected a tree with nonnegative\
    \ lengths\");\n            if (w > std::numeric_limits<D>::max()-sum) throw std::overflow_error(\"\
    sum of tree lengths\");\n            sum += w;\n            if (!w) zero.merge(u,v);\n\
    \        }\n        Compressed c;\n        std::vector<int> id(n,-1);\n      \
    \  c.component.resize(n);\n        for (int v = 0; v < n; ++v) {\n           \
    \ auto& i = id[zero.leader(v)];\n            if (i < 0) { i = static_cast<int>(c.representative.size());\
    \ c.representative.push_back(v); }\n            c.component[v] = i;\n        }\n\
    \        for (auto [u,v,w] : input) if (w) {\n            c.edges.emplace_back(c.component[u],c.component[v]);\
    \ c.lengths.push_back(w);\n        }\n        return c;\n    }\n\n    HeavyLightDecomposition\
    \ tree;\n    std::vector<int> component, representative, count;\n    std::vector<D>\
    \ depth;\n    std::vector<W> mass;\n    FenwickTree<W> fenwick;\n    W total =\
    \ 0;\n\n    EqualDistanceTreeVertices(Compressed c,std::span<const W> initial)\n\
    \        : tree(static_cast<int>(c.representative.size()),c.edges),component(std::move(c.component)),\n\
    \          representative(std::move(c.representative)),count(tree.size()),depth(tree.size()),\n\
    \          mass(component.size(),1),fenwick(0) {\n        if (!initial.empty()\
    \ && initial.size() != component.size())\n            throw std::invalid_argument(\"\
    equidistant tree mass size\");\n        if (!initial.empty()) mass.assign(initial.begin(),initial.end());\n\
    \        std::vector<W> ordered(tree.size());\n        std::vector<D> above(tree.size());\n\
    \        for (std::size_t e = 0; e < c.edges.size(); ++e) {\n            const\
    \ auto [u,v] = c.edges[e];\n            above[tree.parent(u) == v ? u : v] = c.lengths[e];\n\
    \        }\n        for (int i = 1; i < tree.size(); ++i) {\n            const\
    \ int v = tree.vertex_at(i);\n            depth[v] = depth[tree.parent(v)]+above[v];\n\
    \        }\n        for (std::size_t v = 0; v < mass.size(); ++v) {\n        \
    \    if (mass[v] > std::numeric_limits<W>::max()-total)\n                throw\
    \ std::overflow_error(\"sum of equidistant tree masses\");\n            total\
    \ += mass[v];\n            const int a = component[v];\n            ++count[a];\
    \ ordered[tree.position(a)] += mass[v];\n        }\n        for (int i = tree.size();\
    \ i-- > 1;) {\n            const int v = tree.vertex_at(i);\n            count[tree.parent(v)]\
    \ += count[v];\n        }\n        fenwick = FenwickTree<W>(std::move(ordered));\n\
    \    }\n    std::pair<int,W> side(int center,int toward) const {\n        const\
    \ int next = tree.kth_on_path(center,toward,1);\n        const bool down = tree.parent(next)\
    \ == center;\n        const int x = down ? next : center;\n        const auto\
    \ [l,r] = tree.subtree(x);\n        const W w = fenwick.sum(l,r);\n        return\
    \ down ? std::pair{count[x],w} :\n                      std::pair{static_cast<int>(component.size())-count[x],total-w};\n\
    \    }\n\npublic:\n    EqualDistanceTreeVertices(int n,std::span<const TreeLengthEdge>\
    \ edges,\n                              std::span<const W> initial = {})\n   \
    \     : EqualDistanceTreeVertices(compress(n,edges),initial) {}\n\n    void set_mass(int\
    \ v,W w) {\n        const int a = component.at(v);\n        const W rest = total-mass[v];\n\
    \        if (w > std::numeric_limits<W>::max()-rest)\n            throw std::overflow_error(\"\
    sum of equidistant tree masses\");\n        fenwick.add(tree.position(a),w-mass[v]);\n\
    \        mass[v] = w; total = rest+w;\n    }\n\n    EquidistantTreeResult query(int\
    \ u,int v) const {\n        u = component.at(u); v = component.at(v);\n      \
    \  const int n = static_cast<int>(component.size());\n        if (u == v) return\
    \ {n,total,std::nullopt};\n        const int a = tree.lca(u,v);\n        const\
    \ D length = (depth[u]-depth[a])+(depth[v]-depth[a]);\n        if (length%2) return\
    \ {0,0,std::nullopt};\n        const D half = length/2;\n        const int x =\
    \ depth[u]-depth[a] >= half ? u : v;\n        const D target = depth[x]-half;\n\
    \        int l = 0,r = tree.depth(x)-tree.depth(a);\n        while (l < r) {\n\
    \            const int mid = l+(r-l)/2;\n            if (depth[tree.ancestor(x,mid)]\
    \ <= target) r = mid;\n            else l = mid+1;\n        }\n        const int\
    \ m = tree.ancestor(x,l);\n        if (depth[m] != target) return {0,0,std::nullopt};\n\
    \        const auto [c,w] = side(m,u);\n        const auto [d,z] = side(m,v);\n\
    \        return {n-c-d,total-w-z,representative[m]};\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/tree/TreeDiameter.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/tree/EqualDistanceTreeVertices.hpp
  requiredBy:
  - tests/daily_equal_distance_tree_vertices.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/EqualDistanceTreeVertices.hpp
layout: document
title: "\u6728\u306E\u4E8C\u9802\u70B9\u304B\u3089\u7B49\u8DDD\u96E2\u306B\u3042\u308B\
  \u9802\u70B9 (EqualDistanceTreeVertices)"
---

非負の辺長を持つ木と二頂点が与えられる。二頂点から等距離にある頂点の個数と、それらの頂点の重みの総和を求める。頂点重みは更新できる。

## 問題例

二人が同じ移動距離で到着できる待ち合わせ場所の個数を求める。[Codeforces 519E](https://codeforces.com/problemset/problem/519/E) は辺長が全て 1 の場合。

## API

- `EqualDistanceTreeVertices(n,edges,initial={})`: `TreeLengthEdge` の無向木。辺長は非負で総和は符号付き 64 bit に収まること。初期重みの指定が空なら全頂点の重みは 1。空でなければ頂点数分の重みを指定する。
- `query(u,v)`: 等距離の頂点数 `count` と重み合計 `mass`。`midpoint` は中点に対応する 0 長辺連結成分で最小の元の頂点 ID。二頂点が同じ 0 長辺連結成分にある場合は全頂点が該当し、`midpoint` のみ `nullopt`。該当頂点なしなら `{0,0,nullopt}`。
- `set_mass(v,w)`: 頂点重みを置き換える。重みとその合計は `uint64_t` の範囲内。総重みが超過する場合は `std::overflow_error` で状態を保つ。辺長の変更は扱わない。

## 計算量

元の頂点数を $N$、0 長辺縮約後の頂点数を $C$ とする。非空木で構築 $O(N\alpha(N))$、領域 $O(N)$。
照会 $O(\log^2 C)$、重み更新 $O(\log C)$。同じ縮約頂点への照会は $O(1)$。空木には有効な頂点照会・更新はない。

縮約頂点数 $C=1$ の照会・重み更新は定数時間。

長さ 0 の辺を縮約する。二頂点間のパスの中点が頂点なら、そこから双方へ向かう二方向の成分を除く。中点が正長の辺の内部なら該当する頂点はない。

```cpp
#include "daily/tree/EqualDistanceTreeVertices.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<TreeLengthEdge> edges{ {0,1,3}, {1,2,0}, {2,3,3}, {2,4,5} };
        EqualDistanceTreeVertices x(5,edges);
        assert(x.query(0,3).count == 3);
        x.set_mass(4,12);
        assert(x.query(0,3).mass == 14);
}
```
