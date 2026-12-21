---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_reduction_and_timetable.cpp
    title: tests/daily_reduction_and_timetable.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DAGTransitiveReduction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGTransitiveReduction.hpp
  bundledCode: "#line 2 \"daily/graph/DAGTransitiveReduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGTransitiveReduction.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DAGTransitiveReduction.hpp\"\
    \n#include <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#line 12 \"daily/graph/DAGTransitiveReduction.hpp\"\n\nnamespace\
    \ eez::daily {\n\ninline std::optional<std::vector<std::size_t>> dag_transitive_reduction(\n\
    \    int n,std::span<const std::pair<int,int>> edges) {\n    using Id=std::size_t;\n\
    \    using Word=std::uint64_t;\n    if(n<0) throw std::invalid_argument(\"negative\
    \ DAG vertex count\");\n    std::vector<std::vector<int>> g(n);\n    std::vector<std::vector<Id>>\
    \ outgoing(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v]=edges[i];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"DAG endpoint\"\
    );\n        g[u].push_back(v);outgoing[u].push_back(i);\n    }\n    const auto\
    \ topo=topological_sort(g);\n    if(!topo.acyclic()) return std::nullopt;\n  \
    \  std::vector<int> number(n);\n    for(int i=0;i<n;++i) number[topo.order[i]]=i;\n\
    \    std::vector<int> indegree(n);\n    for(auto& row:outgoing) {\n        std::sort(row.begin(),row.end(),[&](Id\
    \ a,Id b) {\n            return std::pair{number[edges[a].second],a}<std::pair{number[edges[b].second],b};\n\
    \        });\n        row.erase(std::unique(row.begin(),row.end(),[&](Id a,Id\
    \ b) {\n            return edges[a].second==edges[b].second;\n        }),row.end());\n\
    \        for(auto e:row) ++indegree[edges[e].second];\n    }\n    std::vector<bool>\
    \ keep(edges.size()),candidate(n);\n    for(const auto& row:outgoing) for(Id id:row)\
    \ {\n        const int v=edges[id].second;\n        if(row.size()==1 || indegree[v]==1)\
    \ keep[id]=true;\n        else candidate[v]=true;\n    }\n    std::vector<int>\
    \ targets;\n    for(int v:topo.order) if(candidate[v]) targets.push_back(v);\n\
    \    std::vector<Word> mask(n),reach(n);\n    // A direct successor can be an\
    \ alternate path only if its topological rank is earlier.\n    for(Id base=0;base<targets.size();base+=64)\
    \ {\n        const Id width=std::min(Id{64},targets.size()-base);\n        for(Id\
    \ j=0;j<width;++j) mask[targets[base+j]]=Word{1}<<j;\n        for(auto it=topo.order.rbegin();it!=topo.order.rend();++it)\
    \ {\n            const int u=*it;\n            Word seen=0;\n            for(Id\
    \ id:outgoing[u]) {\n                const int v=edges[id].second;\n         \
    \       if(mask[v] && !(seen&mask[v])) keep[id]=true;\n                seen|=reach[v];\n\
    \            }\n            reach[u]=seen|mask[u];\n        }\n        for(Id\
    \ j=0;j<width;++j) mask[targets[base+j]]=0;\n    }\n    std::vector<Id> result;\n\
    \    for(Id i=0;i<keep.size();++i) if(keep[i]) result.push_back(i);\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGTransitiveReduction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DAGTransitiveReduction.hpp.html\n\
    #include \"TopologicalSort.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ninline std::optional<std::vector<std::size_t>>\
    \ dag_transitive_reduction(\n    int n,std::span<const std::pair<int,int>> edges)\
    \ {\n    using Id=std::size_t;\n    using Word=std::uint64_t;\n    if(n<0) throw\
    \ std::invalid_argument(\"negative DAG vertex count\");\n    std::vector<std::vector<int>>\
    \ g(n);\n    std::vector<std::vector<Id>> outgoing(n);\n    for(Id i=0;i<edges.size();++i)\
    \ {\n        auto [u,v]=edges[i];\n        if(u<0 || u>=n || v<0 || v>=n) throw\
    \ std::out_of_range(\"DAG endpoint\");\n        g[u].push_back(v);outgoing[u].push_back(i);\n\
    \    }\n    const auto topo=topological_sort(g);\n    if(!topo.acyclic()) return\
    \ std::nullopt;\n    std::vector<int> number(n);\n    for(int i=0;i<n;++i) number[topo.order[i]]=i;\n\
    \    std::vector<int> indegree(n);\n    for(auto& row:outgoing) {\n        std::sort(row.begin(),row.end(),[&](Id\
    \ a,Id b) {\n            return std::pair{number[edges[a].second],a}<std::pair{number[edges[b].second],b};\n\
    \        });\n        row.erase(std::unique(row.begin(),row.end(),[&](Id a,Id\
    \ b) {\n            return edges[a].second==edges[b].second;\n        }),row.end());\n\
    \        for(auto e:row) ++indegree[edges[e].second];\n    }\n    std::vector<bool>\
    \ keep(edges.size()),candidate(n);\n    for(const auto& row:outgoing) for(Id id:row)\
    \ {\n        const int v=edges[id].second;\n        if(row.size()==1 || indegree[v]==1)\
    \ keep[id]=true;\n        else candidate[v]=true;\n    }\n    std::vector<int>\
    \ targets;\n    for(int v:topo.order) if(candidate[v]) targets.push_back(v);\n\
    \    std::vector<Word> mask(n),reach(n);\n    // A direct successor can be an\
    \ alternate path only if its topological rank is earlier.\n    for(Id base=0;base<targets.size();base+=64)\
    \ {\n        const Id width=std::min(Id{64},targets.size()-base);\n        for(Id\
    \ j=0;j<width;++j) mask[targets[base+j]]=Word{1}<<j;\n        for(auto it=topo.order.rbegin();it!=topo.order.rend();++it)\
    \ {\n            const int u=*it;\n            Word seen=0;\n            for(Id\
    \ id:outgoing[u]) {\n                const int v=edges[id].second;\n         \
    \       if(mask[v] && !(seen&mask[v])) keep[id]=true;\n                seen|=reach[v];\n\
    \            }\n            reach[u]=seen|mask[u];\n        }\n        for(Id\
    \ j=0;j<width;++j) mask[targets[base+j]]=0;\n    }\n    std::vector<Id> result;\n\
    \    for(Id i=0;i<keep.size();++i) if(keep[i]) result.push_back(i);\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/DAGTransitiveReduction.hpp
  requiredBy:
  - tests/daily_reduction_and_timetable.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DAGTransitiveReduction.hpp
