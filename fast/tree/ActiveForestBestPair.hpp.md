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
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/active_forest_best_pair.cpp
    title: benchmarks/active_forest_best_pair.cpp
  - icon: ':warning:'
    path: tests/active_forest_best_pair.cpp
    title: tests/active_forest_best_pair.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/tree/ActiveForestBestPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/tree/ActiveForestBestPair.hpp
  bundledCode: "#line 2 \"fast/tree/ActiveForestBestPair.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/ActiveForestBestPair.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#line 8 \"daily/tree/CentroidDecomposition.hpp\"\
    \n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i] is the original-tree\
    \ distance to the\n// centroid ancestor at depth i (if distances were requested).\n\
    struct CentroidDecomposition {\n    std::vector<int> parent, level;\n    std::vector<std::vector<int>>\
    \ dist;\n\n    CentroidDecomposition(int n, std::span<const std::pair<int,int>>\
    \ edges,\n                          bool store_distances = false) {\n        if\
    \ (n < 0 || edges.size() > (n ? std::size_t(n - 1) : 0))\n            throw std::invalid_argument(\"\
    expected a forest\");\n        std::vector<std::vector<int>> adj(n);\n       \
    \ for (auto [u, v] : edges) {\n            if (u < 0 || v < 0 || u >= n || v >=\
    \ n) throw std::out_of_range(\"forest endpoint\");\n            adj[u].push_back(v);\
    \ adj[v].push_back(u);\n        }\n        parent.assign(n, -1); level.assign(n,\
    \ -1);\n        if (store_distances) dist.resize(n);\n        std::vector<int>\
    \ tree_parent(n), sub(n), seen(n, -1), order;\n        std::vector<std::pair<int,int>>\
    \ todo;\n        int epoch = 0;\n        for (int root = 0; root < n; ++root)\
    \ if (level[root] < 0) {\n            todo.emplace_back(root, -1);\n         \
    \   while (!todo.empty()) {\n                auto [s, p] = todo.back(); todo.pop_back();\n\
    \                order.assign(1, s); tree_parent[s] = -1; seen[s] = epoch;\n \
    \               for (std::size_t k = 0; k < order.size(); ++k) {\n           \
    \         int u = order[k]; sub[u] = 1;\n                    for (int v : adj[u])\
    \ if (level[v] < 0 && v != tree_parent[u]) {\n                        if (seen[v]\
    \ == epoch) throw std::invalid_argument(\"forest has a cycle\");\n           \
    \             seen[v] = epoch; tree_parent[v] = u; order.push_back(v);\n     \
    \               }\n                }\n                ++epoch;\n             \
    \   const int count = int(order.size());\n                // Follow the only child\
    \ whose subtree exceeds half, if it exists.\n                int c = s;\n    \
    \            for (auto it = order.rbegin(); it != order.rend(); ++it) {\n    \
    \                int u = *it;\n                    if (tree_parent[u] >= 0) sub[tree_parent[u]]\
    \ += sub[u];\n                    if (sub[u] > count / 2 && c == s) c = u;\n \
    \               }\n                parent[c] = p; level[c] = p == -1 ? 0 : level[p]\
    \ + 1;\n                if (store_distances) {\n                    order.assign(1,\
    \ c); tree_parent[c] = -1; dist[c].push_back(0);\n                    for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                        int u = order[k];\n\
    \                        for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"fast/tree/ActiveForestBestPair.hpp\"\
    \n#include <array>\n#include <compare>\n#line 9 \"fast/tree/ActiveForestBestPair.hpp\"\
    \n#include <cstdint>\n#include <iterator>\n#include <limits>\n#include <optional>\n\
    #include <set>\n#line 16 \"fast/tree/ActiveForestBestPair.hpp\"\n#include <tuple>\n\
    #line 19 \"fast/tree/ActiveForestBestPair.hpp\"\n\nnamespace eez::fast {\n\nclass\
    \ ActiveForestBestPair {\npublic:\n    using I=std::int64_t;\n    using Wide=__int128_t;\n\
    \    struct Edge { int u,v; I weight; };\n    struct Pair { Wide value; int first,second;\
    \ bool operator==(const Pair&) const=default; };\n    enum class Objective { minimum,maximum\
    \ };\n\nprivate:\n    using W=Wide;\n    struct Record { W value; int vertex;\
    \ };\n    struct Step { int slot,branch; };\n    struct Branch { int center; std::array<int,3>\
    \ cut; std::array<int,2> best{-1,-1}; };\n    struct Candidate { W value; int\
    \ vertex,branch; auto operator<=>(const Candidate&) const=default; };\n    struct\
    \ Key { W value; int u,v; auto operator<=>(const Key&) const=default; };\n   \
    \ std::vector<std::vector<Step>> steps_;\n    std::vector<Record> ranked_;\n \
    \   std::vector<Branch> branches_;\n    std::vector<std::array<std::set<Candidate>,2>>\
    \ center_;\n    std::vector<std::uint8_t> side_;\n    std::vector<bool> active_;\n\
    \    eez::daily::FenwickTree<int> enabled_{0};\n    std::set<Key> global_;\n \
    \   Objective objective_;\n    bool cross_;\n\n    void check(int v) const {\n\
    \        if(v<0||std::size_t(v)>=active_.size())throw std::out_of_range(\"active\
    \ forest pair vertex\");\n    }\n    W orient(W w) const {return objective_==Objective::minimum?w:-w;}\n\
    \    Candidate candidate(int slot,int branch) const {\n        const auto a=ranked_[slot];\n\
    \        return {a.value,a.vertex,branch};\n    }\n    static Key key(Candidate\
    \ a,Candidate b) {\n        if(b.vertex<a.vertex)std::swap(a,b);\n        return\
    \ {a.value+b.value,a.vertex,b.vertex};\n    }\n    std::optional<Key> center_best(int\
    \ c) const {\n        const auto& a=center_[c][0];\n        if(a.empty())return\
    \ std::nullopt;\n        auto p=a.begin(),pp=std::next(p);\n        if(!cross_){\n\
    \            if(pp==a.end())return std::nullopt;\n            return key(*p,*pp);\n\
    \        }\n        const auto& b=center_[c][1];\n        if(b.empty())return\
    \ std::nullopt;\n        auto q=b.begin(),qq=std::next(q);\n        if(p->branch!=q->branch)return\
    \ key(*p,*q);\n        if(pp==a.end())return qq==b.end()?std::nullopt:std::optional{key(*p,*qq)};\n\
    \        if(qq==b.end())return key(*pp,*q);\n        return std::min(key(*pp,*q),key(*p,*qq));\n\
    \    }\n    void change(Step s,int side,bool value) {\n        auto& b=branches_[s.branch];\n\
    \        const int old=b.best[side];\n        enabled_.add(s.slot,value?1:-1);\n\
    \        const int from=enabled_.prefix_sum(b.cut[side]);\n        const int to=enabled_.prefix_sum(b.cut[side+1]);\n\
    \        const int now=from==to?-1:static_cast<int>(enabled_.lower_bound(from+1));\n\
    \        if(old==now)return;\n        if(auto prior=center_best(b.center))global_.erase(*prior);\n\
    \        auto& best=center_[b.center][side];\n        if(old>=0)best.erase(candidate(old,s.branch));\n\
    \        if(now>=0)best.insert(candidate(now,s.branch));\n        b.best[side]=now;\n\
    \        if(auto next=center_best(b.center))global_.insert(*next);\n    }\n\n\
    public:\n    // All vertices initially inactive. Nonempty side requires vertices\
    \ in different binary groups.\n    ActiveForestBestPair(int vertices,std::span<const\
    \ Edge> edges,std::span<const I> fees={},\n                         std::span<const\
    \ std::uint8_t> side={},Objective objective=Objective::minimum)\n        :objective_(objective),cross_(!side.empty()){\n\
    \        if(vertices<0)throw std::invalid_argument(\"negative active forest pair\
    \ size\");\n        if(vertices>=std::numeric_limits<int>::max()/2)\n        \
    \    throw std::length_error(\"active forest pair size\");\n        if(objective!=Objective::minimum&&objective!=Objective::maximum)\n\
    \            throw std::invalid_argument(\"active forest pair objective\");\n\
    \        const auto n=std::size_t(vertices);\n        if((!fees.empty()&&fees.size()!=n)||(!side.empty()&&side.size()!=n))\n\
    \            throw std::invalid_argument(\"active forest pair option size\");\n\
    \        if(edges.size()>(n?n-1:0))throw std::invalid_argument(\"expected a forest\"\
    );\n        side_.resize(n);\n        for(std::size_t i=0;i<side.size();++i){\n\
    \            if(side[i]>1)throw std::invalid_argument(\"active forest pair side\
    \ is not binary\");\n            side_[i]=side[i];\n        }\n        steps_.resize(n);\n\
    \        active_.resize(n);\n        center_.resize(n);\n        std::vector<std::pair<int,int>>\
    \ plain;\n        std::vector<std::vector<std::pair<int,I>>> adj(n);\n       \
    \ plain.reserve(edges.size());\n        for(auto [u,v,w]:edges){\n           \
    \ check(u);check(v);\n            plain.emplace_back(u,v);\n            adj[u].emplace_back(v,w);adj[v].emplace_back(u,w);\n\
    \        }\n        const eez::daily::CentroidDecomposition tree(vertices,plain);\n\
    \        constexpr auto cap=std::size_t(std::numeric_limits<int>::max())-1;\n\
    \        std::size_t records=0;\n        for(int v=0;v<vertices;++v){\n      \
    \      const auto h=std::size_t(tree.level[v])+1;\n            if(h>cap-records)throw\
    \ std::length_error(\"too many active forest pair records\");\n            records+=h;\n\
    \            steps_[v].reserve(h);\n        }\n        ranked_.reserve(records);\n\
    \        branches_.reserve(n+edges.size());\n        struct Visit { int v,p;W\
    \ dist; };\n        std::vector<Visit> members;\n        for(int c=0;c<vertices;++c){\n\
    \            const auto add_branch=[&](){\n                std::sort(members.begin(),members.end(),[&](Visit\
    \ a,Visit b){\n                    return std::tuple{side_[a.v],a.dist,a.v}<std::tuple{side_[b.v],b.dist,b.v};\n\
    \                });\n                const int t=static_cast<int>(branches_.size()),l=static_cast<int>(ranked_.size());\n\
    \                int m=l;\n                for(auto [v,p,d]:members){\n      \
    \              (void)p;\n                    const int slot=static_cast<int>(ranked_.size());\n\
    \                    steps_[v].push_back({slot,t});\n                    ranked_.push_back({d,v});\n\
    \                    if(side_[v]==0)++m;\n                }\n                branches_.push_back({c,{l,m,static_cast<int>(ranked_.size())}});\n\
    \            };\n            members.assign(1,Visit{c,-1,fees.empty()?0:orient(fees[c])});\n\
    \            add_branch();\n            for(auto [v,w]:adj[c])if(tree.level[v]>tree.level[c]){\n\
    \                members.assign(1,Visit{v,c,orient(w)});\n                for(std::size_t\
    \ i=0;i<members.size();++i){\n                    const auto [u,p,d]=members[i];\n\
    \                    for(auto [a,b]:adj[u])if(a!=p&&tree.level[a]>tree.level[c])\n\
    \                        members.push_back({a,u,d+orient(b)});\n             \
    \       if(!fees.empty())members[i].dist+=orient(fees[u]);\n                }\n\
    \                add_branch();\n            }\n        }\n        enabled_=eez::daily::FenwickTree<int>(ranked_.size());\n\
    \    }\n\n    bool active(int vertex) const {check(vertex);return active_[vertex];}\n\
    \    bool set_active(int vertex,bool enabled=true) {\n        check(vertex);\n\
    \        if(active_[vertex]==enabled)return false;\n        const auto side=side_[vertex];\n\
    \        for(Step s:steps_[vertex])change(s,side,enabled);\n        active_[vertex]=enabled;\n\
    \        return true;\n    }\n    std::optional<Pair> best() const {\n       \
    \ if(global_.empty())return std::nullopt;\n        const auto a=*global_.begin();\n\
    \        return Pair{orient(a.value),a.u,a.v};\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/ActiveForestBestPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/tree/ActiveForestBestPair.hpp.html\n\
    #include \"../../daily/data-structure/FenwickTree.hpp\"\n#include \"../../daily/tree/CentroidDecomposition.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <iterator>\n#include <limits>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\nclass ActiveForestBestPair\
    \ {\npublic:\n    using I=std::int64_t;\n    using Wide=__int128_t;\n    struct\
    \ Edge { int u,v; I weight; };\n    struct Pair { Wide value; int first,second;\
    \ bool operator==(const Pair&) const=default; };\n    enum class Objective { minimum,maximum\
    \ };\n\nprivate:\n    using W=Wide;\n    struct Record { W value; int vertex;\
    \ };\n    struct Step { int slot,branch; };\n    struct Branch { int center; std::array<int,3>\
    \ cut; std::array<int,2> best{-1,-1}; };\n    struct Candidate { W value; int\
    \ vertex,branch; auto operator<=>(const Candidate&) const=default; };\n    struct\
    \ Key { W value; int u,v; auto operator<=>(const Key&) const=default; };\n   \
    \ std::vector<std::vector<Step>> steps_;\n    std::vector<Record> ranked_;\n \
    \   std::vector<Branch> branches_;\n    std::vector<std::array<std::set<Candidate>,2>>\
    \ center_;\n    std::vector<std::uint8_t> side_;\n    std::vector<bool> active_;\n\
    \    eez::daily::FenwickTree<int> enabled_{0};\n    std::set<Key> global_;\n \
    \   Objective objective_;\n    bool cross_;\n\n    void check(int v) const {\n\
    \        if(v<0||std::size_t(v)>=active_.size())throw std::out_of_range(\"active\
    \ forest pair vertex\");\n    }\n    W orient(W w) const {return objective_==Objective::minimum?w:-w;}\n\
    \    Candidate candidate(int slot,int branch) const {\n        const auto a=ranked_[slot];\n\
    \        return {a.value,a.vertex,branch};\n    }\n    static Key key(Candidate\
    \ a,Candidate b) {\n        if(b.vertex<a.vertex)std::swap(a,b);\n        return\
    \ {a.value+b.value,a.vertex,b.vertex};\n    }\n    std::optional<Key> center_best(int\
    \ c) const {\n        const auto& a=center_[c][0];\n        if(a.empty())return\
    \ std::nullopt;\n        auto p=a.begin(),pp=std::next(p);\n        if(!cross_){\n\
    \            if(pp==a.end())return std::nullopt;\n            return key(*p,*pp);\n\
    \        }\n        const auto& b=center_[c][1];\n        if(b.empty())return\
    \ std::nullopt;\n        auto q=b.begin(),qq=std::next(q);\n        if(p->branch!=q->branch)return\
    \ key(*p,*q);\n        if(pp==a.end())return qq==b.end()?std::nullopt:std::optional{key(*p,*qq)};\n\
    \        if(qq==b.end())return key(*pp,*q);\n        return std::min(key(*pp,*q),key(*p,*qq));\n\
    \    }\n    void change(Step s,int side,bool value) {\n        auto& b=branches_[s.branch];\n\
    \        const int old=b.best[side];\n        enabled_.add(s.slot,value?1:-1);\n\
    \        const int from=enabled_.prefix_sum(b.cut[side]);\n        const int to=enabled_.prefix_sum(b.cut[side+1]);\n\
    \        const int now=from==to?-1:static_cast<int>(enabled_.lower_bound(from+1));\n\
    \        if(old==now)return;\n        if(auto prior=center_best(b.center))global_.erase(*prior);\n\
    \        auto& best=center_[b.center][side];\n        if(old>=0)best.erase(candidate(old,s.branch));\n\
    \        if(now>=0)best.insert(candidate(now,s.branch));\n        b.best[side]=now;\n\
    \        if(auto next=center_best(b.center))global_.insert(*next);\n    }\n\n\
    public:\n    // All vertices initially inactive. Nonempty side requires vertices\
    \ in different binary groups.\n    ActiveForestBestPair(int vertices,std::span<const\
    \ Edge> edges,std::span<const I> fees={},\n                         std::span<const\
    \ std::uint8_t> side={},Objective objective=Objective::minimum)\n        :objective_(objective),cross_(!side.empty()){\n\
    \        if(vertices<0)throw std::invalid_argument(\"negative active forest pair\
    \ size\");\n        if(vertices>=std::numeric_limits<int>::max()/2)\n        \
    \    throw std::length_error(\"active forest pair size\");\n        if(objective!=Objective::minimum&&objective!=Objective::maximum)\n\
    \            throw std::invalid_argument(\"active forest pair objective\");\n\
    \        const auto n=std::size_t(vertices);\n        if((!fees.empty()&&fees.size()!=n)||(!side.empty()&&side.size()!=n))\n\
    \            throw std::invalid_argument(\"active forest pair option size\");\n\
    \        if(edges.size()>(n?n-1:0))throw std::invalid_argument(\"expected a forest\"\
    );\n        side_.resize(n);\n        for(std::size_t i=0;i<side.size();++i){\n\
    \            if(side[i]>1)throw std::invalid_argument(\"active forest pair side\
    \ is not binary\");\n            side_[i]=side[i];\n        }\n        steps_.resize(n);\n\
    \        active_.resize(n);\n        center_.resize(n);\n        std::vector<std::pair<int,int>>\
    \ plain;\n        std::vector<std::vector<std::pair<int,I>>> adj(n);\n       \
    \ plain.reserve(edges.size());\n        for(auto [u,v,w]:edges){\n           \
    \ check(u);check(v);\n            plain.emplace_back(u,v);\n            adj[u].emplace_back(v,w);adj[v].emplace_back(u,w);\n\
    \        }\n        const eez::daily::CentroidDecomposition tree(vertices,plain);\n\
    \        constexpr auto cap=std::size_t(std::numeric_limits<int>::max())-1;\n\
    \        std::size_t records=0;\n        for(int v=0;v<vertices;++v){\n      \
    \      const auto h=std::size_t(tree.level[v])+1;\n            if(h>cap-records)throw\
    \ std::length_error(\"too many active forest pair records\");\n            records+=h;\n\
    \            steps_[v].reserve(h);\n        }\n        ranked_.reserve(records);\n\
    \        branches_.reserve(n+edges.size());\n        struct Visit { int v,p;W\
    \ dist; };\n        std::vector<Visit> members;\n        for(int c=0;c<vertices;++c){\n\
    \            const auto add_branch=[&](){\n                std::sort(members.begin(),members.end(),[&](Visit\
    \ a,Visit b){\n                    return std::tuple{side_[a.v],a.dist,a.v}<std::tuple{side_[b.v],b.dist,b.v};\n\
    \                });\n                const int t=static_cast<int>(branches_.size()),l=static_cast<int>(ranked_.size());\n\
    \                int m=l;\n                for(auto [v,p,d]:members){\n      \
    \              (void)p;\n                    const int slot=static_cast<int>(ranked_.size());\n\
    \                    steps_[v].push_back({slot,t});\n                    ranked_.push_back({d,v});\n\
    \                    if(side_[v]==0)++m;\n                }\n                branches_.push_back({c,{l,m,static_cast<int>(ranked_.size())}});\n\
    \            };\n            members.assign(1,Visit{c,-1,fees.empty()?0:orient(fees[c])});\n\
    \            add_branch();\n            for(auto [v,w]:adj[c])if(tree.level[v]>tree.level[c]){\n\
    \                members.assign(1,Visit{v,c,orient(w)});\n                for(std::size_t\
    \ i=0;i<members.size();++i){\n                    const auto [u,p,d]=members[i];\n\
    \                    for(auto [a,b]:adj[u])if(a!=p&&tree.level[a]>tree.level[c])\n\
    \                        members.push_back({a,u,d+orient(b)});\n             \
    \       if(!fees.empty())members[i].dist+=orient(fees[u]);\n                }\n\
    \                add_branch();\n            }\n        }\n        enabled_=eez::daily::FenwickTree<int>(ranked_.size());\n\
    \    }\n\n    bool active(int vertex) const {check(vertex);return active_[vertex];}\n\
    \    bool set_active(int vertex,bool enabled=true) {\n        check(vertex);\n\
    \        if(active_[vertex]==enabled)return false;\n        const auto side=side_[vertex];\n\
    \        for(Step s:steps_[vertex])change(s,side,enabled);\n        active_[vertex]=enabled;\n\
    \        return true;\n    }\n    std::optional<Pair> best() const {\n       \
    \ if(global_.empty())return std::nullopt;\n        const auto a=*global_.begin();\n\
    \        return Pair{orient(a.value),a.u,a.v};\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  - daily/tree/CentroidDecomposition.hpp
  isVerificationFile: false
  path: fast/tree/ActiveForestBestPair.hpp
  requiredBy:
  - tests/active_forest_best_pair.cpp
  - benchmarks/active_forest_best_pair.cpp
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/tree/ActiveForestBestPair.hpp
layout: document
title: "\u52D5\u7684\u306A\u6709\u52B9\u9802\u70B9\u5BFE\u306E\u30D1\u30B9\u91CD\u307F\
  \uFF0B\u4E21\u7AEF\u8CBB\u7528\u306E\u6700\u5C0F\u5024\u30FB\u6700\u5927\u5024\uFF08\
  \u68EE\uFF09"
