---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_forest_labeling.cpp
    title: tests/daily_forest_labeling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/ForestLabeling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/ForestLabeling.hpp
  bundledCode: "#line 2 \"daily/tree/ForestLabeling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/ForestLabeling.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nusing ForestLabelCost=std::optional<std::int64_t>;\n\
    \nstruct ForestLabelEdge {\n    int u,v;\n    std::vector<std::vector<ForestLabelCost>>\
    \ cost; // Label at u, then label at v.\n};\nstruct ForestLabelingResult {\n \
    \   std::int64_t cost;\n    std::vector<std::size_t> labels;\n    std::vector<std::vector<ForestLabelCost>>\
    \ forced_cost;\n};\n\ninline std::optional<ForestLabelingResult> minimum_cost_forest_labeling(\n\
    \    std::span<const std::vector<ForestLabelCost>> unary,std::span<const ForestLabelEdge>\
    \ edges) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    using Cost=ForestLabelCost;\n    if(unary.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"forest labeling vertex count\");\n    const\
    \ int n=static_cast<int>(unary.size());\n    constexpr U limit=std::numeric_limits<I>::max();\n\
    \    U magnitude=0;\n    auto abs=[](Cost x)->U {return !x?0:*x<0?U(-(*x+1))+1:U(*x);};\n\
    \    auto allow=[&](U factor) {\n        if(factor>limit-magnitude) throw std::overflow_error(\"\
    forest labeling factor magnitude\");\n        magnitude+=factor;\n    };\n   \
    \ for(const auto& row:unary) {\n        if(row.empty()) throw std::invalid_argument(\"\
    empty forest labeling domain\");\n        U bound=0;\n        for(Cost c:row)\
    \ bound=std::max(bound,abs(c));\n        allow(bound);\n    }\n\n    const Id\
    \ nil=edges.size();\n    struct Link {int vertex;Id id;unsigned side;};\n    std::vector<std::vector<Link>>\
    \ graph(n);\n    for(Id id=0;id<edges.size();++id) {\n        const auto& e=edges[id];\n\
    \        if(e.u<0 || e.u>=n || e.v<0 || e.v>=n) throw std::out_of_range(\"forest\
    \ labeling vertex\");\n        if(e.cost.size()!=unary[e.u].size()) throw std::invalid_argument(\"\
    forest labeling table height\");\n        U bound=0;\n        for(const auto&\
    \ row:e.cost) {\n            if(row.size()!=unary[e.v].size()) throw std::invalid_argument(\"\
    forest labeling table width\");\n            for(Cost c:row) bound=std::max(bound,abs(c));\n\
    \        }\n        allow(bound);\n        graph[e.u].push_back({e.v,id,0});graph[e.v].push_back({e.u,id,1});\n\
    \    }\n    auto pair_cost=[&](Link a,Id u,Id v)->const Cost& {\n        return\
    \ a.side?edges[a.id].cost[v][u]:edges[a.id].cost[u][v];\n    };\n    std::vector<Link>\
    \ parent(n,{-1,nil,0});\n    std::vector<int> order,roots,root_of(n,-1);\n   \
    \ for(int s=0;s<n;++s) if(root_of[s]<0) {\n        const Id start=order.size();\n\
    \        order.push_back(s);roots.push_back(s);root_of[s]=s;\n        for(Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for(auto a:graph[u]) if(a.id!=parent[u].id)\
    \ {\n                const int v=a.vertex;\n                if(root_of[v]>=0)\
    \ throw std::invalid_argument(\"labeling requires forest edges\");\n         \
    \       root_of[v]=s;parent[v]={u,a.id,a.side^1U};order.push_back(v);\n      \
    \      }\n        }\n    }\n\n    struct Aggregate {I total=0;Id missing=0;};\n\
    \    std::vector<std::array<std::vector<Cost>,2>> messages(edges.size());\n  \
    \  auto sum=[&](int u,bool all) {\n        std::vector<Aggregate> acc(unary[u].size());\n\
    \        for(Id i=0;i<acc.size();++i) {\n            if(unary[u][i]) acc[i].total=*unary[u][i];else\
    \ ++acc[i].missing;\n        }\n        for(auto a:graph[u]) if(all || a.id!=parent[u].id)\
    \ {\n            const auto& from=messages[a.id][a.side^1U];\n            for(Id\
    \ i=0;i<acc.size();++i) {\n                if(from[i]) acc[i].total+=*from[i];else\
    \ ++acc[i].missing;\n            }\n        }\n        return acc;\n    };\n \
    \   auto send=[&](const std::vector<Aggregate>& acc,Link a,bool exclude_neighbor)\
    \ {\n        auto& to=messages[a.id][a.side];\n        to.resize(unary[a.vertex].size());\n\
    \        for(Id i=0;i<acc.size();++i) {\n            auto [value,missing]=acc[i];\n\
    \            if(exclude_neighbor) {\n                const auto& excluded=messages[a.id][a.side^1U][i];\n\
    \                if(excluded) value-=*excluded;else --missing;\n            }\n\
    \            if(missing) continue;\n            for(Id j=0;j<to.size();++j) if(const\
    \ auto& c=pair_cost(a,i,j)) {\n                const I candidate=value+*c;\n \
    \               if(!to[j] || candidate<*to[j]) to[j]=candidate;\n            }\n\
    \        }\n    };\n    std::vector<std::vector<Cost>> down(n);\n    for(auto\
    \ it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n     \
    \   const auto acc=sum(u,false);\n        down[u].resize(acc.size());\n      \
    \  for(Id i=0;i<acc.size();++i) if(!acc[i].missing) down[u][i]=acc[i].total;\n\
    \        if(parent[u].id!=nil) send(acc,parent[u],false);\n    }\n    ForestLabelingResult\
    \ out{0,std::vector<Id>(n),std::vector<std::vector<Cost>>(n)};\n    std::vector<I>\
    \ component_cost(n);\n    for(int s:roots) {\n        Cost best;\n        for(Id\
    \ i=0;i<down[s].size();++i) if(down[s][i] && (!best || *down[s][i]<*best)) {\n\
    \            best=down[s][i];out.labels[s]=i;\n        }\n        if(!best) return\
    \ std::nullopt;\n        out.cost+=*best;component_cost[s]=*best;\n    }\n   \
    \ for(int u:order) {\n        const auto acc=sum(u,true);\n        const I outside=out.cost-component_cost[root_of[u]];\n\
    \        auto& values=out.forced_cost[u];values.resize(acc.size());\n        for(Id\
    \ i=0;i<acc.size();++i) if(!acc[i].missing) values[i]=outside+acc[i].total;\n\
    \        for(auto a:graph[u]) if(a.id!=parent[u].id) {\n            const int\
    \ v=a.vertex;\n            Cost best;\n            for(Id j=0;j<down[v].size();++j)\
    \ {\n                const auto& c=pair_cost(a,out.labels[u],j);\n           \
    \     if(c && down[v][j]) {\n                    const I candidate=*c+*down[v][j];\n\
    \                    if(!best || candidate<*best) {best=candidate;out.labels[v]=j;}\n\
    \                }\n            }\n            if(!best) throw std::logic_error(\"\
    forest labeling witness invariant\");\n            send(acc,a,true);\n       \
    \ }\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/ForestLabeling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/ForestLabeling.hpp.html\n#include\
    \ <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nusing ForestLabelCost=std::optional<std::int64_t>;\n\
    \nstruct ForestLabelEdge {\n    int u,v;\n    std::vector<std::vector<ForestLabelCost>>\
    \ cost; // Label at u, then label at v.\n};\nstruct ForestLabelingResult {\n \
    \   std::int64_t cost;\n    std::vector<std::size_t> labels;\n    std::vector<std::vector<ForestLabelCost>>\
    \ forced_cost;\n};\n\ninline std::optional<ForestLabelingResult> minimum_cost_forest_labeling(\n\
    \    std::span<const std::vector<ForestLabelCost>> unary,std::span<const ForestLabelEdge>\
    \ edges) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    using Cost=ForestLabelCost;\n    if(unary.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"forest labeling vertex count\");\n    const\
    \ int n=static_cast<int>(unary.size());\n    constexpr U limit=std::numeric_limits<I>::max();\n\
    \    U magnitude=0;\n    auto abs=[](Cost x)->U {return !x?0:*x<0?U(-(*x+1))+1:U(*x);};\n\
    \    auto allow=[&](U factor) {\n        if(factor>limit-magnitude) throw std::overflow_error(\"\
    forest labeling factor magnitude\");\n        magnitude+=factor;\n    };\n   \
    \ for(const auto& row:unary) {\n        if(row.empty()) throw std::invalid_argument(\"\
    empty forest labeling domain\");\n        U bound=0;\n        for(Cost c:row)\
    \ bound=std::max(bound,abs(c));\n        allow(bound);\n    }\n\n    const Id\
    \ nil=edges.size();\n    struct Link {int vertex;Id id;unsigned side;};\n    std::vector<std::vector<Link>>\
    \ graph(n);\n    for(Id id=0;id<edges.size();++id) {\n        const auto& e=edges[id];\n\
    \        if(e.u<0 || e.u>=n || e.v<0 || e.v>=n) throw std::out_of_range(\"forest\
    \ labeling vertex\");\n        if(e.cost.size()!=unary[e.u].size()) throw std::invalid_argument(\"\
    forest labeling table height\");\n        U bound=0;\n        for(const auto&\
    \ row:e.cost) {\n            if(row.size()!=unary[e.v].size()) throw std::invalid_argument(\"\
    forest labeling table width\");\n            for(Cost c:row) bound=std::max(bound,abs(c));\n\
    \        }\n        allow(bound);\n        graph[e.u].push_back({e.v,id,0});graph[e.v].push_back({e.u,id,1});\n\
    \    }\n    auto pair_cost=[&](Link a,Id u,Id v)->const Cost& {\n        return\
    \ a.side?edges[a.id].cost[v][u]:edges[a.id].cost[u][v];\n    };\n    std::vector<Link>\
    \ parent(n,{-1,nil,0});\n    std::vector<int> order,roots,root_of(n,-1);\n   \
    \ for(int s=0;s<n;++s) if(root_of[s]<0) {\n        const Id start=order.size();\n\
    \        order.push_back(s);roots.push_back(s);root_of[s]=s;\n        for(Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for(auto a:graph[u]) if(a.id!=parent[u].id)\
    \ {\n                const int v=a.vertex;\n                if(root_of[v]>=0)\
    \ throw std::invalid_argument(\"labeling requires forest edges\");\n         \
    \       root_of[v]=s;parent[v]={u,a.id,a.side^1U};order.push_back(v);\n      \
    \      }\n        }\n    }\n\n    struct Aggregate {I total=0;Id missing=0;};\n\
    \    std::vector<std::array<std::vector<Cost>,2>> messages(edges.size());\n  \
    \  auto sum=[&](int u,bool all) {\n        std::vector<Aggregate> acc(unary[u].size());\n\
    \        for(Id i=0;i<acc.size();++i) {\n            if(unary[u][i]) acc[i].total=*unary[u][i];else\
    \ ++acc[i].missing;\n        }\n        for(auto a:graph[u]) if(all || a.id!=parent[u].id)\
    \ {\n            const auto& from=messages[a.id][a.side^1U];\n            for(Id\
    \ i=0;i<acc.size();++i) {\n                if(from[i]) acc[i].total+=*from[i];else\
    \ ++acc[i].missing;\n            }\n        }\n        return acc;\n    };\n \
    \   auto send=[&](const std::vector<Aggregate>& acc,Link a,bool exclude_neighbor)\
    \ {\n        auto& to=messages[a.id][a.side];\n        to.resize(unary[a.vertex].size());\n\
    \        for(Id i=0;i<acc.size();++i) {\n            auto [value,missing]=acc[i];\n\
    \            if(exclude_neighbor) {\n                const auto& excluded=messages[a.id][a.side^1U][i];\n\
    \                if(excluded) value-=*excluded;else --missing;\n            }\n\
    \            if(missing) continue;\n            for(Id j=0;j<to.size();++j) if(const\
    \ auto& c=pair_cost(a,i,j)) {\n                const I candidate=value+*c;\n \
    \               if(!to[j] || candidate<*to[j]) to[j]=candidate;\n            }\n\
    \        }\n    };\n    std::vector<std::vector<Cost>> down(n);\n    for(auto\
    \ it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n     \
    \   const auto acc=sum(u,false);\n        down[u].resize(acc.size());\n      \
    \  for(Id i=0;i<acc.size();++i) if(!acc[i].missing) down[u][i]=acc[i].total;\n\
    \        if(parent[u].id!=nil) send(acc,parent[u],false);\n    }\n    ForestLabelingResult\
    \ out{0,std::vector<Id>(n),std::vector<std::vector<Cost>>(n)};\n    std::vector<I>\
    \ component_cost(n);\n    for(int s:roots) {\n        Cost best;\n        for(Id\
    \ i=0;i<down[s].size();++i) if(down[s][i] && (!best || *down[s][i]<*best)) {\n\
    \            best=down[s][i];out.labels[s]=i;\n        }\n        if(!best) return\
    \ std::nullopt;\n        out.cost+=*best;component_cost[s]=*best;\n    }\n   \
    \ for(int u:order) {\n        const auto acc=sum(u,true);\n        const I outside=out.cost-component_cost[root_of[u]];\n\
    \        auto& values=out.forced_cost[u];values.resize(acc.size());\n        for(Id\
    \ i=0;i<acc.size();++i) if(!acc[i].missing) values[i]=outside+acc[i].total;\n\
    \        for(auto a:graph[u]) if(a.id!=parent[u].id) {\n            const int\
    \ v=a.vertex;\n            Cost best;\n            for(Id j=0;j<down[v].size();++j)\
    \ {\n                const auto& c=pair_cost(a,out.labels[u],j);\n           \
    \     if(c && down[v][j]) {\n                    const I candidate=*c+*down[v][j];\n\
    \                    if(!best || candidate<*best) {best=candidate;out.labels[v]=j;}\n\
    \                }\n            }\n            if(!best) throw std::logic_error(\"\
    forest labeling witness invariant\");\n            send(acc,a,true);\n       \
    \ }\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/ForestLabeling.hpp
  requiredBy:
  - tests/daily_forest_labeling.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/ForestLabeling.hpp
