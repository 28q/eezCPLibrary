---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_periodic_timetable_routes.cpp
    title: tests/daily_periodic_timetable_routes.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/PeriodicTimetableRoutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/PeriodicTimetableRoutes.hpp
  bundledCode: "#line 2 \"daily/graph/PeriodicTimetableRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/PeriodicTimetableRoutes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct PeriodicTripArc\
    \ {\n    int from,to;\n    std::uint64_t first,period,duration;\n    std::optional<std::uint64_t>\
    \ last = std::nullopt;\n};\nstruct TimedRouteStep { std::size_t arc_id; std::uint64_t\
    \ departure,arrival; };\nstruct PeriodicTimetableRoute { std::uint64_t departure,arrival;\
    \ std::vector<TimedRouteStep> rides; };\n\nclass PeriodicTimetableRoutes {\n \
    \   using W = std::uint64_t;\n    using Id = std::size_t;\n    std::vector<PeriodicTripArc>\
    \ arcs;\n    std::vector<std::vector<Id>> out,in;\n    static std::size_t checked(int\
    \ n) {\n        if (n < 0) throw std::invalid_argument(\"negative timetable graph\
    \ size\");\n        return n;\n    }\n    void check(int v) const {\n        if\
    \ (v < 0 || static_cast<Id>(v) >= out.size()) throw std::out_of_range(\"timetable\
    \ vertex\");\n    }\n    static std::optional<W> next_trip(const PeriodicTripArc&\
    \ a,W t) {\n        constexpr W max = std::numeric_limits<W>::max();\n       \
    \ W dep = a.first;\n        if (t > a.first) {\n            if (!a.period) return\
    \ std::nullopt;\n            const W mod = (t-a.first)%a.period, wait = mod ?\
    \ a.period-mod : 0;\n            if (wait > max-t) return std::nullopt;\n    \
    \        dep = t+wait;\n        }\n        if ((a.last && dep > *a.last) || a.duration\
    \ > max-dep) return std::nullopt;\n        return dep;\n    }\n    static std::optional<W>\
    \ previous_trip(const PeriodicTripArc& a,W deadline) {\n        if (deadline <\
    \ a.duration) return std::nullopt;\n        W cap = deadline-a.duration;\n   \
    \     if (a.last) cap = std::min(cap,*a.last);\n        if (cap < a.first) return\
    \ std::nullopt;\n        return a.period ? cap-(cap-a.first)%a.period : a.first;\n\
    \    }\n    std::optional<PeriodicTimetableRoute> solve(int s,int t,W time,bool\
    \ reverse) const {\n        check(s); check(t);\n        if (s == t) return PeriodicTimetableRoute{time,time,{}};\n\
    \        const int start = reverse ? t : s, finish = reverse ? s : t;\n      \
    \  std::vector<std::optional<W>> best(out.size());\n        std::vector<TimedRouteStep>\
    \ used(out.size());\n        using Item = std::pair<W,int>;\n        auto compare\
    \ = [reverse](Item a,Item b) { return reverse ? a.first < b.first : a.first >\
    \ b.first; };\n        std::priority_queue<Item,std::vector<Item>,decltype(compare)>\
    \ q(compare);\n        best[start] = time;\n        q.emplace(time,start);\n \
    \       while (!q.empty()) {\n            const auto [x,u] = q.top(); q.pop();\n\
    \            if (x != *best[u]) continue;\n            if (u == finish) break;\n\
    \            for (Id id : reverse ? in[u] : out[u]) {\n                const auto&\
    \ a = arcs[id];\n                const int v = reverse ? a.from : a.to;\n    \
    \            const auto dep = reverse ? previous_trip(a,x) : next_trip(a,x);\n\
    \                if (!dep) continue;\n                const W arrival = *dep+a.duration,\
    \ candidate = reverse ? *dep : arrival;\n                if (!best[v] || (reverse\
    \ ? candidate > *best[v] : candidate < *best[v])) {\n                    best[v]\
    \ = candidate;\n                    used[v] = {id,*dep,arrival};\n           \
    \         q.emplace(candidate,v);\n                }\n            }\n        }\n\
    \        if (!best[finish]) return std::nullopt;\n        PeriodicTimetableRoute\
    \ result{0,0,{}};\n        for (int v = finish; v != start;) {\n            const\
    \ auto step = used[v];\n            result.rides.push_back(step);\n          \
    \  v = reverse ? arcs[step.arc_id].to : arcs[step.arc_id].from;\n        }\n \
    \       if (!reverse) std::reverse(result.rides.begin(),result.rides.end());\n\
    \        result.departure = result.rides.front().departure;\n        result.arrival\
    \ = result.rides.back().arrival;\n        return result;\n    }\n\npublic:\n \
    \   PeriodicTimetableRoutes(int n,std::span<const PeriodicTripArc> input)\n  \
    \      : arcs(input.begin(),input.end()),out(checked(n)),in(n) {\n        for\
    \ (Id i = 0; i < arcs.size(); ++i) {\n            auto [u,v,f,p,d,l] = arcs[i];\n\
    \            check(u); check(v);\n            if (l && *l < f) throw std::invalid_argument(\"\
    last timetable departure precedes first\");\n            out[u].push_back(i);\n\
    \            in[v].push_back(i);\n        }\n    }\n    std::optional<PeriodicTimetableRoute>\
    \ earliest(int u,int v,W ready) const {\n        return solve(u,v,ready,false);\n\
    \    }\n    std::optional<PeriodicTimetableRoute> latest(int u,int v,W deadline)\
    \ const {\n        return solve(u,v,deadline,true);\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/PeriodicTimetableRoutes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/PeriodicTimetableRoutes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct PeriodicTripArc\
    \ {\n    int from,to;\n    std::uint64_t first,period,duration;\n    std::optional<std::uint64_t>\
    \ last = std::nullopt;\n};\nstruct TimedRouteStep { std::size_t arc_id; std::uint64_t\
    \ departure,arrival; };\nstruct PeriodicTimetableRoute { std::uint64_t departure,arrival;\
    \ std::vector<TimedRouteStep> rides; };\n\nclass PeriodicTimetableRoutes {\n \
    \   using W = std::uint64_t;\n    using Id = std::size_t;\n    std::vector<PeriodicTripArc>\
    \ arcs;\n    std::vector<std::vector<Id>> out,in;\n    static std::size_t checked(int\
    \ n) {\n        if (n < 0) throw std::invalid_argument(\"negative timetable graph\
    \ size\");\n        return n;\n    }\n    void check(int v) const {\n        if\
    \ (v < 0 || static_cast<Id>(v) >= out.size()) throw std::out_of_range(\"timetable\
    \ vertex\");\n    }\n    static std::optional<W> next_trip(const PeriodicTripArc&\
    \ a,W t) {\n        constexpr W max = std::numeric_limits<W>::max();\n       \
    \ W dep = a.first;\n        if (t > a.first) {\n            if (!a.period) return\
    \ std::nullopt;\n            const W mod = (t-a.first)%a.period, wait = mod ?\
    \ a.period-mod : 0;\n            if (wait > max-t) return std::nullopt;\n    \
    \        dep = t+wait;\n        }\n        if ((a.last && dep > *a.last) || a.duration\
    \ > max-dep) return std::nullopt;\n        return dep;\n    }\n    static std::optional<W>\
    \ previous_trip(const PeriodicTripArc& a,W deadline) {\n        if (deadline <\
    \ a.duration) return std::nullopt;\n        W cap = deadline-a.duration;\n   \
    \     if (a.last) cap = std::min(cap,*a.last);\n        if (cap < a.first) return\
    \ std::nullopt;\n        return a.period ? cap-(cap-a.first)%a.period : a.first;\n\
    \    }\n    std::optional<PeriodicTimetableRoute> solve(int s,int t,W time,bool\
    \ reverse) const {\n        check(s); check(t);\n        if (s == t) return PeriodicTimetableRoute{time,time,{}};\n\
    \        const int start = reverse ? t : s, finish = reverse ? s : t;\n      \
    \  std::vector<std::optional<W>> best(out.size());\n        std::vector<TimedRouteStep>\
    \ used(out.size());\n        using Item = std::pair<W,int>;\n        auto compare\
    \ = [reverse](Item a,Item b) { return reverse ? a.first < b.first : a.first >\
    \ b.first; };\n        std::priority_queue<Item,std::vector<Item>,decltype(compare)>\
    \ q(compare);\n        best[start] = time;\n        q.emplace(time,start);\n \
    \       while (!q.empty()) {\n            const auto [x,u] = q.top(); q.pop();\n\
    \            if (x != *best[u]) continue;\n            if (u == finish) break;\n\
    \            for (Id id : reverse ? in[u] : out[u]) {\n                const auto&\
    \ a = arcs[id];\n                const int v = reverse ? a.from : a.to;\n    \
    \            const auto dep = reverse ? previous_trip(a,x) : next_trip(a,x);\n\
    \                if (!dep) continue;\n                const W arrival = *dep+a.duration,\
    \ candidate = reverse ? *dep : arrival;\n                if (!best[v] || (reverse\
    \ ? candidate > *best[v] : candidate < *best[v])) {\n                    best[v]\
    \ = candidate;\n                    used[v] = {id,*dep,arrival};\n           \
    \         q.emplace(candidate,v);\n                }\n            }\n        }\n\
    \        if (!best[finish]) return std::nullopt;\n        PeriodicTimetableRoute\
    \ result{0,0,{}};\n        for (int v = finish; v != start;) {\n            const\
    \ auto step = used[v];\n            result.rides.push_back(step);\n          \
    \  v = reverse ? arcs[step.arc_id].to : arcs[step.arc_id].from;\n        }\n \
    \       if (!reverse) std::reverse(result.rides.begin(),result.rides.end());\n\
    \        result.departure = result.rides.front().departure;\n        result.arrival\
    \ = result.rides.back().arrival;\n        return result;\n    }\n\npublic:\n \
    \   PeriodicTimetableRoutes(int n,std::span<const PeriodicTripArc> input)\n  \
    \      : arcs(input.begin(),input.end()),out(checked(n)),in(n) {\n        for\
    \ (Id i = 0; i < arcs.size(); ++i) {\n            auto [u,v,f,p,d,l] = arcs[i];\n\
    \            check(u); check(v);\n            if (l && *l < f) throw std::invalid_argument(\"\
    last timetable departure precedes first\");\n            out[u].push_back(i);\n\
    \            in[v].push_back(i);\n        }\n    }\n    std::optional<PeriodicTimetableRoute>\
    \ earliest(int u,int v,W ready) const {\n        return solve(u,v,ready,false);\n\
    \    }\n    std::optional<PeriodicTimetableRoute> latest(int u,int v,W deadline)\
    \ const {\n        return solve(u,v,deadline,true);\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/PeriodicTimetableRoutes.hpp
  requiredBy:
  - tests/daily_periodic_timetable_routes.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/PeriodicTimetableRoutes.hpp