---

## 問題

符号付き重みを持つ森と頂点ごとの費用が与えられる。頂点をオンラインで有効・無効にするたびに、同じ連結成分の相異なる有効頂点 $u,v$ について

$$
\operatorname{path\_sum}(u,v)+\operatorname{fee}(u)+\operatorname{fee}(v)
$$

を最小（または最大）にする組を求める。頂点を2グループに分け、異なるグループの頂点だけを組にすることもできる。

同じ値なら、頂点番号を昇順に並べた組が辞書順で最小のものを返す。負の辺重みでは通常の距離の公理を仮定せず、木の唯一のパスの重みの和を使う。

## API

`eez::fast::ActiveForestBestPair` を使う。頂点番号は0始まり。

| 項目 | 意味 |
| --- | --- |
| `ActiveForestBestPair(n,edges[,fees[,side[,objective]]])` | 森を前処理する。 `Edge{u,v,weight}` の重みは符号付き64ビット。最初は全頂点が無効。 |
| `fees` | 頂点ごとの符号付き64ビットの費用。省略時はすべて0。 |
| `side` | 0または1を格納する `std::uint8_t` の列。指定時は異なる番号のグループ間だけを対象にする。省略時は制約なし。 |
| `Objective::minimum / maximum` | 最小化または最大化。既定は最小化。 |
| `set_active(v[,enabled])` | 既定は有効化。実際に状態が変わったときだけ `true`。 |
| `active(v)` | 現在の有効状態。 |
| `best()` | `Pair{value,first,second}`。値は符号付き128ビット、頂点番号は昇順。対象の組がなければ `std::nullopt`。 |

