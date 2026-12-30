---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rendezvous_and_routing.cpp
    title: tests/daily_rendezvous_and_routing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/FuelPriceRouting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FuelPriceRouting.hpp
  bundledCode: "#line 2 \"daily/graph/FuelPriceRouting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FuelPriceRouting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct FuelRoad { int source,target; std::size_t consumption; };\nstruct FuelAction\
    \ {\n    enum Kind { Buy, Travel };\n    Kind kind;\n    int vertex; // Vertex\
    \ at which the action begins.\n    std::size_t road; // Input ID for Travel; road_count\
    \ for Buy.\n    std::size_t amount; // Quantity bought or consumed.\n};\nstruct\
    \ FuelRoute {\n    std::uint64_t cost;\n    std::size_t final_fuel;\n    std::vector<FuelAction>\
    \ actions;\n};\n\ninline std::optional<FuelRoute> minimum_fuel_route(std::span<const\
    \ std::uint64_t> price,\n    std::span<const FuelRoad> roads,std::size_t capacity,int\
    \ source,int target,\n    std::size_t initial_fuel=0,std::size_t required_fuel=0)\
    \ {\n    using Id=std::size_t;\n    using Cost=std::uint64_t;\n    const Id n=price.size(),\
    \ bound=std::numeric_limits<Id>::max();\n    if(n>static_cast<Id>(std::numeric_limits<int>::max())\
    \ || capacity==bound || (n && capacity+1>bound/n))\n        throw std::length_error(\"\
    too many fuel states\");\n    auto check=[&](int v) {\n        if(v<0 || static_cast<Id>(v)>=n)\
    \ throw std::out_of_range(\"fuel route vertex\");\n    };\n    check(source);check(target);\n\
    \    if(initial_fuel>capacity || required_fuel>capacity) throw std::invalid_argument(\"\
    fuel outside tank\");\n    const Id width=capacity+1,missing=roads.size(),states=n*width;\n\
    \    std::vector<std::vector<Id>> out(n);\n    for(Id i=0;i<roads.size();++i)\
    \ {\n        auto [u,v,w]=roads[i];check(u);check(v);\n        if(w<=capacity)\
    \ out[u].push_back(i);\n    }\n    using Item=std::pair<Cost,Id>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n    struct Pred { Id state,road; };\n    std::vector<Pred> pred(states,{states,missing});\n\
    \    std::vector<Cost> dist(states);\n    const Id start=Id(source)*width+initial_fuel;\n\
    \    pred[start].state=start;queue.emplace(0,start);\n    while(!queue.empty())\
    \ {\n        const auto [cost,s]=queue.top();queue.pop();\n        if(cost!=dist[s])\
    \ continue;\n        const int v=static_cast<int>(s/width);\n        const Id\
    \ load=s%width;\n        if(v==target && load>=required_fuel) {\n            FuelRoute\
    \ result{cost,load,{}};\n            for(Id x=s;x!=start;) {\n               \
    \ const auto [prev,road]=pred[x];\n                if(road==missing) {\n     \
    \               const int p=static_cast<int>(prev/width);\n                  \
    \  if(!result.actions.empty() && result.actions.back().kind==FuelAction::Buy &&\n\
    \                       result.actions.back().vertex==p) ++result.actions.back().amount;\n\
    \                    else result.actions.push_back({FuelAction::Buy,p,missing,1});\n\
    \                } else result.actions.push_back({FuelAction::Travel,roads[road].source,road,roads[road].consumption});\n\
    \                x=prev;\n            }\n            std::reverse(result.actions.begin(),result.actions.end());\n\
    \            return result;\n        }\n        auto relax=[&](Id t,Cost next,Id\
    \ road) {\n            if(pred[t].state==states || next<dist[t]) {\n         \
    \       pred[t]={s,road};dist[t]=next;queue.emplace(next,t);\n            }\n\
    \        };\n        if(load<capacity && price[v]<=std::numeric_limits<Cost>::max()-cost)\n\
    \            relax(s+1,cost+price[v],missing);\n        for(Id i:out[v]) {\n \
    \           const auto [u,to,w]=roads[i];(void)u;\n            if(w<=load) relax(Id(to)*width+load-w,cost,i);\n\
    \        }\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FuelPriceRouting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/FuelPriceRouting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct FuelRoad { int source,target; std::size_t consumption; };\nstruct FuelAction\
    \ {\n    enum Kind { Buy, Travel };\n    Kind kind;\n    int vertex; // Vertex\
    \ at which the action begins.\n    std::size_t road; // Input ID for Travel; road_count\
    \ for Buy.\n    std::size_t amount; // Quantity bought or consumed.\n};\nstruct\
    \ FuelRoute {\n    std::uint64_t cost;\n    std::size_t final_fuel;\n    std::vector<FuelAction>\
    \ actions;\n};\n\ninline std::optional<FuelRoute> minimum_fuel_route(std::span<const\
    \ std::uint64_t> price,\n    std::span<const FuelRoad> roads,std::size_t capacity,int\
    \ source,int target,\n    std::size_t initial_fuel=0,std::size_t required_fuel=0)\
    \ {\n    using Id=std::size_t;\n    using Cost=std::uint64_t;\n    const Id n=price.size(),\
    \ bound=std::numeric_limits<Id>::max();\n    if(n>static_cast<Id>(std::numeric_limits<int>::max())\
    \ || capacity==bound || (n && capacity+1>bound/n))\n        throw std::length_error(\"\
    too many fuel states\");\n    auto check=[&](int v) {\n        if(v<0 || static_cast<Id>(v)>=n)\
    \ throw std::out_of_range(\"fuel route vertex\");\n    };\n    check(source);check(target);\n\
    \    if(initial_fuel>capacity || required_fuel>capacity) throw std::invalid_argument(\"\
    fuel outside tank\");\n    const Id width=capacity+1,missing=roads.size(),states=n*width;\n\
    \    std::vector<std::vector<Id>> out(n);\n    for(Id i=0;i<roads.size();++i)\
    \ {\n        auto [u,v,w]=roads[i];check(u);check(v);\n        if(w<=capacity)\
    \ out[u].push_back(i);\n    }\n    using Item=std::pair<Cost,Id>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n    struct Pred { Id state,road; };\n    std::vector<Pred> pred(states,{states,missing});\n\
    \    std::vector<Cost> dist(states);\n    const Id start=Id(source)*width+initial_fuel;\n\
    \    pred[start].state=start;queue.emplace(0,start);\n    while(!queue.empty())\
    \ {\n        const auto [cost,s]=queue.top();queue.pop();\n        if(cost!=dist[s])\
    \ continue;\n        const int v=static_cast<int>(s/width);\n        const Id\
    \ load=s%width;\n        if(v==target && load>=required_fuel) {\n            FuelRoute\
    \ result{cost,load,{}};\n            for(Id x=s;x!=start;) {\n               \
    \ const auto [prev,road]=pred[x];\n                if(road==missing) {\n     \
    \               const int p=static_cast<int>(prev/width);\n                  \
    \  if(!result.actions.empty() && result.actions.back().kind==FuelAction::Buy &&\n\
    \                       result.actions.back().vertex==p) ++result.actions.back().amount;\n\
    \                    else result.actions.push_back({FuelAction::Buy,p,missing,1});\n\
    \                } else result.actions.push_back({FuelAction::Travel,roads[road].source,road,roads[road].consumption});\n\
    \                x=prev;\n            }\n            std::reverse(result.actions.begin(),result.actions.end());\n\
    \            return result;\n        }\n        auto relax=[&](Id t,Cost next,Id\
    \ road) {\n            if(pred[t].state==states || next<dist[t]) {\n         \
    \       pred[t]={s,road};dist[t]=next;queue.emplace(next,t);\n            }\n\
    \        };\n        if(load<capacity && price[v]<=std::numeric_limits<Cost>::max()-cost)\n\
    \            relax(s+1,cost+price[v],missing);\n        for(Id i:out[v]) {\n \
    \           const auto [u,to,w]=roads[i];(void)u;\n            if(w<=load) relax(Id(to)*width+load-w,cost,i);\n\
    \        }\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/FuelPriceRouting.hpp
  requiredBy:
  - tests/daily_rendezvous_and_routing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/FuelPriceRouting.hpp
