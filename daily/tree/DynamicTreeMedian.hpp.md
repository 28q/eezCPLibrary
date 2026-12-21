---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_tree_median.cpp
    title: tests/daily_dynamic_tree_median.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeMedian.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeMedian.hpp
  bundledCode: "#line 2 \"daily/tree/DynamicTreeMedian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeMedian.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree.hpp\"\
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
    \ 6 \"daily/tree/DynamicTreeMedian.hpp\"\n#include <cstdint>\n#line 8 \"daily/tree/DynamicTreeMedian.hpp\"\
    \n#include <optional>\n#line 13 \"daily/tree/DynamicTreeMedian.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct TreeMedianPath { int u,v; bool all_vertices; };\n\n//\
    \ The minimizing vertices for sum(mass[x]*distance(v,x)), for any positive edge\
    \ lengths.\nclass DynamicTreeMedian {\n    using W = std::uint64_t;\n    HeavyLightDecomposition\
    \ tree;\n    std::vector<W> mass;\n    FenwickTree<W> fenwick;\n    W total =\
    \ 0;\n    int root;\n\n    static int size_checked(std::size_t size) {\n     \
    \   if (size > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n  \
    \          throw std::length_error(\"dynamic tree median size\");\n        return\
    \ static_cast<int>(size);\n    }\n    int lowest(int v,W threshold) const {\n\
    \        int l = 0,r = tree.depth(v);\n        while (l < r) {\n            const\
    \ int mid = l+(r-l)/2;\n            const int a = tree.ancestor(v,mid);\n    \
    \        const auto [begin,end] = tree.subtree(a);\n            if (fenwick.sum(begin,end)\
    \ >= threshold) r = mid;\n            else l = mid+1;\n        }\n        return\
    \ tree.ancestor(v,l);\n    }\n    long long distance(int u,int v) const {\n  \
    \      const auto d = tree.depth(tree.lca(u,v));\n        return (tree.depth(u)-d)+static_cast<long\
    \ long>(tree.depth(v)-d);\n    }\n\npublic:\n    DynamicTreeMedian(std::span<const\
    \ W> weights,std::span<const std::pair<int,int>> edges,int r = 0)\n        : tree(size_checked(weights.size()),edges,r),\
    \ mass(weights.begin(),weights.end()), fenwick(0), root(r) {\n        std::vector<W>\
    \ ordered(weights.size());\n        for (int v = 0; v < tree.size(); ++v) {\n\
    \            const W w = mass[v];\n            if (w > std::numeric_limits<W>::max()-total)\n\
    \                throw std::overflow_error(\"total tree median demand\");\n  \
    \          total += w;\n            ordered[tree.position(v)] = w;\n        }\n\
    \        fenwick = FenwickTree<W>(std::move(ordered));\n    }\n\n    int size()\
    \ const { return tree.size(); }\n    W total_demand() const { return total; }\n\
    \    void set_demand(int v,W weight) {\n        const int pos = tree.position(v);\
    \ // checks v before reading mass[v]\n        const W rest = total-mass[v];\n\
    \        if (weight > std::numeric_limits<W>::max()-rest)\n            throw std::overflow_error(\"\
    total tree median demand\");\n        // Unsigned subtraction encodes negative\
    \ deltas; every updated node's\n        // actual sum is in [0,total], so the\
    \ final modular sum is exact.\n        fenwick.add(pos,weight-mass[v]);\n    \
    \    mass[v] = weight;\n        total = rest+weight;\n    }\n    std::optional<TreeMedianPath>\
    \ medians() const {\n        if (!tree.size()) return std::nullopt;\n        if\
    \ (!total) return TreeMedianPath{root,root,true};\n        const W half = total/2;\n\
    \        const int w = tree.vertex_at(static_cast<int>(fenwick.lower_bound(half+1)));\n\
    \        const int hub = lowest(w,half+1);\n        if (total&1) return TreeMedianPath{hub,hub,false};\n\
    \n        // A subtree with exactly half the mass intersects at least one of\n\
    \        // the two middle ranks. The strict hub covers the other endpoint when\n\
    \        // both ranks happen to lie in the same half-mass branch.\n        const\
    \ int v = tree.vertex_at(static_cast<int>(fenwick.lower_bound(half)));\n     \
    \   const int a = lowest(v,half), b = lowest(w,half);\n        TreeMedianPath\
    \ path{hub,a,false};\n        long long far = distance(hub,a);\n        if (const\
    \ auto d = distance(hub,b); d > far) { path = {hub,b,false}; far = d; }\n    \
    \    if (distance(a,b) > far) path = {a,b,false};\n        return path;\n    }\n\
    \    bool is_median(int v) const {\n        (void)tree.depth(v);\n        const\
    \ auto p = medians();\n        return p->all_vertices || distance(p->u,v)+distance(v,p->v)\
    \ == distance(p->u,p->v);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeMedian.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeMedian.hpp.html\n\
    #include \"HeavyLightDecomposition.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct TreeMedianPath { int u,v; bool all_vertices;\
    \ };\n\n// The minimizing vertices for sum(mass[x]*distance(v,x)), for any positive\
    \ edge lengths.\nclass DynamicTreeMedian {\n    using W = std::uint64_t;\n   \
    \ HeavyLightDecomposition tree;\n    std::vector<W> mass;\n    FenwickTree<W>\
    \ fenwick;\n    W total = 0;\n    int root;\n\n    static int size_checked(std::size_t\
    \ size) {\n        if (size > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"dynamic tree median size\");\n        return\
    \ static_cast<int>(size);\n    }\n    int lowest(int v,W threshold) const {\n\
    \        int l = 0,r = tree.depth(v);\n        while (l < r) {\n            const\
    \ int mid = l+(r-l)/2;\n            const int a = tree.ancestor(v,mid);\n    \
    \        const auto [begin,end] = tree.subtree(a);\n            if (fenwick.sum(begin,end)\
    \ >= threshold) r = mid;\n            else l = mid+1;\n        }\n        return\
    \ tree.ancestor(v,l);\n    }\n    long long distance(int u,int v) const {\n  \
    \      const auto d = tree.depth(tree.lca(u,v));\n        return (tree.depth(u)-d)+static_cast<long\
    \ long>(tree.depth(v)-d);\n    }\n\npublic:\n    DynamicTreeMedian(std::span<const\
    \ W> weights,std::span<const std::pair<int,int>> edges,int r = 0)\n        : tree(size_checked(weights.size()),edges,r),\
    \ mass(weights.begin(),weights.end()), fenwick(0), root(r) {\n        std::vector<W>\
    \ ordered(weights.size());\n        for (int v = 0; v < tree.size(); ++v) {\n\
    \            const W w = mass[v];\n            if (w > std::numeric_limits<W>::max()-total)\n\
    \                throw std::overflow_error(\"total tree median demand\");\n  \
    \          total += w;\n            ordered[tree.position(v)] = w;\n        }\n\
    \        fenwick = FenwickTree<W>(std::move(ordered));\n    }\n\n    int size()\
    \ const { return tree.size(); }\n    W total_demand() const { return total; }\n\
    \    void set_demand(int v,W weight) {\n        const int pos = tree.position(v);\
    \ // checks v before reading mass[v]\n        const W rest = total-mass[v];\n\
    \        if (weight > std::numeric_limits<W>::max()-rest)\n            throw std::overflow_error(\"\
    total tree median demand\");\n        // Unsigned subtraction encodes negative\
    \ deltas; every updated node's\n        // actual sum is in [0,total], so the\
    \ final modular sum is exact.\n        fenwick.add(pos,weight-mass[v]);\n    \
    \    mass[v] = weight;\n        total = rest+weight;\n    }\n    std::optional<TreeMedianPath>\
    \ medians() const {\n        if (!tree.size()) return std::nullopt;\n        if\
    \ (!total) return TreeMedianPath{root,root,true};\n        const W half = total/2;\n\
    \        const int w = tree.vertex_at(static_cast<int>(fenwick.lower_bound(half+1)));\n\
    \        const int hub = lowest(w,half+1);\n        if (total&1) return TreeMedianPath{hub,hub,false};\n\
    \n        // A subtree with exactly half the mass intersects at least one of\n\
    \        // the two middle ranks. The strict hub covers the other endpoint when\n\
    \        // both ranks happen to lie in the same half-mass branch.\n        const\
    \ int v = tree.vertex_at(static_cast<int>(fenwick.lower_bound(half)));\n     \
    \   const int a = lowest(v,half), b = lowest(w,half);\n        TreeMedianPath\
    \ path{hub,a,false};\n        long long far = distance(hub,a);\n        if (const\
    \ auto d = distance(hub,b); d > far) { path = {hub,b,false}; far = d; }\n    \
    \    if (distance(a,b) > far) path = {a,b,false};\n        return path;\n    }\n\
    \    bool is_median(int v) const {\n        (void)tree.depth(v);\n        const\
    \ auto p = medians();\n        return p->all_vertices || distance(p->u,v)+distance(v,p->v)\
    \ == distance(p->u,p->v);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/tree/DynamicTreeMedian.hpp
  requiredBy:
  - tests/daily_dynamic_tree_median.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/DynamicTreeMedian.hpp