森・費用・グループは前処理後に変えられない。単一の始点から最も近い有効頂点を探す場合は [SignedActiveTreeExtrema](https://28q.github.io/eezCPLibrary/daily/tree/SignedActiveTreeExtrema.hpp.html)、非負辺の木で費用なしの最大距離だけが必要なら [ActiveTreeDiameter](https://28q.github.io/eezCPLibrary/daily/tree/ActiveTreeDiameter.hpp.html) も参照。

## 計算量と仕組み

頂点数 $N\ge2$ で、前処理 $O(N\log^2 N)$、領域 $O(N\log N)$、有効・無効の変更 $O(\log^2 N)$、最良ペアの取得 $O(1)$。頂点が高々1つなら、構築・更新・取得はいずれも定数。

重心分解で、2頂点が初めて異なる枝に分かれる重心を考える。その2頂点を結ぶパスは必ずその重心を通る。重心自身は単独の枝として扱う。したがって、各枝・各グループで、重心からのパス和と頂点費用の和が最良の頂点だけを候補として持てばよい。

各枝の頂点をグループと順位で並べ、有効状態を Fenwick 木に入れる。重心では異なる枝の候補だけを組にする。グループ制約ありで、各グループの最良候補が同じ枝にある場合は、片方だけを次点の枝に替える2通りを比べる。頂点 $v$ の切り替え時は $v$ が属する重心の候補だけを更新する。$N\ge2$ なら該当する重心は $O(\log N)$ 個。

## 使用例

~~~cpp
#include "fast/tree/ActiveForestBestPair.hpp"
#include <cassert>
#include <vector>

int main() {
    using Index = eez::fast::ActiveForestBestPair;
    const std::vector<Index::Edge> edges{ {0,1,7}, {1,2,-10}, {1,3,2} };
    const std::vector<Index::I> fees{2,0,1,-1};
    const std::vector<std::uint8_t> side{0,0,1,1};
    Index index(4, edges, fees, side);
    index.set_active(0);
    index.set_active(2);
    index.set_active(3);
    assert(index.best() == (Index::Pair{0,0,2}));
    index.set_active(2, false);
    assert(index.best() == (Index::Pair{10,0,3}));
}
~~~

## 計測

状態が変わるたびに、符号付きの木DPを全頂点で線形時間でやり直す方式と比較した。比較側も状態が変わらないとき、また必要なグループが空のときは計算を省く。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。全変更で値と頂点番号が一致した。

| 入力 | 頂点数 | 変更数 | 線形DP | 本実装 |
| --- | ---: | ---: | ---: | ---: |
| 符号付きの木・2グループ・最小化 | 18,000 | 5,100 | 792.70 | 37.03 |
| 符号付きの鎖・最大化 | 20,000 | 4,300 | 1,151.83 | 59.66 |
| 符号付きの星形・2グループ | 26,000 | 5,000 | 734.99 | 11.04 |
| 小さな木 | 80 | 22 | 0.0188 | 0.0437 |
| 変更が少数 | 18,000 | 4 | 2.82 | 22.61 |

変更が少ない場合は前処理が支配的なので、線形DPのやり直しが速いことがある。計測用コードは `benchmarks/active_forest_best_pair.cpp`。

## 参考

- [Gawrychowski・Landau・Mozes・Weimann, The Nearest Colored Node in a Tree](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.CPM.2016.25) — 色付き木の動的問い合わせにおける重心分解。ここでは固定された森全体の最良ペア・費用・符号付きパス和に使う。
