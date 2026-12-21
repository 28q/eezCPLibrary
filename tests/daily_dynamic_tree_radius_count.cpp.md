---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  - icon: ':warning:'
    path: daily/tree/DynamicTreeRadiusCount.hpp
    title: "\u68EE\u306E\u6709\u52B9\u9802\u70B9\u306E\u8DDD\u96E2\u7BC4\u56F2\u30FB\
      \u9806\u4F4D\u554F\u3044\u5408\u308F\u305B (DynamicTreeRadiusCount)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/DynamicTreeRadiusCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeRadiusCount.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T>\
    \ tree_;\n    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0)\
    \ - n); }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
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
    \ 7 \"daily/tree/DynamicTreeRadiusCount.hpp\"\n#include <optional>\n#line 12 \"\
    daily/tree/DynamicTreeRadiusCount.hpp\"\n\nnamespace eez::daily {\n\nclass DynamicTreeRadiusCount\
    \ {\n    using Id=std::size_t;\n    CentroidDecomposition tree_;\n    std::vector<bool>\
    \ active_;\n    std::vector<FenwickTree<int>> all_,branch_;\n\n    void check(int\
    \ v) const {\n        if(v<0 || static_cast<Id>(v)>=active_.size()) throw std::out_of_range(\"\
    tree radius vertex\");\n    }\n    static int prefix(const FenwickTree<int>& tree,int\
    \ radius) {\n        return tree.prefix_sum(std::min(tree.size(),static_cast<Id>(radius)+1));\n\
    \    }\n    int count_checked(int v,int radius) const {\n        if(radius<0)\
    \ return 0;\n        int answer=0;\n        for(int c=v,child=-1;c>=0;child=c,c=tree_.parent[c])\
    \ {\n            const int need=radius-tree_.dist[v][tree_.level[c]];\n      \
    \      if(need>=0)\n                answer+=prefix(all_[c],need)-(child<0?0:prefix(branch_[child],need));\n\
    \        }\n        return answer;\n    }\n\npublic:\n    DynamicTreeRadiusCount(int\
    \ n,std::span<const std::pair<int,int>> edges)\n        :tree_(n,edges,true),active_(n)\
    \ {\n        std::vector<int> max_all(n),max_branch(n,-1);\n        for(int v=0;v<n;++v)\
    \ for(int c=v,child=-1;c>=0;child=c,c=tree_.parent[c]) {\n            const int\
    \ d=tree_.dist[v][tree_.level[c]];\n            max_all[c]=std::max(max_all[c],d);\n\
    \            if(child>=0) max_branch[child]=std::max(max_branch[child],d);\n \
    \       }\n        all_.reserve(n);branch_.reserve(n);\n        for(int c=0;c<n;++c)\
    \ {\n            all_.emplace_back(static_cast<Id>(max_all[c])+1);\n         \
    \   branch_.emplace_back(static_cast<Id>(max_branch[c]+1));\n        }\n    }\n\
    \n    bool active(int v) const {check(v);return active_[v];}\n    bool set_active(int\
    \ v,bool on=true) {\n        check(v);\n        if(active_[v]==on) return false;\n\
    \        active_[v]=on;\n        const int delta=on?1:-1;\n        for(int c=v,child=-1;c>=0;child=c,c=tree_.parent[c])\
    \ {\n            const int d=tree_.dist[v][tree_.level[c]];\n            all_[c].add(d,delta);\n\
    \            // This branch's histogram is measured from its parent centroid c.\n\
    \            if(child>=0) branch_[child].add(d,delta);\n        }\n        return\
    \ true;\n    }\n\n    int count_within(int v,int radius) const {check(v);return\
    \ count_checked(v,radius);}\n    int count_between(int v,int low,int high) const\
    \ {\n        check(v);\n        if(low>high) return 0;\n        return count_checked(v,high)-(low<=0?0:count_checked(v,low-1));\n\
    \    }\n\n    std::optional<int> kth_distance(int v,Id k) const {\n        check(v);\n\
    \        int lo=0,hi=static_cast<int>(active_.size())-1;\n        if(k>=static_cast<Id>(count_checked(v,hi)))\
    \ return std::nullopt;\n        while(lo<hi) {\n            const int mid=lo+(hi-lo)/2;\n\
    \            if(k<static_cast<Id>(count_checked(v,mid))) hi=mid;\n           \
    \ else lo=mid+1;\n        }\n        return lo;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n#line 3 \"tests/daily_dynamic_tree_radius_count.cpp\"\n#include\
    \ <cassert>\n#line 5 \"tests/daily_dynamic_tree_radius_count.cpp\"\n#include <limits>\n\
    #line 7 \"tests/daily_dynamic_tree_radius_count.cpp\"\n#include <random>\n#line\
    \ 10 \"tests/daily_dynamic_tree_radius_count.cpp\"\nusing namespace eez::daily;\n\
    \nint main() {\n    std::mt19937 gen(832977);\n    auto r=[&](unsigned n){return\
    \ static_cast<int>(gen()%n);};\n    for(int it=0;it<2200;++it) {\n        const\
    \ int n=1+r(44);\n        std::vector<std::pair<int,int>> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for(int i=1;i<n;++i) if(r(5)) {\n            int p=r(i);\n  \
    \          edges.emplace_back(i,p);g[i].push_back(p);g[p].push_back(i);\n    \
    \    }\n        std::vector<bool> active(n);\n        DynamicTreeRadiusCount index(n,edges);\n\
    \        assert(!index.kth_distance(0,0));\n        for(int j=0;j<44;++j) {\n\
    \            const int i=r(n);\n            const bool on=r(2);\n            assert(index.set_active(i,on)==(active[i]!=on));\n\
    \            active[i]=on;\n            assert(index.active(i)==on);\n       \
    \     for(int t=0;t<3;++t) {\n                const int s=r(n);\n            \
    \    std::vector<int> dist(n,-1),q{s},available;dist[s]=0;\n                for(std::size_t\
    \ p=0;p<q.size();++p) {\n                    const int u=q[p];\n             \
    \       if(active[u]) available.push_back(dist[u]);\n                    for(int\
    \ v:g[u]) if(dist[v]<0) {dist[v]=dist[u]+1;q.push_back(v);}\n                }\n\
    \                std::sort(available.begin(),available.end());\n             \
    \   const int low=r(n+4)-2,high=r(n+4)-1;\n                const auto k=static_cast<std::size_t>(r(n+1));\n\
    \                const auto count=std::count_if(available.begin(),available.end(),[&](int\
    \ d){return d<=high;});\n                const auto band=std::count_if(available.begin(),available.end(),[&](int\
    \ d){return low<=d && d<=high;});\n                assert(index.count_within(s,high)==count);\n\
    \                assert(index.count_between(s,low,high)==band);\n            \
    \    assert(index.kth_distance(s,k)==(k<available.size()?std::optional<int>{available[k]}:std::nullopt));\n\
    \            }\n        }\n    }\n    constexpr int n=125000;\n    std::vector<std::pair<int,int>>\
    \ line;\n    for(int i=0;i+1<n;++i) line.emplace_back(i,i+1);\n    DynamicTreeRadiusCount\
    \ tree(n,line);\n    for(int i=0;i<n;++i) tree.set_active(i);\n    assert(tree.count_within(0,100)==101);\n\
    \    assert(tree.count_between(n-1,99,100)==2);\n    assert(tree.count_between(0,std::numeric_limits<int>::min(),std::numeric_limits<int>::max())==n);\n\
    \    assert(tree.kth_distance(0,n-1)==n-1);\n    tree.set_active(0,false);\n \
    \   assert(tree.kth_distance(0,0)==1);\n    assert(!tree.kth_distance(0,n-1));\n\
    }\n"
  code: "#include \"../daily/tree/DynamicTreeRadiusCount.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    \nint main() {\n    std::mt19937 gen(832977);\n    auto r=[&](unsigned n){return\
    \ static_cast<int>(gen()%n);};\n    for(int it=0;it<2200;++it) {\n        const\
    \ int n=1+r(44);\n        std::vector<std::pair<int,int>> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for(int i=1;i<n;++i) if(r(5)) {\n            int p=r(i);\n  \
    \          edges.emplace_back(i,p);g[i].push_back(p);g[p].push_back(i);\n    \
    \    }\n        std::vector<bool> active(n);\n        DynamicTreeRadiusCount index(n,edges);\n\
    \        assert(!index.kth_distance(0,0));\n        for(int j=0;j<44;++j) {\n\
    \            const int i=r(n);\n            const bool on=r(2);\n            assert(index.set_active(i,on)==(active[i]!=on));\n\
    \            active[i]=on;\n            assert(index.active(i)==on);\n       \
    \     for(int t=0;t<3;++t) {\n                const int s=r(n);\n            \
    \    std::vector<int> dist(n,-1),q{s},available;dist[s]=0;\n                for(std::size_t\
    \ p=0;p<q.size();++p) {\n                    const int u=q[p];\n             \
    \       if(active[u]) available.push_back(dist[u]);\n                    for(int\
    \ v:g[u]) if(dist[v]<0) {dist[v]=dist[u]+1;q.push_back(v);}\n                }\n\
    \                std::sort(available.begin(),available.end());\n             \
    \   const int low=r(n+4)-2,high=r(n+4)-1;\n                const auto k=static_cast<std::size_t>(r(n+1));\n\
    \                const auto count=std::count_if(available.begin(),available.end(),[&](int\
    \ d){return d<=high;});\n                const auto band=std::count_if(available.begin(),available.end(),[&](int\
    \ d){return low<=d && d<=high;});\n                assert(index.count_within(s,high)==count);\n\
    \                assert(index.count_between(s,low,high)==band);\n            \
    \    assert(index.kth_distance(s,k)==(k<available.size()?std::optional<int>{available[k]}:std::nullopt));\n\
    \            }\n        }\n    }\n    constexpr int n=125000;\n    std::vector<std::pair<int,int>>\
    \ line;\n    for(int i=0;i+1<n;++i) line.emplace_back(i,i+1);\n    DynamicTreeRadiusCount\
    \ tree(n,line);\n    for(int i=0;i<n;++i) tree.set_active(i);\n    assert(tree.count_within(0,100)==101);\n\
    \    assert(tree.count_between(n-1,99,100)==2);\n    assert(tree.count_between(0,std::numeric_limits<int>::min(),std::numeric_limits<int>::max())==n);\n\
    \    assert(tree.kth_distance(0,n-1)==n-1);\n    tree.set_active(0,false);\n \
    \   assert(tree.kth_distance(0,0)==1);\n    assert(!tree.kth_distance(0,n-1));\n\
    }\n"
  dependsOn:
  - daily/tree/DynamicTreeRadiusCount.hpp
  - daily/tree/CentroidDecomposition.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_tree_radius_count.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_tree_radius_count.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_tree_radius_count.cpp
- /library/tests/daily_dynamic_tree_radius_count.cpp.html
title: tests/daily_dynamic_tree_radius_count.cpp
---