layout: document
title: "DAG \u306E\u63A8\u79FB\u7C21\u7D04 (DAGTransitiveReduction)"
---

有向非巡回グラフが与えられる。頂点間の到達可能性を変えずに残す最小の辺集合を求める。

## 問題例

作業間の依存関係から、他の作業を経由すれば分かる冗長な先行制約を取り除く。

## API

- `dag_transitive_reduction(n,edges)`: 頂点数と有向辺の端点列を渡す。
- 自己ループを含む閉路があれば `nullopt`。DAG なら残す入力辺 ID を昇順で返す。辺がなければ成功した空列であり、失敗とは異なる。
- 平行辺は同じ到達可能性を持つため、残すなら元の ID が最小の一辺。重みは対象外。負の頂点数は std::invalid_argument、範囲外の端点は std::out_of_range。推移簡約は照会用の到達行列や経路を返さない。

## 計算量

時間 $O((N+M)(1+\lceil K/64\rceil)+M\log(M+2))$、領域 $O(N+M)$。
$N,M$ は頂点数・入力辺数。閉路があれば入力検査とトポロジカルソートまでを $O(N+M)$ 時間で行い、簡約のための整列・伝播はしません。$K$ は平行辺を除いた後、入次数が 2 以上で、出次数が 2 以上の頂点から入辺を持つ頂点数です。$K=0$ ならビット伝播は行いません。 C++20、AVX2 不要です。

終点をトポロジカル順に見て、すでに検討した出辺を通って到達可能ならその出辺を除く。到達状況を 64 終点ずつまとめて伝播する。

```cpp
#include "daily/graph/DAGTransitiveReduction.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{ {0, 1}, {0, 2}, {1, 2}, {0, 1} };
    const auto reduced = dag_transitive_reduction(3, e);
    assert((reduced == std::vector<std::size_t>{0, 2}));
}
```