layout: document
title: "\u68EE\u306E\u30E9\u30D9\u30EB\u5272\u5F53\u3068\u56FA\u5B9A\u30E9\u30D9\u30EB\
  \u5225\u306E\u6700\u5C0F\u8CBB\u7528 (ForestLabeling)"
---

森の各頂点に選べるラベルごとの費用、各辺に両端のラベル組ごとの費用が与えられる。全費用が最小となるラベル割当と、各頂点の各ラベルを固定したときの最小費用を求める。

## 問題例

木状のシステムで各装置のタイプを選ぶ。装置ごとの導入費用と、隣り合う装置の組合せの接続費用を足し、特定の装置だけタイプを指定した場合の最安値も求める。

## API

- `minimum_cost_forest_labeling(unary,edges)`: `unary[v][i]` は頂点 $v$ にラベル $i$ を選ぶ費用。各頂点のラベル数は 1 以上で異なってもよい。
- `ForestLabelEdge{u,v,cost}` の `cost[i][j]` は u に $i$、v に $j$ を選ぶ費用。行列は入力端点順。
- 費用型 `ForestLabelCost` は `optional<int64_t>`。負費用を許し、`nullopt` はその割当を禁止する。
- 戻り値の `cost`・`labels` は最小費用と最適割当。`forced_cost[v][i]` は v のラベルを $i$ に固定した**全体**の最小費用。不可能な固定は `nullopt`、全体が不可能なら関数が `nullopt`。
- 頂点・辺の各費用表で許可された費用の絶対値最大を求める（全候補が禁止の場合は $0$）。その総和が `int64_t` を超えると `std::overflow_error`。
- グラフは無向森に限る。自己ループ・平行辺などの閉路や、空のラベル集合・不正な費用表の形は `std::invalid_argument`。
- 空の森では費用 $0$・空のラベル列と固定費用表を返す。

## 計算量

時間 $O(Q+P)$、追加領域 $O(Q+S)$（空の森はともに $O(1)$）。
$Q=\sum_v K_v$、$P=\sum_{uv\in E} K_u K_v$、$S=\sum_{uv\in E}(K_u+K_v)$ とし、$K_v$ は頂点 $v$ のラベル数です。辺ごとに保存するのはラベル表全体ではなく、両方向のメッセージだけです。 C++20、AVX2 不要です。

辺の両方向について、相手のラベルごとに最安の部分割当を送る。各頂点で不要な枝の寄与を引き、実現不能なメッセージは個数で管理して、固定ラベル別の全体費用を得る。

```cpp
#include "daily/tree/ForestLabeling.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using C = ForestLabelCost;
    const std::vector<std::vector<C>> unary{ {0, 5}, {1, 0} };
    const std::vector<C> row0{0, std::nullopt}, row1{std::nullopt, 0};
    const std::vector<ForestLabelEdge> edges{ {0, 1, {row0, row1} } };
    const auto answer = minimum_cost_forest_labeling(unary, edges);
    assert(answer && answer->cost == 1 && answer->forced_cost[0][1] == 5);
}
```
