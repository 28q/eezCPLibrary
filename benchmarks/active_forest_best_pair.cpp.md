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
    path: fast/tree/ActiveForestBestPair.hpp
    title: "\u52D5\u7684\u306A\u6709\u52B9\u9802\u70B9\u5BFE\u306E\u30D1\u30B9\u91CD\
      \u307F\uFF0B\u4E21\u7AEF\u8CBB\u7528\u306E\u6700\u5C0F\u5024\u30FB\u6700\u5927\
      \u5024\uFF08\u68EE\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \        return Pair{orient(a.value),a.u,a.v};\n    }\n};\n\n} // namespace eez::fast\n\
    #line 4 \"benchmarks/active_forest_best_pair.cpp\"\n#include <cassert>\n#include\
    \ <chrono>\n#line 9 \"benchmarks/active_forest_best_pair.cpp\"\n#include <iostream>\n\
    #line 11 \"benchmarks/active_forest_best_pair.cpp\"\n#include <random>\n#line\
    \ 15 \"benchmarks/active_forest_best_pair.cpp\"\nusing S=eez::fast::ActiveForestBestPair;\n\
    using E=S::Edge;\nusing I=S::I;\nusing C=std::uint8_t;\nusing P=S::Pair;\nusing\
    \ Clock=std::chrono::steady_clock;\n\nclass Linear {\n    struct Hit {I value;int\
    \ vertex;};\n    struct Score {I value;int first,second;auto operator<=>(const\
    \ Score&) const=default;};\n    std::vector<int> p_,order_;\n    std::vector<I>\
    \ edge_,fee_;\n    std::vector<C> part_;\n    std::vector<std::array<Hit,2>> best_;\n\
    \    std::vector<bool> on_;\n    std::array<int,2> count_{};\n    std::optional<P>\
    \ cached_;\n    bool cross_,reverse_;\n\npublic:\n    Linear(int n,const std::vector<E>&\
    \ edges,const std::vector<I>& fee,\n           const std::vector<C>& parts,S::Objective\
    \ objective)\n        :p_(n,-2),edge_(n),fee_(fee),part_(n),best_(n),on_(n),\n\
    \          cross_(!parts.empty()),reverse_(objective==S::Objective::maximum){\n\
    \        if(cross_)part_=parts;\n        std::vector<std::vector<std::pair<int,I>>>\
    \ adj(n);\n        for(auto[u,v,w]:edges){\n            w=reverse_?-w:w;\n   \
    \         adj[u].push_back({v,w});adj[v].push_back({u,w});\n        }\n      \
    \  if(reverse_)for(auto& f:fee_)f=-f;\n        for(int i=0;i<n;i++)if(p_[i]==-2){\n\
    \            std::size_t l=order_.size();\n            order_.push_back(i);p_[i]=-1;\n\
    \            for(;l<order_.size();++l){\n                const int u=order_[l];\n\
    \                for(auto[v,w]:adj[u])if(v!=p_[u]){\n                    p_[v]=u;edge_[v]=w;order_.push_back(v);\n\
    \                }\n            }\n        }\n    }\n    std::optional<P> set(int\
    \ i,bool on){\n        if(on_[i]==on)return cached_;\n        on_[i]=on;\n   \
    \     count_[part_[i]]+=on?1:-1;\n        if(cross_?(!count_[0]||!count_[1]):count_[0]<2){\n\
    \            cached_.reset();return cached_;\n        }\n        for(std::size_t\
    \ j=0;j<on_.size();++j){\n            best_[j]={Hit{0,-1},Hit{0,-1}};\n      \
    \      if(on_[j])best_[j][part_[j]]={fee_[j],static_cast<int>(j)};\n        }\n\
    \        std::optional<Score> ans;\n        const auto relax=[&](Hit a,Hit b,I\
    \ e){\n            if(a.vertex<0||b.vertex<0)return;\n            const auto u=std::min(a.vertex,b.vertex),v=std::max(a.vertex,b.vertex);\n\
    \            const Score next{a.value+b.value+e,u,v};\n            if(!ans||next<*ans)ans=next;\n\
    \        };\n        for(std::size_t j=order_.size();j--;){\n            const\
    \ auto v=order_[j],parent=p_[v];\n            if(parent<0)continue;\n        \
    \    auto& a=best_[parent];\n            auto b=best_[v];\n            if(cross_){relax(a[0],b[1],edge_[v]);relax(a[1],b[0],edge_[v]);}\n\
    \            else relax(a[0],b[0],edge_[v]);\n            for(int q=0;q<(cross_?2:1);q++)if(b[q].vertex>=0){\n\
    \                b[q].value+=edge_[v];\n                if(a[q].vertex<0||std::pair{b[q].value,b[q].vertex}<std::pair{a[q].value,a[q].vertex})\n\
    \                    a[q]=b[q];\n            }\n        }\n        if(ans)cached_=P{reverse_?-ans->value:ans->value,ans->first,ans->second};\n\
    \        else cached_.reset();\n        return cached_;\n    }\n};\n\nint main(){\n\
    \    std::mt19937_64 rng(139740129);\n    for(auto[n,q,mode]:{std::tuple{18000,5100,0},{20000,4300,1},{26000,5000,2},\n\
    \                          {80,22,3},{18000,4,4}}){\n        std::vector<E> e;\n\
    \        std::vector<I> fee;\n        std::vector<C> side;\n        for(int i=0;i<n;i++){\n\
    \            fee.push_back(I(rng()%5001)-2500);\n            if(mode!=1)side.push_back(static_cast<C>(rng()%2));\n\
    \            if(i){\n                const int p=mode==1?i-1:mode==2?0:int(rng()%i);\n\
    \                e.push_back({p,i,I(rng()%2001)-1000});\n            }\n     \
    \   }\n        std::vector<std::pair<int,bool>> events;\n        for(int i=0;i<q;i++)events.emplace_back(int(rng()%n),rng()%3!=0);\n\
    \        const auto objective=mode==1?S::Objective::maximum:S::Objective::minimum;\n\
    \        std::vector<std::optional<P>> expected;\n        std::array<std::vector<double>,2>\
    \ t,on;\n        for(int j=0;j<5;j++)for(int k=0;k<2;k++){\n            const\
    \ int a=(j+k)%2;\n            std::vector<std::optional<P>> got;\n           \
    \ got.reserve(q);\n            const auto begin=Clock::now();\n            Clock::time_point\
    \ ready,end;\n            if(a){\n                S idx(n,e,fee,side,objective);\n\
    \                ready=Clock::now();\n                for(auto [i,b]:events){idx.set_active(i,b);got.push_back(idx.best());}\n\
    \                end=Clock::now();\n            }else{\n                Linear\
    \ old(n,e,fee,side,objective);\n                ready=Clock::now();\n        \
    \        for(auto [i,b]:events)got.push_back(old.set(i,b));\n                end=Clock::now();\n\
    \            }\n            if(expected.empty())expected=got;else assert(got==expected);\n\
    \            t[a].push_back(std::chrono::duration<double,std::milli>(end-begin).count());\n\
    \            on[a].push_back(std::chrono::duration<double,std::milli>(end-ready).count());\n\
    \        }\n        for(auto* x:{&t,&on})for(auto& y:*x)std::sort(y.begin(),y.end());\n\
    \        std::cout<<\"mode=\"<<mode<<\" n=\"<<n<<\" q=\"<<q<<\" total linear/index\
    \ \"<<t[0][2]<<\"/\"\n                 <<t[1][2]<<\" online \"<<on[0][2]<<\"/\"\
    <<on[1][2]<<\"ms\\n\"<<std::flush;\n    }\n}\n"
  code: "#include \"../fast/tree/ActiveForestBestPair.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <chrono>\n#include <compare>\n\
    #include <cstddef>\n#include <cstdint>\n#include <iostream>\n#include <optional>\n\
    #include <random>\n#include <tuple>\n#include <utility>\n#include <vector>\nusing\
    \ S=eez::fast::ActiveForestBestPair;\nusing E=S::Edge;\nusing I=S::I;\nusing C=std::uint8_t;\n\
    using P=S::Pair;\nusing Clock=std::chrono::steady_clock;\n\nclass Linear {\n \
    \   struct Hit {I value;int vertex;};\n    struct Score {I value;int first,second;auto\
    \ operator<=>(const Score&) const=default;};\n    std::vector<int> p_,order_;\n\
    \    std::vector<I> edge_,fee_;\n    std::vector<C> part_;\n    std::vector<std::array<Hit,2>>\
    \ best_;\n    std::vector<bool> on_;\n    std::array<int,2> count_{};\n    std::optional<P>\
    \ cached_;\n    bool cross_,reverse_;\n\npublic:\n    Linear(int n,const std::vector<E>&\
    \ edges,const std::vector<I>& fee,\n           const std::vector<C>& parts,S::Objective\
    \ objective)\n        :p_(n,-2),edge_(n),fee_(fee),part_(n),best_(n),on_(n),\n\
    \          cross_(!parts.empty()),reverse_(objective==S::Objective::maximum){\n\
    \        if(cross_)part_=parts;\n        std::vector<std::vector<std::pair<int,I>>>\
    \ adj(n);\n        for(auto[u,v,w]:edges){\n            w=reverse_?-w:w;\n   \
    \         adj[u].push_back({v,w});adj[v].push_back({u,w});\n        }\n      \
    \  if(reverse_)for(auto& f:fee_)f=-f;\n        for(int i=0;i<n;i++)if(p_[i]==-2){\n\
    \            std::size_t l=order_.size();\n            order_.push_back(i);p_[i]=-1;\n\
    \            for(;l<order_.size();++l){\n                const int u=order_[l];\n\
    \                for(auto[v,w]:adj[u])if(v!=p_[u]){\n                    p_[v]=u;edge_[v]=w;order_.push_back(v);\n\
    \                }\n            }\n        }\n    }\n    std::optional<P> set(int\
    \ i,bool on){\n        if(on_[i]==on)return cached_;\n        on_[i]=on;\n   \
    \     count_[part_[i]]+=on?1:-1;\n        if(cross_?(!count_[0]||!count_[1]):count_[0]<2){\n\
    \            cached_.reset();return cached_;\n        }\n        for(std::size_t\
    \ j=0;j<on_.size();++j){\n            best_[j]={Hit{0,-1},Hit{0,-1}};\n      \
    \      if(on_[j])best_[j][part_[j]]={fee_[j],static_cast<int>(j)};\n        }\n\
    \        std::optional<Score> ans;\n        const auto relax=[&](Hit a,Hit b,I\
    \ e){\n            if(a.vertex<0||b.vertex<0)return;\n            const auto u=std::min(a.vertex,b.vertex),v=std::max(a.vertex,b.vertex);\n\
    \            const Score next{a.value+b.value+e,u,v};\n            if(!ans||next<*ans)ans=next;\n\
    \        };\n        for(std::size_t j=order_.size();j--;){\n            const\
    \ auto v=order_[j],parent=p_[v];\n            if(parent<0)continue;\n        \
    \    auto& a=best_[parent];\n            auto b=best_[v];\n            if(cross_){relax(a[0],b[1],edge_[v]);relax(a[1],b[0],edge_[v]);}\n\
    \            else relax(a[0],b[0],edge_[v]);\n            for(int q=0;q<(cross_?2:1);q++)if(b[q].vertex>=0){\n\
    \                b[q].value+=edge_[v];\n                if(a[q].vertex<0||std::pair{b[q].value,b[q].vertex}<std::pair{a[q].value,a[q].vertex})\n\
    \                    a[q]=b[q];\n            }\n        }\n        if(ans)cached_=P{reverse_?-ans->value:ans->value,ans->first,ans->second};\n\
    \        else cached_.reset();\n        return cached_;\n    }\n};\n\nint main(){\n\
    \    std::mt19937_64 rng(139740129);\n    for(auto[n,q,mode]:{std::tuple{18000,5100,0},{20000,4300,1},{26000,5000,2},\n\
    \                          {80,22,3},{18000,4,4}}){\n        std::vector<E> e;\n\
    \        std::vector<I> fee;\n        std::vector<C> side;\n        for(int i=0;i<n;i++){\n\
    \            fee.push_back(I(rng()%5001)-2500);\n            if(mode!=1)side.push_back(static_cast<C>(rng()%2));\n\
    \            if(i){\n                const int p=mode==1?i-1:mode==2?0:int(rng()%i);\n\
    \                e.push_back({p,i,I(rng()%2001)-1000});\n            }\n     \
    \   }\n        std::vector<std::pair<int,bool>> events;\n        for(int i=0;i<q;i++)events.emplace_back(int(rng()%n),rng()%3!=0);\n\
    \        const auto objective=mode==1?S::Objective::maximum:S::Objective::minimum;\n\
    \        std::vector<std::optional<P>> expected;\n        std::array<std::vector<double>,2>\
    \ t,on;\n        for(int j=0;j<5;j++)for(int k=0;k<2;k++){\n            const\
    \ int a=(j+k)%2;\n            std::vector<std::optional<P>> got;\n           \
    \ got.reserve(q);\n            const auto begin=Clock::now();\n            Clock::time_point\
    \ ready,end;\n            if(a){\n                S idx(n,e,fee,side,objective);\n\
    \                ready=Clock::now();\n                for(auto [i,b]:events){idx.set_active(i,b);got.push_back(idx.best());}\n\
    \                end=Clock::now();\n            }else{\n                Linear\
    \ old(n,e,fee,side,objective);\n                ready=Clock::now();\n        \
    \        for(auto [i,b]:events)got.push_back(old.set(i,b));\n                end=Clock::now();\n\
    \            }\n            if(expected.empty())expected=got;else assert(got==expected);\n\
    \            t[a].push_back(std::chrono::duration<double,std::milli>(end-begin).count());\n\
    \            on[a].push_back(std::chrono::duration<double,std::milli>(end-ready).count());\n\
    \        }\n        for(auto* x:{&t,&on})for(auto& y:*x)std::sort(y.begin(),y.end());\n\
    \        std::cout<<\"mode=\"<<mode<<\" n=\"<<n<<\" q=\"<<q<<\" total linear/index\
    \ \"<<t[0][2]<<\"/\"\n                 <<t[1][2]<<\" online \"<<on[0][2]<<\"/\"\
    <<on[1][2]<<\"ms\\n\"<<std::flush;\n    }\n}\n"
  dependsOn:
  - fast/tree/ActiveForestBestPair.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/tree/CentroidDecomposition.hpp
  isVerificationFile: false
  path: benchmarks/active_forest_best_pair.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/active_forest_best_pair.cpp
layout: document
redirect_from:
- /library/benchmarks/active_forest_best_pair.cpp
- /library/benchmarks/active_forest_best_pair.cpp.html
title: benchmarks/active_forest_best_pair.cpp
---
