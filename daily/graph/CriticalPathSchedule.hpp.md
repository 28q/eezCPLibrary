---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/CriticalPathSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CriticalPathSchedule.hpp
  bundledCode: "#line 2 \"daily/graph/CriticalPathSchedule.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CriticalPathSchedule.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/CriticalPathSchedule.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #line 11 \"daily/graph/CriticalPathSchedule.hpp\"\n\nnamespace eez::daily {\n\n\
    struct PrecedenceTask { std::uint64_t duration,release=0; };\nstruct PrecedenceLag\
    \ { int before,after; std::uint64_t lag=0; };\nstruct CriticalSchedule {\n   \
    \ std::uint64_t makespan;\n    std::vector<std::uint64_t> earliest,latest,slack;\n\
    \    std::vector<int> critical_path;\n};\n\ninline CriticalSchedule critical_path_schedule(std::span<const\
    \ PrecedenceTask> tasks,\n                                               std::span<const\
    \ PrecedenceLag> edges) {\n    using W=std::uint64_t;\n    using Id=std::size_t;\n\
    \    if (tasks.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n    \
    \    throw std::length_error(\"too many precedence tasks\");\n    const int n=static_cast<int>(tasks.size());\n\
    \    auto add=[](W a,W b) {\n        if (b>std::numeric_limits<W>::max()-a) throw\
    \ std::overflow_error(\"schedule time\");\n        return a+b;\n    };\n    std::vector<std::vector<int>>\
    \ g(n);\n    std::vector<std::vector<Id>> arcs(n);\n    for (Id i=0;i<edges.size();++i)\
    \ {\n        const auto [a,b,z]=edges[i]; (void)z;\n        if (a<0 || a>=n ||\
    \ b<0 || b>=n) throw std::out_of_range(\"precedence task\");\n        g[a].push_back(b);\
    \ arcs[a].push_back(i);\n    }\n    auto topo=topological_sort(g);\n    if (!topo.acyclic())\
    \ throw std::invalid_argument(\"cyclic precedence\");\n    CriticalSchedule out{0,std::vector<W>(n),std::vector<W>(n),std::vector<W>(n),{}};\n\
    \    std::vector<int> pred(n,-1);\n    for (int v=0;v<n;++v) out.earliest[v]=tasks[v].release;\n\
    \    int last=-1;\n    for (int u:topo.order) {\n        const W finish=add(out.earliest[u],tasks[u].duration);\n\
    \        if (last==-1 || finish>out.makespan) { out.makespan=finish; last=u; }\n\
    \        for (Id e:arcs[u]) {\n            const auto& edge=edges[e];\n      \
    \      const W start=add(finish,edge.lag);\n            if (start>out.earliest[edge.after])\
    \ { out.earliest[edge.after]=start; pred[edge.after]=u; }\n        }\n    }\n\
    \    for (auto i=topo.order.rbegin();i!=topo.order.rend();++i) {\n        const\
    \ int u=*i;\n        out.latest[u]=out.makespan-tasks[u].duration;\n        for\
    \ (Id e:arcs[u]) {\n            const auto& edge=edges[e];\n            out.latest[u]=std::min(out.latest[u],out.latest[edge.after]-edge.lag-tasks[u].duration);\n\
    \        }\n        out.slack[u]=out.latest[u]-out.earliest[u];\n    }\n    for\
    \ (int u=last;u!=-1;u=pred[u]) out.critical_path.push_back(u);\n    std::reverse(out.critical_path.begin(),out.critical_path.end());\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CriticalPathSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/CriticalPathSchedule.hpp.html\n\
    #include \"TopologicalSort.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct PrecedenceTask { std::uint64_t\
    \ duration,release=0; };\nstruct PrecedenceLag { int before,after; std::uint64_t\
    \ lag=0; };\nstruct CriticalSchedule {\n    std::uint64_t makespan;\n    std::vector<std::uint64_t>\
    \ earliest,latest,slack;\n    std::vector<int> critical_path;\n};\n\ninline CriticalSchedule\
    \ critical_path_schedule(std::span<const PrecedenceTask> tasks,\n            \
    \                                   std::span<const PrecedenceLag> edges) {\n\
    \    using W=std::uint64_t;\n    using Id=std::size_t;\n    if (tasks.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many precedence tasks\");\n    const int\
    \ n=static_cast<int>(tasks.size());\n    auto add=[](W a,W b) {\n        if (b>std::numeric_limits<W>::max()-a)\
    \ throw std::overflow_error(\"schedule time\");\n        return a+b;\n    };\n\
    \    std::vector<std::vector<int>> g(n);\n    std::vector<std::vector<Id>> arcs(n);\n\
    \    for (Id i=0;i<edges.size();++i) {\n        const auto [a,b,z]=edges[i]; (void)z;\n\
    \        if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range(\"precedence\
    \ task\");\n        g[a].push_back(b); arcs[a].push_back(i);\n    }\n    auto\
    \ topo=topological_sort(g);\n    if (!topo.acyclic()) throw std::invalid_argument(\"\
    cyclic precedence\");\n    CriticalSchedule out{0,std::vector<W>(n),std::vector<W>(n),std::vector<W>(n),{}};\n\
    \    std::vector<int> pred(n,-1);\n    for (int v=0;v<n;++v) out.earliest[v]=tasks[v].release;\n\
    \    int last=-1;\n    for (int u:topo.order) {\n        const W finish=add(out.earliest[u],tasks[u].duration);\n\
    \        if (last==-1 || finish>out.makespan) { out.makespan=finish; last=u; }\n\
    \        for (Id e:arcs[u]) {\n            const auto& edge=edges[e];\n      \
    \      const W start=add(finish,edge.lag);\n            if (start>out.earliest[edge.after])\
    \ { out.earliest[edge.after]=start; pred[edge.after]=u; }\n        }\n    }\n\
    \    for (auto i=topo.order.rbegin();i!=topo.order.rend();++i) {\n        const\
    \ int u=*i;\n        out.latest[u]=out.makespan-tasks[u].duration;\n        for\
    \ (Id e:arcs[u]) {\n            const auto& edge=edges[e];\n            out.latest[u]=std::min(out.latest[u],out.latest[edge.after]-edge.lag-tasks[u].duration);\n\
    \        }\n        out.slack[u]=out.latest[u]-out.earliest[u];\n    }\n    for\
    \ (int u=last;u!=-1;u=pred[u]) out.critical_path.push_back(u);\n    std::reverse(out.critical_path.begin(),out.critical_path.end());\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/CriticalPathSchedule.hpp
  requiredBy:
  - tests/daily_graph_resilience_and_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/CriticalPathSchedule.hpp
