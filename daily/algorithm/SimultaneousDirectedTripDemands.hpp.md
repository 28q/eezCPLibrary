---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousDirectedTripDemands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousDirectedTripDemands.hpp
  bundledCode: "#line 2 \"daily/algorithm/SimultaneousDirectedTripDemands.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousDirectedTripDemands.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/Lowlink.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n#line 4\
    \ \"daily/graph/Lowlink.hpp\"\n#include <cstddef>\n#line 7 \"daily/graph/Lowlink.hpp\"\
    \n#include <utility>\n#line 9 \"daily/graph/Lowlink.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct Lowlink {\n    struct Bridge { int from_component, to_component;\
    \ std::size_t edge_id; };\n    std::vector<int> order, low, component;\n    std::vector<bool>\
    \ articulation, is_bridge;\n    std::vector<std::vector<int>> groups;\n    std::vector<Bridge>\
    \ bridge_forest;\n\n    Lowlink(int n, std::span<const std::pair<int, int>> edges)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n\
    \        using Size = std::size_t;\n        const Size no_edge = edges.size();\n\
    \        std::vector<std::vector<Size>> adj(n);\n        for (Size i = 0; i <\
    \ edges.size(); ++i) {\n            auto [u, v] = edges[i];\n            if (u\
    \ < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"lowlink vertex\"\
    );\n            adj[u].push_back(i); adj[v].push_back(i);\n        }\n       \
    \ const auto other = [&](int v, Size i) {\n            auto [a, b] = edges[i];\n\
    \            return v == a ? b : a;\n        };\n        order.assign(n, -1);\
    \ low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/tree/OfflineLCA.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#line\
    \ 9 \"daily/tree/OfflineLCA.hpp\"\n\nnamespace eez::daily {\n\n// Parent -1 denotes\
    \ a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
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
    \ ans;\n}\n}  // namespace eez::daily\n#line 6 \"daily/algorithm/SimultaneousDirectedTripDemands.hpp\"\
    \n#include <optional>\n#line 8 \"daily/algorithm/SimultaneousDirectedTripDemands.hpp\"\
    \n\nnamespace eez::daily {\nstruct SimultaneousDirectedTripDemands {\n    using\
    \ Edge=std::pair<int,int>;\n    static std::optional<std::vector<Edge>> solve(int\
    \ n,std::span<const Edge> e,std::span<const Edge> trips){\n        using namespace\
    \ transport_detail;Lowlink c(n,e);int k=size(c.groups.size());\n        std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ g(k);\n        for(auto [u,v,id]:c.bridge_forest){g[u].emplace_back(v,id);g[v].emplace_back(u,id);}\n\
    \        std::vector<int> p(k,-2),order;std::vector<std::size_t> incoming(k);\n\
    \        for(int s=0;s<k;++s)if(p[s]==-2){std::size_t l=order.size();p[s]=-1;order.push_back(s);\n\
    \            for(;l<order.size();++l){int u=order[l];for(auto [v,id]:g[u])if(v!=p[u]){p[v]=u;incoming[v]=id;order.push_back(v);}}}\n\
    \        std::vector<Edge> req;size(trips.size());\n        for(auto [u,v]:trips){check(0<=u&&u<n&&0<=v&&v<n);req.emplace_back(c.component[u],c.component[v]);}\n\
    \        auto lca=offline_lca(p,req);std::vector<long long> up(k),dn(k);\n   \
    \     for(std::size_t i=0;i<req.size();++i){auto [u,v]=req[i];int h=lca[i];if(h<0)return\
    \ {};\n            ++up[u];--up[h];++dn[v];--dn[h];}\n        std::vector<Edge>\
    \ out(e.begin(),e.end());\n        // Lowlink's DFS entry order alone cannot identify\
    \ a parallel parent edge;\n        // perform a fresh DFS within each bridgeless\
    \ part, consuming each edge ID once.\n        std::vector<std::vector<std::size_t>>\
    \ adj(n);\n        for(std::size_t i=0;i<e.size();++i)if(!c.is_bridge[i]){auto\
    \ [u,v]=e[i];adj[u].push_back(i);adj[v].push_back(i);}\n        std::vector<char>\
    \ seen(n),used(e.size());std::vector<std::size_t> pos(n);\n        for(int s=0;s<n;++s)if(!seen[s]){std::vector<int>\
    \ st{s};seen[s]=1;\n            while(!st.empty()){int u=st.back();if(pos[u]==adj[u].size()){st.pop_back();continue;}\n\
    \                auto id=adj[u][pos[u]++];if(used[id])continue;used[id]=1;auto\
    \ [a,b]=e[id];int v=(a==u?b:a);\n                out[id]={u,v};if(!seen[v]){seen[v]=1;st.push_back(v);}}}\n\
    \        for(auto i=order.rbegin();i!=order.rend();++i){int v=*i;if(p[v]<0)continue;\n\
    \            if(up[v]&&dn[v])return {};\n            auto &road=out[incoming[v]];\n\
    \            if((c.component[road.first]==v)!=(up[v]>0))std::swap(road.first,road.second);\n\
    \            up[p[v]]+=up[v];dn[p[v]]+=dn[v];\n        }\n        return out;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousDirectedTripDemands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousDirectedTripDemands.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/Lowlink.hpp\"\n#include\
    \ \"../tree/OfflineLCA.hpp\"\n#include <optional>\n#include <utility>\n\nnamespace\
    \ eez::daily {\nstruct SimultaneousDirectedTripDemands {\n    using Edge=std::pair<int,int>;\n\
    \    static std::optional<std::vector<Edge>> solve(int n,std::span<const Edge>\
    \ e,std::span<const Edge> trips){\n        using namespace transport_detail;Lowlink\
    \ c(n,e);int k=size(c.groups.size());\n        std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ g(k);\n        for(auto [u,v,id]:c.bridge_forest){g[u].emplace_back(v,id);g[v].emplace_back(u,id);}\n\
    \        std::vector<int> p(k,-2),order;std::vector<std::size_t> incoming(k);\n\
    \        for(int s=0;s<k;++s)if(p[s]==-2){std::size_t l=order.size();p[s]=-1;order.push_back(s);\n\
    \            for(;l<order.size();++l){int u=order[l];for(auto [v,id]:g[u])if(v!=p[u]){p[v]=u;incoming[v]=id;order.push_back(v);}}}\n\
    \        std::vector<Edge> req;size(trips.size());\n        for(auto [u,v]:trips){check(0<=u&&u<n&&0<=v&&v<n);req.emplace_back(c.component[u],c.component[v]);}\n\
    \        auto lca=offline_lca(p,req);std::vector<long long> up(k),dn(k);\n   \
    \     for(std::size_t i=0;i<req.size();++i){auto [u,v]=req[i];int h=lca[i];if(h<0)return\
    \ {};\n            ++up[u];--up[h];++dn[v];--dn[h];}\n        std::vector<Edge>\
    \ out(e.begin(),e.end());\n        // Lowlink's DFS entry order alone cannot identify\
    \ a parallel parent edge;\n        // perform a fresh DFS within each bridgeless\
    \ part, consuming each edge ID once.\n        std::vector<std::vector<std::size_t>>\
    \ adj(n);\n        for(std::size_t i=0;i<e.size();++i)if(!c.is_bridge[i]){auto\
    \ [u,v]=e[i];adj[u].push_back(i);adj[v].push_back(i);}\n        std::vector<char>\
    \ seen(n),used(e.size());std::vector<std::size_t> pos(n);\n        for(int s=0;s<n;++s)if(!seen[s]){std::vector<int>\
    \ st{s};seen[s]=1;\n            while(!st.empty()){int u=st.back();if(pos[u]==adj[u].size()){st.pop_back();continue;}\n\
    \                auto id=adj[u][pos[u]++];if(used[id])continue;used[id]=1;auto\
    \ [a,b]=e[id];int v=(a==u?b:a);\n                out[id]={u,v};if(!seen[v]){seen[v]=1;st.push_back(v);}}}\n\
    \        for(auto i=order.rbegin();i!=order.rend();++i){int v=*i;if(p[v]<0)continue;\n\
    \            if(up[v]&&dn[v])return {};\n            auto &road=out[incoming[v]];\n\
    \            if((c.component[road.first]==v)!=(up[v]>0))std::swap(road.first,road.second);\n\
    \            up[p[v]]+=up[v];dn[p[v]]+=dn[v];\n        }\n        return out;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/Lowlink.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: daily/algorithm/SimultaneousDirectedTripDemands.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SimultaneousDirectedTripDemands.hpp
layout: document
title: "\u6307\u5B9A\u5168\u6709\u5411\u5230\u9054\u8981\u6C42\u3092\u6E80\u305F\u3059\
  \u7121\u5411\u30B0\u30E9\u30D5\u5411\u304D\u4ED8\u3051"
---

## 問題

無向道路網の全道路に一つずつ向きを付ける。指定された出発駅から到着駅への経路が全て同時に存在する向き付けを求める。

## API

`SimultaneousDirectedTripDemands::solve(n, roads, trips)` は `optional<vector<pair<int,int>>>`。駅 0 始まり、道路と旅程はいずれも端点対。多重辺・非連結可。

## 計算量

要求数を $Q$ として時間 $O((N+M+Q)\alpha(N))$、空間 $O(N+M+Q)$。

## なぜ正しいか

橋を除いた各成分は DFS の木辺を下向き、戻り辺を上向きにすれば強連結になる。橋の森で各旅程の始点から LCA までは上向き、LCA から終点までは下向きが必須。頂点差分を子から親へ集め、橋の両方向が要求されていないことが必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SimultaneousDirectedTripDemands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2}}, q{{0,2},{2,0}};
    assert(!SimultaneousDirectedTripDemands::solve(3,e,q));
}
~~~
{% endraw %}
