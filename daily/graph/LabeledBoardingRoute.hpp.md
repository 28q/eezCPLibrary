---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_labeled_boarding_route.cpp
    title: tests/daily_labeled_boarding_route.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/LabeledBoardingRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/LabeledBoardingRoute.hpp
  bundledCode: "#line 2 \"daily/graph/LabeledBoardingRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/LabeledBoardingRoute.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct LabeledRideArc\
    \ { int from, to; long long label, cost; };\nstruct RouteBoarding { int vertex;\
    \ long long label; std::size_t first_arc; };\nstruct LabeledBoardingRoute {\n\
    \    long long cost;\n    std::vector<std::size_t> arc_ids;\n    std::vector<RouteBoarding>\
    \ boardings;\n};\n\n// boarding(vertex,label) gives a nonnegative fare, or nullopt\
    \ to forbid boarding.\ntemplate<class Boarding>\nstd::optional<LabeledBoardingRoute>\
    \ minimum_labeled_boarding_route(\n    int n,std::span<const LabeledRideArc> rides,int\
    \ source,int target,Boarding boarding) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative boarding graph size\");\n    auto check = [&](int v) {\n        if (v\
    \ < 0 || v >= n) throw std::out_of_range(\"boarding graph endpoint\");\n    };\n\
    \    check(source); check(target);\n    using State = std::pair<int,long long>;\n\
    \    std::vector<State> states;\n    if (rides.size() > states.max_size()/2) throw\
    \ std::length_error(\"too many ride arcs\");\n    states.reserve(2*rides.size());\n\
    \    for (auto [u,v,c,w] : rides) {\n        check(u); check(v);\n        if (w\
    \ < 0) throw std::invalid_argument(\"negative ride cost\");\n        states.emplace_back(u,c);\
    \ states.emplace_back(v,c);\n    }\n    std::sort(states.begin(),states.end());\n\
    \    states.erase(std::unique(states.begin(),states.end()),states.end());\n  \
    \  if (states.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()-n))\n\
    \        throw std::length_error(\"too many boarding states\");\n    struct Arc\
    \ { int to; long long cost; std::size_t id; };\n    std::vector<std::vector<Arc>>\
    \ graph(n+states.size());\n    const auto sentinel = rides.size();\n    auto state\
    \ = [&](int v,long long c) {\n        return n+static_cast<int>(std::lower_bound(states.begin(),states.end(),State{v,c})-states.begin());\n\
    \    };\n    for (std::size_t i = 0; i < rides.size(); ++i) {\n        const auto\
    \ [u,v,c,w] = rides[i];\n        graph[state(u,c)].push_back({state(v,c),w,i});\n\
    \    }\n    for (std::size_t i = 0; i < states.size(); ++i) {\n        const int\
    \ s = n+static_cast<int>(i);\n        auto [v,c] = states[i];\n        graph[s].push_back({v,0,sentinel});\
    \ // alighting is always allowed and free\n        const std::optional<long long>\
    \ fare = boarding(v,c);\n        if (fare) {\n            if (*fare < 0) throw\
    \ std::invalid_argument(\"negative boarding fare\");\n            graph[v].push_back({s,*fare,sentinel});\n\
    \        }\n    }\n\n    using U = unsigned long long;\n    using Item = std::pair<U,int>;\n\
    \    constexpr U large = static_cast<U>(std::numeric_limits<long long>::max())+1;\n\
    \    constexpr U none = std::numeric_limits<U>::max();\n    std::vector<U> dist(graph.size(),none);\n\
    \    std::vector<int> parent(graph.size(),-1);\n    std::vector<std::size_t> via(graph.size(),sentinel);\n\
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n    dist[source]\
    \ = 0; q.emplace(0,source);\n    while (!q.empty()) {\n        auto [d,u] = q.top();\
    \ q.pop();\n        if (dist[u] != d) continue;\n        if (u == target) break;\n\
    \        for (auto [v,w,id] : graph[u]) {\n            const U dw = static_cast<U>(w)\
    \ >= large-d ? large : d+static_cast<U>(w);\n            if (dw < dist[v]) {\n\
    \                dist[v] = dw; parent[v] = u; via[v] = id; q.emplace(dw,v);\n\
    \            }\n        }\n    }\n    if (dist[target] == none) return std::nullopt;\n\
    \    if (dist[target] == large) throw std::overflow_error(\"minimum boarding route\
    \ cost overflow\");\n    LabeledBoardingRoute result{static_cast<long long>(dist[target]),{},{}};\n\
    \    for (int u = target; u != source; u = parent[u]) {\n        const int p =\
    \ parent[u];\n        if (via[u] != sentinel) result.arc_ids.push_back(via[u]);\n\
    \        else if (p < n && u >= n)\n            result.boardings.push_back({p,states[u-n].second,result.arc_ids.size()});\n\
    \    }\n    for (auto& b : result.boardings) b.first_arc = result.arc_ids.size()-b.first_arc;\n\
    \    std::reverse(result.arc_ids.begin(),result.arc_ids.end());\n    std::reverse(result.boardings.begin(),result.boardings.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/LabeledBoardingRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/LabeledBoardingRoute.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct LabeledRideArc\
    \ { int from, to; long long label, cost; };\nstruct RouteBoarding { int vertex;\
    \ long long label; std::size_t first_arc; };\nstruct LabeledBoardingRoute {\n\
    \    long long cost;\n    std::vector<std::size_t> arc_ids;\n    std::vector<RouteBoarding>\
    \ boardings;\n};\n\n// boarding(vertex,label) gives a nonnegative fare, or nullopt\
    \ to forbid boarding.\ntemplate<class Boarding>\nstd::optional<LabeledBoardingRoute>\
    \ minimum_labeled_boarding_route(\n    int n,std::span<const LabeledRideArc> rides,int\
    \ source,int target,Boarding boarding) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative boarding graph size\");\n    auto check = [&](int v) {\n        if (v\
    \ < 0 || v >= n) throw std::out_of_range(\"boarding graph endpoint\");\n    };\n\
    \    check(source); check(target);\n    using State = std::pair<int,long long>;\n\
    \    std::vector<State> states;\n    if (rides.size() > states.max_size()/2) throw\
    \ std::length_error(\"too many ride arcs\");\n    states.reserve(2*rides.size());\n\
    \    for (auto [u,v,c,w] : rides) {\n        check(u); check(v);\n        if (w\
    \ < 0) throw std::invalid_argument(\"negative ride cost\");\n        states.emplace_back(u,c);\
    \ states.emplace_back(v,c);\n    }\n    std::sort(states.begin(),states.end());\n\
    \    states.erase(std::unique(states.begin(),states.end()),states.end());\n  \
    \  if (states.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()-n))\n\
    \        throw std::length_error(\"too many boarding states\");\n    struct Arc\
    \ { int to; long long cost; std::size_t id; };\n    std::vector<std::vector<Arc>>\
    \ graph(n+states.size());\n    const auto sentinel = rides.size();\n    auto state\
    \ = [&](int v,long long c) {\n        return n+static_cast<int>(std::lower_bound(states.begin(),states.end(),State{v,c})-states.begin());\n\
    \    };\n    for (std::size_t i = 0; i < rides.size(); ++i) {\n        const auto\
    \ [u,v,c,w] = rides[i];\n        graph[state(u,c)].push_back({state(v,c),w,i});\n\
    \    }\n    for (std::size_t i = 0; i < states.size(); ++i) {\n        const int\
    \ s = n+static_cast<int>(i);\n        auto [v,c] = states[i];\n        graph[s].push_back({v,0,sentinel});\
    \ // alighting is always allowed and free\n        const std::optional<long long>\
    \ fare = boarding(v,c);\n        if (fare) {\n            if (*fare < 0) throw\
    \ std::invalid_argument(\"negative boarding fare\");\n            graph[v].push_back({s,*fare,sentinel});\n\
    \        }\n    }\n\n    using U = unsigned long long;\n    using Item = std::pair<U,int>;\n\
    \    constexpr U large = static_cast<U>(std::numeric_limits<long long>::max())+1;\n\
    \    constexpr U none = std::numeric_limits<U>::max();\n    std::vector<U> dist(graph.size(),none);\n\
    \    std::vector<int> parent(graph.size(),-1);\n    std::vector<std::size_t> via(graph.size(),sentinel);\n\
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n    dist[source]\
    \ = 0; q.emplace(0,source);\n    while (!q.empty()) {\n        auto [d,u] = q.top();\
    \ q.pop();\n        if (dist[u] != d) continue;\n        if (u == target) break;\n\
    \        for (auto [v,w,id] : graph[u]) {\n            const U dw = static_cast<U>(w)\
    \ >= large-d ? large : d+static_cast<U>(w);\n            if (dw < dist[v]) {\n\
    \                dist[v] = dw; parent[v] = u; via[v] = id; q.emplace(dw,v);\n\
    \            }\n        }\n    }\n    if (dist[target] == none) return std::nullopt;\n\
    \    if (dist[target] == large) throw std::overflow_error(\"minimum boarding route\
    \ cost overflow\");\n    LabeledBoardingRoute result{static_cast<long long>(dist[target]),{},{}};\n\
    \    for (int u = target; u != source; u = parent[u]) {\n        const int p =\
    \ parent[u];\n        if (via[u] != sentinel) result.arc_ids.push_back(via[u]);\n\
    \        else if (p < n && u >= n)\n            result.boardings.push_back({p,states[u-n].second,result.arc_ids.size()});\n\
    \    }\n    for (auto& b : result.boardings) b.first_arc = result.arc_ids.size()-b.first_arc;\n\
    \    std::reverse(result.arc_ids.begin(),result.arc_ids.end());\n    std::reverse(result.boardings.begin(),result.boardings.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/LabeledBoardingRoute.hpp
  requiredBy:
  - tests/daily_labeled_boarding_route.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/LabeledBoardingRoute.hpp
