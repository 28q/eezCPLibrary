---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  - icon: ':warning:'
    path: daily/graph/CactusConvexFlow.hpp
    title: "\u30AB\u30AF\u30BF\u30B9\u4E0A\u306E\u51F8\u8CBB\u7528\u30D5\u30ED\u30FC"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/cactus_convex_flow.cpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdlib>\n#include <iostream>\n#include <limits>\n#include\
    \ <optional>\n#include <random>\n#include <vector>\n#line 2 \"daily/graph/CactusConvexFlow.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/CactusConvexFlow.hpp.html\n\
    // Exact bounded convex-cost balances on a cactus multigraph.\n\n#line 6 \"daily/graph/CactusConvexFlow.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/graph/CactusConvexFlow.hpp\"\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <variant>\n#line 2 \"daily/graph/BlockCutForest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html\n\
    #line 4 \"daily/graph/BlockCutForest.hpp\"\n#include <cstddef>\n#line 10 \"daily/graph/BlockCutForest.hpp\"\
    \n\nnamespace eez::daily {\n\nclass BlockCutForest {\n    std::vector<std::vector<int>>\
    \ blocks_, cuts_;\n    std::vector<std::size_t> edge_block_;\n    std::vector<int>\
    \ tin_, tout_, component_;\n    int components_ = 0;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || static_cast<std::size_t>(v) >= tin_.size())\n\
    \            throw std::out_of_range(\"block-cut forest vertex outside graph\"\
    );\n    }\n\n    int part(int v, int x) const {\n        const auto& children\
    \ = cuts_[x];\n        auto it = std::upper_bound(children.begin(), children.end(),\
    \ tin_[v],\n                                   [&](int time, int child) { return\
    \ time < tin_[child]; });\n        if (it != children.begin() && tin_[v] < tout_[*--it])\
    \ return *it;\n        return -1;\n    }\n\n    int local_parts(int x) const {\n\
    \        return static_cast<int>(cuts_[x].size()) + (component_[x] != x);\n  \
    \  }\n\npublic:\n    BlockCutForest(int n, std::span<const std::pair<int, int>>\
    \ edges) {\n        if (n < 0) throw std::invalid_argument(\"negative block-cut\
    \ forest size\");\n        if (edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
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
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 14 \"daily/graph/CactusConvexFlow.hpp\"\
    \n\nnamespace eez::daily {\n\nusing CactusFlowWide = __int128_t;\nstruct CactusFlowHinge\
    \ { std::int64_t at, jump; };\nstruct CactusFlowEdge {\n    int u, v;\n    std::int64_t\
    \ lower, upper, left_slope;\n    std::span<const CactusFlowHinge> hinges;\n};\n\
    struct CactusFlowSolution {\n    CactusFlowWide cost;\n    std::vector<std::int64_t>\
    \ flow;\n};\nstruct CactusFlowFailure {\n    enum Kind { component_balance, bridge_bound,\
    \ cycle_bounds } kind;\n    // A root vertex, bridge edge, or lower-bound edge\
    \ of a cycle, respectively.\n    int first;\n    // Upper-bound edge of a cycle,\
    \ or -1 for the other two kinds.\n    int second;\n    // Component supply, required\
    \ bridge flow, or lower-minus-upper cycle gap.\n    CactusFlowWide discrepancy;\n\
    };\nusing CactusFlowResult = std::variant<CactusFlowSolution, CactusFlowFailure>;\n\
    \ninline CactusFlowResult cactus_convex_flow(std::span<const std::int64_t> supply,\n\
    \                                          std::span<const CactusFlowEdge> edges)\
    \ {\n    using W = CactusFlowWide;\n    using Failure = CactusFlowFailure;\n \
    \   const auto limit = std::size_t(std::numeric_limits<int>::max());\n    if (supply.size()\
    \ > limit || edges.size() > limit)\n        throw std::length_error(\"cactus flow\
    \ graph too large\");\n    const int n = int(supply.size()), m = int(edges.size());\n\
    \    const auto bad = [] { throw std::invalid_argument(\"graph is not a cactus\"\
    ); };\n    constexpr W slope_limit = W(1) << 30;\n    std::vector<std::pair<int,\
    \ int>> ends;\n    std::vector<W> right_slope;\n    ends.reserve(m);\n    right_slope.reserve(m);\n\
    \    for (const auto& e : edges) {\n        if (e.lower > e.upper || e.left_slope\
    \ < -slope_limit || e.left_slope > slope_limit)\n            throw std::invalid_argument(\"\
    invalid edge bounds or slope\");\n        W slope = e.left_slope;\n        std::int64_t\
    \ prev = std::numeric_limits<std::int64_t>::min();\n        for (const auto h\
    \ : e.hinges) {\n            if (h.at < prev || h.jump < 0 || (slope += h.jump)\
    \ > slope_limit)\n                throw std::invalid_argument(\"invalid convex\
    \ hinges or slope\");\n            prev = h.at;\n        }\n        right_slope.push_back(slope);\n\
    \        ends.emplace_back(e.u, e.v);\n    }\n    const BlockCutForest cut(n,\
    \ ends);\n    std::vector<std::vector<int>> block_edges(cut.blocks().size());\n\
    \    for (int i = 0; i < m; ++i) block_edges[cut.edge_blocks()[i]].push_back(i);\n\
    \    std::vector<std::pair<int, int>> local(n);\n    struct Arc { int id, sign;\
    \ }; // sign compared with the input orientation.\n    std::vector<Arc> arcs;\n\
    \    std::vector<std::size_t> cycle_end;\n    std::vector<bool> removed(m), in_cycle(m);\n\
    \    for (std::size_t b = 0; b < block_edges.size(); ++b) {\n        const auto&\
    \ ids = block_edges[b];\n        if (ids.size() <= 1) continue;\n        const\
    \ auto& vs = cut.blocks()[b];\n        if (ids.size() != vs.size()) bad();\n \
    \       for (int v : vs) local[v] = {-1,-1};\n        const auto add_edge = [&](int\
    \ v, int i) {\n            auto& [a, z] = local[v];\n            if (a == -1)\
    \ a = i;\n            else if (z == -1) z = i;\n            else bad();\n    \
    \    };\n        for (const int i : ids) {\n            add_edge(edges[i].u, i);\n\
    \            add_edge(edges[i].v, i);\n        }\n        int v = vs.front(),\
    \ prev = -1;\n        const auto start = arcs.size();\n        do {\n        \
    \    if (arcs.size() - start == ids.size() || local[v].second < 0) bad();\n  \
    \          const auto [a,z] = local[v];\n            const int i = a != prev ?\
    \ a : z;\n            const auto [u,w] = ends[i];\n            const int sign\
    \ = v == u ? 1 : -1;\n            arcs.push_back({i,sign});\n            in_cycle[i]\
    \ = true;\n            v = sign == 1 ? w : u;\n            prev = i;\n       \
    \ } while (v != vs.front());\n        if (arcs.size() - start != ids.size()) bad();\n\
    \        removed[prev] = true;\n        cycle_end.push_back(arcs.size());\n  \
    \  }\n\n    std::vector<std::vector<int>> tree(n);\n    for (int i = 0; i < m;\
    \ ++i) if (!removed[i]) {\n        const auto [u,v] = ends[i];\n        tree[u].push_back(i);\n\
    \        tree[v].push_back(i);\n    }\n    std::vector<int> parent(n,-2), parent_edge(n,-1),\
    \ order;\n    std::vector<W> sum(supply.begin(), supply.end()), base(m);\n   \
    \ order.reserve(n);\n    for (int root = 0; root < n; ++root) {\n        if (parent[root]\
    \ != -2) continue;\n        const auto begin = order.size();\n        parent[root]\
    \ = -1;\n        order.push_back(root);\n        for (auto j = begin; j < order.size();\
    \ ++j) {\n            const int u = order[j];\n            for (int i : tree[u])\
    \ if (i != parent_edge[u]) {\n                const auto [a,b] = ends[i];\n  \
    \              const int v = u == a ? b : a;\n                parent[v] = u;\n\
    \                parent_edge[v] = i;\n                order.push_back(v);\n  \
    \          }\n        }\n        for (auto j = order.size(); j > begin+1;) {\n\
    \            const int v = order[--j], i = parent_edge[v];\n            base[i]\
    \ = ends[i].first == v ? sum[v] : -sum[v];\n            sum[parent[v]] += sum[v];\n\
    \        }\n        if (sum[root]) return Failure{Failure::component_balance,root,-1,sum[root]};\n\
    \    }\n\n    CactusFlowSolution result{0, std::vector<std::int64_t>(m)};\n  \
    \  for (int i = 0; i < m; ++i) if (!in_cycle[i]) {\n        if (base[i] < edges[i].lower\
    \ || base[i] > edges[i].upper)\n            return Failure{Failure::bridge_bound,i,-1,base[i]};\n\
    \        result.flow[i] = std::int64_t(base[i]);\n    }\n    std::vector<std::pair<W,\
    \ W>> events;\n    std::size_t begin = 0;\n    for (auto end : cycle_end) {\n\
    \        W lo = 0, hi = 0;\n        int low_edge = -1, high_edge = -1;\n     \
    \   for (auto j = begin; j < end; ++j) {\n            const auto [i,s] = arcs[j];\n\
    \            const auto& e = edges[i];\n            const W l = (s > 0 ? W(e.lower)\
    \ : -W(e.upper)) - s*base[i];\n            const W r = (s > 0 ? W(e.upper) : -W(e.lower))\
    \ - s*base[i];\n            if (low_edge < 0 || l > lo) { lo = l; low_edge = i;\
    \ }\n            if (high_edge < 0 || r < hi) { hi = r; high_edge = i; }\n   \
    \     }\n        if (lo > hi) return Failure{Failure::cycle_bounds,low_edge,high_edge,lo-hi};\n\
    \n        W chosen = lo, slope = 0;\n        if (lo < hi) {\n            events.clear();\n\
    \            for (auto j = begin; j < end; ++j) {\n                const auto\
    \ [i,s] = arcs[j];\n                slope += s > 0 ? W(edges[i].left_slope) :\
    \ -right_slope[i];\n                for (const auto h : edges[i].hinges) {\n \
    \                   const W t = s*(W(h.at)-base[i]);\n                    if (t\
    \ <= lo) slope += h.jump;\n                    else if (t <= hi && h.jump) events.emplace_back(t,h.jump);\n\
    \                }\n            }\n            if (slope < 0) {\n            \
    \    chosen = hi;\n                std::sort(events.begin(), events.end());\n\
    \                for (const auto& [t,d] : events) {\n                    slope\
    \ += d;\n                    if (slope >= 0) { chosen = t; break; }\n        \
    \        }\n            }\n        }\n        for (auto j = begin; j < end; ++j)\
    \ {\n            const auto [i,s] = arcs[j];\n            result.flow[i] = std::int64_t(base[i]\
    \ + s*chosen);\n        }\n        begin = end;\n    }\n    const auto positive\
    \ = [](W x) { return x > 0 ? x : 0; };\n    for (int i = 0; i < m; ++i) {\n  \
    \      const auto& e = edges[i];\n        const W f = result.flow[i];\n      \
    \  result.cost += W(e.left_slope)*f;\n        for (const auto h : e.hinges)\n\
    \            result.cost += W(h.jump)*(positive(f-h.at)-positive(-W(h.at)));\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 10 \"tests/cactus_convex_flow.cpp\"\
    \n\nusing namespace eez::daily;\nusing S = std::int64_t;\nusing W = CactusFlowWide;\n\
    \nW cost(const CactusFlowEdge& e, S f) {\n    const auto max = [](W x) {return\
    \ x > 0 ? x : 0;};\n    W ans = W(e.left_slope)*f;\n    for (auto [at,jump] :\
    \ e.hinges) ans += jump*(max(W(f)-at)-max(-W(at)));\n    return ans;\n}\n\nvoid\
    \ verify_failure(const CactusFlowFailure& f, const std::vector<S>& supply,\n \
    \                   const std::vector<CactusFlowEdge>& es) {\n    using F = CactusFlowFailure;\n\
    \    std::vector<bool> seen(supply.size());\n    const int start = f.kind == F::component_balance\
    \ ? f.first : es[f.first].u;\n    seen[start] = true;\n    bool more = true;\n\
    \    while (more) {\n        more = false;\n        for (int i = 0; i < int(es.size());\
    \ ++i) {\n            if (f.kind != F::component_balance && (i==f.first || i==f.second))\
    \ continue;\n            auto [u,v,lo,hi,s,hs] = es[i];\n            if (seen[u]\
    \ != seen[v]) { seen[u]=seen[v]=true; more=true; }\n        }\n    }\n    W sum\
    \ = 0;\n    for (std::size_t v = 0; v < supply.size(); ++v) if (seen[v]) sum +=\
    \ supply[v];\n    if (f.kind == F::component_balance) {\n        assert(sum !=\
    \ 0 && f.discrepancy == sum && f.second == -1);\n    } else if (f.kind == F::bridge_bound)\
    \ {\n        assert(!seen[es[f.first].v] && f.discrepancy == sum && f.second ==\
    \ -1);\n        assert(sum < es[f.first].lower || sum > es[f.first].upper);\n\
    \    } else {\n        assert(f.kind == F::cycle_bounds && f.first != f.second);\n\
    \        assert(!seen[es[f.first].v]);\n        const auto& a = es[f.first];\n\
    \        const auto& b = es[f.second];\n        assert(seen[b.u] != seen[b.v]);\n\
    \        const W lo = W(a.lower) + (seen[b.u] ? W(b.lower) : -W(b.upper));\n \
    \       const W hi = W(a.upper) + (seen[b.u] ? W(b.upper) : -W(b.lower));\n  \
    \      assert(sum < lo || sum > hi);\n        assert(f.discrepancy == (sum < lo\
    \ ? lo-sum : sum-hi));\n    }\n}\n\nint main() {\n    std::mt19937 rng(190733);\n\
    \    int feasible = 0, infeasible = 0, certs[3]{};\n    for (int r = 0; r < 7500;\
    \ ++r) {\n        const int n = 1 + rng()%7;\n        std::vector<std::pair<int,int>>\
    \ ee;\n        for (int v=1; v<n;) {\n            const int u=rng()%v, type=rng()%5;\n\
    \            if (!type) { ++v; continue; }\n            ee.emplace_back(u,v);\n\
    \            int last=v++;\n            if (type>=3 && v<n) { ee.emplace_back(last,v);\
    \ last=v++; }\n            if (type>=2) ee.emplace_back(last,u);\n        }\n\
    \        std::shuffle(ee.begin(),ee.end(),rng);\n        std::vector<std::vector<CactusFlowHinge>>\
    \ hh(ee.size());\n        std::vector<CactusFlowEdge> es;\n        std::vector<S>\
    \ supply(n), balance(n);\n        for (std::size_t j=0; j<ee.size(); ++j) {\n\
    \            auto [u,v]=ee[j];\n            if (rng()&1) std::swap(u,v);\n   \
    \         const S low=int(rng()%7)-3, high=low+int(rng()%4);\n            for\
    \ (int i=0, k=rng()%5;i<k;++i) hh[j].push_back({int(rng()%7)-3,int(rng()%5)});\n\
    \            std::sort(hh[j].begin(),hh[j].end(),[](auto a,auto b){return a.at<b.at;});\n\
    \            es.push_back({u,v,low,high,int(rng()%13)-7,hh[j]});\n           \
    \ const S f = low + S(rng()%(high-low+1));\n            supply[u]+=f;\n      \
    \      supply[v]-=f;\n        }\n        if (r%3) {\n            const int a=rng()%n,b=rng()%n;\n\
    \            supply[a]+=1+int(rng()%4);\n            if (r%3==1) supply[b]-=1+int(rng()%4);\n\
    \        }\n        std::optional<W> oracle;\n        const auto dfs = [&](auto&&\
    \ self, std::size_t i, W acc) -> void {\n            if (i==es.size()) {\n   \
    \             if (balance==supply && (!oracle || acc<*oracle)) oracle=acc;\n \
    \               return;\n            }\n            const auto& e=es[i];\n   \
    \         for (S f=e.lower; f<=e.upper; ++f) {\n                balance[e.u]+=f;\
    \ balance[e.v]-=f;\n                self(self,i+1,acc+cost(e,f));\n          \
    \      balance[e.u]-=f; balance[e.v]+=f;\n            }\n        };\n        dfs(dfs,0,0);\n\
    \        const auto answer=cactus_convex_flow(supply,es);\n        if (oracle)\
    \ {\n            ++feasible;\n            const auto& x=std::get<CactusFlowSolution>(answer);\n\
    \            assert(x.cost==*oracle && x.flow.size()==es.size());\n          \
    \  W total=0;\n            for (std::size_t i=0;i<es.size();++i) {\n         \
    \       const auto& e=es[i];\n                const auto f=x.flow[i];\n      \
    \          assert(e.lower<=f && f<=e.upper);\n                balance[e.u]+=f;\
    \ balance[e.v]-=f;\n                total+=cost(e,f);\n            }\n       \
    \     assert(total==x.cost && balance==supply);\n        } else {\n          \
    \  ++infeasible;\n            const auto f=std::get<CactusFlowFailure>(answer);\n\
    \            ++certs[f.kind];\n            verify_failure(f,supply,es);\n    \
    \    }\n    }\n    std::cout << feasible << \" feasible, \" << infeasible << \"\
    \ infeasible (certs \"\n              << certs[0] << ',' << certs[1] << ',' <<\
    \ certs[2] << \")\\n\";\n    for (int c : certs) assert(c>0);\n\n    constexpr\
    \ S min=std::numeric_limits<S>::min(), max=std::numeric_limits<S>::max();\n  \
    \  constexpr S lim=S(1)<<30;\n    const S zero[]={0,0};\n    const CactusFlowHinge\
    \ hh[]={{min,1},{max,1}};\n    const CactusFlowEdge wide[]={{0,1,min,max,0,hh},{1,0,min,max,lim,{}}};\n\
    \    const auto x=std::get<CactusFlowSolution>(cactus_convex_flow(zero,wide));\n\
    \    assert(x.flow[0]==min && x.flow[1]==min && x.cost==W(lim+1)*min);\n    const\
    \ CactusFlowEdge bridge[]={{0,1,min,max,0,{}}};\n    const S wide_supply[]={min,max};\n\
    \    assert(std::get<CactusFlowFailure>(cactus_convex_flow(wide_supply,bridge)).discrepancy==-1);\n\
    \    const S bad_supply[]={0,0,1,0};\n    const CactusFlowEdge bad[]={{0,1,0,1,0,{}},{0,1,0,1,0,{}},{1,0,0,1,0,{}}};\n\
    \    try { (void)cactus_convex_flow(bad_supply,bad); assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    const CactusFlowEdge bad_slope[]={{0,1,min,max,lim,hh}};\n\
    \    try { (void)cactus_convex_flow(zero,bad_slope); assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    constexpr int n=200000;\n    std::vector<S>\
    \ big_supply(n);\n    std::vector<CactusFlowEdge> chain;\n    for (int i=1;i<n;++i)\
    \ chain.push_back({i-1,i,0,1,1,{}});\n    big_supply.front()=1; big_supply.back()=-1;\n\
    \    assert(std::get<CactusFlowSolution>(cactus_convex_flow(big_supply,chain)).cost==n-1);\n\
    \    chain.push_back({0,n-1,0,1,1,{}});\n    assert(std::get<CactusFlowSolution>(cactus_convex_flow(big_supply,chain)).cost==1);\n\
    }\n"
  code: "#include <algorithm>\n#include <cassert>\n#include <cstdlib>\n#include <iostream>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <vector>\n\
    #include \"../daily/graph/CactusConvexFlow.hpp\"\n\nusing namespace eez::daily;\n\
    using S = std::int64_t;\nusing W = CactusFlowWide;\n\nW cost(const CactusFlowEdge&\
    \ e, S f) {\n    const auto max = [](W x) {return x > 0 ? x : 0;};\n    W ans\
    \ = W(e.left_slope)*f;\n    for (auto [at,jump] : e.hinges) ans += jump*(max(W(f)-at)-max(-W(at)));\n\
    \    return ans;\n}\n\nvoid verify_failure(const CactusFlowFailure& f, const std::vector<S>&\
    \ supply,\n                    const std::vector<CactusFlowEdge>& es) {\n    using\
    \ F = CactusFlowFailure;\n    std::vector<bool> seen(supply.size());\n    const\
    \ int start = f.kind == F::component_balance ? f.first : es[f.first].u;\n    seen[start]\
    \ = true;\n    bool more = true;\n    while (more) {\n        more = false;\n\
    \        for (int i = 0; i < int(es.size()); ++i) {\n            if (f.kind !=\
    \ F::component_balance && (i==f.first || i==f.second)) continue;\n           \
    \ auto [u,v,lo,hi,s,hs] = es[i];\n            if (seen[u] != seen[v]) { seen[u]=seen[v]=true;\
    \ more=true; }\n        }\n    }\n    W sum = 0;\n    for (std::size_t v = 0;\
    \ v < supply.size(); ++v) if (seen[v]) sum += supply[v];\n    if (f.kind == F::component_balance)\
    \ {\n        assert(sum != 0 && f.discrepancy == sum && f.second == -1);\n   \
    \ } else if (f.kind == F::bridge_bound) {\n        assert(!seen[es[f.first].v]\
    \ && f.discrepancy == sum && f.second == -1);\n        assert(sum < es[f.first].lower\
    \ || sum > es[f.first].upper);\n    } else {\n        assert(f.kind == F::cycle_bounds\
    \ && f.first != f.second);\n        assert(!seen[es[f.first].v]);\n        const\
    \ auto& a = es[f.first];\n        const auto& b = es[f.second];\n        assert(seen[b.u]\
    \ != seen[b.v]);\n        const W lo = W(a.lower) + (seen[b.u] ? W(b.lower) :\
    \ -W(b.upper));\n        const W hi = W(a.upper) + (seen[b.u] ? W(b.upper) : -W(b.lower));\n\
    \        assert(sum < lo || sum > hi);\n        assert(f.discrepancy == (sum <\
    \ lo ? lo-sum : sum-hi));\n    }\n}\n\nint main() {\n    std::mt19937 rng(190733);\n\
    \    int feasible = 0, infeasible = 0, certs[3]{};\n    for (int r = 0; r < 7500;\
    \ ++r) {\n        const int n = 1 + rng()%7;\n        std::vector<std::pair<int,int>>\
    \ ee;\n        for (int v=1; v<n;) {\n            const int u=rng()%v, type=rng()%5;\n\
    \            if (!type) { ++v; continue; }\n            ee.emplace_back(u,v);\n\
    \            int last=v++;\n            if (type>=3 && v<n) { ee.emplace_back(last,v);\
    \ last=v++; }\n            if (type>=2) ee.emplace_back(last,u);\n        }\n\
    \        std::shuffle(ee.begin(),ee.end(),rng);\n        std::vector<std::vector<CactusFlowHinge>>\
    \ hh(ee.size());\n        std::vector<CactusFlowEdge> es;\n        std::vector<S>\
    \ supply(n), balance(n);\n        for (std::size_t j=0; j<ee.size(); ++j) {\n\
    \            auto [u,v]=ee[j];\n            if (rng()&1) std::swap(u,v);\n   \
    \         const S low=int(rng()%7)-3, high=low+int(rng()%4);\n            for\
    \ (int i=0, k=rng()%5;i<k;++i) hh[j].push_back({int(rng()%7)-3,int(rng()%5)});\n\
    \            std::sort(hh[j].begin(),hh[j].end(),[](auto a,auto b){return a.at<b.at;});\n\
    \            es.push_back({u,v,low,high,int(rng()%13)-7,hh[j]});\n           \
    \ const S f = low + S(rng()%(high-low+1));\n            supply[u]+=f;\n      \
    \      supply[v]-=f;\n        }\n        if (r%3) {\n            const int a=rng()%n,b=rng()%n;\n\
    \            supply[a]+=1+int(rng()%4);\n            if (r%3==1) supply[b]-=1+int(rng()%4);\n\
    \        }\n        std::optional<W> oracle;\n        const auto dfs = [&](auto&&\
    \ self, std::size_t i, W acc) -> void {\n            if (i==es.size()) {\n   \
    \             if (balance==supply && (!oracle || acc<*oracle)) oracle=acc;\n \
    \               return;\n            }\n            const auto& e=es[i];\n   \
    \         for (S f=e.lower; f<=e.upper; ++f) {\n                balance[e.u]+=f;\
    \ balance[e.v]-=f;\n                self(self,i+1,acc+cost(e,f));\n          \
    \      balance[e.u]-=f; balance[e.v]+=f;\n            }\n        };\n        dfs(dfs,0,0);\n\
    \        const auto answer=cactus_convex_flow(supply,es);\n        if (oracle)\
    \ {\n            ++feasible;\n            const auto& x=std::get<CactusFlowSolution>(answer);\n\
    \            assert(x.cost==*oracle && x.flow.size()==es.size());\n          \
    \  W total=0;\n            for (std::size_t i=0;i<es.size();++i) {\n         \
    \       const auto& e=es[i];\n                const auto f=x.flow[i];\n      \
    \          assert(e.lower<=f && f<=e.upper);\n                balance[e.u]+=f;\
    \ balance[e.v]-=f;\n                total+=cost(e,f);\n            }\n       \
    \     assert(total==x.cost && balance==supply);\n        } else {\n          \
    \  ++infeasible;\n            const auto f=std::get<CactusFlowFailure>(answer);\n\
    \            ++certs[f.kind];\n            verify_failure(f,supply,es);\n    \
    \    }\n    }\n    std::cout << feasible << \" feasible, \" << infeasible << \"\
    \ infeasible (certs \"\n              << certs[0] << ',' << certs[1] << ',' <<\
    \ certs[2] << \")\\n\";\n    for (int c : certs) assert(c>0);\n\n    constexpr\
    \ S min=std::numeric_limits<S>::min(), max=std::numeric_limits<S>::max();\n  \
    \  constexpr S lim=S(1)<<30;\n    const S zero[]={0,0};\n    const CactusFlowHinge\
    \ hh[]={{min,1},{max,1}};\n    const CactusFlowEdge wide[]={{0,1,min,max,0,hh},{1,0,min,max,lim,{}}};\n\
    \    const auto x=std::get<CactusFlowSolution>(cactus_convex_flow(zero,wide));\n\
    \    assert(x.flow[0]==min && x.flow[1]==min && x.cost==W(lim+1)*min);\n    const\
    \ CactusFlowEdge bridge[]={{0,1,min,max,0,{}}};\n    const S wide_supply[]={min,max};\n\
    \    assert(std::get<CactusFlowFailure>(cactus_convex_flow(wide_supply,bridge)).discrepancy==-1);\n\
    \    const S bad_supply[]={0,0,1,0};\n    const CactusFlowEdge bad[]={{0,1,0,1,0,{}},{0,1,0,1,0,{}},{1,0,0,1,0,{}}};\n\
    \    try { (void)cactus_convex_flow(bad_supply,bad); assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    const CactusFlowEdge bad_slope[]={{0,1,min,max,lim,hh}};\n\
    \    try { (void)cactus_convex_flow(zero,bad_slope); assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    constexpr int n=200000;\n    std::vector<S>\
    \ big_supply(n);\n    std::vector<CactusFlowEdge> chain;\n    for (int i=1;i<n;++i)\
    \ chain.push_back({i-1,i,0,1,1,{}});\n    big_supply.front()=1; big_supply.back()=-1;\n\
    \    assert(std::get<CactusFlowSolution>(cactus_convex_flow(big_supply,chain)).cost==n-1);\n\
    \    chain.push_back({0,n-1,0,1,1,{}});\n    assert(std::get<CactusFlowSolution>(cactus_convex_flow(big_supply,chain)).cost==1);\n\
    }\n"
  dependsOn:
  - daily/graph/CactusConvexFlow.hpp
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: false
  path: tests/cactus_convex_flow.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/cactus_convex_flow.cpp
layout: document
redirect_from:
- /library/tests/cactus_convex_flow.cpp
- /library/tests/cactus_convex_flow.cpp.html
title: tests/cactus_convex_flow.cpp
---
