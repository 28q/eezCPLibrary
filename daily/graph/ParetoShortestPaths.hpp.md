---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_pareto_and_moments.cpp
    title: tests/daily_graph_pareto_and_moments.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp
    title: verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ParetoShortestPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ParetoShortestPaths.hpp
  bundledCode: "#line 2 \"daily/graph/ParetoShortestPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ParetoShortestPaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ParetoPathEdge { int from,to; std::uint64_t\
    \ resource,cost; };\nstruct ParetoPathChoice { std::uint64_t resource,cost; std::size_t\
    \ handle; };\nstruct ParetoRoute {\n    std::uint64_t resource,cost;\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edges;\n};\n\nclass ParetoShortestPaths\
    \ {\n    using Id=std::size_t;\n    using W=std::uint64_t;\n    static constexpr\
    \ Id nil=std::numeric_limits<Id>::max();\n    struct Label { W resource,cost;\
    \ int vertex; Id prev,edge; };\n    std::vector<Label> labels_;\n    std::vector<std::map<W,Id>>\
    \ front_;\n    void check(int v) const {\n        if (v<0 || static_cast<Id>(v)>=front_.size())\
    \ throw std::out_of_range(\"Pareto path vertex\");\n    }\n    ParetoPathChoice\
    \ choice(Id id) const { return {labels_[id].resource,labels_[id].cost,id}; }\n\
    \npublic:\n    ParetoShortestPaths(int n,std::span<const ParetoPathEdge> edges,int\
    \ source,W resource_limit) {\n        if (n<0) throw std::invalid_argument(\"\
    negative Pareto path size\");\n        front_.resize(n); check(source);\n    \
    \    std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            check(edges[i].from); check(edges[i].to); adj[edges[i].from].push_back(i);\n\
    \        }\n        using Item=std::tuple<W,W,Id>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        auto offer=[&](int v,W a,W b,Id parent,Id e) {\n           \
    \ auto& f=front_[v];\n            auto where=f.lower_bound(a);\n            if\
    \ (where!=f.begin() && labels_[std::prev(where)->second].cost<=b) return;\n  \
    \          if (where!=f.end() && where->first==a && labels_[where->second].cost<=b)\
    \ return;\n            while (where!=f.end() && labels_[where->second].cost>=b)\
    \ where=f.erase(where);\n            const Id id=labels_.size();\n           \
    \ labels_.push_back({a,b,v,parent,e}); f.emplace_hint(where,a,id); queue.emplace(b,a,id);\n\
    \        };\n        offer(source,0,0,nil,nil);\n        while (!queue.empty())\
    \ {\n            auto [b,a,id]=queue.top(); queue.pop();\n            const int\
    \ u=labels_[id].vertex;\n            const auto current=front_[u].find(a);\n \
    \           if (current==front_[u].end() || current->second!=id) continue;\n \
    \           for (Id e:adj[u]) {\n                const auto& x=edges[e];\n   \
    \             if (x.resource<=resource_limit-a && x.cost<=std::numeric_limits<W>::max()-b)\n\
    \                    offer(x.to,a+x.resource,b+x.cost,id,e);\n            }\n\
    \        }\n    }\n    std::vector<ParetoPathChoice> frontier(int vertex) const\
    \ {\n        check(vertex);\n        std::vector<ParetoPathChoice> result;\n \
    \       for (auto [a,id]:front_[vertex]) { (void)a; result.push_back(choice(id));\
    \ }\n        return result;\n    }\n    std::optional<ParetoPathChoice> best_with_budget(int\
    \ vertex,W budget) const {\n        check(vertex);\n        auto it=front_[vertex].upper_bound(budget);\n\
    \        if (it==front_[vertex].begin()) return std::nullopt;\n        return\
    \ choice(std::prev(it)->second);\n    }\n    ParetoRoute route(Id handle) const\
    \ {\n        const auto& last=labels_.at(handle);\n        ParetoRoute result{last.resource,last.cost,{},{}};\n\
    \        for (Id i=handle;i!=nil;i=labels_[i].prev) {\n            result.vertices.push_back(labels_[i].vertex);\n\
    \            if (labels_[i].edge!=nil) result.edges.push_back(labels_[i].edge);\n\
    \        }\n        std::reverse(result.vertices.begin(),result.vertices.end());\n\
    \        std::reverse(result.edges.begin(),result.edges.end());\n        return\
    \ result;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ParetoShortestPaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ParetoShortestPaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ParetoPathEdge { int from,to; std::uint64_t\
    \ resource,cost; };\nstruct ParetoPathChoice { std::uint64_t resource,cost; std::size_t\
    \ handle; };\nstruct ParetoRoute {\n    std::uint64_t resource,cost;\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edges;\n};\n\nclass ParetoShortestPaths\
    \ {\n    using Id=std::size_t;\n    using W=std::uint64_t;\n    static constexpr\
    \ Id nil=std::numeric_limits<Id>::max();\n    struct Label { W resource,cost;\
    \ int vertex; Id prev,edge; };\n    std::vector<Label> labels_;\n    std::vector<std::map<W,Id>>\
    \ front_;\n    void check(int v) const {\n        if (v<0 || static_cast<Id>(v)>=front_.size())\
    \ throw std::out_of_range(\"Pareto path vertex\");\n    }\n    ParetoPathChoice\
    \ choice(Id id) const { return {labels_[id].resource,labels_[id].cost,id}; }\n\
    \npublic:\n    ParetoShortestPaths(int n,std::span<const ParetoPathEdge> edges,int\
    \ source,W resource_limit) {\n        if (n<0) throw std::invalid_argument(\"\
    negative Pareto path size\");\n        front_.resize(n); check(source);\n    \
    \    std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            check(edges[i].from); check(edges[i].to); adj[edges[i].from].push_back(i);\n\
    \        }\n        using Item=std::tuple<W,W,Id>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        auto offer=[&](int v,W a,W b,Id parent,Id e) {\n           \
    \ auto& f=front_[v];\n            auto where=f.lower_bound(a);\n            if\
    \ (where!=f.begin() && labels_[std::prev(where)->second].cost<=b) return;\n  \
    \          if (where!=f.end() && where->first==a && labels_[where->second].cost<=b)\
    \ return;\n            while (where!=f.end() && labels_[where->second].cost>=b)\
    \ where=f.erase(where);\n            const Id id=labels_.size();\n           \
    \ labels_.push_back({a,b,v,parent,e}); f.emplace_hint(where,a,id); queue.emplace(b,a,id);\n\
    \        };\n        offer(source,0,0,nil,nil);\n        while (!queue.empty())\
    \ {\n            auto [b,a,id]=queue.top(); queue.pop();\n            const int\
    \ u=labels_[id].vertex;\n            const auto current=front_[u].find(a);\n \
    \           if (current==front_[u].end() || current->second!=id) continue;\n \
    \           for (Id e:adj[u]) {\n                const auto& x=edges[e];\n   \
    \             if (x.resource<=resource_limit-a && x.cost<=std::numeric_limits<W>::max()-b)\n\
    \                    offer(x.to,a+x.resource,b+x.cost,id,e);\n            }\n\
    \        }\n    }\n    std::vector<ParetoPathChoice> frontier(int vertex) const\
    \ {\n        check(vertex);\n        std::vector<ParetoPathChoice> result;\n \
    \       for (auto [a,id]:front_[vertex]) { (void)a; result.push_back(choice(id));\
    \ }\n        return result;\n    }\n    std::optional<ParetoPathChoice> best_with_budget(int\
    \ vertex,W budget) const {\n        check(vertex);\n        auto it=front_[vertex].upper_bound(budget);\n\
    \        if (it==front_[vertex].begin()) return std::nullopt;\n        return\
    \ choice(std::prev(it)->second);\n    }\n    ParetoRoute route(Id handle) const\
    \ {\n        const auto& last=labels_.at(handle);\n        ParetoRoute result{last.resource,last.cost,{},{}};\n\
    \        for (Id i=handle;i!=nil;i=labels_[i].prev) {\n            result.vertices.push_back(labels_[i].vertex);\n\
    \            if (labels_[i].edge!=nil) result.edges.push_back(labels_[i].edge);\n\
    \        }\n        std::reverse(result.vertices.begin(),result.vertices.end());\n\
    \        std::reverse(result.edges.begin(),result.edges.end());\n        return\
    \ result;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/ParetoShortestPaths.hpp
  requiredBy:
  - tests/daily_graph_pareto_and_moments.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-shortest-path-pareto-zero-resource.test.cpp
