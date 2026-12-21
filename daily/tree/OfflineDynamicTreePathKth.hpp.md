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
    path: tests/daily_offline_dynamic_tree_path_kth.cpp
    title: tests/daily_offline_dynamic_tree_path_kth.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/OfflineDynamicTreePathKth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineDynamicTreePathKth.hpp
  bundledCode: "#line 2 \"daily/tree/OfflineDynamicTreePathKth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineDynamicTreePathKth.hpp.html\n\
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
    \ 5 \"daily/tree/OfflineDynamicTreePathKth.hpp\"\n#include <algorithm>\n#line\
    \ 7 \"daily/tree/OfflineDynamicTreePathKth.hpp\"\n#include <cstdint>\n#include\
    \ <functional>\n#line 12 \"daily/tree/OfflineDynamicTreePathKth.hpp\"\n#include\
    \ <type_traits>\n#line 14 \"daily/tree/OfflineDynamicTreePathKth.hpp\"\n#include\
    \ <variant>\n#line 16 \"daily/tree/OfflineDynamicTreePathKth.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct TreePathKthQuery { int u,v,k; };\ntemplate<class T> struct\
    \ TreePathKthSet { int vertex; T key; };\ntemplate<class T> using TreePathKthOperation\
    \ = std::variant<TreePathKthSet<T>,TreePathKthQuery>;\n\ntemplate<class T,class\
    \ Less = std::less<T>>\nstd::vector<T> offline_dynamic_tree_path_kth(\n    const\
    \ std::vector<T>& initial,std::span<const std::pair<int,int>> edges,\n    std::span<const\
    \ TreePathKthOperation<std::type_identity_t<T>>> operations,Less less = {}) {\n\
    \    using Id = std::size_t;\n    using I = std::int64_t;\n    constexpr auto\
    \ bound = static_cast<Id>(std::numeric_limits<int>::max());\n    if (initial.size()\
    \ > bound) throw std::length_error(\"dynamic tree kth size\");\n    const HeavyLightDecomposition\
    \ tree(static_cast<int>(initial.size()),edges);\n    std::vector<T> keys = initial;\n\
    \    for (const auto& op : operations)\n        if (const auto* p = std::get_if<TreePathKthSet<T>>(&op))\
    \ keys.push_back(p->key);\n    std::sort(keys.begin(),keys.end(),less);\n    keys.erase(std::unique(keys.begin(),keys.end(),[&](const\
    \ T& a,const T& b) {\n        return !less(a,b) && !less(b,a);\n    }),keys.end());\n\
    \    if (keys.size() > bound) throw std::length_error(\"dynamic tree kth key count\"\
    );\n    auto rank = [&](const T& x) {\n        return static_cast<int>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());\n\
    \    };\n\n    struct Event {\n        int a,b,c,arg;\n        Id id;\n      \
    \  int delta;\n        bool low = false;\n    };\n    std::vector<int> current(tree.size());\n\
    \    std::vector<Event> events;\n    std::vector<int> answer;\n    auto update\
    \ = [&](int v,int key,int delta) {\n        const auto [l,r] = tree.subtree(v);\n\
    \        events.push_back({l,r,0,key,0,delta});\n    };\n    for (int v = 0; v\
    \ < tree.size(); ++v) {\n        current[v] = rank(initial[v]);\n        update(v,current[v],1);\n\
    \    }\n    for (const auto& op : operations) {\n        if (const auto* p = std::get_if<TreePathKthSet<T>>(&op))\
    \ {\n            if (p->vertex < 0 || p->vertex >= tree.size())\n            \
    \    throw std::out_of_range(\"dynamic tree kth update vertex\");\n          \
    \  const int k = rank(p->key), old = current[p->vertex];\n            if (k !=\
    \ old) {\n                update(p->vertex,old,-1); update(p->vertex,k,1);\n \
    \               current[p->vertex] = k;\n            }\n        } else {\n   \
    \         const auto [u,v,k] = std::get<TreePathKthQuery>(op);\n            const\
    \ int a = tree.lca(u,v), d = tree.depth(a);\n            const int length = (tree.depth(u)-d)+(tree.depth(v)-d)+1;\n\
    \            if (k < 0 || k >= length) throw std::out_of_range(\"dynamic tree\
    \ kth rank\");\n            events.push_back({tree.position(u),tree.position(v),tree.position(a),k,answer.size(),0});\n\
    \            answer.push_back(0);\n        }\n    }\n    if (answer.empty()) return\
    \ {};\n    FenwickTree<I> bit(static_cast<Id>(tree.size())+1);\n    std::vector<int>\
    \ active(tree.size());\n    std::vector<Event> scratch(events.size());\n    auto\
    \ apply = [&](const Event& x,int delta) {\n        bit.add(x.a,delta);\n     \
    \   bit.add(x.b,-delta);\n        active[x.a] += delta;\n    };\n    auto solve\
    \ = [&](auto&& self,int l,int r,Id begin,Id end,Id queries) -> void {\n      \
    \  if (!queries) return;\n        if (r-l == 1) {\n            for (Id p = begin;\
    \ p < end; ++p) if (!events[p].delta) answer[events[p].id] = l;\n            return;\n\
    \        }\n        const int mid = l+(r-l)/2;\n        Id left = 0,left_queries\
    \ = 0;\n        for (Id p = begin; p < end; ++p) {\n            auto& x = events[p];\n\
    \            if (x.delta) {\n                x.low = x.arg < mid;\n          \
    \      if (x.low) apply(x,x.delta);\n            } else {\n                const\
    \ I count = bit.prefix_sum(x.a+1)+bit.prefix_sum(x.b+1)-\n                   \
    \             2*bit.prefix_sum(x.c+1)+active[x.c];\n                x.low = x.arg\
    \ < count;\n                if (x.low) ++left_queries;\n                else x.arg\
    \ -= static_cast<int>(count);\n            }\n            left += x.low;\n   \
    \     }\n        Id i = begin,j = begin+left;\n        for (Id p = begin; p <\
    \ end; ++p) {\n            const auto& x = events[p];\n            if (x.low)\
    \ {\n                if (x.delta) apply(x,-x.delta);\n                scratch[i++]\
    \ = x;\n            } else scratch[j++] = x;\n        }\n        std::copy(scratch.data()+begin,scratch.data()+end,events.data()+begin);\n\
    \        self(self,l,mid,begin,begin+left,left_queries);\n        self(self,mid,r,begin+left,end,queries-left_queries);\n\
    \    };\n    solve(solve,0,static_cast<int>(keys.size()),0,events.size(),answer.size());\n\
    \    std::vector<T> result;\n    result.reserve(answer.size());\n    for (int\
    \ k : answer) result.push_back(keys[k]);\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineDynamicTreePathKth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/OfflineDynamicTreePathKth.hpp.html\n\
    #include \"HeavyLightDecomposition.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <variant>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct TreePathKthQuery { int u,v,k; };\ntemplate<class T> struct TreePathKthSet\
    \ { int vertex; T key; };\ntemplate<class T> using TreePathKthOperation = std::variant<TreePathKthSet<T>,TreePathKthQuery>;\n\
    \ntemplate<class T,class Less = std::less<T>>\nstd::vector<T> offline_dynamic_tree_path_kth(\n\
    \    const std::vector<T>& initial,std::span<const std::pair<int,int>> edges,\n\
    \    std::span<const TreePathKthOperation<std::type_identity_t<T>>> operations,Less\
    \ less = {}) {\n    using Id = std::size_t;\n    using I = std::int64_t;\n   \
    \ constexpr auto bound = static_cast<Id>(std::numeric_limits<int>::max());\n \
    \   if (initial.size() > bound) throw std::length_error(\"dynamic tree kth size\"\
    );\n    const HeavyLightDecomposition tree(static_cast<int>(initial.size()),edges);\n\
    \    std::vector<T> keys = initial;\n    for (const auto& op : operations)\n \
    \       if (const auto* p = std::get_if<TreePathKthSet<T>>(&op)) keys.push_back(p->key);\n\
    \    std::sort(keys.begin(),keys.end(),less);\n    keys.erase(std::unique(keys.begin(),keys.end(),[&](const\
    \ T& a,const T& b) {\n        return !less(a,b) && !less(b,a);\n    }),keys.end());\n\
    \    if (keys.size() > bound) throw std::length_error(\"dynamic tree kth key count\"\
    );\n    auto rank = [&](const T& x) {\n        return static_cast<int>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin());\n\
    \    };\n\n    struct Event {\n        int a,b,c,arg;\n        Id id;\n      \
    \  int delta;\n        bool low = false;\n    };\n    std::vector<int> current(tree.size());\n\
    \    std::vector<Event> events;\n    std::vector<int> answer;\n    auto update\
    \ = [&](int v,int key,int delta) {\n        const auto [l,r] = tree.subtree(v);\n\
    \        events.push_back({l,r,0,key,0,delta});\n    };\n    for (int v = 0; v\
    \ < tree.size(); ++v) {\n        current[v] = rank(initial[v]);\n        update(v,current[v],1);\n\
    \    }\n    for (const auto& op : operations) {\n        if (const auto* p = std::get_if<TreePathKthSet<T>>(&op))\
    \ {\n            if (p->vertex < 0 || p->vertex >= tree.size())\n            \
    \    throw std::out_of_range(\"dynamic tree kth update vertex\");\n          \
    \  const int k = rank(p->key), old = current[p->vertex];\n            if (k !=\
    \ old) {\n                update(p->vertex,old,-1); update(p->vertex,k,1);\n \
    \               current[p->vertex] = k;\n            }\n        } else {\n   \
    \         const auto [u,v,k] = std::get<TreePathKthQuery>(op);\n            const\
    \ int a = tree.lca(u,v), d = tree.depth(a);\n            const int length = (tree.depth(u)-d)+(tree.depth(v)-d)+1;\n\
    \            if (k < 0 || k >= length) throw std::out_of_range(\"dynamic tree\
    \ kth rank\");\n            events.push_back({tree.position(u),tree.position(v),tree.position(a),k,answer.size(),0});\n\
    \            answer.push_back(0);\n        }\n    }\n    if (answer.empty()) return\
    \ {};\n    FenwickTree<I> bit(static_cast<Id>(tree.size())+1);\n    std::vector<int>\
    \ active(tree.size());\n    std::vector<Event> scratch(events.size());\n    auto\
    \ apply = [&](const Event& x,int delta) {\n        bit.add(x.a,delta);\n     \
    \   bit.add(x.b,-delta);\n        active[x.a] += delta;\n    };\n    auto solve\
    \ = [&](auto&& self,int l,int r,Id begin,Id end,Id queries) -> void {\n      \
    \  if (!queries) return;\n        if (r-l == 1) {\n            for (Id p = begin;\
    \ p < end; ++p) if (!events[p].delta) answer[events[p].id] = l;\n            return;\n\
    \        }\n        const int mid = l+(r-l)/2;\n        Id left = 0,left_queries\
    \ = 0;\n        for (Id p = begin; p < end; ++p) {\n            auto& x = events[p];\n\
    \            if (x.delta) {\n                x.low = x.arg < mid;\n          \
    \      if (x.low) apply(x,x.delta);\n            } else {\n                const\
    \ I count = bit.prefix_sum(x.a+1)+bit.prefix_sum(x.b+1)-\n                   \
    \             2*bit.prefix_sum(x.c+1)+active[x.c];\n                x.low = x.arg\
    \ < count;\n                if (x.low) ++left_queries;\n                else x.arg\
    \ -= static_cast<int>(count);\n            }\n            left += x.low;\n   \
    \     }\n        Id i = begin,j = begin+left;\n        for (Id p = begin; p <\
    \ end; ++p) {\n            const auto& x = events[p];\n            if (x.low)\
    \ {\n                if (x.delta) apply(x,-x.delta);\n                scratch[i++]\
    \ = x;\n            } else scratch[j++] = x;\n        }\n        std::copy(scratch.data()+begin,scratch.data()+end,events.data()+begin);\n\
    \        self(self,l,mid,begin,begin+left,left_queries);\n        self(self,mid,r,begin+left,end,queries-left_queries);\n\
    \    };\n    solve(solve,0,static_cast<int>(keys.size()),0,events.size(),answer.size());\n\
    \    std::vector<T> result;\n    result.reserve(answer.size());\n    for (int\
    \ k : answer) result.push_back(keys[k]);\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/tree/OfflineDynamicTreePathKth.hpp
  requiredBy:
  - tests/daily_offline_dynamic_tree_path_kth.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/OfflineDynamicTreePathKth.hpp
