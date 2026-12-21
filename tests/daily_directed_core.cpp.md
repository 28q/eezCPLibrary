---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/FunctionalGraph.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u9589\u8DEF\u5206\u89E3\u30FB\u30B8\
      \u30E3\u30F3\u30D7\u30FB\u8DDD\u96E2"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  - icon: ':heavy_check_mark:'
    path: daily/logic/TwoSat.hpp
    title: "2-SAT \u306E\u5145\u8DB3\u5224\u5B9A\u3068\u5272\u308A\u5F53\u3066\u306E\
      \u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/graph/FunctionalGraph.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html\n#line\
    \ 4 \"daily/graph/FunctionalGraph.hpp\"\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#line 10 \"daily/graph/FunctionalGraph.hpp\"\
    \n\nnamespace eez::daily {\nclass FunctionalGraph {\n    template<class, class>\
    \ friend class FunctionalGraphFold;\n    using U = std::uint64_t;\n    using Size\
    \ = std::size_t;\n    struct Vertex { int depth = 0, jump = 0, cycle = -1, pos\
    \ = 0; };\n    std::vector<int> next_, cyclic_;\n    std::vector<Vertex> data_;\n\
    \    std::vector<std::pair<int, int>> cycles_; // (offset, length) in successor\
    \ order.\n    void check(int v) const {\n        if (v < 0 || static_cast<Size>(v)\
    \ >= next_.size())\n            throw std::out_of_range(\"functional graph vertex\
    \ outside graph\");\n    }\n\n    template<class Visit>\n    int tail(int v, int\
    \ target, Visit visit) const {\n        while (data_[v].depth > target) {\n  \
    \          const int up = data_[v].jump;\n            bool block = data_[up].depth\
    \ >= target;\n            visit(v, block);\n            v = block ? up : next_[v];\n\
    \        }\n        return v;\n    }\n    template<class BuildBlock>\n    FunctionalGraph(std::span<const\
    \ int> successor, BuildBlock build) {\n        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many functional graph vertices\");\n\
    \        const int n = static_cast<int>(successor.size());\n        next_.assign(successor.begin(),\
    \ successor.end());\n        data_.resize(n);\n        std::vector<int> indegree(n),\
    \ peeled;\n        peeled.reserve(n);\n        for (int w : successor) { check(w);\
    \ ++indegree[w]; }\n        for (int v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);\n\
    \        for (Size i = 0; i < peeled.size(); ++i) {\n            const int w =\
    \ next_[peeled[i]];\n            if (--indegree[w] == 0) peeled.push_back(w);\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            if (!indegree[v]\
    \ || data_[v].cycle != -1) continue;\n            const int c = static_cast<int>(cycles_.size()),\
    \ off = static_cast<int>(cyclic_.size());\n            int w = v;\n          \
    \  do {\n                data_[w] = {0, w, c, static_cast<int>(cyclic_.size())\
    \ - off};\n                cyclic_.push_back(w);\n                w = next_[w];\n\
    \            } while (w != v);\n            cycles_.emplace_back(off, static_cast<int>(cyclic_.size())\
    \ - off);\n        }\n        for (auto it = peeled.rbegin(); it != peeled.rend();\
    \ ++it) {\n            const int v = *it, p = next_[v], a = data_[p].jump, b =\
    \ data_[a].jump;\n            data_[v] = {data_[p].depth + 1, p, data_[p].cycle,\
    \ data_[p].pos};\n            // Merge equal adjacent tail blocks (lengths 1,\
    \ 3, 7, ...).\n            if (data_[p].depth - data_[a].depth == data_[a].depth\
    \ - data_[b].depth) {\n                data_[v].jump = b;\n                build(v,\
    \ p, a, true);\n            } else build(v, p, a, false);\n        }\n    }\n\
    public:\n    explicit FunctionalGraph(std::span<const int> successor)\n      \
    \  : FunctionalGraph(successor, [](int,int,int,bool){}) {}\n    int size() const\
    \ { return static_cast<int>(next_.size()); }\n    int cycle_count() const { return\
    \ static_cast<int>(cycles_.size()); }\n    int cycle_id(int v) const { check(v);\
    \ return data_[v].cycle; }\n    int depth(int v) const { check(v); return data_[v].depth;\
    \ }\n    int entry(int v) const {\n        check(v); const auto& d = data_[v];\n\
    \        return cyclic_[cycles_[d.cycle].first + d.pos];\n    }\n    std::span<const\
    \ int> cycle(int id) const {\n        const auto [off,len] = cycles_.at(id);\n\
    \        return std::span<const int>(cyclic_).subspan(off,len);\n    }\n    int\
    \ jump(int v, U steps) const {\n        check(v);\n        const U depth = data_[v].depth;\n\
    \        if (steps < depth) return tail(v, static_cast<int>(depth - steps), [](int,bool){});\n\
    \        const auto& d = data_[v];\n        const auto [start, length] = cycles_[d.cycle];\n\
    \        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];\n\
    \    }\n\n    // First time at target; -1 if unreachable.\n    int distance(int\
    \ from, int target) const {\n        check(from); check(target);\n        const\
    \ auto& a = data_[from]; const auto& b = data_[target];\n        if (a.cycle !=\
    \ b.cycle) return -1;\n        if (b.depth) {\n            if (a.depth < b.depth\
    \ || tail(from, b.depth, [](int,bool){}) != target) return -1;\n            return\
    \ a.depth - b.depth;\n        }\n        const U len = cycles_[a.cycle].second;\n\
    \        return static_cast<int>(U(a.depth) + (U(b.pos) + len - a.pos) % len);\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/graph/TopologicalSort.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 5 \"daily/graph/TopologicalSort.hpp\"\n#include <functional>\n#include <queue>\n\
    #line 8 \"daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ TopologicalOrder {\n    std::vector<int> order, cycle; // cycle omits the repeated\
    \ closing vertex\n    bool unique; // false if the graph is cyclic\n    bool acyclic()\
    \ const { return cycle.empty(); }\n};\n\ninline TopologicalOrder topological_sort(const\
    \ std::vector<std::vector<int>>& g,\n                                        \
    \ bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n   \
    \ std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int v :\
    \ row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn =\
    \ [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n\
    \        while (!q.empty()) {\n            r.unique &= q.size() == 1;\n      \
    \      int v = top(q); q.pop(); r.order.push_back(v);\n            for (int w\
    \ : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
    #line 6 \"daily/graph/ShortestPath.hpp\"\n#include <deque>\n#line 9 \"daily/graph/ShortestPath.hpp\"\
    \n#include <optional>\n#line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct WeightedArc { int to; std::int64_t cost; };\nusing WeightedDigraph\
    \ = std::vector<std::vector<WeightedArc>>;\nstruct ShortestPaths {\n    std::vector<std::optional<std::int64_t>>\
    \ dist;\n    std::vector<int> parent; // -1 at sources and unreachable vertices\n\
    \    std::vector<int> path(int to) const {\n        if (!dist.at(to)) return {};\n\
    \        std::vector<int> vs;\n        for (int v = to; v != -1; v = parent[v])\
    \ vs.push_back(v);\n        std::reverse(vs.begin(), vs.end()); return vs;\n \
    \   }\n};\n\ninline ShortestPaths bfs(const std::vector<std::vector<int>>& g,\
    \ const std::vector<int>& sources) {\n    ShortestPaths r; r.dist.resize(g.size());\
    \ r.parent.assign(g.size(), -1);\n    std::queue<int> q;\n    for (int s : sources)\
    \ if (!r.dist.at(s)) { r.dist[s] = 0; q.push(s); }\n    while (!q.empty()) {\n\
    \        int v = q.front(); q.pop();\n        for (int u : g[v]) if (!r.dist.at(u))\
    \ {\n            r.dist[u] = *r.dist[v]+1; r.parent[u] = v; q.push(u);\n     \
    \   }\n    }\n    return r;\n}\ninline ShortestPaths bfs(const std::vector<std::vector<int>>&\
    \ g, int source) {\n    return bfs(g, std::vector<int>{source});\n}\n\nnamespace\
    \ shortest_path_detail {\nusing Item = std::pair<std::int64_t,int>;\ntemplate<class\
    \ Push, class Pop, class Empty>\nShortestPaths search(const WeightedDigraph& g,\
    \ const std::vector<int>& sources,\n                     bool binary, Push push,\
    \ Pop pop, Empty empty) {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(),\
    \ -1);\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s},\
    \ 0); }\n    while (!empty()) {\n        auto [d,v] = pop();\n        if (d !=\
    \ *r.dist[v]) continue;\n        for (auto [w,c] : g[v]) {\n            auto&\
    \ best = r.dist.at(w);\n            if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"\
    edge cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() -\
    \ d) continue;\n            if (!best || d+c < *best) {\n                best\
    \ = d+c; r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n\
    \    }\n    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
    \ dijkstra(const WeightedDigraph& g, const std::vector<int>& sources) {\n    using\
    \ namespace shortest_path_detail;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    return search(g, sources, false, [&](Item x, auto){q.push(x);},\n  \
    \                [&]{auto x = q.top(); q.pop(); return x;}, [&]{return q.empty();});\n\
    }\ninline ShortestPaths dijkstra(const WeightedDigraph& g, int source) {\n   \
    \ return dijkstra(g, std::vector<int>{source});\n}\ninline ShortestPaths zero_one_bfs(const\
    \ WeightedDigraph& g, const std::vector<int>& sources) {\n    using namespace\
    \ shortest_path_detail;\n    std::deque<Item> q;\n    return search(g, sources,\
    \ true, [&](Item x, auto c){if (c) q.push_back(x); else q.push_front(x);},\n \
    \                 [&]{auto x = q.front(); q.pop_front(); return x;}, [&]{return\
    \ q.empty();});\n}\ninline ShortestPaths zero_one_bfs(const WeightedDigraph& g,\
    \ int source) {\n    return zero_one_bfs(g, std::vector<int>{source});\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/logic/TwoSat.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/logic/TwoSat.hpp.html\n\
    #line 8 \"daily/logic/TwoSat.hpp\"\n\nnamespace eez::daily {\n// Literal 2*i is\
    \ !x[i], 2*i+1 is x[i]. Negation toggles the low bit.\nclass TwoSat {\n    std::vector<std::vector<int>>\
    \ g_;\n    void check(int a) const {\n        if (a < 0 || static_cast<std::size_t>(a)\
    \ >= g_.size()) throw std::out_of_range(\"literal\");\n    }\npublic:\n    explicit\
    \ TwoSat(int n) {\n        if (n < 0 || n > std::numeric_limits<int>::max()/2)\
    \ throw std::invalid_argument(\"variables\");\n        g_.resize(2*n);\n    }\n\
    \    static int literal(int i, bool positive = true) {\n        if (i < 0 || i\
    \ > std::numeric_limits<int>::max()/2) throw std::out_of_range(\"variable\");\n\
    \        return 2*i + positive;\n    }\n    void either(int a, int b) {\n    \
    \    check(a); check(b);\n        g_[a^1].push_back(b); g_[b^1].push_back(a);\n\
    \    }\n    void force(int a) { either(a,a); }\n    void implies(int a, int b)\
    \ { either(a^1,b); }\n    void exclusive_or(int a, int b) { either(a,b); either(a^1,b^1);\
    \ }\n    std::optional<std::vector<bool>> solve() const {\n        auto ids =\
    \ scc_ids(g_);\n        std::vector<bool> result(g_.size()/2);\n        for (int\
    \ i = 0; i < static_cast<int>(result.size()); ++i) {\n            if (ids.id[2*i]\
    \ == ids.id[2*i+1]) return std::nullopt;\n            result[i] = ids.id[2*i]\
    \ < ids.id[2*i+1];\n        }\n        return result;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 6 \"tests/daily_directed_core.cpp\"\n#include <cassert>\n\
    #line 8 \"tests/daily_directed_core.cpp\"\n#include <numeric>\n#include <random>\n\
    #include <set>\n\nusing namespace eez::daily;\nusing Rows = std::vector<std::vector<int>>;\n\
    std::mt19937 rng(168072968);\n\nvoid directed() {\n    for (int tc=0;tc<1700;++tc)\
    \ {\n        int n=rng()%8;\n        Rows g(n), reach(n,std::vector<int>(n));\n\
    \        for (int i=0;i<n;++i) {\n            reach[i][i]=1;\n            for\
    \ (int j=0;j<n;++j) if (rng()%6==0) {\n                g[i].push_back(j); if (rng()%3==0)\
    \ g[i].push_back(j);\n                reach[i][j]=1;\n            }\n        }\n\
    \        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n    \
    \        reach[i][j]|=reach[i][k]&reach[k][j];\n        auto r=strongly_connected_components(g);\
    \ auto ids=scc_ids(g);\n        assert(ids.id==r.id && ids.count==int(r.groups.size()));\n\
    \        std::set<std::pair<int,int>> edges;\n        for (int i=0;i<n;++i) {\n\
    \            for (int j=0;j<n;++j) assert((r.id[i]==r.id[j])==(reach[i][j]&&reach[j][i]));\n\
    \            for (int j:g[i]) if (r.id[i]!=r.id[j]) {\n                assert(r.id[i]<r.id[j]);\
    \ edges.emplace(r.id[i],r.id[j]);\n            }\n        }\n        std::vector<int>\
    \ seen(n);\n        for(int c=0;c<ids.count;++c) {\n            for (int v:r.groups[c])\
    \ { assert(r.id[v]==c); ++seen[v]; }\n            for (int d:r.dag[c]) assert(edges.erase({c,d})==1);\n\
    \        }\n        assert(std::all_of(seen.begin(),seen.end(),[](int x){return\
    \ x==1;})&&edges.empty());\n        std::vector<int> p(n),first; std::iota(p.begin(),p.end(),0);\
    \ int count=0;\n        auto legal=[&](const std::vector<int>& seq) {\n      \
    \      std::vector<int> available(n);\n            for (int v:seq) {\n       \
    \         if (available[v]) return false;\n                for(int i=0;i<n;++i)\
    \ if (!available[i] && std::find(g[i].begin(),g[i].end(),v)!=g[i].end()) return\
    \ false;\n                available[v]=1;\n            }\n            return true;\n\
    \        };\n        // Enumerate permutations by independently checking the positions\
    \ of each edge.\n        do {\n            std::vector<int> pos(n);\n        \
    \    for(int i=0;i<n;++i) pos[p[i]]=i;\n            bool ok=true;\n          \
    \  for(int i=0;i<n && ok;++i) for(int j:g[i]) if(pos[i]>=pos[j]) {ok=false;break;}\n\
    \            if(ok) {if(++count==1) first=p; else break;}\n        } while(std::next_permutation(p.begin(),p.end()));\n\
    \        for (bool lex:{false,true}) {\n            auto t=topological_sort(g,lex);\n\
    \            assert(t.acyclic()==(count>0) && t.unique==(count==1) && legal(t.order));\n\
    \            if (count) assert(int(t.order.size())==n && (!lex || t.order==first));\n\
    \            else {\n                assert(int(t.order.size())<n);\n        \
    \        std::set<int> vs(t.cycle.begin(),t.cycle.end()); assert(vs.size()==t.cycle.size());\n\
    \                for(std::size_t i=0;i<t.cycle.size();++i) {\n               \
    \     auto& row=g[t.cycle[i]]; int w=t.cycle[(i+1)%t.cycle.size()];\n        \
    \            assert(std::find(row.begin(),row.end(),w)!=row.end());\n        \
    \        }\n            }\n        }\n    }\n}\n\nvoid functional() {\n    assert(FunctionalGraph(std::vector<int>{}).cycle_count()==0);\n\
    \    for(int n=1;n<=5;++n) {\n        int total=1;for(int i=0;i<n;++i) total*=n;\n\
    \        for(int mask=0;mask<total;++mask) {\n            int code=mask; std::vector<int>\
    \ nx(n);\n            for(int& x:nx) { x=code%n; code/=n; }\n            FunctionalGraph\
    \ f(nx); std::vector<int> cyclic(n);\n            for(int id=0;id<f.cycle_count();++id)\
    \ {\n                auto c=f.cycle(id); assert(!c.empty());\n               \
    \ for(std::size_t i=0;i<c.size();++i) {\n                    assert(nx[c[i]]==c[(i+1)%c.size()]\
    \ && f.cycle_id(c[i])==id);\n                    assert(!cyclic[c[i]]++);\n  \
    \              }\n            }\n            for(int v=0;v<n;++v) {\n        \
    \        std::vector<int> pos(n,-1), walk;\n                int w=v;while(pos[w]<0)\
    \ {pos[w]=int(walk.size());walk.push_back(w);w=nx[w];}\n                int tail=pos[w],\
    \ period=int(walk.size())-tail;\n                assert(f.depth(v)==tail && f.entry(v)==w\
    \ && cyclic[v]==(tail==0));\n                assert(f.cycle_id(w)==f.cycle_id(v)\
    \ && int(f.cycle(f.cycle_id(v)).size())==period);\n                for(int u=0;u<n;++u)\
    \ assert(f.distance(v,u)==pos[u]);\n                auto jump=[&](std::uint64_t\
    \ k){return k<walk.size()?walk[k]:walk[tail+(k-tail)%period];};\n            \
    \    for(std::uint64_t k:std::vector<std::uint64_t>{0,1,2,3,5,9,17,rng(),UINT64_MAX})\n\
    \                    assert(f.jump(v,k)==jump(k));\n            }\n        }\n\
    \    }\n}\n\nvoid sat() {\n    for (int tc=0;tc<2500;++tc) {\n        int n=1+rng()%7;\
    \ TwoSat t(n); std::vector<std::pair<int,int>> cs;\n        auto ok=[&](int mask){\n\
    \            auto value=[&](int a){return ((mask>>(a/2))&1)==(a&1);};\n      \
    \      for(auto [a,b]:cs) if (!value(a)&&!value(b)) return false;\n          \
    \  return true;\n        };\n        for(int step=0;step<12;++step) {\n      \
    \      int a=rng()%(2*n),b=rng()%(2*n);\n            switch(rng()%4) {\n     \
    \       case 0: t.either(a,b);cs.emplace_back(a,b);break;\n            case 1:\
    \ t.implies(a,b);cs.emplace_back(a^1,b);break;\n            case 2: t.exclusive_or(a,b);cs.emplace_back(a,b);cs.emplace_back(a^1,b^1);break;\n\
    \            default:t.force(a);cs.emplace_back(a,a);\n            }\n       \
    \     bool possible=false;for(int mask=0;mask<(1<<n);++mask) possible |= ok(mask);\n\
    \            auto m=t.solve();assert(bool(m)==possible);\n            if(m) {int\
    \ mask=0;for(int i=0;i<n;++i) if((*m)[i]) mask|=1<<i; assert(ok(mask));}\n   \
    \     }\n    }\n    assert(TwoSat(0).solve().value().empty());\n}\n\nvoid paths()\
    \ {\n    using I=std::int64_t; constexpr I INF=999999999999LL, M=INT64_MAX;\n\
    \    for(int tc=0;tc<2000;++tc) {\n        int n=1+rng()%14;bool binary=tc%2;\n\
    \        WeightedDigraph g(n);std::vector<std::vector<I>> d(n,std::vector<I>(n,INF));\n\
    \        for(int i=0;i<n;++i) d[i][i]=0;\n        for(int j=int(rng()%(n*n+1));j--;)\
    \ {\n            int a=rng()%n,b=rng()%n;I w=rng()%(binary?2:36);\n          \
    \  g[a].push_back({b,w}); d[a][b]=std::min(d[a][b],w);\n        }\n        for(int\
    \ k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        std::vector<int> sources(rng()%(n+2));\n        for(int& s:sources) s=rng()%n;\n\
    \        Rows unweighted(n); std::vector<std::vector<I>> hops(n,std::vector<I>(n,INF));\n\
    \        for (int i=0;i<n;++i) {\n            for (auto e:g[i]) { unweighted[i].push_back(e.to);\
    \ hops[i][e.to]=1; }\n            hops[i][i]=0;\n        }\n        for(int k=0;k<n;++k)\
    \ for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n            hops[i][j]=std::min(hops[i][j],hops[i][k]+hops[k][j]);\n\
    \        auto b=bfs(unweighted,sources);\n        for(int v=0;v<n;++v) {\n   \
    \         I h=INF; for(int s:sources) h=std::min(h,hops[s][v]);\n            assert(b.dist[v].value_or(INF)==h);\n\
    \            auto p=b.path(v);\n            if(h==INF) assert(p.empty());\n  \
    \          else {\n                assert(I(p.size())==h+1 && p.back()==v && std::find(sources.begin(),sources.end(),p.front())!=sources.end());\n\
    \                for(std::size_t j=1;j<p.size();++j) {\n                    auto&\
    \ row=unweighted[p[j-1]];\n                    assert(std::find(row.begin(),row.end(),p[j])!=row.end());\n\
    \                }\n            }\n        }\n        auto r=binary?zero_one_bfs(g,sources):dijkstra(g,sources);\n\
    \        for(int v=0;v<n;++v) {\n            I best=INF;for(int s:sources) best=std::min(best,d[s][v]);\n\
    \            assert(r.dist[v].value_or(INF)==best);\n            auto p=r.path(v);if(best==INF){assert(p.empty());continue;}\n\
    \            assert(!p.empty() && int(p.size())<=n && p.back()==v);\n        \
    \    assert(std::find(sources.begin(),sources.end(),p.front())!=sources.end());\n\
    \            for(std::size_t i=1;i<p.size();++i) {\n                bool edge=false;for(auto\
    \ [w,c]:g[p[i-1]]) edge |= w==p[i] && *r.dist[w]==*r.dist[p[i-1]]+c;\n       \
    \         assert(edge);\n            }\n        }\n    }\n    WeightedDigraph\
    \ g(5);g[0]={{1,M},{3,1}};g[1]={{2,1},{4,0}};g[3]={{2,2}};\n    auto r=dijkstra(g,0);assert(r.dist[1]==M&&r.dist[4]==M&&r.dist[2]==3);\n\
    \    g[3].clear();assert(!dijkstra(g,0).dist[2]);\n}\n\nint main() {\n    directed();functional();sat();paths();\n\
    \    // A recursive DFS over this chain would typically exhaust its stack.\n \
    \   int n=200000; Rows g(n);std::vector<int> f(n,n-1);\n    for(int i=0;i<n-1;++i)\
    \ {g[i].push_back(i+1);f[i]=i+1;}\n    assert(scc_ids(g).count==n && topological_sort(g).unique);\n\
    \    FunctionalGraph fg(f); assert(fg.distance(0,n-1)==n-1 && fg.jump(0,UINT64_MAX)==n-1);\n\
    }\n"
  code: "#include \"../daily/graph/StronglyConnectedComponents.hpp\"\n#include \"\
    ../daily/graph/FunctionalGraph.hpp\"\n#include \"../daily/graph/TopologicalSort.hpp\"\
    \n#include \"../daily/graph/ShortestPath.hpp\"\n#include \"../daily/logic/TwoSat.hpp\"\
    \n#include <cassert>\n#include <functional>\n#include <numeric>\n#include <random>\n\
    #include <set>\n\nusing namespace eez::daily;\nusing Rows = std::vector<std::vector<int>>;\n\
    std::mt19937 rng(168072968);\n\nvoid directed() {\n    for (int tc=0;tc<1700;++tc)\
    \ {\n        int n=rng()%8;\n        Rows g(n), reach(n,std::vector<int>(n));\n\
    \        for (int i=0;i<n;++i) {\n            reach[i][i]=1;\n            for\
    \ (int j=0;j<n;++j) if (rng()%6==0) {\n                g[i].push_back(j); if (rng()%3==0)\
    \ g[i].push_back(j);\n                reach[i][j]=1;\n            }\n        }\n\
    \        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n    \
    \        reach[i][j]|=reach[i][k]&reach[k][j];\n        auto r=strongly_connected_components(g);\
    \ auto ids=scc_ids(g);\n        assert(ids.id==r.id && ids.count==int(r.groups.size()));\n\
    \        std::set<std::pair<int,int>> edges;\n        for (int i=0;i<n;++i) {\n\
    \            for (int j=0;j<n;++j) assert((r.id[i]==r.id[j])==(reach[i][j]&&reach[j][i]));\n\
    \            for (int j:g[i]) if (r.id[i]!=r.id[j]) {\n                assert(r.id[i]<r.id[j]);\
    \ edges.emplace(r.id[i],r.id[j]);\n            }\n        }\n        std::vector<int>\
    \ seen(n);\n        for(int c=0;c<ids.count;++c) {\n            for (int v:r.groups[c])\
    \ { assert(r.id[v]==c); ++seen[v]; }\n            for (int d:r.dag[c]) assert(edges.erase({c,d})==1);\n\
    \        }\n        assert(std::all_of(seen.begin(),seen.end(),[](int x){return\
    \ x==1;})&&edges.empty());\n        std::vector<int> p(n),first; std::iota(p.begin(),p.end(),0);\
    \ int count=0;\n        auto legal=[&](const std::vector<int>& seq) {\n      \
    \      std::vector<int> available(n);\n            for (int v:seq) {\n       \
    \         if (available[v]) return false;\n                for(int i=0;i<n;++i)\
    \ if (!available[i] && std::find(g[i].begin(),g[i].end(),v)!=g[i].end()) return\
    \ false;\n                available[v]=1;\n            }\n            return true;\n\
    \        };\n        // Enumerate permutations by independently checking the positions\
    \ of each edge.\n        do {\n            std::vector<int> pos(n);\n        \
    \    for(int i=0;i<n;++i) pos[p[i]]=i;\n            bool ok=true;\n          \
    \  for(int i=0;i<n && ok;++i) for(int j:g[i]) if(pos[i]>=pos[j]) {ok=false;break;}\n\
    \            if(ok) {if(++count==1) first=p; else break;}\n        } while(std::next_permutation(p.begin(),p.end()));\n\
    \        for (bool lex:{false,true}) {\n            auto t=topological_sort(g,lex);\n\
    \            assert(t.acyclic()==(count>0) && t.unique==(count==1) && legal(t.order));\n\
    \            if (count) assert(int(t.order.size())==n && (!lex || t.order==first));\n\
    \            else {\n                assert(int(t.order.size())<n);\n        \
    \        std::set<int> vs(t.cycle.begin(),t.cycle.end()); assert(vs.size()==t.cycle.size());\n\
    \                for(std::size_t i=0;i<t.cycle.size();++i) {\n               \
    \     auto& row=g[t.cycle[i]]; int w=t.cycle[(i+1)%t.cycle.size()];\n        \
    \            assert(std::find(row.begin(),row.end(),w)!=row.end());\n        \
    \        }\n            }\n        }\n    }\n}\n\nvoid functional() {\n    assert(FunctionalGraph(std::vector<int>{}).cycle_count()==0);\n\
    \    for(int n=1;n<=5;++n) {\n        int total=1;for(int i=0;i<n;++i) total*=n;\n\
    \        for(int mask=0;mask<total;++mask) {\n            int code=mask; std::vector<int>\
    \ nx(n);\n            for(int& x:nx) { x=code%n; code/=n; }\n            FunctionalGraph\
    \ f(nx); std::vector<int> cyclic(n);\n            for(int id=0;id<f.cycle_count();++id)\
    \ {\n                auto c=f.cycle(id); assert(!c.empty());\n               \
    \ for(std::size_t i=0;i<c.size();++i) {\n                    assert(nx[c[i]]==c[(i+1)%c.size()]\
    \ && f.cycle_id(c[i])==id);\n                    assert(!cyclic[c[i]]++);\n  \
    \              }\n            }\n            for(int v=0;v<n;++v) {\n        \
    \        std::vector<int> pos(n,-1), walk;\n                int w=v;while(pos[w]<0)\
    \ {pos[w]=int(walk.size());walk.push_back(w);w=nx[w];}\n                int tail=pos[w],\
    \ period=int(walk.size())-tail;\n                assert(f.depth(v)==tail && f.entry(v)==w\
    \ && cyclic[v]==(tail==0));\n                assert(f.cycle_id(w)==f.cycle_id(v)\
    \ && int(f.cycle(f.cycle_id(v)).size())==period);\n                for(int u=0;u<n;++u)\
    \ assert(f.distance(v,u)==pos[u]);\n                auto jump=[&](std::uint64_t\
    \ k){return k<walk.size()?walk[k]:walk[tail+(k-tail)%period];};\n            \
    \    for(std::uint64_t k:std::vector<std::uint64_t>{0,1,2,3,5,9,17,rng(),UINT64_MAX})\n\
    \                    assert(f.jump(v,k)==jump(k));\n            }\n        }\n\
    \    }\n}\n\nvoid sat() {\n    for (int tc=0;tc<2500;++tc) {\n        int n=1+rng()%7;\
    \ TwoSat t(n); std::vector<std::pair<int,int>> cs;\n        auto ok=[&](int mask){\n\
    \            auto value=[&](int a){return ((mask>>(a/2))&1)==(a&1);};\n      \
    \      for(auto [a,b]:cs) if (!value(a)&&!value(b)) return false;\n          \
    \  return true;\n        };\n        for(int step=0;step<12;++step) {\n      \
    \      int a=rng()%(2*n),b=rng()%(2*n);\n            switch(rng()%4) {\n     \
    \       case 0: t.either(a,b);cs.emplace_back(a,b);break;\n            case 1:\
    \ t.implies(a,b);cs.emplace_back(a^1,b);break;\n            case 2: t.exclusive_or(a,b);cs.emplace_back(a,b);cs.emplace_back(a^1,b^1);break;\n\
    \            default:t.force(a);cs.emplace_back(a,a);\n            }\n       \
    \     bool possible=false;for(int mask=0;mask<(1<<n);++mask) possible |= ok(mask);\n\
    \            auto m=t.solve();assert(bool(m)==possible);\n            if(m) {int\
    \ mask=0;for(int i=0;i<n;++i) if((*m)[i]) mask|=1<<i; assert(ok(mask));}\n   \
    \     }\n    }\n    assert(TwoSat(0).solve().value().empty());\n}\n\nvoid paths()\
    \ {\n    using I=std::int64_t; constexpr I INF=999999999999LL, M=INT64_MAX;\n\
    \    for(int tc=0;tc<2000;++tc) {\n        int n=1+rng()%14;bool binary=tc%2;\n\
    \        WeightedDigraph g(n);std::vector<std::vector<I>> d(n,std::vector<I>(n,INF));\n\
    \        for(int i=0;i<n;++i) d[i][i]=0;\n        for(int j=int(rng()%(n*n+1));j--;)\
    \ {\n            int a=rng()%n,b=rng()%n;I w=rng()%(binary?2:36);\n          \
    \  g[a].push_back({b,w}); d[a][b]=std::min(d[a][b],w);\n        }\n        for(int\
    \ k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        std::vector<int> sources(rng()%(n+2));\n        for(int& s:sources) s=rng()%n;\n\
    \        Rows unweighted(n); std::vector<std::vector<I>> hops(n,std::vector<I>(n,INF));\n\
    \        for (int i=0;i<n;++i) {\n            for (auto e:g[i]) { unweighted[i].push_back(e.to);\
    \ hops[i][e.to]=1; }\n            hops[i][i]=0;\n        }\n        for(int k=0;k<n;++k)\
    \ for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n            hops[i][j]=std::min(hops[i][j],hops[i][k]+hops[k][j]);\n\
    \        auto b=bfs(unweighted,sources);\n        for(int v=0;v<n;++v) {\n   \
    \         I h=INF; for(int s:sources) h=std::min(h,hops[s][v]);\n            assert(b.dist[v].value_or(INF)==h);\n\
    \            auto p=b.path(v);\n            if(h==INF) assert(p.empty());\n  \
    \          else {\n                assert(I(p.size())==h+1 && p.back()==v && std::find(sources.begin(),sources.end(),p.front())!=sources.end());\n\
    \                for(std::size_t j=1;j<p.size();++j) {\n                    auto&\
    \ row=unweighted[p[j-1]];\n                    assert(std::find(row.begin(),row.end(),p[j])!=row.end());\n\
    \                }\n            }\n        }\n        auto r=binary?zero_one_bfs(g,sources):dijkstra(g,sources);\n\
    \        for(int v=0;v<n;++v) {\n            I best=INF;for(int s:sources) best=std::min(best,d[s][v]);\n\
    \            assert(r.dist[v].value_or(INF)==best);\n            auto p=r.path(v);if(best==INF){assert(p.empty());continue;}\n\
    \            assert(!p.empty() && int(p.size())<=n && p.back()==v);\n        \
    \    assert(std::find(sources.begin(),sources.end(),p.front())!=sources.end());\n\
    \            for(std::size_t i=1;i<p.size();++i) {\n                bool edge=false;for(auto\
    \ [w,c]:g[p[i-1]]) edge |= w==p[i] && *r.dist[w]==*r.dist[p[i-1]]+c;\n       \
    \         assert(edge);\n            }\n        }\n    }\n    WeightedDigraph\
    \ g(5);g[0]={{1,M},{3,1}};g[1]={{2,1},{4,0}};g[3]={{2,2}};\n    auto r=dijkstra(g,0);assert(r.dist[1]==M&&r.dist[4]==M&&r.dist[2]==3);\n\
    \    g[3].clear();assert(!dijkstra(g,0).dist[2]);\n}\n\nint main() {\n    directed();functional();sat();paths();\n\
    \    // A recursive DFS over this chain would typically exhaust its stack.\n \
    \   int n=200000; Rows g(n);std::vector<int> f(n,n-1);\n    for(int i=0;i<n-1;++i)\
    \ {g[i].push_back(i+1);f[i]=i+1;}\n    assert(scc_ids(g).count==n && topological_sort(g).unique);\n\
    \    FunctionalGraph fg(f); assert(fg.distance(0,n-1)==n-1 && fg.jump(0,UINT64_MAX)==n-1);\n\
    }\n"
  dependsOn:
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/graph/FunctionalGraph.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/graph/ShortestPath.hpp
  - daily/logic/TwoSat.hpp
  isVerificationFile: false
  path: tests/daily_directed_core.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_directed_core.cpp
layout: document
redirect_from:
- /library/tests/daily_directed_core.cpp
- /library/tests/daily_directed_core.cpp.html
title: tests/daily_directed_core.cpp
---