documentation_of: daily/graph/ParetoShortestPaths.hpp
layout: document
title: "\u8CC7\u6E90\u5236\u7D04\u4ED8\u304D\u7D4C\u8DEF\u306E\u30D1\u30EC\u30FC\u30C8\
  \u6700\u77ED\u8DEF"
---

有向グラフ、始点、資源使用量の上限に対し、各到達先で非支配な $(\text{資源使用量},\text{費用})$ の組を求める。
資源と費用の両方が同じか小さく、少なくとも一方が真に小さい別の組があれば、その組は除く。

一辺の費用・資源は非負の符号なし64ビット整数。上限と型の範囲内の経路だけを扱う。同じ費用・資源の経路が複数あれば一つを保持する。始点では資源・費用とも $0$ の空経路が候補。上限・費用の `UINT64_MAX` ちょうどは有効。

## 問題例

各辺に二種類の非負コストがある有向グラフで、一方の総和の上限付きの最小費用、または両コストの非支配解集合を求める。

## API

`ParetoShortestPaths(n, edges, source, resource_limit)` に `ParetoPathEdge{from,to,resource,cost}` の列を渡す。
- `frontier(v)`：資源昇順・費用降順で非支配な `{resource,cost,handle}` のコピーを返します。到達できなければ空です。
- `best_with_budget(v,budget)`：予算以内で最小費用の要素。なければ `nullopt`。
  構築時の上限を超える予算を渡しても、それより多くの資源を使う経路は検索しません。
- `route(handle)`：返された同じインデックスのハンドルから、資源・費用と頂点列・入力辺番号列を復元する。範囲外のハンドルは `std::out_of_range`。別の索引から来た同じ整数は識別できないので使わない。

## 計算量

処理した辺遷移の数を $A$、採用したラベル総数を $R$ として構築時間 $O(N+M+(A+R)\log(R+2))$、構築時領域 $O(N+M+R)$、構築後の保持領域 $O(N+R)$。$R$ には最終的に支配されて前線から外れた採用済みラベルも含む。入力隣接リストは保存しない。頂点 $v$ の非支配点数を $F_v$ として、一覧は $O(F_v)$、予算照会は $O(\log(F_v+2))$。辺数 $L$ の経路復元は時間・追加領域とも $O(L)$。非支配点数は最悪指数的だが、各頂点の資源上限まで全配列を確保する必要はない。辺を含まない経路の復元は定数時間・領域。

```cpp
#include "daily/graph/ParetoShortestPaths.hpp"
int main() {
    std::vector<eez::daily::ParetoPathEdge> e={ {0,1,1,9},{0,1,4,2} };
    eez::daily::ParetoShortestPaths p(2,e,0,4);
    return !(p.best_with_budget(1,3)->cost==9 && p.best_with_budget(1,4)->cost==2);
}
```