layout: document
title: "\u4E57\u8ECA\u6599\u91D1\u3064\u304D\u30E9\u30D9\u30EB\u4ED8\u304D\u6700\u77ED\
  \u7D4C\u8DEF (LabeledBoardingRoute)"
---

各辺のラベルと移動費用、各頂点で各ラベルに乗り始める費用、始点と終点が与えられる。同じラベルの辺を続ける間は乗車料金を払い直さず、最小費用の経路を求める。

## 問題例

複数の鉄道会社が運行する路線で、同じ会社を使い続ける間は最初の一度だけ料金を払う。初乗りが駅・会社ごとに異なる場合や、特定の駅では乗車できない場合も扱える。[ARC061 E](https://atcoder.jp/contests/arc061/tasks/arc061_c) は初乗り一律の例。

## API

- `minimum_labeled_boarding_route(n,rides,s,t,boarding)`: `LabeledRideArc{from,to,label,cost}` は有向辺。逆方向も通れる場合は別の辺を加える。
- `boarding(v,label)` は乗車費用、`nullopt` はその駅・ラベルでの乗車禁止。乗車禁止でも乗ったまま通過でき、降車は常に無料。費用は非負。
- 経路がなければ `nullopt`。`cost` は最小費用、`arc_ids` は通った辺の入力順 ID、`boardings` は乗車した頂点・ラベル・経路中の最初の辺の添字。
- 始点ではどのラベルにも乗っていない。始点と終点が同じなら費用 0、空の経路です。この場合でも辺と乗車料金を検査します。経路が存在して最小費用が `long long` に収まらない場合は `std::overflow_error`。

## 計算量

乗車費用関数を除く時間 $O(N+M\log M)$、領域 $O(N+M)$。辺数が $1$以下なら、その整列費用は入力走査に含まれる。
$N$ は頂点数、$M$ は辺数。乗車費用関数の呼び出しは、辺に現れる頂点・ラベルの組ごとに一度です。終点側にだけ現れる組や、始点から到達できない組にも呼び出します。 C++20、AVX2 不要です。

駅で降りている状態と、実際に接続する各ラベルに乗っている状態を分け、乗車・降車・移動の辺を張って Dijkstra 法を適用する。

```cpp
#include "daily/graph/LabeledBoardingRoute.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<LabeledRideArc> rides{ {0,1,7,2}, {1,2,7,1}, {1,2,8,0} };
        const auto a = minimum_labeled_boarding_route(3,rides,0,2,[](int,long long) {
            return std::optional<long long>{4};
        });
        assert(a && a->cost == 7 && a->boardings.size() == 1);
}
```
