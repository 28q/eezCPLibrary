---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteEdgeColoring.hpp
    title: "\u4E8C\u90E8\u591A\u91CD\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u8FBA\u5F69\
      \u8272"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatchingAnalysis.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u306E\u5FC5\u9808\
      \u8FBA\u30FB\u4EFB\u610F\u8FBA\u30FB\u4E0D\u4F7F\u7528\u8FBA (BipartiteMatchingAnalysis)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BipartiteEdgeColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteEdgeColoring.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatchingAnalysis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatchingAnalysis.hpp.html\n\
    \n#line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it\
    \ is unmatched.\n    std::vector<int> left_edge, right_edge;\n    std::vector<int>\
    \ edge_ids, left_cover, right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    constexpr\
    \ int inf=std::numeric_limits<int>::max();\n    if(nl<0 || nr<0) throw std::invalid_argument(\"\
    negative bipartite size\");\n    if (nl==inf || edges.size()>std::size_t(inf))\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    std::vector<std::vector<int>>\
    \ adj(nl);\n    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"\
    invalid bipartite endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int>\
    \ left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n    std::vector<std::size_t>\
    \ cursor(nl);\n    // Hopcroft-Karp; find the shortest augmenting length in left-vertex\
    \ layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n \
    \       queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
    \        int limit=inf;\n        for(std::size_t i=0;i<queue.size();++i) {\n \
    \           int u=queue[i];\n            if(dist[u]>=limit) break;\n         \
    \   for(int id:adj[u]) {\n                int other=right[edges[id].second];\n\
    \                if(other==-1) limit=dist[u]+1;\n                else {\n    \
    \                int w=edges[other].first;\n                    if(dist[w]==inf)\
    \ {dist[w]=dist[u]+1;queue.push_back(w);}\n                }\n            }\n\
    \        }\n        if(limit==inf) break;\n        std::fill(cursor.begin(),cursor.end(),0);\n\
    \        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0)\
    \ {\n            stack.clear(); path.clear(); stack.push_back(start);\n      \
    \      while(!stack.empty()) {\n                int u=stack.back();\n        \
    \        if(cursor[u]==adj[u].size()) {\n                    dist[u]=inf;\n  \
    \                  stack.pop_back();\n                    if(!path.empty()) path.pop_back();\n\
    \                    continue;\n                }\n                int id=adj[u][cursor[u]++],\
    \ other=right[edges[id].second];\n                if(other==-1) {\n          \
    \          if(dist[u]+1!=limit) continue;\n                    path.push_back(id);\n\
    \                    for(int e:path) {\n                        auto [a,b]=edges[e];\n\
    \                        left[a]=right[b]=e;\n                    }\n        \
    \            break;\n                }\n                const int w=edges[other].first;\n\
    \                if(dist[u]+1<limit && dist[w]==dist[u]+1) {\n               \
    \     path.push_back(id);\n                    stack.push_back(w);\n         \
    \       }\n            }\n        }\n    }\n\n    // From free left vertices,\
    \ traverse unmatched L->R and matched R->L arcs.\n    std::vector<bool> reach_l(nl),\
    \ reach_r(nr);\n    queue.clear();\n    for (int u=0;u<nl;++u) if (left[u]==-1)\
    \ {\n        reach_l[u]=true;\n        queue.push_back(u);\n    }\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        for (int e:adj[u])\
    \ {\n            int v=edges[e].second;\n            if (e==left[u] || reach_r[v])\
    \ continue;\n            reach_r[v]=true;\n            if (right[v]!=-1) {\n \
    \               int w=edges[right[v]].first;\n                if (!reach_l[w])\
    \ { reach_l[w]=true; queue.push_back(w); }\n            }\n        }\n    }\n\
    \    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};\n\
    \    for (int u=0;u<nl;++u) {\n        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);\n\
    \        if (!reach_l[u]) result.left_cover.push_back(u);\n    }\n    for (int\
    \ v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 11 \"daily/graph/BipartiteMatchingAnalysis.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class MatchingEdge { never, optional, forced\
    \ };\nstruct BipartiteMatchingAnalysis {\n    std::vector<int> matching;\n   \
    \ std::vector<MatchingEdge> status;\n};\n\n// Input edge IDs are their indices,\
    \ including parallel edges.\ninline BipartiteMatchingAnalysis analyze_bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    if (nl<0\
    \ || nr<0) throw std::invalid_argument(\"negative bipartite size\");\n    if (nl>std::numeric_limits<int>::max()-2-nr)\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    auto match=bipartite_matching(nl,nr,edges);\n\
    \    const auto& left=match.left_edge;\n    const auto& right=match.right_edge;\n\
    \    // Residual arcs of the unit flow network. Keep source/sink arcs: they\n\
    \    // account for exchanging which vertices are left unmatched.\n    const int\
    \ s=nl+nr,t=s+1,n=t+1;\n    std::vector<std::vector<int>> forward(n),backward(n);\n\
    \    auto arc=[&](int u,int v,bool matched) {\n        if(matched) std::swap(u,v);\n\
    \        forward[u].push_back(v);\n        backward[v].push_back(u);\n    };\n\
    \    for(int u=0;u<nl;++u) arc(s,u,left[u]!=-1);\n    for(int v=0;v<nr;++v) arc(nl+v,t,right[v]!=-1);\n\
    \    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        arc(u,nl+v,left[u]==id);\n    }\n\n    // Iterative Kosaraju SCC.\n \
    \   std::vector<bool> seen(n);\n    std::vector<int> finish,stack,component(n,-1);\n\
    \    std::vector<std::pair<int,std::size_t>> dfs;\n    for(int v=0;v<n;++v) if(!seen[v])\
    \ {\n        seen[v]=true; dfs.emplace_back(v,0);\n        while(!dfs.empty())\
    \ {\n            auto& [u,i]=dfs.back();\n            if(i==forward[u].size())\
    \ {finish.push_back(u);dfs.pop_back();continue;}\n            int w=forward[u][i++];\n\
    \            if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}\n        }\n \
    \   }\n    for(auto i=finish.rbegin();i!=finish.rend();++i) if(component[*i]==-1)\
    \ {\n        component[*i]=*i; stack.push_back(*i);\n        while(!stack.empty())\
    \ {\n            int u=stack.back(); stack.pop_back();\n            for(int w:backward[u])\
    \ if(component[w]==-1) {\n                component[w]=*i;\n                stack.push_back(w);\n\
    \            }\n        }\n    }\n    BipartiteMatchingAnalysis result;\n    result.matching=std::move(match.edge_ids);\n\
    \    result.status.reserve(edges.size());\n    for(int id=0;id<int(edges.size());++id)\
    \ {\n        auto [u,v]=edges[id];\n        result.status.push_back(component[u]==component[nl+v]\
    \ ? MatchingEdge::optional :\n                                left[u]==id ? MatchingEdge::forced\
    \ : MatchingEdge::never);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/graph/BipartiteEdgeColoring.hpp\"\n#include <array>\n#line 12\
    \ \"daily/graph/BipartiteEdgeColoring.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ BipartiteEdgeColoring {\n    int colors = 0;\n    std::vector<int> edge_colors;\n\
    };\n\ninline BipartiteEdgeColoring color_bipartite_edges(\n    int left, int right,\
    \ std::span<const std::pair<int, int>> edges) {\n    using Size = std::size_t;\n\
    \    using Edge = std::pair<int, int>;\n    constexpr int max_id = std::numeric_limits<int>::max();\n\
    \    if (left < 0 || right < 0) throw std::invalid_argument(\"negative bipartite\
    \ side size\");\n    if (edges.size() > static_cast<Size>(max_id)) throw std::length_error(\"\
    too many bipartite edges\");\n    if (edges.empty()) return {};\n\n    std::vector<int>\
    \ left_degree(left), right_degree(right);\n    int delta = 0;\n    for (const\
    \ auto& [u, v] : edges) {\n        if (u < 0 || u >= left || v < 0 || v >= right)\n\
    \            throw std::out_of_range(\"bipartite coloring endpoint outside graph\"\
    );\n        delta = std::max(delta, std::max(++left_degree[u], ++right_degree[v]));\n\
    \    }\n\n    // Pack vertices without ever splitting the incidence list of a\
    \ vertex.\n    const auto pack = [&](std::vector<int>& degree) {\n        std::vector<int>\
    \ deficit;\n        for (int& d : degree) {\n            if (!d) continue;\n \
    \           if (deficit.empty() || d > deficit.back()) deficit.push_back(delta);\n\
    \            deficit.back() -= d;\n            d = static_cast<int>(deficit.size()\
    \ - 1);\n        }\n        return deficit;\n    };\n    auto ld = pack(left_degree),\
    \ rd = pack(right_degree);\n    const int k = static_cast<int>(std::max(ld.size(),\
    \ rd.size()));\n    if (k > (max_id - 2) / 2 || delta > max_id / k)\n        throw\
    \ std::length_error(\"regularized bipartite graph is too large\");\n    ld.resize(k,\
    \ delta);\n    rd.resize(k, delta);\n    std::vector<Edge> regular;\n    regular.reserve(static_cast<Size>(k)\
    \ * delta);\n    for (const auto& [a, b] : edges) regular.emplace_back(left_degree[a],\
    \ right_degree[b]);\n    for (int a = 0, b = 0; a < k && b < k;) {\n        const\
    \ int count = std::min(ld[a], rd[b]);\n        for (int i = 0; i < count; ++i)\
    \ regular.emplace_back(a, b);\n        ld[a] -= count; rd[b] -= count;\n     \
    \   if (!ld[a]) ++a;\n        if (!rd[b]) ++b;\n    }\n\n    BipartiteEdgeColoring\
    \ result{delta, std::vector<int>(edges.size())};\n    const auto paint = [&](int\
    \ id, int color) {\n        if (static_cast<Size>(id) < edges.size()) result.edge_colors[id]\
    \ = color;\n    };\n    const auto solve = [&](const auto& self, std::vector<int>\
    \ ids, int d, int first) -> void {\n        if (d == 1) {\n            for (int\
    \ id : ids) paint(id, first);\n            return;\n        }\n        if (d %\
    \ 2) {\n            std::vector<Edge> graph;\n            graph.reserve(ids.size());\n\
    \            for (int id : ids) graph.push_back(regular[id]);\n            const\
    \ auto matching = analyze_bipartite_matching(k, k, graph).matching;\n        \
    \    if (matching.size() != static_cast<Size>(k))\n                throw std::logic_error(\"\
    regular graph must admit a perfect matching\");\n            for (int id : matching)\
    \ { paint(ids[id], first); ids[id] = -1; }\n            ids.erase(std::remove(ids.begin(),\
    \ ids.end(), -1), ids.end());\n            ++first;\n            --d;\n      \
    \  }\n        std::array<std::vector<int>, 2> halves;\n        {\n           \
    \ std::vector<std::array<int, 2>> mate(ids.size());\n            for (int side\
    \ : {0, 1}) {\n                std::vector<int> pending(k, -1);\n            \
    \    for (int i = 0; i < static_cast<int>(ids.size()); ++i) {\n              \
    \      const auto [a, b] = regular[ids[i]];\n                    int& prev = pending[side\
    \ ? b : a];\n                    if (prev == -1) prev = i;\n                 \
    \   else { mate[i][side] = prev; mate[prev][side] = i; prev = -1; }\n        \
    \        }\n            }\n            for (auto& half : halves) half.reserve(ids.size()\
    \ / 2);\n            // Pairings form even alternating cycles. Split each pair\
    \ between colors.\n            for (int i = 0; i < static_cast<int>(ids.size());\
    \ ++i) {\n                if (ids[i] == -1) continue;\n                int j =\
    \ i, side = 0;\n                do {\n                    halves[side].push_back(ids[j]);\n\
    \                    ids[j] = -1;\n                    j = mate[j][side];\n  \
    \                  side ^= 1;\n                } while (j != i);\n           \
    \ }\n        }\n        std::vector<int>().swap(ids);\n        self(self, std::move(halves[0]),\
    \ d / 2, first);\n        self(self, std::move(halves[1]), d / 2, first + d /\
    \ 2);\n    };\n    std::vector<int> ids(regular.size());\n    for (Size i = 0;\
    \ i < ids.size(); ++i) ids[i] = static_cast<int>(i);\n    solve(solve, std::move(ids),\
    \ delta, 0);\n    return result;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/bipartite_edge_coloring.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/bipartite_edge_coloring.cpp\"\n#include\
    \ <random>\n#line 9 \"tests/bipartite_edge_coloring.cpp\"\n\nusing Edge = std::pair<int,\
    \ int>;\nusing eez::daily::color_bipartite_edges;\n\nstatic int brute(int n, int\
    \ m, const std::vector<Edge>& e) {\n    for (unsigned width = 0; width <= e.size();\
    \ ++width) {\n        std::vector<unsigned> l(n), r(m);\n        const auto search\
    \ = [&](const auto& self, std::size_t i, unsigned used) {\n            if (i ==\
    \ e.size()) return true;\n            const auto [u, v] = e[i];\n            for\
    \ (unsigned c = 0; c < width && c <= used; ++c) {\n                const auto\
    \ bit = 1U << c;\n                if ((l[u] | r[v]) & bit) continue;\n       \
    \         l[u] ^= bit; r[v] ^= bit;\n                if (self(self, i + 1, std::max(c\
    \ + 1, used))) return true;\n                l[u] ^= bit; r[v] ^= bit;\n     \
    \       }\n            return false;\n        };\n        if (search(search, 0,\
    \ 0)) return static_cast<int>(width);\n    }\n    return -1;\n}\n\nstatic int\
    \ certify(int n, int m, const std::vector<Edge>& e) {\n    std::vector<int> d(n),\
    \ f(m);\n    int delta = 0;\n    for (auto [u, v] : e) delta = std::max(delta,\
    \ std::max(++d[u], ++f[v]));\n    const auto colors = color_bipartite_edges(n,\
    \ m, e);\n    assert(colors.colors == delta && colors.edge_colors.size() == e.size());\n\
    \    for (int side : {0, 1}) {\n        std::vector<Edge> witness;\n        witness.reserve(e.size());\n\
    \        for (std::size_t i = 0; i < e.size(); ++i) {\n            const int c\
    \ = colors.edge_colors[i];\n            assert(0 <= c && c < delta);\n       \
    \     witness.emplace_back(side ? e[i].second : e[i].first, c);\n        }\n \
    \       std::sort(witness.begin(), witness.end());\n        assert(std::adjacent_find(witness.begin(),\
    \ witness.end()) == witness.end());\n    }\n    return colors.colors;\n}\n\nint\
    \ main() {\n    std::mt19937 rng(28804831);\n    assert(certify(0, 0, {}) == 0\
    \ && certify(0, 100, {}) == 0);\n    std::size_t checked = 0;\n    for (int t\
    \ = 0; t < 8800; ++t) {\n        const int n = 1 + rng() % (t < 4000 ? 5 : 40);\n\
    \        const int m = 1 + rng() % (t < 4000 ? 5 : 40);\n        const unsigned\
    \ k = rng() % (t < 4000 ? 11 : 201);\n        std::vector<Edge> e;\n        for\
    \ (unsigned i = 0; i < k; ++i) e.emplace_back(rng() % n, rng() % m);\n       \
    \ std::shuffle(e.begin(), e.end(), rng);\n        const int result = certify(n,\
    \ m, e);\n        if (t < 4000) assert(result == brute(n, m, e));\n        checked\
    \ += k;\n    }\n    assert(checked > 400000);\n    std::vector<Edge> e(100000,\
    \ {0, 0});\n    assert(certify(1, 1, e) == 100000); // All parallel.\n    for\
    \ (int i = 0; i < 100000; ++i) e[i].second = i;\n    assert(certify(1, 100000,\
    \ e) == 100000); // Star.\n    for (int i = 0; i < 100000; ++i) e[i] = {i / 2,\
    \ (i + 1) / 2};\n    assert(certify(50000, 50001, e) == 2); // Alternating chain.\n\
    \    e.clear();\n    constexpr int n = 997;\n    for (int l = 0; l < n; ++l)\n\
    \        for (int d = 0; d < 99; ++d) e.emplace_back(l, (l + d) % n);\n    std::shuffle(e.begin(),\
    \ e.end(), rng);\n    assert(certify(n, n, e) == 99); // Odd-degree regular recursion.\n\
    \    bool bad = false;\n    try { (void)color_bipartite_edges(-1, 0, {}); } catch\
    \ (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n    bad =\
    \ false;\n    try { (void)color_bipartite_edges(0, 1, std::vector<Edge>{{0, 0}});\
    \ }\n    catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n\
    }\n"
  code: "#include \"../daily/graph/BipartiteEdgeColoring.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <random>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nusing Edge = std::pair<int, int>;\nusing\
    \ eez::daily::color_bipartite_edges;\n\nstatic int brute(int n, int m, const std::vector<Edge>&\
    \ e) {\n    for (unsigned width = 0; width <= e.size(); ++width) {\n        std::vector<unsigned>\
    \ l(n), r(m);\n        const auto search = [&](const auto& self, std::size_t i,\
    \ unsigned used) {\n            if (i == e.size()) return true;\n            const\
    \ auto [u, v] = e[i];\n            for (unsigned c = 0; c < width && c <= used;\
    \ ++c) {\n                const auto bit = 1U << c;\n                if ((l[u]\
    \ | r[v]) & bit) continue;\n                l[u] ^= bit; r[v] ^= bit;\n      \
    \          if (self(self, i + 1, std::max(c + 1, used))) return true;\n      \
    \          l[u] ^= bit; r[v] ^= bit;\n            }\n            return false;\n\
    \        };\n        if (search(search, 0, 0)) return static_cast<int>(width);\n\
    \    }\n    return -1;\n}\n\nstatic int certify(int n, int m, const std::vector<Edge>&\
    \ e) {\n    std::vector<int> d(n), f(m);\n    int delta = 0;\n    for (auto [u,\
    \ v] : e) delta = std::max(delta, std::max(++d[u], ++f[v]));\n    const auto colors\
    \ = color_bipartite_edges(n, m, e);\n    assert(colors.colors == delta && colors.edge_colors.size()\
    \ == e.size());\n    for (int side : {0, 1}) {\n        std::vector<Edge> witness;\n\
    \        witness.reserve(e.size());\n        for (std::size_t i = 0; i < e.size();\
    \ ++i) {\n            const int c = colors.edge_colors[i];\n            assert(0\
    \ <= c && c < delta);\n            witness.emplace_back(side ? e[i].second : e[i].first,\
    \ c);\n        }\n        std::sort(witness.begin(), witness.end());\n       \
    \ assert(std::adjacent_find(witness.begin(), witness.end()) == witness.end());\n\
    \    }\n    return colors.colors;\n}\n\nint main() {\n    std::mt19937 rng(28804831);\n\
    \    assert(certify(0, 0, {}) == 0 && certify(0, 100, {}) == 0);\n    std::size_t\
    \ checked = 0;\n    for (int t = 0; t < 8800; ++t) {\n        const int n = 1\
    \ + rng() % (t < 4000 ? 5 : 40);\n        const int m = 1 + rng() % (t < 4000\
    \ ? 5 : 40);\n        const unsigned k = rng() % (t < 4000 ? 11 : 201);\n    \
    \    std::vector<Edge> e;\n        for (unsigned i = 0; i < k; ++i) e.emplace_back(rng()\
    \ % n, rng() % m);\n        std::shuffle(e.begin(), e.end(), rng);\n        const\
    \ int result = certify(n, m, e);\n        if (t < 4000) assert(result == brute(n,\
    \ m, e));\n        checked += k;\n    }\n    assert(checked > 400000);\n    std::vector<Edge>\
    \ e(100000, {0, 0});\n    assert(certify(1, 1, e) == 100000); // All parallel.\n\
    \    for (int i = 0; i < 100000; ++i) e[i].second = i;\n    assert(certify(1,\
    \ 100000, e) == 100000); // Star.\n    for (int i = 0; i < 100000; ++i) e[i] =\
    \ {i / 2, (i + 1) / 2};\n    assert(certify(50000, 50001, e) == 2); // Alternating\
    \ chain.\n    e.clear();\n    constexpr int n = 997;\n    for (int l = 0; l <\
    \ n; ++l)\n        for (int d = 0; d < 99; ++d) e.emplace_back(l, (l + d) % n);\n\
    \    std::shuffle(e.begin(), e.end(), rng);\n    assert(certify(n, n, e) == 99);\
    \ // Odd-degree regular recursion.\n    bool bad = false;\n    try { (void)color_bipartite_edges(-1,\
    \ 0, {}); } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \    bad = false;\n    try { (void)color_bipartite_edges(0, 1, std::vector<Edge>{{0,\
    \ 0}}); }\n    catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n\
    }\n"
  dependsOn:
  - daily/graph/BipartiteEdgeColoring.hpp
  - daily/graph/BipartiteMatchingAnalysis.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: tests/bipartite_edge_coloring.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bipartite_edge_coloring.cpp
layout: document
redirect_from:
- /library/tests/bipartite_edge_coloring.cpp
- /library/tests/bipartite_edge_coloring.cpp.html
title: tests/bipartite_edge_coloring.cpp
---
