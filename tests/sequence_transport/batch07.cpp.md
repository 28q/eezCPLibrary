---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColorPourPuzzle.hpp
    title: "\u5BB9\u91CF\u4ED8\u304D\u30B9\u30BF\u30C3\u30AF\u306E\u540C\u5024\u63A5\
      \u5C3E\u8F9E\u79FB\u9001\u306B\u3088\u308B\u6700\u77ED\u914D\u7F6E\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/EndStonePacking.hpp
    title: "\u7AEF\u70B9\u3092\u53B3\u5BC6\u5185\u90E8\u306E\u672A\u9078\u629E\u5EA7\
      \u6A19\u3078\u79FB\u3059\u9023\u7D9A\u6574\u6570\u96C6\u5408\u5316\u306E\u6700\
      \u5C11\u30FB\u6700\u591A\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FloodSeedCompletion.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u5230\u9054\u9589\u5305\u3092\u76EE\
      \u6A19\u96C6\u5408\u306B\u3059\u308B\u6700\u5C11\u59CB\u70B9\u8FFD\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/GraphOneRoundSwaps.hpp
    title: "\u7AEF\u70B9\u7D20\u306A\u8FBA\u96C6\u5408\u306E\u4E00\u62EC\u4EA4\u63DB\
      \u306B\u3088\u308B\u9802\u70B9\u5024\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/IntervalWaypointLeaps.hpp
    title: "\u533A\u9593\u5217\u306E\u9806\u6B21\u8A2A\u554F\u306B\u304A\u3051\u308B\
      \u6700\u5927\u79FB\u52D5\u8DDD\u96E2\u306E\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/LampToggleWalk.hpp
    title: "\u8A2A\u554F\u9802\u70B9\u306E\u4E8C\u5024\u72B6\u614B\u3092\u53CD\u8EE2\
      \u3059\u308B\u6307\u5B9A\u6700\u7D42\u72B6\u614B\u306E\u6700\u77ED\u6709\u5411\
      \u6B69\u9053"
  - icon: ':warning:'
    path: daily/algorithm/LatestPassengerBoarding.hpp
    title: "\u5BB9\u91CF\u4ED8\u304D\u6642\u523B\u9806\u5272\u5F53\u306B\u8FFD\u52A0\
      \u3067\u304D\u308B\u8981\u7D20\u306E\u6700\u9045\u5230\u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/SameLabelTransit.hpp
    title: "\u96A3\u63A5\u4F4D\u7F6E\u307E\u305F\u306F\u540C\u5024\u30E9\u30D9\u30EB\
      \u3078\u306E\u9077\u79FB\u3092\u8A31\u3059\u4E00\u6B21\u5143\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SignalSecondArrival.hpp
    title: "\u5468\u671F\u7684\u306A\u5168\u9802\u70B9\u306E\u51FA\u767A\u53EF\u5426\
      \u5236\u7D04\u4ED8\u304D\u7B2C\u4E8C\u6700\u65E9\u5230\u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/TubePairUnload.hpp
    title: "\u8907\u6570\u30B9\u30BF\u30C3\u30AF\u306E\u5148\u982D\u306E\u540C\u5024\
      \u30DA\u30A2\u3092\u524A\u9664\u3059\u308B\u5168\u7A7A\u5316\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/TubePairUnload.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TubePairUnload.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TubePairUnload.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TubePairUnload.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\n// Each colour\
    \ occurs exactly twice. Tubes are listed top first.\ninline std::optional<std::vector<std::pair<int,\
    \ int>>>\ntube_pair_unload(const std::vector<std::vector<int>> &tubes, int colors)\
    \ {\n    using namespace transport_detail;\n    check(colors >= 0);\n    int k\
    \ = size(tubes.size());\n    std::vector<int> freq(colors), waiting(colors, -1),\
    \ pos(k);\n    for (auto &t : tubes) {\n        (void)size(t.size());\n      \
    \  for (int c : t) {\n            check(0 <= c && c < colors);\n            check(++freq[c]\
    \ <= 2);\n        }\n    }\n    for (int a : freq)\n        check(a == 2);\n \
    \   std::vector<std::pair<int, int>> done;\n    auto expose = [&](int i) {\n \
    \       if (pos[i] == int(tubes[i].size()))\n            return;\n        int\
    \ c = tubes[i][pos[i]];\n        if (waiting[c] < 0)\n            waiting[c] =\
    \ i;\n        else {\n            done.emplace_back(waiting[c], i);\n        \
    \    waiting[c] = -1;\n        }\n    };\n    for (int i = 0; i < k; i++)\n  \
    \      expose(i);\n    for (std::size_t t = 0; t < done.size(); ++t) {\n     \
    \   auto [u, v] = done[t];\n        ++pos[u];\n        ++pos[v];\n        expose(u);\n\
    \        expose(v);\n    }\n    if (done.size() != std::size_t(colors))\n    \
    \    return std::nullopt;\n    return done;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/ColorPourPuzzle.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorPourPuzzle.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorPourPuzzle.hpp.html\n\
    #line 6 \"daily/algorithm/ColorPourPuzzle.hpp\"\n#include <map>\n#line 8 \"daily/algorithm/ColorPourPuzzle.hpp\"\
    \nnamespace eez::daily {\n// Tubes are bottom first. Always pour as much of the\
    \ top run as fits.\ninline std::optional<std::vector<std::pair<int, int>>>\ncolor_pour_puzzle(const\
    \ std::vector<std::vector<int>> &p, const std::vector<std::vector<int>> &q,\n\
    \                  int capacity, std::size_t limit = 100000) {\n    using namespace\
    \ transport_detail;\n    check(capacity >= 0 && p.size() == q.size() && limit\
    \ > 0);\n    int n = size(p.size());\n    if (n > 16 || capacity > 16)\n     \
    \   throw std::length_error(\"color pour dimensions\");\n    std::vector<int>\
    \ a, b;\n    for (auto &v : p) {\n        check(v.size() <= std::size_t(capacity));\n\
    \        a.insert(a.end(), v.begin(), v.end());\n    }\n    for (auto &v : q)\
    \ {\n        check(v.size() <= std::size_t(capacity));\n        b.insert(b.end(),\
    \ v.begin(), v.end());\n    }\n    std::sort(a.begin(), a.end());\n    std::sort(b.begin(),\
    \ b.end());\n    if (a != b)\n        return std::nullopt;\n    using M = std::pair<int,\
    \ int>;\n    using S = std::vector<std::vector<int>>;\n    std::map<S, std::size_t>\
    \ id;\n    id[p] = 0;\n    std::vector<S> states{p};\n    std::vector<std::pair<std::size_t,\
    \ M>> pred(1);\n    for (std::size_t pos = 0; pos < states.size(); ++pos) {\n\
    \        S s = states[pos];\n        if (s == q) {\n            std::vector<M>\
    \ out;\n            for (auto x = pos; x; x = pred[x].first)\n               \
    \ out.push_back(pred[x].second);\n            std::reverse(out.begin(), out.end());\n\
    \            return out;\n        }\n        for (int i = 0; i < n; ++i)\n   \
    \         if (!s[i].empty())\n                for (int j = 0; j < n; ++j)\n  \
    \                  if (i != j && int(s[j].size()) < capacity &&\n            \
    \            (s[j].empty() || s[j].back() == s[i].back())) {\n               \
    \         S t = s;\n                        int c = t[i].back();\n           \
    \             while (int(t[j].size()) < capacity && !t[i].empty() && t[i].back()\
    \ == c) {\n                            t[j].push_back(c);\n                  \
    \          t[i].pop_back();\n                        }\n                     \
    \   if (id.contains(t))\n                            continue;\n             \
    \           if (states.size() >= limit)\n                            throw std::length_error(\"\
    color pour state budget\");\n                        id[t] = states.size();\n\
    \                        states.push_back(std::move(t));\n                   \
    \     pred.push_back({pos, {i, j}});\n                    }\n    }\n    return\
    \ std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GraphOneRoundSwaps.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GraphOneRoundSwaps.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GraphOneRoundSwaps.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#line 5 \"daily/graph/BipartiteMatching.hpp\"\n#include <cstddef>\n#line 11\
    \ \"daily/graph/BipartiteMatching.hpp\"\n\nnamespace eez::daily {\n\nstruct BipartiteMatching\
    \ {\n    // Edge ID at each vertex, or -1 if it is unmatched.\n    std::vector<int>\
    \ left_edge, right_edge;\n    std::vector<int> edge_ids, left_cover, right_cover;\n\
    };\n\ninline BipartiteMatching bipartite_matching(\n    int nl,int nr,std::span<const\
    \ std::pair<int,int>> edges) {\n    constexpr int inf=std::numeric_limits<int>::max();\n\
    \    if(nl<0 || nr<0) throw std::invalid_argument(\"negative bipartite size\"\
    );\n    if (nl==inf || edges.size()>std::size_t(inf))\n        throw std::length_error(\"\
    bipartite graph too large\");\n    std::vector<std::vector<int>> adj(nl);\n  \
    \  for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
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
    }\n\n} // namespace eez::daily\n#line 7 \"daily/algorithm/GraphOneRoundSwaps.hpp\"\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>>\ngraph_one_round_swaps(std::span<const\
    \ int> p, std::span<const int> q,\n                      std::span<const std::pair<int,\
    \ int>> edges) {\n    using namespace transport_detail;\n    check(p.size() ==\
    \ q.size());\n    int n = size(p.size());\n    int m = size(edges.size());\n \
    \   std::vector<int> idx(n, -1);\n    int l = 0, r = 0;\n    for (int i = 0; i\
    \ < n; ++i)\n        if (p[i] != q[i])\n            idx[i] = p[i] < q[i] ? l++\
    \ : r++;\n    std::vector<std::pair<int, int>> e;\n    std::vector<int> eid;\n\
    \    for (int i = 0; i < m; ++i) {\n        auto [a, b] = edges[i];\n        check(a\
    \ >= 0 && a < n && b >= 0 && b < n);\n        if (p[a] == q[a] || p[a] != q[b]\
    \ || q[a] != p[b])\n            continue;\n        if (p[a] > q[a])\n        \
    \    std::swap(a, b);\n        e.emplace_back(idx[a], idx[b]);\n        eid.push_back(i);\n\
    \    }\n    if (l != r)\n        return std::nullopt;\n    auto match = bipartite_matching(l,\
    \ r, e);\n    if (int(match.edge_ids.size()) != l)\n        return std::nullopt;\n\
    \    for (auto &id : match.edge_ids)\n        id = eid[id];\n    return match.edge_ids;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LampToggleWalk.hpp\"\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LampToggleWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LampToggleWalk.hpp.html\n\
    #line 7 \"daily/algorithm/LampToggleWalk.hpp\"\nnamespace eez::daily {\n// Starting\
    \ at start does not touch a lamp. Every arrival at a neighbor toggles that lamp.\n\
    inline std::optional<std::vector<int>> lamp_toggle_walk(const std::vector<std::vector<int>>\
    \ &g,\n                                                        std::span<const\
    \ int> p, std::span<const int> q,\n                                          \
    \              int start, int goal,\n                                        \
    \                std::size_t budget = 5000000) {\n    using namespace transport_detail;\n\
    \    int n = size(g.size());\n    check(p.size() == g.size() && q.size() == g.size()\
    \ && start >= 0 && start < n && goal >= 0 &&\n          goal < n);\n    bits(p);\n\
    \    bits(q);\n    for (auto &x : g)\n        for (int v : x)\n            check(v\
    \ >= 0 && v < n);\n    if (n > 20)\n        throw std::length_error(\"lamp walk\
    \ vertices\");\n    int mask = 0;\n    for (int i = 0; i < n; ++i)\n        mask\
    \ |= (p[i] ^ q[i]) << i;\n    if (!mask && start == goal)\n        return std::vector<int>{start};\n\
    \    int S = (1 << n) * n;\n    if (std::size_t(S) > budget)\n        throw std::length_error(\"\
    lamp walk state budget\");\n    std::vector<int> par(S, -2), queue{start};\n \
    \   par[start] = -1;\n    int terminal = mask * n + goal;\n    for (std::size_t\
    \ i = 0; i < queue.size() && par[terminal] == -2; ++i) {\n        int s = queue[i];\n\
    \        for (int v : g[s % n]) {\n            int t = ((s / n) ^ (1 << v)) *\
    \ n + v;\n            if (par[t] == -2) {\n                par[t] = s;\n     \
    \           queue.push_back(t);\n            }\n        }\n    }\n    if (par[terminal]\
    \ == -2)\n        return std::nullopt;\n    std::vector<int> out;\n    for (int\
    \ x = terminal; x != -1; x = par[x])\n        out.push_back(x % n);\n    std::reverse(out.begin(),\
    \ out.end());\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FloodSeedCompletion.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloodSeedCompletion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FloodSeedCompletion.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 7 \"daily/algorithm/FloodSeedCompletion.hpp\"\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> flood_seed_completion(const\
    \ std::vector<std::vector<int>> &g,\n                                        \
    \                     std::span<const int> p,\n                              \
    \                               std::span<const int> q) {\n    using namespace\
    \ transport_detail;\n    int n = size(g.size());\n    check(g.size() == p.size()\
    \ && g.size() == q.size());\n    bits(p);\n    bits(q);\n    for (auto &v : g)\n\
    \        for (int u : v)\n            check(u >= 0 && u < n);\n    for (int i\
    \ = 0; i < n; ++i) {\n        if (p[i] && !q[i])\n            return std::nullopt;\n\
    \        for (int v : g[i])\n            if (q[i] && !q[v])\n                return\
    \ std::nullopt;\n    }\n    auto s = scc_ids(g);\n    std::vector<int> rep(s.count,\
    \ -1);\n    std::vector<bool> pre(s.count);\n    for (int i = 0; i < n; ++i)\n\
    \        if (q[i]) {\n            int a = s.id[i];\n            rep[a] = i;\n\
    \            if (p[i])\n                pre[a] = true;\n            for (int v\
    \ : g[i])\n                if (s.id[v] != a)\n                    pre[s.id[v]]\
    \ = true;\n        }\n    std::vector<int> out;\n    for (int i = 0; i < s.count;\
    \ ++i)\n        if (rep[i] >= 0 && !pre[i])\n            out.push_back(rep[i]);\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IntervalWaypointLeaps.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalWaypointLeaps.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalWaypointLeaps.hpp.html\n\
    #line 6 \"daily/algorithm/IntervalWaypointLeaps.hpp\"\nnamespace eez::daily {\n\
    struct IntervalLeapPlan {\n    std::int64_t step;\n    std::vector<std::int64_t>\
    \ positions;\n};\ninline IntervalLeapPlan interval_waypoint_leaps(int start,\n\
    \                                                std::span<const std::pair<int,\
    \ int>> windows) {\n    using I = std::int64_t;\n    for (auto [a, b] : windows)\n\
    \        transport_detail::check(a <= b);\n    auto run = [&](I k, std::vector<std::pair<I,\
    \ I>> *hist) {\n        I a = start, b = start;\n        for (auto [l, r] : windows)\
    \ {\n            a = std::max<I>(l, a - k);\n            b = std::min<I>(r, b\
    \ + k);\n            if (a > b)\n                return false;\n            if\
    \ (hist)\n                hist->emplace_back(a, b);\n        }\n        return\
    \ true;\n    };\n    I lo = -1, hi = I(std::numeric_limits<int>::max()) - std::numeric_limits<int>::min();\n\
    \    while (hi - lo > 1) {\n        I m = (lo + hi) / 2;\n        if (run(m, nullptr))\n\
    \            hi = m;\n        else\n            lo = m;\n    }\n    std::vector<std::pair<I,\
    \ I>> hist;\n    run(hi, &hist);\n    std::vector<I> x(hist.size());\n    for\
    \ (std::size_t i = hist.size(); i-- > 0;)\n        x[i] = i + 1 == x.size() ?\
    \ hist[i].first : std::clamp(x[i + 1], hist[i].first, hist[i].second);\n    return\
    \ {hi, std::move(x)};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EndStonePacking.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndStonePacking.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EndStonePacking.hpp.html\n\
    #line 6 \"daily/algorithm/EndStonePacking.hpp\"\nnamespace eez::daily {\n// One\
    \ move takes a current endpoint and places it strictly between the remaining endpoints.\n\
    inline std::pair<std::int64_t, std::int64_t> end_stone_packing(std::vector<int>\
    \ x) {\n    using namespace transport_detail;\n    using I = std::int64_t;\n \
    \   int n = size(x.size());\n    check(n >= 3);\n    std::sort(x.begin(), x.end());\n\
    \    check(std::adjacent_find(x.begin(), x.end()) == x.end());\n    I low = n;\n\
    \    for (int l = 0, r = 0; r < n; ++r) {\n        while (I(x[r]) - x[l] >= n)\n\
    \            ++l;\n        I count = r - l + 1;\n        if (count == n - 1 &&\
    \ I(x[r]) - x[l] == n - 2)\n            low = std::min<I>(low, 2);\n        else\n\
    \            low = std::min<I>(low, n - count);\n    }\n    I high = std::max(I(x[n\
    \ - 2]) - x[0], I(x[n - 1]) - x[1]) - (n - 2);\n    return {low, high};\n}\n}\
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/SameLabelTransit.hpp\"\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLabelTransit.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SameLabelTransit.hpp.html\n\
    #line 6 \"daily/algorithm/SameLabelTransit.hpp\"\nnamespace eez::daily {\ninline\
    \ std::vector<int> same_label_transit(std::span<const int> labels, int s, int\
    \ goal) {\n    using namespace transport_detail;\n    int n = size(labels.size());\n\
    \    check(0 <= s && s < n && 0 <= goal && goal < n);\n    std::map<int, std::vector<int>>\
    \ groups;\n    for (int i = 0; i < n; ++i)\n        groups[labels[i]].push_back(i);\n\
    \    std::vector<int> par(n, -1), queue{s};\n    par[s] = s;\n    for (std::size_t\
    \ i = 0; i < queue.size() && par[goal] < 0; ++i) {\n        int u = queue[i];\n\
    \        auto visit = [&](int v) {\n            if (v >= 0 && v < n && par[v]\
    \ < 0) {\n                par[v] = u;\n                queue.push_back(v);\n \
    \           }\n        };\n        if (u)\n            visit(u - 1);\n       \
    \ if (u < n - 1)\n            visit(u + 1);\n        auto it = groups.find(labels[u]);\n\
    \        if (it != groups.end()) {\n            for (int v : it->second)\n   \
    \             visit(v);\n            groups.erase(it);\n        }\n    }\n   \
    \ std::vector<int> out{goal};\n    while (out.back() != s)\n        out.push_back(par[out.back()]);\n\
    \    std::reverse(out.begin(), out.end());\n    return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/SignalSecondArrival.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignalSecondArrival.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignalSecondArrival.hpp.html\n\
    #line 6 \"daily/algorithm/SignalSecondArrival.hpp\"\nnamespace eez::daily {\n\
    // Directed adjacency accepted. A nonempty walk may revisit either endpoint.\n\
    inline std::optional<std::uint64_t> signal_second_arrival(const std::vector<std::vector<int>>\
    \ &g,\n                                                          int start, int\
    \ goal, std::uint64_t travel,\n                                              \
    \            std::uint64_t phase) {\n    using namespace transport_detail;\n \
    \   int n = size(g.size());\n    check(0 <= start && start < n && 0 <= goal &&\
    \ goal < n && travel && phase);\n    for (auto &x : g)\n        for (int v : x)\n\
    \            check(0 <= v && v < n);\n    std::vector<U> a(n, ~U(0)), b = a;\n\
    \    std::vector<std::pair<int, U>> queue{{start, 0}};\n    a[start] = 0;\n  \
    \  for (std::size_t i = 0; i < queue.size(); ++i) {\n        auto [u, h] = queue[i];\n\
    \        if (u == goal && h == b[u]) {\n            U t = 0;\n            for\
    \ (U j = 0; j < h; ++j) {\n                if ((t / phase) % 2)\n            \
    \        t = add(t, phase - t % phase);\n                t = add(t, travel);\n\
    \            }\n            return t;\n        }\n        for (int v : g[u]) {\n\
    \            U d = h + 1;\n            if (d < a[v]) {\n                a[v] =\
    \ d;\n                queue.emplace_back(v, d);\n            } else if (d != a[v]\
    \ && d < b[v]) {\n                b[v] = d;\n                queue.emplace_back(v,\
    \ d);\n            }\n        }\n    }\n    return std::nullopt;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/LatestPassengerBoarding.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatestPassengerBoarding.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LatestPassengerBoarding.hpp.html\n\
    #line 6 \"daily/algorithm/LatestPassengerBoarding.hpp\"\n#include <set>\nnamespace\
    \ eez::daily {\n// Distinct existing passenger arrivals; buses have identical\
    \ positive capacity.\ninline std::optional<std::int64_t> latest_passenger_boarding(std::vector<int>\
    \ departures,\n                                                             std::vector<int>\
    \ passengers, int capacity,\n                                                \
    \             int earliest = 0) {\n    using namespace transport_detail;\n   \
    \ check(capacity > 0);\n    std::sort(departures.begin(), departures.end());\n\
    \    std::sort(passengers.begin(), passengers.end());\n    check(std::adjacent_find(passengers.begin(),\
    \ passengers.end()) == passengers.end());\n    if (departures.empty())\n     \
    \   return std::nullopt;\n    std::size_t i = 0;\n    int used = 0;\n    for (int\
    \ t : departures) {\n        used = 0;\n        while (i < passengers.size() &&\
    \ passengers[i] <= t && used < capacity) {\n            ++i;\n            ++used;\n\
    \        }\n    }\n    std::int64_t ans = used == capacity ? std::int64_t(passengers[i\
    \ - 1]) - 1 : departures.back();\n    while (i && passengers[i - 1] > ans)\n \
    \       --i;\n    while (i && passengers[i - 1] == ans) {\n        --i;\n    \
    \    --ans;\n    }\n    if (ans < earliest)\n        return std::nullopt;\n  \
    \  return ans;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch07.cpp\"\
    \n#include <iostream>\n#line 14 \"tests/sequence_transport/batch07.cpp\"\n#include\
    \ <queue>\n#include <numeric>\n#include <cstdlib>\n#include <random>\n#include\
    \ <bit>\n#include <functional>\nusing namespace std;\nusing namespace eez::daily;\n\
    using V = vector<int>;\nusing G = vector<V>;\nusing E = pair<int, int>;\nusing\
    \ I = int64_t;\nusing U = uint64_t;\nlong long checks = 0;\nvoid ok(bool x) {\n\
    \    ++checks;\n    if (!x) {\n        cerr << \"failure at \" << checks << \"\
    \\n\";\n        abort();\n    }\n}\n\nbool tubeoracle(G a) {\n    bool empty =\
    \ true;\n    for (int i = 0; i < int(a.size()); i++)\n        if (!a[i].empty())\
    \ {\n            empty = false;\n            for (int j = 0; j < i; j++)\n   \
    \             if (!a[j].empty() && a[i][0] == a[j][0]) {\n                   \
    \ G b = a;\n                    b[i].erase(b[i].begin());\n                  \
    \  b[j].erase(b[j].begin());\n                    if (tubeoracle(b))\n       \
    \                 return true;\n                }\n        }\n    return empty;\n\
    }\nG pour(G t, int i, int j, int cap) {\n    if (i == j || t[i].empty() || int(t[j].size())\
    \ == cap ||\n        (!t[j].empty() && t[i].back() != t[j].back()))\n        return\
    \ t;\n    int c = t[i].back(), num = 0;\n    for (auto k = t[i].rbegin(); k !=\
    \ t[i].rend() && *k == c; ++k)\n        ++num;\n    num = min(num, cap - int(t[j].size()));\n\
    \    t[i].resize(t[i].size() - num);\n    t[j].insert(t[j].end(), num, c);\n \
    \   return t;\n}\nvoid tubes() {\n    V c{0, 0, 1, 1, 2, 2};\n    do {\n     \
    \   for (int a = 0; a <= 6; a++)\n            for (int b = a; b <= 6; b++) {\n\
    \                G p{V(c.begin(), c.begin() + a), V(c.begin() + a, c.begin() +\
    \ b),\n                    V(c.begin() + b, c.end())};\n                auto out\
    \ = tube_pair_unload(p, 3);\n                ok(bool(out) == tubeoracle(p));\n\
    \                if (out) {\n                    for (auto [x, y] : *out) {\n\
    \                        ok(x != y && !p[x].empty() && !p[y].empty() && p[x][0]\
    \ == p[y][0]);\n                        p[x].erase(p[x].begin());\n          \
    \              p[y].erase(p[y].begin());\n                    }\n            \
    \        ok(p == G(3));\n                }\n            }\n    } while (next_permutation(c.begin(),\
    \ c.end()));\n    set<G> states;\n    V e{0, 0, 1, 1};\n    do {\n        for\
    \ (int a = 0; a <= 2; ++a)\n            for (int b = a; b <= 4 && b - a <= 2;\
    \ ++b)\n                if (4 - b <= 2)\n                    states.insert({V(e.begin(),\
    \ e.begin() + a), V(e.begin() + a, e.begin() + b),\n                         \
    \          V(e.begin() + b, e.end())});\n    } while (next_permutation(e.begin(),\
    \ e.end()));\n    for (auto &p : states) {\n        map<G, int> d{{p, 0}};\n \
    \       vector<G> cur{p};\n        for (size_t h = 0; h < cur.size(); ++h)\n \
    \           for (int a = 0; a < 3; ++a)\n                for (int b = 0; b < 3;\
    \ ++b) {\n                    auto t = pour(cur[h], a, b, 2);\n              \
    \      if (d.emplace(t, d[cur[h]] + 1).second)\n                        cur.push_back(t);\n\
    \                }\n        for (auto &q : states) {\n            auto ans = color_pour_puzzle(p,\
    \ q, 2);\n            ok(bool(ans) == d.contains(q));\n            if (ans) {\n\
    \                G s = p;\n                ok(int(ans->size()) == d[q]);\n   \
    \             for (auto [a, b] : *ans) {\n                    auto t = pour(s,\
    \ a, b, 2);\n                    ok(s != t);\n                    s = t;\n   \
    \             }\n                ok(s == q);\n            }\n        }\n    }\n\
    \    bool limit = false;\n    try {\n        (void)color_pour_puzzle(G{{0}, {1},\
    \ {}}, G{{}, {1}, {0}}, 1, 1);\n    } catch (const length_error &) {\n       \
    \ limit = true;\n    }\n    ok(limit);\n}\nvoid graphs(mt19937 &r) {\n    for\
    \ (int it = 0; it < 2800; ++it) {\n        int n = 1 + r() % 6;\n        G g(n);\n\
    \        vector<E> e;\n        for (int i = 0; i < n; ++i)\n            for (int\
    \ j = 0; j < n; ++j)\n                if (r() % 4 == 0) {\n                  \
    \  g[i].push_back(j);\n                    if (i < j)\n                      \
    \  e.emplace_back(i, j);\n                }\n        V p(n), q(n);\n        for\
    \ (int &i : p)\n            i = r() % 2;\n        for (int &i : q)\n         \
    \   i = r() % 2;\n        auto seeds = flood_seed_completion(g, p, q);\n     \
    \   int best = 99;\n        for (int a = 0; a < 1 << n; ++a) {\n            auto\
    \ reached = p;\n            for (int v = 0; v < n; ++v)\n                if (a\
    \ >> v & 1)\n                    reached[v] = 1;\n            for (int k = 0;\
    \ k < n; ++k)\n                for (int v = 0; v < n; ++v)\n                 \
    \   if (reached[v])\n                        for (int u : g[v])\n            \
    \                reached[u] = 1;\n            if (reached == q)\n            \
    \    best = min(best, popcount(unsigned(a)));\n        }\n        ok((seeds ?\
    \ int(seeds->size()) : 99) == best);\n        if (seeds) {\n            V x =\
    \ p;\n            for (int v : *seeds)\n                x[v] = 1;\n          \
    \  for (int k = 0; k < n; ++k)\n                for (int v = 0; v < n; ++v)\n\
    \                    if (x[v])\n                        for (int u : g[v])\n \
    \                           x[u] = 1;\n            ok(x == q);\n        }\n  \
    \      int s = r() % n, t = r() % n;\n        vector<pair<V, int>> z{{p, s}};\n\
    \        map<pair<V, int>, int> dist{{z[0], 0}};\n        for (size_t h = 0; h\
    \ < z.size(); ++h) {\n            auto [x, v] = z[h];\n            for (int u\
    \ : g[v]) {\n                auto y = x;\n                y[u] ^= 1;\n       \
    \         pair<V, int> k{y, u};\n                if (dist.emplace(k, dist[z[h]]\
    \ + 1).second)\n                    z.push_back(k);\n            }\n        }\n\
    \        auto path = lamp_toggle_walk(g, p, q, s, t);\n        ok(bool(path) ==\
    \ dist.contains({q, t}));\n        if (path) {\n            ok(path->front() ==\
    \ s && path->back() == t && int(path->size()) == dist[{q, t}] + 1);\n        \
    \    auto x = p;\n            for (size_t h = 1; h < path->size(); ++h) {\n  \
    \              int u = (*path)[h - 1], v = (*path)[h];\n                ok(find(g[u].begin(),\
    \ g[u].end(), v) != g[u].end());\n                x[v] ^= 1;\n            }\n\
    \            ok(x == q);\n        }\n        for (int &i : p)\n            i =\
    \ r() % 3;\n        for (int &i : q)\n            i = r() % 3;\n        bool can\
    \ = false;\n        for (int a = 0; a < 1 << e.size(); ++a) {\n            V x\
    \ = p, used(n);\n            bool good = true;\n            for (int i = 0; i\
    \ < int(e.size()); ++i)\n                if (a >> i & 1) {\n                 \
    \   auto [u, v] = e[i];\n                    if (used[u]++ || used[v]++)\n   \
    \                     good = false;\n                    swap(x[u], x[v]);\n \
    \               }\n            can |= good && x == q;\n        }\n        auto\
    \ rem = graph_one_round_swaps(p, q, e);\n        ok(bool(rem) == can);\n     \
    \   if (rem) {\n            V used(n);\n            for (int id : *rem) {\n  \
    \              auto [u, v] = e[id];\n                ok(!used[u]++ && !used[v]++);\n\
    \                swap(p[u], p[v]);\n            }\n            ok(p == q);\n \
    \       }\n        // Independent exact-front time simulation, retaining each\
    \ possible time, not shortest-hop\n        // distances.\n        int T = 1 +\
    \ r() % 5, phase = 1 + r() % 4;\n        set<int> reach{s};\n        int cnt =\
    \ 0;\n        optional<U> ans;\n        U time = 0;\n        for (int h = 0; h\
    \ <= 3 * n + 3; ++h) {\n            if (reach.contains(t) && ++cnt == 2) {\n \
    \               ans = time;\n                break;\n            }\n         \
    \   while ((time / phase) % 2)\n                ++time;\n            time += T;\n\
    \            set<int> next;\n            for (int v : reach)\n               \
    \ for (int u : g[v])\n                    next.insert(u);\n            reach =\
    \ next;\n        }\n        ok(ans == signal_second_arrival(g, s, t, T, phase));\n\
    \    }\n}\nvoid linear(mt19937 &r) {\n    for (int it = 0; it < 6500; ++it) {\n\
    \        int n = r() % 7, s = int(r() % 9) - 4;\n        vector<E> ranges;\n \
    \       V dp(11, 999), ndp;\n        dp[s + 5] = 0;\n        for (int i = 0; i\
    \ < n; ++i) {\n            int a = int(r() % 11) - 5, b = int(r() % 11) - 5;\n\
    \            if (a > b)\n                swap(a, b);\n            ranges.emplace_back(a,\
    \ b);\n            ndp.assign(11, 999);\n            for (int j = a; j <= b; ++j)\n\
    \                for (int k = -5; k <= 5; ++k)\n                    ndp[j + 5]\
    \ = min(ndp[j + 5], max(dp[k + 5], abs(k - j)));\n            swap(dp, ndp);\n\
    \        }\n        auto plan = interval_waypoint_leaps(s, ranges);\n        ok(plan.step\
    \ == *min_element(dp.begin(), dp.end()));\n        I here = s;\n        for (int\
    \ i = 0; i < n; ++i) {\n            I x = plan.positions[i];\n            ok(x\
    \ >= ranges[i].first && x <= ranges[i].second && abs(here - x) <= plan.step);\n\
    \            here = x;\n        }\n        int m = 1 + r() % 16;\n        V lab(m);\n\
    \        for (int &x : lab)\n            x = r() % 5;\n        int a = r() % m,\
    \ b = r() % m;\n        V d(m, 125), qs{a};\n        d[a] = 0;\n        for (size_t\
    \ i = 0; i < qs.size(); i++)\n            for (int j = 0; j < m; j++)\n      \
    \          if ((abs(qs[i] - j) == 1 || lab[qs[i]] == lab[j]) && d[j] == 125) {\n\
    \                    d[j] = d[qs[i]] + 1;\n                    qs.push_back(j);\n\
    \                }\n        auto path = same_label_transit(lab, a, b);\n     \
    \   ok(path.front() == a && path.back() == b && int(path.size()) == d[b] + 1);\n\
    \        for (size_t i = 1; i < path.size(); i++)\n            ok(abs(path[i]\
    \ - path[i - 1]) == 1 || lab[path[i]] == lab[path[i - 1]]);\n        V buses,\
    \ pass;\n        for (int i = 0; i < 8; ++i) {\n            if (r() % 4 == 0)\n\
    \                buses.push_back(i);\n            if (r() % 3 == 0)\n        \
    \        pass.push_back(i);\n        }\n        int cap = 1 + r() % 3, first =\
    \ r() % 3;\n        optional<I> best;\n        for (int x = first; x < 8; ++x)\n\
    \            if (!binary_search(pass.begin(), pass.end(), x)) {\n            \
    \    auto ppl = pass;\n                ppl.push_back(x);\n                sort(ppl.begin(),\
    \ ppl.end());\n                size_t idx = 0;\n                bool boarded =\
    \ false;\n                for (int tm : buses)\n                    for (int j\
    \ = 0; j < cap && idx < ppl.size() && ppl[idx] <= tm; ++j)\n                 \
    \       boarded |= ppl[idx++] == x;\n                if (boarded)\n          \
    \          best = x;\n            }\n        ok(latest_passenger_boarding(buses,\
    \ pass, cap, first) == best);\n    }\n    map<V, pair<I, I>> memo;\n    function<pair<I,\
    \ I>(V)> f = [&](V x) -> pair<I, I> {\n        if (memo.contains(x))\n       \
    \     return memo[x];\n        if (x.back() - x.front() + 1 == int(x.size()))\n\
    \            return {0, 0};\n        I lo = 999, hi = -1;\n        for (int end\
    \ : {0, int(x.size()) - 1}) {\n            auto y = x;\n            y.erase(y.begin()\
    \ + end);\n            for (int j = y.front() + 1; j < y.back(); ++j)\n      \
    \          if (!binary_search(y.begin(), y.end(), j)) {\n                    auto\
    \ z = y;\n                    z.insert(lower_bound(z.begin(), z.end(), j), j);\n\
    \                    auto [a, b] = f(z);\n                    lo = min(lo, a +\
    \ 1);\n                    hi = max(hi, b + 1);\n                }\n        }\n\
    \        return memo[x] = {lo, hi};\n    };\n    for (unsigned x = 0; x < 1U <<\
    \ 12; ++x)\n        if (popcount(x) >= 3) {\n            V s;\n            for\
    \ (int i = 0; i < 12; ++i)\n                if (x >> i & 1)\n                \
    \    s.push_back(i);\n            ok(end_stone_packing(s) == f(s));\n        }\n\
    }\nint main() {\n    mt19937 r(791);\n    tubes();\n    graphs(r);\n    linear(r);\n\
    \    cout << \"transport VII: \" << checks << \" checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/TubePairUnload.hpp\"\n#include \"../../daily/algorithm/ColorPourPuzzle.hpp\"\
    \n#include \"../../daily/algorithm/GraphOneRoundSwaps.hpp\"\n#include \"../../daily/algorithm/LampToggleWalk.hpp\"\
    \n#include \"../../daily/algorithm/FloodSeedCompletion.hpp\"\n#include \"../../daily/algorithm/IntervalWaypointLeaps.hpp\"\
    \n#include \"../../daily/algorithm/EndStonePacking.hpp\"\n#include \"../../daily/algorithm/SameLabelTransit.hpp\"\
    \n#include \"../../daily/algorithm/SignalSecondArrival.hpp\"\n#include \"../../daily/algorithm/LatestPassengerBoarding.hpp\"\
    \n#include <iostream>\n#include <set>\n#include <map>\n#include <queue>\n#include\
    \ <numeric>\n#include <cstdlib>\n#include <random>\n#include <bit>\n#include <functional>\n\
    using namespace std;\nusing namespace eez::daily;\nusing V = vector<int>;\nusing\
    \ G = vector<V>;\nusing E = pair<int, int>;\nusing I = int64_t;\nusing U = uint64_t;\n\
    long long checks = 0;\nvoid ok(bool x) {\n    ++checks;\n    if (!x) {\n     \
    \   cerr << \"failure at \" << checks << \"\\n\";\n        abort();\n    }\n}\n\
    \nbool tubeoracle(G a) {\n    bool empty = true;\n    for (int i = 0; i < int(a.size());\
    \ i++)\n        if (!a[i].empty()) {\n            empty = false;\n           \
    \ for (int j = 0; j < i; j++)\n                if (!a[j].empty() && a[i][0] ==\
    \ a[j][0]) {\n                    G b = a;\n                    b[i].erase(b[i].begin());\n\
    \                    b[j].erase(b[j].begin());\n                    if (tubeoracle(b))\n\
    \                        return true;\n                }\n        }\n    return\
    \ empty;\n}\nG pour(G t, int i, int j, int cap) {\n    if (i == j || t[i].empty()\
    \ || int(t[j].size()) == cap ||\n        (!t[j].empty() && t[i].back() != t[j].back()))\n\
    \        return t;\n    int c = t[i].back(), num = 0;\n    for (auto k = t[i].rbegin();\
    \ k != t[i].rend() && *k == c; ++k)\n        ++num;\n    num = min(num, cap -\
    \ int(t[j].size()));\n    t[i].resize(t[i].size() - num);\n    t[j].insert(t[j].end(),\
    \ num, c);\n    return t;\n}\nvoid tubes() {\n    V c{0, 0, 1, 1, 2, 2};\n   \
    \ do {\n        for (int a = 0; a <= 6; a++)\n            for (int b = a; b <=\
    \ 6; b++) {\n                G p{V(c.begin(), c.begin() + a), V(c.begin() + a,\
    \ c.begin() + b),\n                    V(c.begin() + b, c.end())};\n         \
    \       auto out = tube_pair_unload(p, 3);\n                ok(bool(out) == tubeoracle(p));\n\
    \                if (out) {\n                    for (auto [x, y] : *out) {\n\
    \                        ok(x != y && !p[x].empty() && !p[y].empty() && p[x][0]\
    \ == p[y][0]);\n                        p[x].erase(p[x].begin());\n          \
    \              p[y].erase(p[y].begin());\n                    }\n            \
    \        ok(p == G(3));\n                }\n            }\n    } while (next_permutation(c.begin(),\
    \ c.end()));\n    set<G> states;\n    V e{0, 0, 1, 1};\n    do {\n        for\
    \ (int a = 0; a <= 2; ++a)\n            for (int b = a; b <= 4 && b - a <= 2;\
    \ ++b)\n                if (4 - b <= 2)\n                    states.insert({V(e.begin(),\
    \ e.begin() + a), V(e.begin() + a, e.begin() + b),\n                         \
    \          V(e.begin() + b, e.end())});\n    } while (next_permutation(e.begin(),\
    \ e.end()));\n    for (auto &p : states) {\n        map<G, int> d{{p, 0}};\n \
    \       vector<G> cur{p};\n        for (size_t h = 0; h < cur.size(); ++h)\n \
    \           for (int a = 0; a < 3; ++a)\n                for (int b = 0; b < 3;\
    \ ++b) {\n                    auto t = pour(cur[h], a, b, 2);\n              \
    \      if (d.emplace(t, d[cur[h]] + 1).second)\n                        cur.push_back(t);\n\
    \                }\n        for (auto &q : states) {\n            auto ans = color_pour_puzzle(p,\
    \ q, 2);\n            ok(bool(ans) == d.contains(q));\n            if (ans) {\n\
    \                G s = p;\n                ok(int(ans->size()) == d[q]);\n   \
    \             for (auto [a, b] : *ans) {\n                    auto t = pour(s,\
    \ a, b, 2);\n                    ok(s != t);\n                    s = t;\n   \
    \             }\n                ok(s == q);\n            }\n        }\n    }\n\
    \    bool limit = false;\n    try {\n        (void)color_pour_puzzle(G{{0}, {1},\
    \ {}}, G{{}, {1}, {0}}, 1, 1);\n    } catch (const length_error &) {\n       \
    \ limit = true;\n    }\n    ok(limit);\n}\nvoid graphs(mt19937 &r) {\n    for\
    \ (int it = 0; it < 2800; ++it) {\n        int n = 1 + r() % 6;\n        G g(n);\n\
    \        vector<E> e;\n        for (int i = 0; i < n; ++i)\n            for (int\
    \ j = 0; j < n; ++j)\n                if (r() % 4 == 0) {\n                  \
    \  g[i].push_back(j);\n                    if (i < j)\n                      \
    \  e.emplace_back(i, j);\n                }\n        V p(n), q(n);\n        for\
    \ (int &i : p)\n            i = r() % 2;\n        for (int &i : q)\n         \
    \   i = r() % 2;\n        auto seeds = flood_seed_completion(g, p, q);\n     \
    \   int best = 99;\n        for (int a = 0; a < 1 << n; ++a) {\n            auto\
    \ reached = p;\n            for (int v = 0; v < n; ++v)\n                if (a\
    \ >> v & 1)\n                    reached[v] = 1;\n            for (int k = 0;\
    \ k < n; ++k)\n                for (int v = 0; v < n; ++v)\n                 \
    \   if (reached[v])\n                        for (int u : g[v])\n            \
    \                reached[u] = 1;\n            if (reached == q)\n            \
    \    best = min(best, popcount(unsigned(a)));\n        }\n        ok((seeds ?\
    \ int(seeds->size()) : 99) == best);\n        if (seeds) {\n            V x =\
    \ p;\n            for (int v : *seeds)\n                x[v] = 1;\n          \
    \  for (int k = 0; k < n; ++k)\n                for (int v = 0; v < n; ++v)\n\
    \                    if (x[v])\n                        for (int u : g[v])\n \
    \                           x[u] = 1;\n            ok(x == q);\n        }\n  \
    \      int s = r() % n, t = r() % n;\n        vector<pair<V, int>> z{{p, s}};\n\
    \        map<pair<V, int>, int> dist{{z[0], 0}};\n        for (size_t h = 0; h\
    \ < z.size(); ++h) {\n            auto [x, v] = z[h];\n            for (int u\
    \ : g[v]) {\n                auto y = x;\n                y[u] ^= 1;\n       \
    \         pair<V, int> k{y, u};\n                if (dist.emplace(k, dist[z[h]]\
    \ + 1).second)\n                    z.push_back(k);\n            }\n        }\n\
    \        auto path = lamp_toggle_walk(g, p, q, s, t);\n        ok(bool(path) ==\
    \ dist.contains({q, t}));\n        if (path) {\n            ok(path->front() ==\
    \ s && path->back() == t && int(path->size()) == dist[{q, t}] + 1);\n        \
    \    auto x = p;\n            for (size_t h = 1; h < path->size(); ++h) {\n  \
    \              int u = (*path)[h - 1], v = (*path)[h];\n                ok(find(g[u].begin(),\
    \ g[u].end(), v) != g[u].end());\n                x[v] ^= 1;\n            }\n\
    \            ok(x == q);\n        }\n        for (int &i : p)\n            i =\
    \ r() % 3;\n        for (int &i : q)\n            i = r() % 3;\n        bool can\
    \ = false;\n        for (int a = 0; a < 1 << e.size(); ++a) {\n            V x\
    \ = p, used(n);\n            bool good = true;\n            for (int i = 0; i\
    \ < int(e.size()); ++i)\n                if (a >> i & 1) {\n                 \
    \   auto [u, v] = e[i];\n                    if (used[u]++ || used[v]++)\n   \
    \                     good = false;\n                    swap(x[u], x[v]);\n \
    \               }\n            can |= good && x == q;\n        }\n        auto\
    \ rem = graph_one_round_swaps(p, q, e);\n        ok(bool(rem) == can);\n     \
    \   if (rem) {\n            V used(n);\n            for (int id : *rem) {\n  \
    \              auto [u, v] = e[id];\n                ok(!used[u]++ && !used[v]++);\n\
    \                swap(p[u], p[v]);\n            }\n            ok(p == q);\n \
    \       }\n        // Independent exact-front time simulation, retaining each\
    \ possible time, not shortest-hop\n        // distances.\n        int T = 1 +\
    \ r() % 5, phase = 1 + r() % 4;\n        set<int> reach{s};\n        int cnt =\
    \ 0;\n        optional<U> ans;\n        U time = 0;\n        for (int h = 0; h\
    \ <= 3 * n + 3; ++h) {\n            if (reach.contains(t) && ++cnt == 2) {\n \
    \               ans = time;\n                break;\n            }\n         \
    \   while ((time / phase) % 2)\n                ++time;\n            time += T;\n\
    \            set<int> next;\n            for (int v : reach)\n               \
    \ for (int u : g[v])\n                    next.insert(u);\n            reach =\
    \ next;\n        }\n        ok(ans == signal_second_arrival(g, s, t, T, phase));\n\
    \    }\n}\nvoid linear(mt19937 &r) {\n    for (int it = 0; it < 6500; ++it) {\n\
    \        int n = r() % 7, s = int(r() % 9) - 4;\n        vector<E> ranges;\n \
    \       V dp(11, 999), ndp;\n        dp[s + 5] = 0;\n        for (int i = 0; i\
    \ < n; ++i) {\n            int a = int(r() % 11) - 5, b = int(r() % 11) - 5;\n\
    \            if (a > b)\n                swap(a, b);\n            ranges.emplace_back(a,\
    \ b);\n            ndp.assign(11, 999);\n            for (int j = a; j <= b; ++j)\n\
    \                for (int k = -5; k <= 5; ++k)\n                    ndp[j + 5]\
    \ = min(ndp[j + 5], max(dp[k + 5], abs(k - j)));\n            swap(dp, ndp);\n\
    \        }\n        auto plan = interval_waypoint_leaps(s, ranges);\n        ok(plan.step\
    \ == *min_element(dp.begin(), dp.end()));\n        I here = s;\n        for (int\
    \ i = 0; i < n; ++i) {\n            I x = plan.positions[i];\n            ok(x\
    \ >= ranges[i].first && x <= ranges[i].second && abs(here - x) <= plan.step);\n\
    \            here = x;\n        }\n        int m = 1 + r() % 16;\n        V lab(m);\n\
    \        for (int &x : lab)\n            x = r() % 5;\n        int a = r() % m,\
    \ b = r() % m;\n        V d(m, 125), qs{a};\n        d[a] = 0;\n        for (size_t\
    \ i = 0; i < qs.size(); i++)\n            for (int j = 0; j < m; j++)\n      \
    \          if ((abs(qs[i] - j) == 1 || lab[qs[i]] == lab[j]) && d[j] == 125) {\n\
    \                    d[j] = d[qs[i]] + 1;\n                    qs.push_back(j);\n\
    \                }\n        auto path = same_label_transit(lab, a, b);\n     \
    \   ok(path.front() == a && path.back() == b && int(path.size()) == d[b] + 1);\n\
    \        for (size_t i = 1; i < path.size(); i++)\n            ok(abs(path[i]\
    \ - path[i - 1]) == 1 || lab[path[i]] == lab[path[i - 1]]);\n        V buses,\
    \ pass;\n        for (int i = 0; i < 8; ++i) {\n            if (r() % 4 == 0)\n\
    \                buses.push_back(i);\n            if (r() % 3 == 0)\n        \
    \        pass.push_back(i);\n        }\n        int cap = 1 + r() % 3, first =\
    \ r() % 3;\n        optional<I> best;\n        for (int x = first; x < 8; ++x)\n\
    \            if (!binary_search(pass.begin(), pass.end(), x)) {\n            \
    \    auto ppl = pass;\n                ppl.push_back(x);\n                sort(ppl.begin(),\
    \ ppl.end());\n                size_t idx = 0;\n                bool boarded =\
    \ false;\n                for (int tm : buses)\n                    for (int j\
    \ = 0; j < cap && idx < ppl.size() && ppl[idx] <= tm; ++j)\n                 \
    \       boarded |= ppl[idx++] == x;\n                if (boarded)\n          \
    \          best = x;\n            }\n        ok(latest_passenger_boarding(buses,\
    \ pass, cap, first) == best);\n    }\n    map<V, pair<I, I>> memo;\n    function<pair<I,\
    \ I>(V)> f = [&](V x) -> pair<I, I> {\n        if (memo.contains(x))\n       \
    \     return memo[x];\n        if (x.back() - x.front() + 1 == int(x.size()))\n\
    \            return {0, 0};\n        I lo = 999, hi = -1;\n        for (int end\
    \ : {0, int(x.size()) - 1}) {\n            auto y = x;\n            y.erase(y.begin()\
    \ + end);\n            for (int j = y.front() + 1; j < y.back(); ++j)\n      \
    \          if (!binary_search(y.begin(), y.end(), j)) {\n                    auto\
    \ z = y;\n                    z.insert(lower_bound(z.begin(), z.end(), j), j);\n\
    \                    auto [a, b] = f(z);\n                    lo = min(lo, a +\
    \ 1);\n                    hi = max(hi, b + 1);\n                }\n        }\n\
    \        return memo[x] = {lo, hi};\n    };\n    for (unsigned x = 0; x < 1U <<\
    \ 12; ++x)\n        if (popcount(x) >= 3) {\n            V s;\n            for\
    \ (int i = 0; i < 12; ++i)\n                if (x >> i & 1)\n                \
    \    s.push_back(i);\n            ok(end_stone_packing(s) == f(s));\n        }\n\
    }\nint main() {\n    mt19937 r(791);\n    tubes();\n    graphs(r);\n    linear(r);\n\
    \    cout << \"transport VII: \" << checks << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TubePairUnload.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/ColorPourPuzzle.hpp
  - daily/algorithm/GraphOneRoundSwaps.hpp
  - daily/graph/BipartiteMatching.hpp
  - daily/algorithm/LampToggleWalk.hpp
  - daily/algorithm/FloodSeedCompletion.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/algorithm/IntervalWaypointLeaps.hpp
  - daily/algorithm/EndStonePacking.hpp
  - daily/algorithm/SameLabelTransit.hpp
  - daily/algorithm/SignalSecondArrival.hpp
  - daily/algorithm/LatestPassengerBoarding.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch07.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch07.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch07.cpp
- /library/tests/sequence_transport/batch07.cpp.html
title: tests/sequence_transport/batch07.cpp
---