layout: document
title: "\u5468\u671F\u7684\u306A\u6642\u523B\u8868\u306E\u6700\u65E9\u5230\u7740\u30FB\
  \u6700\u9045\u51FA\u767A (PeriodicTimetableRoutes)"
---

辺ごとの始発時刻、運行間隔、所要時間、任意の終発上限が与えられる。待ち時間を許して、指定時刻以降に出発する最早到着経路、または指定時刻までに到着する最遅出発経路を求める。

## 問題例

同じ間隔で発車する電車を乗り継ぐ。今から最も早く到着する時刻と、到着期限に間に合う最も遅い出発時刻の両方を求める。[ABC192 E](https://atcoder.jp/contests/abc192/tasks/abc192_e) は最早到着のみの例。

## API

- `PeriodicTimetableRoutes(n,arcs)`: 有向辺 `PeriodicTripArc{from,to,first,period,duration,last}` を構築する。`last` は発車時刻の上限（含む）で省略可能。`period==0` は一便のみ。
- `earliest(u,v,ready)`: `ready` 以降に乗車する最早到着。`latest(u,v,deadline)`: `deadline` までに到着する最遅出発。
- 可能なら実際の出発・到着時刻と、元の辺 ID・乗車時刻・降車時刻を順に返す。乗換時間は 0。該当経路がなければ `nullopt`。始点と終点が同じなら指定時刻の空経路。
- 時刻と所要時間は `uint64_t`。計算範囲外に到着する便は利用できない。

## 計算量

構築 $O(N+M)$、一回の経路計算 $O((N+M)\log M)$、領域 $O(N+M)$。辺数が $1$ 以下なら一回の経路計算は $O(N)$。
$N$ は頂点数、$M$ は運行パターン数。周期ごとの便を展開しません。 C++20、AVX2 不要です。

辺ごとに次の発車時刻を定数時間で求めて前向きに Dijkstra 法を適用する。最遅出発では辺を逆に見て、到着期限を満たす最後の発車時刻を使う。

```cpp
#include "daily/graph/PeriodicTimetableRoutes.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<PeriodicTripArc> trains{ {0,1,0,3,2}, {1,2,0,4,3} };
        const PeriodicTimetableRoutes t(3,trains);
        assert(t.earliest(0,2,0)->arrival==7);
        assert(t.latest(0,2,11)->departure==6);
}
```