layout: document
title: "\u9700\u8981\u3092\u66F4\u65B0\u3067\u304D\u308B\u6728\u4E0A\u306E\u91CD\u307F\
  \u4ED8\u304D\u4E2D\u592E\u5024 (DynamicTreeMedian)"
---

正の辺長を持つ木と各頂点の非負需要が与えられる。頂点の需要を更新しながら、全頂点への距離を需要で重み付けした総和が最小となる頂点をすべて求める。

## 問題例

木状の道路網で各地点の利用者数が変わる。利用者全員の移動距離の合計を最小にする施設の候補地点を求める。辺の長さがどれも正なら、最適な頂点の集合は辺長の具体値に依存しない。

## API

- `DynamicTreeMedian(weights,edges,root=0)`: 固定した無向木を構築し、頂点数は `weights.size()` で決まる。辺長を入力する必要はない。需要は `uint64_t`、総需要も同型の範囲内。
- `size()`、`total_demand()`：頂点数と総需要。
- `set_demand(v,w)`: 頂点 `v` の需要を置き換える。総需要が範囲を超える更新は例外になり、状態を変えない。
- `medians()`: `u,v` を両端とするパス上の頂点がすべて、かつそれだけが最適。総需要 0 なら `all_vertices` が真で全頂点最適（両端は根）。空の木なら `nullopt`。
- `is_median(v)`: 頂点 `v` が最適か。最小の距離総和の値自体は返さない。辺長 0 を許す場合は追加の最適頂点を取りこぼす可能性がある。
  `set_demand` と `is_median` は先に頂点を検査し、範囲外は `std::out_of_range`。空の木に有効な頂点 ID はない。

## 計算量

構築 $O(N)$、更新 $O(\log N)$、取得 $O(\log^2 N)$、領域 $O(N)$。
$N$ は頂点数（対数は $N\ge2$）。中央値パス取得・頂点判定の最悪時間は同じで、総需要 0 ならどちらも $O(1)$。空の木のパス取得も $O(1)$。

ある頂点を除いたとき、どの連結成分にも全需要の半分を超える需要がなければ最適。部分木の需要を DFS 順の Fenwick 木で保持し、中央の需要順位から最適頂点列の両端を特定する。

```cpp
#include "daily/tree/DynamicTreeMedian.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::uint64_t> weights{4,0,4};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        DynamicTreeMedian med(weights,edges);
        assert(med.is_median(0) && med.is_median(1) && med.is_median(2));
        med.set_demand(2,5);
        assert(!med.is_median(1) && med.is_median(2));
}
```