layout: document
title: "\u9802\u70B9\u3067\u306E\u8CC7\u6E90\u8FFD\u52A0\u8CBB\u7528\u30FB\u8FBA\u3067\
  \u306E\u8CC7\u6E90\u6D88\u8CBB\u4ED8\u304D\u6700\u77ED\u8DEF"
---

頂点ごとの資源単位追加費用、辺の資源消費量、資源容量・初期量・終点での必要量に対し、資源量の制約を満たす始点から終点までの最小追加費用と操作列を求める。

## 問題例

容量制約付き整数資源を頂点ごとの単位費用で追加・辺で消費する経路探索。資源を捨てる操作はない。

頂点と残り燃料を状態にし、燃料の購入・道路の通過を辺とする状態グラフで Dijkstra 法を実行する。

## API

`minimum_fuel_route(price, roads, capacity, source, target, initial_fuel=0, required_fuel=0)`。
`FuelRoad{source,target,consumption}` は有向辺です。無向の道路は逆方向も追加します。
`FuelRoute{cost, final_fuel, actions}` は費用、到着燃料、順序付きの購入・移動操作を返します。
`FuelAction` の `kind` は `Buy` または `Travel`、`vertex` は操作開始の頂点、`amount` は購入量または消費量です。
`road` は移動なら入力順の辺 ID、購入なら辺数です。燃料は整数単位で捨てる操作はありません。
費用が `uint64_t` に収まる計画がなければ `nullopt`。終点での購入により、必要量以上を満たして終了することもできる。連続する同じ地点の購入操作は一件にまとめて返す。
初期燃料・終点で必要な燃料はともにタンク容量以下とし、容量を超える消費量の辺は端点を検査した後で探索から除く。範囲外の頂点は `std::out_of_range`、初期・必要燃料が容量を超える場合は `std::invalid_argument`。
費用が同じ最適計画の間で、到着燃料や操作数は最適化しません。

## 計算量

頂点数 $N$、入力辺数 $M$、タンク容量 $B$ 以下の消費量の辺数 $F$ とする。$X=(N+F)(B+1)$ とすると、$X\ge2$ では時間 $O(M+X\log X)$、追加領域 $O(X)$。$X=1$ なら時間 $O(M+1)$、追加領域は定数。容量を超える辺は入力検査以外の費用に影響しない。

```cpp
#include "daily/graph/FuelPriceRouting.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::uint64_t> prices{2, 20, 0};
    const std::vector<FuelRoad> roads{ {0, 1, 1}, {1, 2, 1} };
    assert(minimum_fuel_route(prices, roads, 2, 0, 2)->cost == 4);
}
```