layout: document
title: "\u9802\u70B9\u5024\u306E\u66F4\u65B0\u3092\u542B\u3080\u6728\u30D1\u30B9\u306E\
  \u7B2C K \u8981\u7D20 (OfflineDynamicTreePathKth)"
---

木、頂点の初期値、頂点値の置換とパスの順位クエリからなる列が与えられる。各クエリの時点で、指定二頂点間のパスに含まれる値のうち小さい方から指定順位の値を求める。

## 問題例

道路網が木で、各地点の測定値を変更できる。過去のイベント列が与えられたとき、各照会時点のパス上の中央値や下位分位点を答える。

## API

- `offline_dynamic_tree_path_kth(initial,edges,operations,less={})`: 無向木と、時系列順の操作を渡す。既定では値の昇順。
- `TreePathKthSet<T>{vertex,key}`: 頂点値を置き換える。`TreePathKthQuery{u,v,k}`: 両端を含むパスの `k` 番目を求める。順位は 0 始まり、同じ値も頂点ごとに数える。
- 答えはクエリ順。前後の操作を一括で受け取るオフライン処理。範囲外の頂点・負またはパス長以上の順位は `std::out_of_range`。クエリがなくても木・更新を検査する。`less` は狭義弱順序で、比較同値の値は圧縮時の代表値を返す。どの入力値が代表になるかは未規定。

## 計算量

時間 $O((N+U)\log(N+U)+(N+U+Q)\log V\log N)$、領域 $O(N+U+Q)$。
$N$ は頂点数、$U$ は置換数、$Q$ はクエリ数、$V$ は現れる異なる値の数。対数の引数が $1$ 以下なら、その因子は定数とする。 C++20、AVX2 不要です。

比較同値の値への置換はイベントを追加しない。クエリがなければ、入力検査・値圧縮・初回イベント構築の後で終了し、Fenwick 木を使った分割統治はしない。
値を圧縮し、順位クエリを値域で分割統治する。あるしきい値以下の頂点を部分木への加算に変え、LCA を使ってパス上の個数を Fenwick 木で集計する。

```cpp
#include "daily/tree/OfflineDynamicTreePathKth.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> values{3,8,3};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        const std::vector<TreePathKthOperation<int>> ops{
            TreePathKthQuery{0,2,1}, TreePathKthSet<int>{1,1}, TreePathKthQuery{0,2,0}
        };
        const std::vector<int> expected{3,1};
        assert(offline_dynamic_tree_path_kth(values,edges,ops) == expected);
}
```
