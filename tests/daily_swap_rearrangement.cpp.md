---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SwapRearrangement.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u7121\u5411\u8FBA\u4E0A\u306E\u4EA4\u63DB\
      \u306B\u3088\u308B\u5217\u306E\u4E26\u3079\u66FF\u3048"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SwapRearrangement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwapRearrangement.hpp.html\n\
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
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/tree/OfflineLCA.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#line\
    \ 5 \"daily/tree/OfflineLCA.hpp\"\n#include <span>\n#line 9 \"daily/tree/OfflineLCA.hpp\"\
    \n\nnamespace eez::daily {\n\n// Parent -1 denotes a root. Answers are in input\
    \ query order.\ninline std::vector<int> offline_lca(std::span<const int> parent,\n\
    \                                    std::span<const std::pair<int,int>> queries)\
    \ {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 5 \"daily/algorithm/SwapRearrangement.hpp\"\
    \n#include <algorithm>\n#line 9 \"daily/algorithm/SwapRearrangement.hpp\"\n#include\
    \ <map>\n#include <optional>\n#line 15 \"daily/algorithm/SwapRearrangement.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct ArbitrarySwapPlan {\n    std::vector<std::pair<int,int>>\
    \ swaps;\n    int lower_bound = 0;\n    bool minimum() const { return swaps.size()\
    \ == static_cast<std::size_t>(lower_bound); }\n};\n\nnamespace swap_rearrangement_detail\
    \ {\ninline int size(std::size_t n) {\n    if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many positions\");\n    return static_cast<int>(n);\n\
    }\n\n// Vertices of the mismatch multigraph are (component,value). Its directed\n\
    // edges are positions, from the initial to the requested value.\ntemplate<class\
    \ Seq, class Component>\nstd::optional<ArbitrarySwapPlan> plan(int n, const Seq&\
    \ from, const Seq& to, Component component) {\n    using Key = std::pair<int,typename\
    \ Seq::value_type>;\n    std::map<Key,int> ids;\n    std::map<std::pair<int,int>,std::vector<int>>\
    \ buckets;\n    std::vector<int> incoming, outgoing, dest(n,-1);\n    auto id\
    \ = [&](Key x) {\n        auto [it,fresh] = ids.try_emplace(std::move(x),0);\n\
    \        if (fresh) {\n            it->second = size(incoming.size());\n     \
    \       incoming.push_back(0); outgoing.push_back(0);\n        }\n        return\
    \ it->second;\n    };\n    int wrong = 0;\n    for (int i=0; i<n; ++i) if (from[i]\
    \ != to[i]) {\n        const int c = component(i);\n        int x = id({c,from[i]}),\
    \ y = id({c,to[i]});\n        ++outgoing[x]; ++incoming[y]; ++wrong;\n       \
    \ dest[i] = y; buckets[{x,y}].push_back(i);\n    }\n    if (incoming != outgoing)\
    \ return std::nullopt;\n    ArbitrarySwapPlan ans;\n    if (!wrong) return ans;\n\
    \    const bool unique = *std::max_element(outgoing.begin(),outgoing.end()) ==\
    \ 1;\n    for (auto& [xy, positions] : buckets) if (xy.first < xy.second) {\n\
    \        auto it = buckets.find({xy.second,xy.first});\n        if (it == buckets.end())\
    \ continue;\n        auto& reverse = it->second;\n        while (!positions.empty()\
    \ && !reverse.empty()) {\n            ans.swaps.emplace_back(positions.back(),reverse.back());\n\
    \            positions.pop_back(); reverse.pop_back();\n        }\n    }\n   \
    \ // At most 'pairs' disjoint 2-cycles; all other cycles have length >= 3.\n \
    \   const int pairs = static_cast<int>(ans.swaps.size());\n    ans.lower_bound\
    \ = wrong - pairs - (wrong - 2*pairs)/3;\n    std::vector<std::vector<int>> adj(outgoing.size());\n\
    \    for (auto& [xy, positions] : buckets) {\n        auto& a = adj[xy.first];\n\
    \        a.insert(a.end(),positions.begin(),positions.end());\n    }\n    // Split\
    \ each closed walk into simple cycles as soon as a vertex repeats.\n    std::vector<int>\
    \ where(adj.size(),-1), stack, edge;\n    for (std::size_t s=0; s<adj.size();\
    \ ++s) if (!adj[s].empty()) {\n        stack = {static_cast<int>(s)}; where[s]\
    \ = 0;\n        while (!adj[stack.back()].empty()) {\n            auto& a = adj[stack.back()];\n\
    \            int e = a.back(); a.pop_back(); edge.push_back(e);\n            const\
    \ int y = dest[e], start = where[y];\n            if (start < 0) {\n         \
    \       where[y] = static_cast<int>(stack.size()); stack.push_back(y);\n     \
    \       } else {\n                for (std::size_t j = static_cast<std::size_t>(start)+1;\
    \ j<edge.size(); ++j) {\n                    ans.swaps.emplace_back(edge[j-1],edge[j]);\
    \ where[stack[j]] = -1;\n                }\n                stack.resize(static_cast<std::size_t>(start)+1);\
    \ edge.resize(start);\n            }\n        }\n        where[s] = -1;\n    }\n\
    \    if (unique) ans.lower_bound = static_cast<int>(ans.swaps.size());\n    return\
    \ ans;\n}\n} // namespace swap_rearrangement_detail\n\n// Arbitrary pairs of positions.\
    \ A returned schedule is always executable;\n// shortest if minimum() is true,\
    \ including <= 3 distinct mismatching values.\ntemplate<class Seq>\nstd::optional<ArbitrarySwapPlan>\
    \ arbitrary_swap_plan(const Seq& from, const Seq& to) {\n    if (from.size() !=\
    \ to.size()) return std::nullopt;\n    return swap_rearrangement_detail::plan(swap_rearrangement_detail::size(from.size()),\n\
    \                                           from,to,[](int) { return 0; });\n\
    }\n\n// Each operation swaps the endpoints of a supplied undirected edge.\n//\
    \ Keep only O(N) tree-path transpositions; expand them on demand.\nclass EdgeSwapPlan\
    \ {\n    struct Move { int u,v,ancestor; };\n    std::vector<int> parent_;\n \
    \   std::vector<Move> moves_;\n    std::uint64_t count_ = 0, lower_ = 0;\n   \
    \ EdgeSwapPlan() = default;\npublic:\n    std::uint64_t count() const { return\
    \ count_; }\n    std::uint64_t lower_bound() const { return lower_; }\n    bool\
    \ minimum() const { return count_ == lower_; }\n\n    template<class Seq>\n  \
    \  static std::optional<EdgeSwapPlan> build(const Seq& from, const Seq& to,\n\
    \                                              std::span<const std::pair<int,int>>\
    \ edges) {\n        if (from.size() != to.size()) return std::nullopt;\n     \
    \   const int n = swap_rearrangement_detail::size(from.size());\n        UnionFind\
    \ uf(static_cast<std::uint32_t>(n));\n        std::vector<std::vector<int>> tree(n);\n\
    \        for (auto [u,v] : edges) {\n            if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"edge swap vertex\");\n            if (uf.merge(u,v))\
    \ { tree[u].push_back(v); tree[v].push_back(u); }\n        }\n        auto a =\
    \ swap_rearrangement_detail::plan(n,from,to,[&](int i){ return uf.leader(i); });\n\
    \        if (!a) return std::nullopt;\n        EdgeSwapPlan out;\n        out.lower_\
    \ = static_cast<std::uint64_t>(a->lower_bound);\n        if (a->swaps.empty())\
    \ return out;\n        out.parent_.assign(n,-2);\n        std::vector<int> depth(n),\
    \ queue;\n        for (int s=0; s<n; ++s) if (out.parent_[s] == -2) {\n      \
    \      queue = {s}; out.parent_[s] = -1;\n            for (std::size_t i=0; i<queue.size();\
    \ ++i) {\n                const int u = queue[i];\n                for (int v\
    \ : tree[u]) if (v != out.parent_[u]) {\n                    out.parent_[v] =\
    \ u; depth[v] = depth[u]+1; queue.push_back(v);\n                }\n         \
    \   }\n        }\n        const auto lca = offline_lca(out.parent_,a->swaps);\n\
    \        for (std::size_t i=0; i<a->swaps.size(); ++i) {\n            auto [u,v]\
    \ = a->swaps[i];\n            const int w = lca[i];\n            auto d = std::uint64_t(depth[u]-depth[w])\
    \ + std::uint64_t(depth[v]-depth[w]);\n            out.count_ += 2*d-1;\n    \
    \        out.moves_.push_back({u,v,w});\n        }\n        return out;\n    }\n\
    \n    template<class Emit>\n    void for_each_swap(Emit emit) const {\n      \
    \  std::vector<int> path, tail;\n        for (auto [u,v,w] : moves_) {\n     \
    \       path.clear(); tail.clear();\n            for (; u != w; u = parent_[u])\
    \ path.push_back(u);\n            path.push_back(w);\n            for (; v !=\
    \ w; v = parent_[v]) tail.push_back(v);\n            path.insert(path.end(),tail.rbegin(),tail.rend());\n\
    \            for (std::size_t i=1; i<path.size(); ++i) emit(path[i-1],path[i]);\n\
    \            for (std::size_t i=path.size()-2; i>0; --i) emit(path[i-1],path[i]);\n\
    \        }\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_swap_rearrangement.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_swap_rearrangement.cpp\"\n#include\
    \ <iostream>\n#line 7 \"tests/daily_swap_rearrangement.cpp\"\n#include <numeric>\n\
    #include <queue>\n#include <random>\n#include <set>\n#include <string>\n#line\
    \ 13 \"tests/daily_swap_rearrangement.cpp\"\n\nusing A = std::vector<int>;\nusing\
    \ E = std::pair<int,int>;\nusing eez::daily::arbitrary_swap_plan;\nusing eez::daily::EdgeSwapPlan;\n\
    \nstatic unsigned long long free_checks=0, edge_checks=0;\nstatic std::vector<A>\
    \ words(int n,int k) {\n    std::vector<A> all(1);\n    for (int i=0;i<n;++i)\
    \ {\n        std::vector<A> next;\n        for (auto p:all) for (int x=0;x<k;++x)\
    \ {\n            p.push_back(x); next.push_back(p); p.pop_back();\n        }\n\
    \        all=std::move(next);\n    }\n    return all;\n}\nstatic std::vector<E>\
    \ complete(int n) {\n    std::vector<E> e;\n    for(int i=0;i<n;++i) for(int j=i+1;j<n;++j)\
    \ e.emplace_back(i,j);\n    return e;\n}\nstatic std::map<A,int> bfs(A p,const\
    \ std::vector<E>& e) {\n    std::map<A,int> seen{{p,0}}; std::queue<A> q; q.push(p);\n\
    \    while(!q.empty()) {\n        auto x=q.front(); q.pop(); int d=seen.at(x);\n\
    \        for(auto [a,b]:e) {\n            std::swap(x[a],x[b]);\n            if(seen.emplace(x,d+1).second)\
    \ q.push(x);\n            std::swap(x[a],x[b]);\n        }\n    }\n    return\
    \ seen;\n}\nstatic void free_check(const A& p,const A& q,int d) {\n    ++free_checks;\n\
    \    auto r=arbitrary_swap_plan(p,q);\n    assert(bool(r)==(d>=0)); if(!r) return;\n\
    \    auto x=p; std::set<int> colors; int wrong=0;\n    for(std::size_t i=0;i<p.size();++i)\
    \ if(p[i]!=q[i]) { ++wrong; colors.insert(p[i]); }\n    for(auto [i,j]:r->swaps)\
    \ {assert(i!=j); std::swap(x.at(i),x.at(j));}\n    assert(x==q && r->lower_bound<=d\
    \ && d<=int(r->swaps.size()));\n    if(r->minimum()) assert(d==int(r->swaps.size()));\n\
    \    if(colors.size()<=3 || int(colors.size())==wrong) assert(r->minimum());\n\
    }\nstatic void graph_check(const A& p,const A& q,const std::vector<E>& edges,int\
    \ d) {\n    ++edge_checks;\n    const auto r=EdgeSwapPlan::build(p,q,edges);\n\
    \    assert(bool(r)==(d>=0)); if(!r) return;\n    auto x=p; std::uint64_t count=0;\n\
    \    r->for_each_swap([&](int a,int b) {\n        assert(a!=b && (std::find(edges.begin(),edges.end(),E{a,b})!=edges.end()\n\
    \                    || std::find(edges.begin(),edges.end(),E{b,a})!=edges.end()));\n\
    \        std::swap(x.at(a),x.at(b)); ++count;\n    });\n    assert(x==q && count==r->count()\
    \ && r->lower_bound()<=std::uint64_t(d));\n    assert(std::uint64_t(d)<=count\
    \ && (!r->minimum() || count==std::uint64_t(d)));\n}\nint main() {\n    for(int\
    \ n=0;n<=6;++n) {\n        auto w=words(n,3); auto e=complete(n);\n        for(const\
    \ auto& p:w) {\n            auto d=bfs(p,e);\n            if(n<=4) for(const auto&\
    \ q:w) free_check(p,q,d.contains(q)?d.at(q):-1);\n            else for(const auto&\
    \ [q,l]:d) free_check(p,q,l);\n        }\n    }\n    for(int n=0;n<=4;++n) {\n\
    \        auto edges=complete(n); auto w=words(n,n<=3?3:2);\n        for(std::size_t\
    \ mask=0;mask<(std::size_t{1}<<edges.size());++mask) {\n            std::vector<E>\
    \ e;\n            for(std::size_t i=0;i<edges.size();++i) if((mask>>i)&1) e.push_back(edges[i]);\n\
    \            for(const auto& p:w) {\n                auto d=bfs(p,e);\n      \
    \          for(const auto& q:w) graph_check(p,q,e,d.contains(q)?d.at(q):-1);\n\
    \            }\n        }\n    }\n    std::mt19937 rng(124787);\n    for(int rep=0;rep<220;++rep)\
    \ {\n        int n=5+rng()%3; A p(n); for(int& x:p)x=int(rng()%5)-2;\n       \
    \ auto g=complete(n); auto e=g;\n        std::shuffle(e.begin(),e.end(),rng);\
    \ e.resize(rng()%(e.size()+1));\n        e.emplace_back(0,0); e.emplace_back(e.back());\n\
    \        if(e.size()>2) e.emplace_back(e[0].second,e[0].first);\n        auto\
    \ all=bfs(p,g); auto d=bfs(p,e);\n        for(const auto& [q,l]:all) {\n     \
    \       free_check(p,q,l); graph_check(p,q,e,d.contains(q)?d.at(q):-1);\n    \
    \    }\n    }\n    std::vector<std::string> a={\"pear\",\"pear\",\"apple\"}, b={\"\
    apple\",\"pear\",\"pear\"};\n    auto s=arbitrary_swap_plan(a,b); assert(s &&\
    \ s->minimum() && s->swaps.size()==1);\n    assert(!arbitrary_swap_plan(A{1},A{}));\n\
    \    assert(!EdgeSwapPlan::build(A{1},A{},{}));\n    for(E invalid:std::vector<E>{{-1,0},{0,2}})\
    \ {\n        bool threw=false;\n        try {(void)EdgeSwapPlan::build(A{1,2},A{1,2},std::vector<E>{invalid});}\n\
    \        catch(const std::out_of_range&) {threw=true;}\n        assert(threw);\n\
    \    }\n    constexpr int n=100000; A p(n), q(n); std::iota(p.begin(),p.end(),0);\n\
    \    std::reverse_copy(p.begin(),p.end(),q.begin());\n    std::vector<E> line;\
    \ for(int i=1;i<n;++i) line.emplace_back(i-1,i);\n    auto plan=EdgeSwapPlan::build(p,q,line);\n\
    \    assert(plan && plan->count()==std::uint64_t(n)*(n-1)/2 && plan->lower_bound()==n/2);\n\
    \    std::cout << \"free \" << free_checks << \", graph \" << edge_checks << \"\
    \\n\";\n}\n"
  code: "#include \"../daily/algorithm/SwapRearrangement.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <map>\n\
    #include <numeric>\n#include <queue>\n#include <random>\n#include <set>\n#include\
    \ <string>\n#include <vector>\n\nusing A = std::vector<int>;\nusing E = std::pair<int,int>;\n\
    using eez::daily::arbitrary_swap_plan;\nusing eez::daily::EdgeSwapPlan;\n\nstatic\
    \ unsigned long long free_checks=0, edge_checks=0;\nstatic std::vector<A> words(int\
    \ n,int k) {\n    std::vector<A> all(1);\n    for (int i=0;i<n;++i) {\n      \
    \  std::vector<A> next;\n        for (auto p:all) for (int x=0;x<k;++x) {\n  \
    \          p.push_back(x); next.push_back(p); p.pop_back();\n        }\n     \
    \   all=std::move(next);\n    }\n    return all;\n}\nstatic std::vector<E> complete(int\
    \ n) {\n    std::vector<E> e;\n    for(int i=0;i<n;++i) for(int j=i+1;j<n;++j)\
    \ e.emplace_back(i,j);\n    return e;\n}\nstatic std::map<A,int> bfs(A p,const\
    \ std::vector<E>& e) {\n    std::map<A,int> seen{{p,0}}; std::queue<A> q; q.push(p);\n\
    \    while(!q.empty()) {\n        auto x=q.front(); q.pop(); int d=seen.at(x);\n\
    \        for(auto [a,b]:e) {\n            std::swap(x[a],x[b]);\n            if(seen.emplace(x,d+1).second)\
    \ q.push(x);\n            std::swap(x[a],x[b]);\n        }\n    }\n    return\
    \ seen;\n}\nstatic void free_check(const A& p,const A& q,int d) {\n    ++free_checks;\n\
    \    auto r=arbitrary_swap_plan(p,q);\n    assert(bool(r)==(d>=0)); if(!r) return;\n\
    \    auto x=p; std::set<int> colors; int wrong=0;\n    for(std::size_t i=0;i<p.size();++i)\
    \ if(p[i]!=q[i]) { ++wrong; colors.insert(p[i]); }\n    for(auto [i,j]:r->swaps)\
    \ {assert(i!=j); std::swap(x.at(i),x.at(j));}\n    assert(x==q && r->lower_bound<=d\
    \ && d<=int(r->swaps.size()));\n    if(r->minimum()) assert(d==int(r->swaps.size()));\n\
    \    if(colors.size()<=3 || int(colors.size())==wrong) assert(r->minimum());\n\
    }\nstatic void graph_check(const A& p,const A& q,const std::vector<E>& edges,int\
    \ d) {\n    ++edge_checks;\n    const auto r=EdgeSwapPlan::build(p,q,edges);\n\
    \    assert(bool(r)==(d>=0)); if(!r) return;\n    auto x=p; std::uint64_t count=0;\n\
    \    r->for_each_swap([&](int a,int b) {\n        assert(a!=b && (std::find(edges.begin(),edges.end(),E{a,b})!=edges.end()\n\
    \                    || std::find(edges.begin(),edges.end(),E{b,a})!=edges.end()));\n\
    \        std::swap(x.at(a),x.at(b)); ++count;\n    });\n    assert(x==q && count==r->count()\
    \ && r->lower_bound()<=std::uint64_t(d));\n    assert(std::uint64_t(d)<=count\
    \ && (!r->minimum() || count==std::uint64_t(d)));\n}\nint main() {\n    for(int\
    \ n=0;n<=6;++n) {\n        auto w=words(n,3); auto e=complete(n);\n        for(const\
    \ auto& p:w) {\n            auto d=bfs(p,e);\n            if(n<=4) for(const auto&\
    \ q:w) free_check(p,q,d.contains(q)?d.at(q):-1);\n            else for(const auto&\
    \ [q,l]:d) free_check(p,q,l);\n        }\n    }\n    for(int n=0;n<=4;++n) {\n\
    \        auto edges=complete(n); auto w=words(n,n<=3?3:2);\n        for(std::size_t\
    \ mask=0;mask<(std::size_t{1}<<edges.size());++mask) {\n            std::vector<E>\
    \ e;\n            for(std::size_t i=0;i<edges.size();++i) if((mask>>i)&1) e.push_back(edges[i]);\n\
    \            for(const auto& p:w) {\n                auto d=bfs(p,e);\n      \
    \          for(const auto& q:w) graph_check(p,q,e,d.contains(q)?d.at(q):-1);\n\
    \            }\n        }\n    }\n    std::mt19937 rng(124787);\n    for(int rep=0;rep<220;++rep)\
    \ {\n        int n=5+rng()%3; A p(n); for(int& x:p)x=int(rng()%5)-2;\n       \
    \ auto g=complete(n); auto e=g;\n        std::shuffle(e.begin(),e.end(),rng);\
    \ e.resize(rng()%(e.size()+1));\n        e.emplace_back(0,0); e.emplace_back(e.back());\n\
    \        if(e.size()>2) e.emplace_back(e[0].second,e[0].first);\n        auto\
    \ all=bfs(p,g); auto d=bfs(p,e);\n        for(const auto& [q,l]:all) {\n     \
    \       free_check(p,q,l); graph_check(p,q,e,d.contains(q)?d.at(q):-1);\n    \
    \    }\n    }\n    std::vector<std::string> a={\"pear\",\"pear\",\"apple\"}, b={\"\
    apple\",\"pear\",\"pear\"};\n    auto s=arbitrary_swap_plan(a,b); assert(s &&\
    \ s->minimum() && s->swaps.size()==1);\n    assert(!arbitrary_swap_plan(A{1},A{}));\n\
    \    assert(!EdgeSwapPlan::build(A{1},A{},{}));\n    for(E invalid:std::vector<E>{{-1,0},{0,2}})\
    \ {\n        bool threw=false;\n        try {(void)EdgeSwapPlan::build(A{1,2},A{1,2},std::vector<E>{invalid});}\n\
    \        catch(const std::out_of_range&) {threw=true;}\n        assert(threw);\n\
    \    }\n    constexpr int n=100000; A p(n), q(n); std::iota(p.begin(),p.end(),0);\n\
    \    std::reverse_copy(p.begin(),p.end(),q.begin());\n    std::vector<E> line;\
    \ for(int i=1;i<n;++i) line.emplace_back(i-1,i);\n    auto plan=EdgeSwapPlan::build(p,q,line);\n\
    \    assert(plan && plan->count()==std::uint64_t(n)*(n-1)/2 && plan->lower_bound()==n/2);\n\
    \    std::cout << \"free \" << free_checks << \", graph \" << edge_checks << \"\
    \\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SwapRearrangement.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: tests/daily_swap_rearrangement.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:34:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_swap_rearrangement.cpp
layout: document
redirect_from:
- /library/tests/daily_swap_rearrangement.cpp
- /library/tests/daily_swap_rearrangement.cpp.html
title: tests/daily_swap_rearrangement.cpp
---
