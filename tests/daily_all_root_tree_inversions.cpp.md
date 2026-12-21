---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/tree/AllRootTreeInversions.hpp
    title: "\u5168\u3066\u306E\u6839\u3067\u306E\u6728\u306E\u8EE2\u5012\u6570 (AllRootTreeInversions)"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/AllRootTreeInversions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/AllRootTreeInversions.hpp.html\n\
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
    \ 5 \"daily/tree/AllRootTreeInversions.hpp\"\n#include <algorithm>\n#line 7 \"\
    daily/tree/AllRootTreeInversions.hpp\"\n#include <functional>\n#line 9 \"daily/tree/AllRootTreeInversions.hpp\"\
    \n#include <numeric>\n#line 14 \"daily/tree/AllRootTreeInversions.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Count distinct ancestor-descendant pairs, strict by default.\n\
    template<class T,class Less = std::less<T>>\nstd::vector<long long> all_root_tree_inversions(\n\
    \    const std::vector<T>& keys,std::span<const std::pair<int,int>> edges,\n \
    \   bool weak = false,Less less = {}) {\n    using Id = std::size_t;\n    if (keys.size()\
    \ > static_cast<Id>(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    tree inversion size\");\n    const int n = static_cast<int>(keys.size());\n  \
    \  const HeavyLightDecomposition tree(n,edges);\n    if (!n) return {};\n    std::vector<int>\
    \ vertices(n);\n    std::iota(vertices.begin(),vertices.end(),0);\n    auto before\
    \ = [&](int u,int v) { return less(keys[u],keys[v]); };\n    std::sort(vertices.begin(),vertices.end(),before);\n\
    \n    struct Query { int at,threshold; bool lost; };\n    std::vector<Query> queries;\n\
    \    if (keys.size() > queries.max_size()/2) throw std::length_error(\"tree inversion\
    \ requests\");\n    queries.reserve(2*keys.size());\n    for (int v = 0; v < n;\
    \ ++v) {\n        queries.push_back({v,v,false});\n        if (tree.parent(v)\
    \ >= 0) queries.push_back({v,tree.parent(v),true});\n    }\n    std::sort(queries.begin(),queries.end(),[&](Query\
    \ a,Query b) { return before(a.threshold,b.threshold); });\n    FenwickTree<int>\
    \ bit(keys.size());\n    std::vector<int> lose(n),gain(n);\n    int inserted =\
    \ 0;\n    long long first = 0;\n    for (auto [v,threshold,lost] : queries) {\n\
    \        while (inserted < n && (weak ? !before(threshold,vertices[inserted])\
    \ : before(vertices[inserted],threshold))) {\n            bit.add(tree.position(vertices[inserted++]),1);\n\
    \        }\n        const auto [l,r] = tree.subtree(v);\n        const int sub\
    \ = bit.sum(l,r);\n        if (lost) lose[v] = sub;\n        else {\n        \
    \    first += sub-static_cast<int>(weak); // The root itself is not a descendant\
    \ pair.\n            gain[v] = inserted-sub;\n        }\n    }\n    std::vector<long\
    \ long> result(n);\n    result[0] = first;\n    for (int i = 1; i < n; ++i) {\n\
    \        const int v = tree.vertex_at(i);\n        // Rerooting across its incident\
    \ edge only changes pairs whose\n        // ancestor is the old root (lost) or\
    \ the new root (gained).\n        result[v] = result[tree.parent(v)]-lose[v]+gain[v];\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_all_root_tree_inversions.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <sstream>\n#include <string>\n\
    \nusing namespace eez::daily;\nstatic void sample(const char* input,const std::vector<long\
    \ long>& expected) {\n    std::istringstream in(input);\n    int n;in>>n;\n  \
    \  std::vector<int> keys(n);\n    std::iota(keys.begin(),keys.end(),1);\n    std::vector<std::pair<int,int>>\
    \ e;\n    for(int i=1;i<n;++i){int u,v;in>>u>>v;e.emplace_back(u-1,v-1);}\n  \
    \  assert(all_root_tree_inversions(keys,e)==expected);\n}\nint main() {\n    using\
    \ E=std::pair<int,int>;\n    std::mt19937 rng(438437);\n    assert(all_root_tree_inversions(std::vector<int>{},{}).empty());\n\
    \    for(int trial=0;trial<5100;++trial) {\n        const int n=1+rng()%41;\n\
    \        std::vector<int> keys(n);\n        std::vector<E> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for(int v=0;v<n;++v) {\n            keys[v]=static_cast<int>(rng()%11)-5;\n\
    \            if(v) {\n                const int p=trial%7?v==1?0:static_cast<int>(rng()%v):v-1;\n\
    \                edges.emplace_back(v,p);g[v].push_back(p);g[p].push_back(v);\n\
    \            }\n        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n\
    \        const auto compare=[&](int a,int b){return trial%2?a<b:a>b;};\n     \
    \   std::vector<long long> strict(n),weak(n);\n        for(int r=0;r<n;++r) {\n\
    \            std::vector<int> todo{r},parent(n,-1);\n            parent[r]=r;\n\
    \            for(std::size_t i=0;i<todo.size();++i)for(int v:g[todo[i]])if(parent[v]<0){\n\
    \                parent[v]=todo[i];todo.push_back(v);\n            }\n       \
    \     for(int v=0;v<n;++v)if(v!=r)for(int p=parent[v];;p=parent[p]) {\n      \
    \          strict[r]+=compare(keys[v],keys[p]);\n                weak[r]+=!compare(keys[p],keys[v]);\n\
    \                if(p==r)break;\n            }\n        }\n        assert(all_root_tree_inversions(keys,edges,false,compare)==strict);\n\
    \        assert(all_root_tree_inversions(keys,edges,true,compare)==weak);\n  \
    \  }\n    sample(\"7 1 2 2 3 2 4 4 5 4 6 6 7\",{0,1,3,4,8,9,15});\n    sample(\"\
    15 14 9 9 1 1 6 6 12 12 2 2 15 15 4 4 11 11 13 13 3 3 8 8 10 10 7 7 5\",\n   \
    \        {36,29,32,29,48,37,45,37,44,42,33,36,35,57,35});\n    sample(\"24 7 18\
    \ 4 2 5 8 5 15 6 5 13 8 4 6 7 11 23 16 6 18 24 16 14 21 20 15 16 18 3 16 11 10\
    \ 9 11 15 14 12 19 5 1 9 17 5 22 11 19\",\n           {20,20,41,20,21,20,28,28,43,44,36,63,40,46,34,40,59,28,53,53,66,42,62,63});\n\
    \    constexpr int n=200000;\n    std::vector<E> path;\n    std::vector<int> keys(n);\n\
    \    for(int i=0;i<n;++i){keys[i]=i;if(i)path.emplace_back(i-1,i);}\n    const\
    \ auto ans=all_root_tree_inversions(keys,path);\n    for(int i=0;i<n;++i)assert(ans[i]==1LL*i*(i+1)/2);\n\
    }\n"
  code: "#include \"../daily/tree/AllRootTreeInversions.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <sstream>\n#include <string>\n\nusing namespace eez::daily;\n\
    static void sample(const char* input,const std::vector<long long>& expected) {\n\
    \    std::istringstream in(input);\n    int n;in>>n;\n    std::vector<int> keys(n);\n\
    \    std::iota(keys.begin(),keys.end(),1);\n    std::vector<std::pair<int,int>>\
    \ e;\n    for(int i=1;i<n;++i){int u,v;in>>u>>v;e.emplace_back(u-1,v-1);}\n  \
    \  assert(all_root_tree_inversions(keys,e)==expected);\n}\nint main() {\n    using\
    \ E=std::pair<int,int>;\n    std::mt19937 rng(438437);\n    assert(all_root_tree_inversions(std::vector<int>{},{}).empty());\n\
    \    for(int trial=0;trial<5100;++trial) {\n        const int n=1+rng()%41;\n\
    \        std::vector<int> keys(n);\n        std::vector<E> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for(int v=0;v<n;++v) {\n            keys[v]=static_cast<int>(rng()%11)-5;\n\
    \            if(v) {\n                const int p=trial%7?v==1?0:static_cast<int>(rng()%v):v-1;\n\
    \                edges.emplace_back(v,p);g[v].push_back(p);g[p].push_back(v);\n\
    \            }\n        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n\
    \        const auto compare=[&](int a,int b){return trial%2?a<b:a>b;};\n     \
    \   std::vector<long long> strict(n),weak(n);\n        for(int r=0;r<n;++r) {\n\
    \            std::vector<int> todo{r},parent(n,-1);\n            parent[r]=r;\n\
    \            for(std::size_t i=0;i<todo.size();++i)for(int v:g[todo[i]])if(parent[v]<0){\n\
    \                parent[v]=todo[i];todo.push_back(v);\n            }\n       \
    \     for(int v=0;v<n;++v)if(v!=r)for(int p=parent[v];;p=parent[p]) {\n      \
    \          strict[r]+=compare(keys[v],keys[p]);\n                weak[r]+=!compare(keys[p],keys[v]);\n\
    \                if(p==r)break;\n            }\n        }\n        assert(all_root_tree_inversions(keys,edges,false,compare)==strict);\n\
    \        assert(all_root_tree_inversions(keys,edges,true,compare)==weak);\n  \
    \  }\n    sample(\"7 1 2 2 3 2 4 4 5 4 6 6 7\",{0,1,3,4,8,9,15});\n    sample(\"\
    15 14 9 9 1 1 6 6 12 12 2 2 15 15 4 4 11 11 13 13 3 3 8 8 10 10 7 7 5\",\n   \
    \        {36,29,32,29,48,37,45,37,44,42,33,36,35,57,35});\n    sample(\"24 7 18\
    \ 4 2 5 8 5 15 6 5 13 8 4 6 7 11 23 16 6 18 24 16 14 21 20 15 16 18 3 16 11 10\
    \ 9 11 15 14 12 19 5 1 9 17 5 22 11 19\",\n           {20,20,41,20,21,20,28,28,43,44,36,63,40,46,34,40,59,28,53,53,66,42,62,63});\n\
    \    constexpr int n=200000;\n    std::vector<E> path;\n    std::vector<int> keys(n);\n\
    \    for(int i=0;i<n;++i){keys[i]=i;if(i)path.emplace_back(i-1,i);}\n    const\
    \ auto ans=all_root_tree_inversions(keys,path);\n    for(int i=0;i<n;++i)assert(ans[i]==1LL*i*(i+1)/2);\n\
    }\n"
  dependsOn:
  - daily/tree/AllRootTreeInversions.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/daily_all_root_tree_inversions.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_all_root_tree_inversions.cpp
layout: document
redirect_from:
- /library/tests/daily_all_root_tree_inversions.cpp
- /library/tests/daily_all_root_tree_inversions.cpp.html
title: tests/daily_all_root_tree_inversions.cpp
---
