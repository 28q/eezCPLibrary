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
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
  bundledCode: "#line 2 \"daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp.html\n\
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
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp\"\
    \n\nnamespace eez::daily {\nstruct UnavoidableRoadTrip{int from,to;std::vector<std::size_t>\
    \ required;};\ninline UnavoidableRoadTrip most_unavoidable_roads_between_stations(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>0);Lowlink\
    \ low(n,edges);int k=size(low.groups.size());\n    std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ g(k);for(auto[a,b,i]:low.bridge_forest){g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \    std::vector<int> p;std::vector<std::size_t> used(k);\n    auto far=[&](int\
    \ s){p.assign(k,-1);p[s]=s;std::vector<int> q{s};for(std::size_t j=0;j<q.size();++j)for(auto[u,i]:g[q[j]])if(p[u]<0){p[u]=q[j];used[u]=i;q.push_back(u);}\n\
    \        check(q.size()==low.groups.size());return q.back();};\n    int a=far(0),b=far(a);UnavoidableRoadTrip\
    \ ans{low.groups[a].front(),low.groups[b].front(),{}};\n    if(a==b && n>1)ans.to=low.groups[a][1];\n\
    \    for(int v=b;v!=a;v=p[v])ans.required.push_back(used[v]);\n    std::reverse(ans.required.begin(),ans.required.end());return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/Lowlink.hpp\"\n#include\
    \ <utility>\n\nnamespace eez::daily {\nstruct UnavoidableRoadTrip{int from,to;std::vector<std::size_t>\
    \ required;};\ninline UnavoidableRoadTrip most_unavoidable_roads_between_stations(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>0);Lowlink\
    \ low(n,edges);int k=size(low.groups.size());\n    std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ g(k);for(auto[a,b,i]:low.bridge_forest){g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \    std::vector<int> p;std::vector<std::size_t> used(k);\n    auto far=[&](int\
    \ s){p.assign(k,-1);p[s]=s;std::vector<int> q{s};for(std::size_t j=0;j<q.size();++j)for(auto[u,i]:g[q[j]])if(p[u]<0){p[u]=q[j];used[u]=i;q.push_back(u);}\n\
    \        check(q.size()==low.groups.size());return q.back();};\n    int a=far(0),b=far(a);UnavoidableRoadTrip\
    \ ans{low.groups[a].front(),low.groups[b].front(),{}};\n    if(a==b && n>1)ans.to=low.groups[a][1];\n\
    \    for(int v=b;v!=a;v=p[v])ans.required.push_back(used[v]);\n    std::reverse(ans.required.begin(),ans.required.end());return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/Lowlink.hpp
  isVerificationFile: false
  path: daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
  requiredBy:
  - tests/sequence_transport/official2_22.cpp
  - tests/sequence_transport/batch2_22.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
layout: document
title: "\u4E8C\u99C5\u9593\u3067\u907F\u3051\u3088\u3046\u306E\u306A\u3044\u9053\u8DEF\
  \u306E\u6700\u5927\u672C\u6570"
---

## 問題

無向連結道路網から二駅を選ぶ。二駅を結ぶ全ての経路が必ず使う道路の本数を最大化し、その二駅を返す。

## API

`most_unavoidable_roads_between_stations(n,edges)`。無向・連結、$N\ge1$。自己ループや並行辺も可。始終点を区別できる $N\ge2$ では異なる二駅を返す。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

必ず通る辺は橋に限られる。橋を除いて連結な駅をまとめると、橋が作る木での距離が元の二駅間の必通道路数になる。木の直径を二回の探索で求め、親辺をたどれば最多の道路と端点を再現できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=most_unavoidable_roads_between_stations(4,{{0,1},{1,2},{2,0},{2,3}});
    assert((z.required==std::vector<std::size_t>{3}));
}
~~~
{% endraw %}
