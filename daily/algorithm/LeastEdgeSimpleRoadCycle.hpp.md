---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeastEdgeSimpleRoadCycle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeastEdgeSimpleRoadCycle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeastEdgeSimpleRoadCycle.hpp.html\n\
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
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/LeastEdgeSimpleRoadCycle.hpp\"\
    \n#include <optional>\n#line 7 \"daily/algorithm/LeastEdgeSimpleRoadCycle.hpp\"\
    \n\nnamespace eez::daily {\nstruct LeastEdgeSimpleRoadCycle {\n    struct Road{int\
    \ u,v;std::int32_t weight;};struct Plan{std::int32_t weight;std::vector<int>vertices,edges;};\n\
    \    static std::optional<Plan> find(int n,std::span<const Road> roads){\n   \
    \     using namespace transport_detail;check(n>=0);int m=size(roads.size());std::vector<std::pair<int,int>>e;\n\
    \        std::vector<std::vector<std::pair<int,int>>>g(n);for(int i=0;i<m;++i){auto[u,v,w]=roads[i];(void)w;check(0<=u&&u<n&&0<=v&&v<n&&u!=v);\n\
    \            g[u].emplace_back(v,i);g[v].emplace_back(u,i);if(u>v)std::swap(u,v);e.emplace_back(u,v);}\n\
    \        auto sorted=e;std::sort(sorted.begin(),sorted.end());check(std::adjacent_find(sorted.begin(),sorted.end())==sorted.end());Lowlink\
    \ low(n,e);\n        int best=-1;for(int i=0;i<m;++i)if(!low.is_bridge[i]&&(best<0||roads[i].weight<roads[best].weight))best=i;\n\
    \        if(best<0)return {};\n        auto[s,t]=e[best];std::vector<int>par(n,-1),edge(n),q{s};par[s]=s;for(std::size_t\
    \ j=0;j<q.size()&&par[t]<0;++j)for(auto[v,id]:g[q[j]])if(id!=best&&par[v]<0){par[v]=q[j];edge[v]=id;q.push_back(v);}\n\
    \        Plan a{roads[best].weight,{}, {}};for(int v=t;v!=s;v=par[v]){a.vertices.push_back(v);a.edges.push_back(edge[v]);}a.vertices.push_back(s);a.edges.push_back(best);\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastEdgeSimpleRoadCycle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeastEdgeSimpleRoadCycle.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/Lowlink.hpp\"\n#include\
    \ <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct LeastEdgeSimpleRoadCycle\
    \ {\n    struct Road{int u,v;std::int32_t weight;};struct Plan{std::int32_t weight;std::vector<int>vertices,edges;};\n\
    \    static std::optional<Plan> find(int n,std::span<const Road> roads){\n   \
    \     using namespace transport_detail;check(n>=0);int m=size(roads.size());std::vector<std::pair<int,int>>e;\n\
    \        std::vector<std::vector<std::pair<int,int>>>g(n);for(int i=0;i<m;++i){auto[u,v,w]=roads[i];(void)w;check(0<=u&&u<n&&0<=v&&v<n&&u!=v);\n\
    \            g[u].emplace_back(v,i);g[v].emplace_back(u,i);if(u>v)std::swap(u,v);e.emplace_back(u,v);}\n\
    \        auto sorted=e;std::sort(sorted.begin(),sorted.end());check(std::adjacent_find(sorted.begin(),sorted.end())==sorted.end());Lowlink\
    \ low(n,e);\n        int best=-1;for(int i=0;i<m;++i)if(!low.is_bridge[i]&&(best<0||roads[i].weight<roads[best].weight))best=i;\n\
    \        if(best<0)return {};\n        auto[s,t]=e[best];std::vector<int>par(n,-1),edge(n),q{s};par[s]=s;for(std::size_t\
    \ j=0;j<q.size()&&par[t]<0;++j)for(auto[v,id]:g[q[j]])if(id!=best&&par[v]<0){par[v]=q[j];edge[v]=id;q.push_back(v);}\n\
    \        Plan a{roads[best].weight,{}, {}};for(int v=t;v!=s;v=par[v]){a.vertices.push_back(v);a.edges.push_back(edge[v]);}a.vertices.push_back(s);a.edges.push_back(best);\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/Lowlink.hpp
  isVerificationFile: false
  path: daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
  requiredBy:
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/batch2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
layout: document
title: "\u5168\u5358\u7D14\u9589\u8DEF\u306B\u304A\u3051\u308B\u6700\u5C0F\u8FBA\u91CD\
  \u307F\u306E\u6700\u5C0F\u5316\u3068\u9589\u8DEF\u5FA9\u5143"
---

## 問題

重み付き単純無向網が与えられる。全ての単純閉路を対象に、閉路上の最小辺重みが可能な限り小さい閉路を一つ求める。

## API

`find(n, roads)`。`Road{u,v,weight}`。0 始まりの単純無向グラフ（自己辺・平行辺なし）を渡す。閉路がない場合は `nullopt`。閉路は同じ始点を末尾に再掲しない。

## 計算量

入力の単純性検査を含め時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

辺が単純閉路の一部になれることと、橋でないことは同値。橋でない辺の中から最も軽いものを選ぶ。この一辺を禁止して両端間を BFS すれば単純な迂回路が必ずあり、元の辺で閉じた周回が目標値を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeastEdgeSimpleRoadCycle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=LeastEdgeSimpleRoadCycle;std::vector<P::Road>e{{0,1,9},{1,2,4},{2,0,7},{0,3,1}};
    auto a=P::find(4,e);assert(a && a->weight==4 && a->vertices.size()==3);
}
~~~
{% endraw %}