layout: document
title: "\u5148\u884C\u5236\u7D04\u306E\u5DE5\u7A0B\u8A08\u753B\u3068\u30AF\u30EA\u30C6\
  \u30A3\u30AB\u30EB\u30D1\u30B9"
---

作業時間・解禁時刻のある作業と先行制約に対し、最短完了時刻、各作業を開始できる最早・最遅時刻、およびクリティカルパスを求める。

作業員数などの同時実行制限はない。各先行制約は前の作業が終わってから次の作業までに必要な待ち時間を指定する。作業番号は $0$ 始まり。時刻は `uint64_t` で、必要な時刻が表現範囲を超えると `std::overflow_error`。
先行制約に閉路があれば `std::invalid_argument`、制約の端点が範囲外なら `std::out_of_range`。同じ二作業間に複数の制約があれば、すべて満たす。所要時間・解禁時刻・待ち時間はいずれも $0$ を許す。

## 問題例

各工程に所要時間と依存関係がある。プロジェクトの最短納期、遅れると納期が遅れる工程、および各工程の余裕を調べる。

## API

`critical_path_schedule(tasks, edges)`。作業は `PrecedenceTask{duration,release}`、制約は `PrecedenceLag{before,after,lag}`。
- `makespan`：全作業を終える最短時刻。作業がなければ $0$。
- `earliest`、`latest`、`slack`：作業ごとの最早開始・最短完了時刻を守る最遅開始・その差。
- `critical_path`：最短完了時刻を決める鎖の作業 ID を時系列順で返す。最初の作業は自身の解禁時刻に始まり、後続は最早開始を決めた先行制約でつながる。作業がある限り、全時刻が $0$ でも空にはならない。
  同点の鎖はすべて列挙せず、平行な先行制約の辺番号は返しません。作業がなければ空です。

## 計算量

時間・領域 $O(N+M)$。トポロジカル順に最早開始を、逆順に最遅開始を計算する。前を選んだ情報から一つのクリティカルパスを復元できる。

```cpp
#include "daily/graph/CriticalPathSchedule.hpp"
int main() {
    std::vector<eez::daily::PrecedenceTask> t={ {4,2},{5,0} };
    std::vector<eez::daily::PrecedenceLag> e={ {0,1,1} };
    auto a=eez::daily::critical_path_schedule(t,e);
    return !(a.makespan==12 && a.earliest[1]==7 && a.slack[0]==0);
}
```
