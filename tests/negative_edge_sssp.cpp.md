---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/graph/NegativeEdgeSSSP.hpp
    title: "\u8CA0\u8FBA\u306E\u7AEF\u70B9\u88AB\u8986\u304C\u5C0F\u3055\u3044\u5358\
      \u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/NegativeEdgeSSSP.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/NegativeEdgeSSSP.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::negative_sssp {\n\
    using Weight = __int128_t;\nstruct Edge { int from, to; long long weight; };\n\
    enum class State { unreachable, finite, minus_infinity };\nstruct Result {\n \
    \   int source, cover_size;\n    std::vector<State> state;\n    std::vector<Weight>\
    \ distance;\n    std::vector<int> parent, parent_edge;\n    std::optional<std::vector<int>>\
    \ path(int t) const {\n        if (t < 0 || std::size_t(t) >= state.size()) throw\
    \ std::out_of_range(\"invalid target\");\n        if (state[t] != State::finite)\
    \ return std::nullopt;\n        std::vector<int> ids;\n        for (; t != source;\
    \ t = parent[t]) ids.push_back(parent_edge[t]);\n        std::reverse(ids.begin(),ids.end());\n\
    \        return ids;\n    }\n};\n\n// Select a minimum number of tail and head\
    \ copies covering all negative arcs.\n// A tail event occurs before its assigned\
    \ negative arc, a head event after.\n// Between consecutive events all remaining\
    \ arcs are nonnegative.\ninline Result solve(int n, const std::vector<Edge>& edges,\
    \ int source, int cover_limit = 64) {\n    using V = std::vector<int>;\n    using\
    \ D = std::vector<Weight>;\n    constexpr Weight inf = Weight(1) << 126;\n   \
    \ if (n < 0 || cover_limit < 0) throw std::invalid_argument(\"negative dimensions\"\
    );\n    if (source < 0 || source >= n) throw std::out_of_range(\"invalid source\"\
    );\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n   \
    \     throw std::length_error(\"too many edges\");\n    std::vector<V> adj(n);\n\
    \    for (int i = 0; i < int(edges.size()); ++i) {\n        const auto& e = edges[i];\n\
    \        if (e.from < 0 || e.from >= n || e.to < 0 || e.to >= n)\n           \
    \ throw std::out_of_range(\"invalid edge\");\n        adj[e.from].push_back(i);\n\
    \    }\n\n    // Augment a bipartite matching by BFS; the last failed search gives\
    \ a cover.\n    V left(n,-1), right(n,-1), prev(n), queue;\n    std::vector<unsigned\
    \ char> seen(n);\n    int k = 0;\n    for (;;) {\n        std::fill(prev.begin(),prev.end(),-1);\n\
    \        std::fill(seen.begin(),seen.end(),0);\n        queue.clear();\n     \
    \   for (int i = 0; i < n; ++i) if (left[i] < 0) {\n            seen[i] = 1;\n\
    \            queue.push_back(i);\n        }\n        int last = -1;\n        for\
    \ (std::size_t j = 0; j < queue.size() && last < 0; ++j) {\n            const\
    \ int u = queue[j];\n            for (int id : adj[u]) {\n                const\
    \ auto& e = edges[id];\n                const int v = e.to;\n                if\
    \ (e.weight >= 0 || prev[v] >= 0) continue;\n                prev[v] = u;\n  \
    \              if (right[v] < 0) { last = v; break; }\n                seen[right[v]]\
    \ = 1;\n                queue.push_back(right[v]);\n            }\n        }\n\
    \        if (last < 0) break;\n        if (++k > cover_limit) throw std::length_error(\"\
    negative endpoint cover too large\");\n        while (last >= 0) {\n         \
    \   const int u = prev[last], old = left[u];\n            left[u] = last;\n  \
    \          right[last] = u;\n            last = old;\n        }\n    }\n\n   \
    \ V vertex;\n    for (int i = 0; i < n; ++i) {\n        left[i] = right[i] = -1;\n\
    \        if (!seen[i]) {\n            left[i] = int(vertex.size());\n        \
    \    vertex.push_back(i);\n        }\n    }\n    const int tails = int(vertex.size());\n\
    \    for (int i = 0; i < n; ++i) if (prev[i] >= 0) {\n        right[i] = int(vertex.size());\n\
    \        vertex.push_back(i);\n    }\n    std::vector<V> assigned(k);\n    for\
    \ (int id = 0; id < int(edges.size()); ++id) {\n        const auto& e = edges[id];\n\
    \        if (e.weight < 0) assigned[left[e.from] >= 0 ? left[e.from] : right[e.to]].push_back(id);\n\
    \    }\n\n    auto seed = [&](D& d, int h, Weight start) {\n        if (h >= tails)\
    \ d[vertex[h]] = std::min(d[vertex[h]],start);\n        else for (int id : assigned[h])\
    \ {\n            const auto& e = edges[id];\n            d[e.to] = std::min(d[e.to],start+e.weight);\n\
    \        }\n    };\n    auto dijkstra = [&](D& d) {\n        using Key = std::pair<Weight,int>;\n\
    \        std::priority_queue<Key,std::vector<Key>,std::greater<Key>> heap;\n \
    \       for (int i = 0; i < n; ++i) if (d[i] != inf) heap.emplace(d[i],i);\n \
    \       while (!heap.empty()) {\n            auto [du,u] = heap.top();\n     \
    \       heap.pop();\n            if (du != d[u]) continue;\n            for (int\
    \ id : adj[u]) {\n                const auto& e = edges[id];\n               \
    \ if (e.weight >= 0 && d[e.to] > du+e.weight) {\n                    d[e.to] =\
    \ du+e.weight;\n                    heap.emplace(d[e.to],e.to);\n            \
    \    }\n            }\n        }\n    };\n    auto finish = [&](const D& d) {\n\
    \        D row(k,inf);\n        for (int h = 0; h < tails; ++h) row[h] = d[vertex[h]];\n\
    \        for (int h = tails; h < k; ++h) for (int id : assigned[h]) {\n      \
    \      const auto& e = edges[id];\n            if (d[e.from] != inf) row[h] =\
    \ std::min(row[h],d[e.from]+e.weight);\n        }\n        return row;\n    };\n\
    \n    D d(n,inf);\n    d[source] = 0;\n    std::vector<unsigned char> bad(n);\n\
    \    // On easy edge orders, a few ordinary relaxations are much cheaper\n   \
    \ // than one Dijkstra per event. An unchanged pass certifies optimality.\n  \
    \  bool settled = false;\n    for (int round = 0; round < 16; ++round) {\n   \
    \     bool changed = false;\n        for (auto [u,v,w] : edges) if (d[u] != inf\
    \ && d[u]+w < d[v]) {\n            d[v] = d[u]+w;\n            changed = true;\n\
    \        }\n        if (!changed) { settled = true; break; }\n    }\n    if (!settled)\
    \ {\n        std::fill(d.begin(),d.end(),inf);\n        d[source] = 0;\n     \
    \   dijkstra(d);\n        D best = finish(d);\n        std::vector<D> leg;\n \
    \       D temp(n,inf);\n        for (int i = 0; i < k; ++i) {\n            std::fill(temp.begin(),temp.end(),inf);\n\
    \            seed(temp,i,0);\n            dijkstra(temp);\n            leg.push_back(finish(temp));\n\
    \        }\n        // Synchronous passes bound every represented walk by (k+1)(n+1)\n\
    \        // original edges, even if a reachable negative cycle exists.\n     \
    \   queue.clear();\n        for (int pass = 0; pass < k; ++pass) {\n         \
    \   D next = best;\n            for (int i = 0; i < k; ++i) if (best[i] != inf)\n\
    \                for (int j = 0; j < k; ++j) if (leg[i][j] != inf)\n         \
    \           next[j] = std::min(next[j],best[i]+leg[i][j]);\n            if (next\
    \ == best) break;\n            if (pass == k-1) {\n                for (int i\
    \ = 0; i < k; ++i) if (next[i] < best[i] && !bad[vertex[i]]) {\n             \
    \       bad[vertex[i]] = 1;\n                    queue.push_back(vertex[i]);\n\
    \                }\n            } else best.swap(next);\n        }\n        for\
    \ (std::size_t i = 0; i < queue.size(); ++i)\n            for (int id : adj[queue[i]])\
    \ {\n                const int v = edges[id].to;\n                if (!bad[v])\
    \ { bad[v] = 1; queue.push_back(v); }\n            }\n\n        if (k) {\n   \
    \         std::fill(d.begin(),d.end(),inf);\n            d[source] = 0;\n    \
    \        for (int i = 0; i < k; ++i)\n                if (best[i] != inf && !bad[vertex[i]])\
    \ seed(d,i,best[i]);\n            dijkstra(d);\n        }\n    }\n    Result out{source,k,std::vector<State>(n),std::move(d),V(n,-1),V(n,-1)};\n\
    \    for (int i = 0; i < n; ++i) {\n        out.state[i] = bad[i] ? State::minus_infinity\
    \ :\n            out.distance[i] == inf ? State::unreachable : State::finite;\n\
    \        if (out.state[i] != State::finite) out.distance[i] = 0;\n    }\n    //\
    \ Select an acyclic predecessor tree in the tight-edge subgraph.\n    queue.clear();\n\
    \    if (!bad[source]) queue.push_back(source);\n    for (std::size_t j = 0; j\
    \ < queue.size(); ++j) {\n        const int u = queue[j];\n        for (int id\
    \ : adj[u]) {\n            const auto& e = edges[id];\n            const int v\
    \ = e.to;\n            if (v != source && out.state[v] == State::finite && out.parent[v]\
    \ < 0 &&\n                out.distance[u]+e.weight == out.distance[v]) {\n   \
    \             out.parent[v] = u;\n                out.parent_edge[v] = id;\n \
    \               queue.push_back(v);\n            }\n        }\n    }\n    return\
    \ out;\n}\n} // namespace eez::fast::negative_sssp\n#line 2 \"tests/negative_edge_sssp.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <random>\n\nusing namespace eez::fast::negative_sssp;\n\
    \nint brute_cover(int n,const std::vector<Edge>& edges) {\n    int best = n;\n\
    \    for (unsigned tails = 0; tails < (1u << n); ++tails) {\n        unsigned\
    \ heads = 0;\n        for (auto [u,v,w] : edges) if (w < 0 && !(tails & (1u <<\
    \ u))) heads |= 1u << v;\n        best = std::min(best,std::popcount(tails)+std::popcount(heads));\n\
    \    }\n    return best;\n}\n\nvoid check(int n,const std::vector<Edge>& edges,int\
    \ start) {\n    constexpr Weight inf = Weight(1)<<110;\n    std::vector<std::vector<Weight>>\
    \ d(n,std::vector<Weight>(n,inf));\n    for (int i=0;i<n;++i) d[i][i]=0;\n   \
    \ for (auto [u,v,w] : edges) d[u][v]=std::min(d[u][v],Weight(w));\n    for (int\
    \ k=0;k<n;++k) for (int i=0;i<n;++i) for (int j=0;j<n;++j)\n        if (d[i][k]!=inf\
    \ && d[k][j]!=inf)\n            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\n\
    \    const int k=brute_cover(n,edges);\n    const auto got=solve(n,edges,start,k);\n\
    \    assert(got.cover_size==k && got.source==start);\n    for (int v=0;v<n;++v)\
    \ {\n        bool bad=false;\n        for (int j=0;j<n;++j) if (d[start][j]!=inf\
    \ && d[j][j]<0 && d[j][v]!=inf) bad=true;\n        if (bad) {\n            assert(got.state[v]==State::minus_infinity\
    \ && !got.path(v));\n        } else if(d[start][v]==inf) {\n            assert(got.state[v]==State::unreachable\
    \ && !got.path(v));\n        } else {\n            assert(got.state[v]==State::finite\
    \ && got.distance[v]==d[start][v]);\n            const auto witness=got.path(v);\n\
    \            assert(witness && witness->size() < std::size_t(n));\n          \
    \  std::vector<bool> visited(n);\n            int u=start;\n            visited[u]=true;\n\
    \            Weight sum=0;\n            for(int id:*witness) {\n             \
    \   assert(0<=id && id < static_cast<int>(edges.size()) && edges[id].from==u);\n\
    \                u=edges[id].to;\n                assert(!visited[u]);\n     \
    \           visited[u]=true;\n                sum+=edges[id].weight;\n       \
    \     }\n            assert(sum==d[start][v] && u==v);\n            if(v==start)\
    \ assert(witness->empty());\n        }\n    }\n    if(k) {\n        try { solve(n,edges,start,k-1);\
    \ assert(false); }\n        catch (const std::length_error&) {}\n    }\n}\n\n\
    int main() {\n    constexpr long long mx=std::numeric_limits<long long>::max();\n\
    \    constexpr long long mn=std::numeric_limits<long long>::min();\n    check(1,{},0);\n\
    \    check(1,{{0,0,-1}},0);\n    check(2,{{0,1,-4},{1,0,4}},0);\n    check(2,{{0,1,-4},{1,0,5},{1,1,0}},0);\n\
    \    check(4,{{0,1,mx},{1,2,mx},{2,3,mn}},0);\n    check(6,{{0,1,7},{0,1,2},{1,2,0},{2,1,0},{2,3,-9},{4,4,-1},{4,5,0}},0);\n\
    \    check(6,{{0,1,0},{1,2,0},{2,1,-1},{2,3,mx},{0,4,8},{4,4,0},{3,5,-2}},0);\n\
    \    check(4,{{0,2,-3},{1,2,-1},{1,3,-2},{0,3,1}},0);\n\n    std::mt19937 rng(70619);\n\
    \    for(int i=0;i<2200;++i){\n        const int n=1+rng()%8;\n        std::vector<Edge>\
    \ e;\n        for(int j=rng()%(n*n+4);j>0;--j) {\n            long long w=int(rng()%23)-11;\n\
    \            if(i%13==0)w=rng()%2?mn:mx;\n            if(i%5==0)w=std::max(0LL,w);\n\
    \            e.push_back({int(rng()%n),int(rng()%n),w});\n        }\n        check(n,e,rng()%n);\n\
    \    }\n\n    // Reverse insertion order allows each preliminary BF scan to traverse\n\
    \    // only one edge. The finite and no-negative-edge versions both fall back.\n\
    \    constexpr int n=12000;\n    std::vector<Edge> chain;\n    for(int i=n-1;i>0;--i)chain.push_back({i-1,i,1});\n\
    \    auto d=solve(n,chain,0,0);\n    assert(d.cover_size==0 && d.distance.back()==n-1\
    \ && d.path(n-1)->size()==n-1);\n    chain[123].weight=mn;\n    d=solve(n,chain,0,1);\n\
    \    assert(d.cover_size==1 && d.state.back()==State::finite);\n    assert(d.distance.back()==Weight(mn)+n-2\
    \ && d.path(n-1)->size()==n-1);\n\n    // A negative cycle reached only after\
    \ many ordered scans, followed by a\n    // nonnegative propagation tail. A disconnected\
    \ negative cycle stays absent.\n    constexpr int m=130;\n    std::vector<Edge>\
    \ cycle{{60,59,-2},{129,129,-1}};\n    for(int i=m-2;i>0;--i)cycle.push_back({i-1,i,1});\n\
    \    const auto bad=solve(m,cycle,0,2);\n    for(int i=0;i<59;++i) assert(bad.state[i]==State::finite\
    \ && bad.distance[i]==i);\n    for(int i=59;i<=128;++i) assert(bad.state[i]==State::minus_infinity\
    \ && !bad.path(i));\n    assert(bad.state[129]==State::unreachable && !bad.path(129));\n\
    \n    try { solve(-1,{},0); assert(false); } catch(const std::invalid_argument&)\
    \ {}\n    try { solve(1,{},0,-1); assert(false); } catch(const std::invalid_argument&)\
    \ {}\n    try { solve(0,{},0); assert(false); } catch(const std::out_of_range&)\
    \ {}\n    try { solve(2,{{0,2,4}},0); assert(false); } catch(const std::out_of_range&)\
    \ {}\n    try { d.path(n); assert(false); } catch(const std::out_of_range&) {}\n\
    }\n"
  code: "#include \"../fast/graph/NegativeEdgeSSSP.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <random>\n\nusing namespace eez::fast::negative_sssp;\n\n\
    int brute_cover(int n,const std::vector<Edge>& edges) {\n    int best = n;\n \
    \   for (unsigned tails = 0; tails < (1u << n); ++tails) {\n        unsigned heads\
    \ = 0;\n        for (auto [u,v,w] : edges) if (w < 0 && !(tails & (1u << u)))\
    \ heads |= 1u << v;\n        best = std::min(best,std::popcount(tails)+std::popcount(heads));\n\
    \    }\n    return best;\n}\n\nvoid check(int n,const std::vector<Edge>& edges,int\
    \ start) {\n    constexpr Weight inf = Weight(1)<<110;\n    std::vector<std::vector<Weight>>\
    \ d(n,std::vector<Weight>(n,inf));\n    for (int i=0;i<n;++i) d[i][i]=0;\n   \
    \ for (auto [u,v,w] : edges) d[u][v]=std::min(d[u][v],Weight(w));\n    for (int\
    \ k=0;k<n;++k) for (int i=0;i<n;++i) for (int j=0;j<n;++j)\n        if (d[i][k]!=inf\
    \ && d[k][j]!=inf)\n            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\n\
    \    const int k=brute_cover(n,edges);\n    const auto got=solve(n,edges,start,k);\n\
    \    assert(got.cover_size==k && got.source==start);\n    for (int v=0;v<n;++v)\
    \ {\n        bool bad=false;\n        for (int j=0;j<n;++j) if (d[start][j]!=inf\
    \ && d[j][j]<0 && d[j][v]!=inf) bad=true;\n        if (bad) {\n            assert(got.state[v]==State::minus_infinity\
    \ && !got.path(v));\n        } else if(d[start][v]==inf) {\n            assert(got.state[v]==State::unreachable\
    \ && !got.path(v));\n        } else {\n            assert(got.state[v]==State::finite\
    \ && got.distance[v]==d[start][v]);\n            const auto witness=got.path(v);\n\
    \            assert(witness && witness->size() < std::size_t(n));\n          \
    \  std::vector<bool> visited(n);\n            int u=start;\n            visited[u]=true;\n\
    \            Weight sum=0;\n            for(int id:*witness) {\n             \
    \   assert(0<=id && id < static_cast<int>(edges.size()) && edges[id].from==u);\n\
    \                u=edges[id].to;\n                assert(!visited[u]);\n     \
    \           visited[u]=true;\n                sum+=edges[id].weight;\n       \
    \     }\n            assert(sum==d[start][v] && u==v);\n            if(v==start)\
    \ assert(witness->empty());\n        }\n    }\n    if(k) {\n        try { solve(n,edges,start,k-1);\
    \ assert(false); }\n        catch (const std::length_error&) {}\n    }\n}\n\n\
    int main() {\n    constexpr long long mx=std::numeric_limits<long long>::max();\n\
    \    constexpr long long mn=std::numeric_limits<long long>::min();\n    check(1,{},0);\n\
    \    check(1,{{0,0,-1}},0);\n    check(2,{{0,1,-4},{1,0,4}},0);\n    check(2,{{0,1,-4},{1,0,5},{1,1,0}},0);\n\
    \    check(4,{{0,1,mx},{1,2,mx},{2,3,mn}},0);\n    check(6,{{0,1,7},{0,1,2},{1,2,0},{2,1,0},{2,3,-9},{4,4,-1},{4,5,0}},0);\n\
    \    check(6,{{0,1,0},{1,2,0},{2,1,-1},{2,3,mx},{0,4,8},{4,4,0},{3,5,-2}},0);\n\
    \    check(4,{{0,2,-3},{1,2,-1},{1,3,-2},{0,3,1}},0);\n\n    std::mt19937 rng(70619);\n\
    \    for(int i=0;i<2200;++i){\n        const int n=1+rng()%8;\n        std::vector<Edge>\
    \ e;\n        for(int j=rng()%(n*n+4);j>0;--j) {\n            long long w=int(rng()%23)-11;\n\
    \            if(i%13==0)w=rng()%2?mn:mx;\n            if(i%5==0)w=std::max(0LL,w);\n\
    \            e.push_back({int(rng()%n),int(rng()%n),w});\n        }\n        check(n,e,rng()%n);\n\
    \    }\n\n    // Reverse insertion order allows each preliminary BF scan to traverse\n\
    \    // only one edge. The finite and no-negative-edge versions both fall back.\n\
    \    constexpr int n=12000;\n    std::vector<Edge> chain;\n    for(int i=n-1;i>0;--i)chain.push_back({i-1,i,1});\n\
    \    auto d=solve(n,chain,0,0);\n    assert(d.cover_size==0 && d.distance.back()==n-1\
    \ && d.path(n-1)->size()==n-1);\n    chain[123].weight=mn;\n    d=solve(n,chain,0,1);\n\
    \    assert(d.cover_size==1 && d.state.back()==State::finite);\n    assert(d.distance.back()==Weight(mn)+n-2\
    \ && d.path(n-1)->size()==n-1);\n\n    // A negative cycle reached only after\
    \ many ordered scans, followed by a\n    // nonnegative propagation tail. A disconnected\
    \ negative cycle stays absent.\n    constexpr int m=130;\n    std::vector<Edge>\
    \ cycle{{60,59,-2},{129,129,-1}};\n    for(int i=m-2;i>0;--i)cycle.push_back({i-1,i,1});\n\
    \    const auto bad=solve(m,cycle,0,2);\n    for(int i=0;i<59;++i) assert(bad.state[i]==State::finite\
    \ && bad.distance[i]==i);\n    for(int i=59;i<=128;++i) assert(bad.state[i]==State::minus_infinity\
    \ && !bad.path(i));\n    assert(bad.state[129]==State::unreachable && !bad.path(129));\n\
    \n    try { solve(-1,{},0); assert(false); } catch(const std::invalid_argument&)\
    \ {}\n    try { solve(1,{},0,-1); assert(false); } catch(const std::invalid_argument&)\
    \ {}\n    try { solve(0,{},0); assert(false); } catch(const std::out_of_range&)\
    \ {}\n    try { solve(2,{{0,2,4}},0); assert(false); } catch(const std::out_of_range&)\
    \ {}\n    try { d.path(n); assert(false); } catch(const std::out_of_range&) {}\n\
    }\n"
  dependsOn:
  - fast/graph/NegativeEdgeSSSP.hpp
  isVerificationFile: false
  path: tests/negative_edge_sssp.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/negative_edge_sssp.cpp
layout: document
redirect_from:
- /library/tests/negative_edge_sssp.cpp
- /library/tests/negative_edge_sssp.cpp.html
title: tests/negative_edge_sssp.cpp
---
