---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/graph/ScheduledEarliestArrival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ScheduledEarliestArrival.hpp
  bundledCode: "#line 2 \"daily/graph/ScheduledEarliestArrival.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ScheduledEarliestArrival.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct ScheduledTrip { int from,to; std::int64_t departure,arrival;\
    \ };\n\nclass ScheduledEarliestArrival {\n    using I=std::int64_t;\n    using\
    \ Id=std::size_t;\n    struct Link { int to; std::vector<Id> ordered,suffix_best;\
    \ };\n    int n_;\n    std::vector<ScheduledTrip> trips_;\n    std::vector<std::vector<Link>>\
    \ links_;\n\n    void check(int v) const {\n        if(v<0 || v>=n_) throw std::out_of_range(\"\
    scheduled route vertex\");\n    }\n\npublic:\n    class Paths {\n        friend\
    \ class ScheduledEarliestArrival;\n        int source_;\n        std::vector<std::optional<I>>\
    \ times_;\n        std::vector<int> parent_;\n        std::vector<Id> trip_;\n\
    \n        Paths(int n,int s):source_(s),times_(n),parent_(n,-1),trip_(n) {}\n\n\
    \    public:\n        std::optional<I> arrival(int target) const {return times_.at(target);}\n\
    \        const std::vector<std::optional<I>>& arrivals() const {return times_;}\n\
    \        std::optional<std::vector<Id>> itinerary(int target) const {\n      \
    \      if(!arrival(target)) return std::nullopt;\n            std::vector<Id>\
    \ route;\n            for(int v=target;v!=source_;v=parent_[v]) route.push_back(trip_[v]);\n\
    \            std::reverse(route.begin(),route.end());\n            return route;\n\
    \        }\n    };\n\n    ScheduledEarliestArrival(int n,std::span<const ScheduledTrip>\
    \ trips):n_(n),trips_(trips.begin(),trips.end()) {\n        if(n<0) throw std::invalid_argument(\"\
    negative scheduled route size\");\n        for(auto [u,v,d,a]:trips_) {\n    \
    \        check(u);check(v);\n            if(a<d) throw std::invalid_argument(\"\
    arrival precedes departure\");\n        }\n        links_.resize(n);\n       \
    \ std::vector<Id> order(trips_.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \        std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n            const\
    \ auto& a=trips_[i];const auto& b=trips_[j];\n            return std::tuple{a.from,a.to,a.departure,i}<std::tuple{b.from,b.to,b.departure,j};\n\
    \        });\n        for(Id i:order) {\n            const auto& t=trips_[i];\n\
    \            auto& row=links_[t.from];\n            if(row.empty() || row.back().to!=t.to)\
    \ row.push_back({t.to,{},{}});\n            row.back().ordered.push_back(i);\n\
    \        }\n        for(auto& row:links_) for(auto& link:row) {\n            link.suffix_best.resize(link.ordered.size());\n\
    \            Id best=link.ordered.back();\n            for(Id j=link.ordered.size();j-->0;)\
    \ {\n                const Id a=link.ordered[j];\n                if(std::pair{trips_[a].arrival,a}<std::pair{trips_[best].arrival,best})\
    \ best=a;\n                link.suffix_best[j]=best;\n            }\n        }\n\
    \    }\n\n    Paths earliest_from(int source,I start_time) const {\n        check(source);\n\
    \        Paths out(n_,source);\n        out.times_[source]=start_time;\n     \
    \   using Item=std::pair<I,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        queue.emplace(start_time,source);\n        while(!queue.empty())\
    \ {\n            const auto [time,u]=queue.top();queue.pop();\n            if(*out.times_[u]!=time)\
    \ continue;\n            for(const Link& link:links_[u]) {\n                const\
    \ auto it=std::lower_bound(link.ordered.begin(),link.ordered.end(),time,\n   \
    \                 [&](Id j,I t){return trips_[j].departure<t;});\n           \
    \     if(it==link.ordered.end()) continue;\n                const Id id=link.suffix_best[it-link.ordered.begin()];\n\
    \                const auto arrive=trips_[id].arrival;\n                if(!out.times_[link.to]\
    \ || arrive<*out.times_[link.to]) {\n                    out.times_[link.to]=arrive;out.parent_[link.to]=u;out.trip_[link.to]=id;\n\
    \                    queue.emplace(arrive,link.to);\n                }\n     \
    \       }\n        }\n        return out;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ScheduledEarliestArrival.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ScheduledEarliestArrival.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct ScheduledTrip { int from,to; std::int64_t departure,arrival;\
    \ };\n\nclass ScheduledEarliestArrival {\n    using I=std::int64_t;\n    using\
    \ Id=std::size_t;\n    struct Link { int to; std::vector<Id> ordered,suffix_best;\
    \ };\n    int n_;\n    std::vector<ScheduledTrip> trips_;\n    std::vector<std::vector<Link>>\
    \ links_;\n\n    void check(int v) const {\n        if(v<0 || v>=n_) throw std::out_of_range(\"\
    scheduled route vertex\");\n    }\n\npublic:\n    class Paths {\n        friend\
    \ class ScheduledEarliestArrival;\n        int source_;\n        std::vector<std::optional<I>>\
    \ times_;\n        std::vector<int> parent_;\n        std::vector<Id> trip_;\n\
    \n        Paths(int n,int s):source_(s),times_(n),parent_(n,-1),trip_(n) {}\n\n\
    \    public:\n        std::optional<I> arrival(int target) const {return times_.at(target);}\n\
    \        const std::vector<std::optional<I>>& arrivals() const {return times_;}\n\
    \        std::optional<std::vector<Id>> itinerary(int target) const {\n      \
    \      if(!arrival(target)) return std::nullopt;\n            std::vector<Id>\
    \ route;\n            for(int v=target;v!=source_;v=parent_[v]) route.push_back(trip_[v]);\n\
    \            std::reverse(route.begin(),route.end());\n            return route;\n\
    \        }\n    };\n\n    ScheduledEarliestArrival(int n,std::span<const ScheduledTrip>\
    \ trips):n_(n),trips_(trips.begin(),trips.end()) {\n        if(n<0) throw std::invalid_argument(\"\
    negative scheduled route size\");\n        for(auto [u,v,d,a]:trips_) {\n    \
    \        check(u);check(v);\n            if(a<d) throw std::invalid_argument(\"\
    arrival precedes departure\");\n        }\n        links_.resize(n);\n       \
    \ std::vector<Id> order(trips_.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \        std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n            const\
    \ auto& a=trips_[i];const auto& b=trips_[j];\n            return std::tuple{a.from,a.to,a.departure,i}<std::tuple{b.from,b.to,b.departure,j};\n\
    \        });\n        for(Id i:order) {\n            const auto& t=trips_[i];\n\
    \            auto& row=links_[t.from];\n            if(row.empty() || row.back().to!=t.to)\
    \ row.push_back({t.to,{},{}});\n            row.back().ordered.push_back(i);\n\
    \        }\n        for(auto& row:links_) for(auto& link:row) {\n            link.suffix_best.resize(link.ordered.size());\n\
    \            Id best=link.ordered.back();\n            for(Id j=link.ordered.size();j-->0;)\
    \ {\n                const Id a=link.ordered[j];\n                if(std::pair{trips_[a].arrival,a}<std::pair{trips_[best].arrival,best})\
    \ best=a;\n                link.suffix_best[j]=best;\n            }\n        }\n\
    \    }\n\n    Paths earliest_from(int source,I start_time) const {\n        check(source);\n\
    \        Paths out(n_,source);\n        out.times_[source]=start_time;\n     \
    \   using Item=std::pair<I,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        queue.emplace(start_time,source);\n        while(!queue.empty())\
    \ {\n            const auto [time,u]=queue.top();queue.pop();\n            if(*out.times_[u]!=time)\
    \ continue;\n            for(const Link& link:links_[u]) {\n                const\
    \ auto it=std::lower_bound(link.ordered.begin(),link.ordered.end(),time,\n   \
    \                 [&](Id j,I t){return trips_[j].departure<t;});\n           \
    \     if(it==link.ordered.end()) continue;\n                const Id id=link.suffix_best[it-link.ordered.begin()];\n\
    \                const auto arrive=trips_[id].arrival;\n                if(!out.times_[link.to]\
    \ || arrive<*out.times_[link.to]) {\n                    out.times_[link.to]=arrive;out.parent_[link.to]=u;out.trip_[link.to]=id;\n\
    \                    queue.emplace(arrive,link.to);\n                }\n     \
    \       }\n        }\n        return out;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/ScheduledEarliestArrival.hpp
  requiredBy:
  - tests/daily_reduction_and_timetable.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/ScheduledEarliestArrival.hpp
layout: document
title: "\u6642\u523B\u8868\u30CD\u30C3\u30C8\u30EF\u30FC\u30AF\u306E\u6700\u65E9\u5230\
  \u7740 (ScheduledEarliestArrival)"
---

出発・到着時刻が固定された便、開始地点、開始時刻が与えられる。各地点への最早到着時刻と、その便の列を求める。

## 問題例

各辺に出発・到着時刻を持つ移動候補があるグラフで、頂点待機を許した最早到着時刻を求める。出発時刻順と到着時刻順が異なる場合も扱う。

## API

- `ScheduledEarliestArrival(n,trips)`: `ScheduledTrip{from,to,departure,arrival}` の列を前処理する。
- `earliest_from(source,start_time)`: 各地点への最早到着を表す `Paths` を返す。時刻は符号付き 64 ビット、`departure <= arrival`。
- `arrival(v)` は最早到着の optional。`arrivals()` は全地点の optional 時刻列への const 参照。`itinerary(v)` は一つの最早経路を、時系列の $0$ 始まりの入力便 ID 列で返す。範囲外の地点は `arrival`・`itinerary` とも例外。
  Paths は結果と復元情報を所有する。前計算オブジェクトの破棄後も使える。`arrivals()` は `Paths` 内部への参照なので、その一時オブジェクトの寿命を越えて保持しない。
- 待機および到着時刻と同時刻の乗継を許す。乗継の最低時間は $0$。到達不能な地点については時刻・便列とも `nullopt`。符号付き64ビットの最小・最大時刻も有効で、時刻に番兵値は使わない。
- 出発地点の最早到着は開始時刻で、便列は空。最早の旅程が複数あるとき、そのどれを返すかは未規定。

地点は 0 始まり。範囲外の頂点は std::out_of_range、地点数が負または到着が出発より早い便は std::invalid_argument。

## 計算量

地点数 $N$、便数 $M$ に対し構築 $O(N+M\log M)$、保持領域 $O(N+M)$。
検索で到達済み地点から調べる有向地点対の集合を $A$、その対 $a$ の便数を $m_a$、キューへの到着時刻の登録回数（開始地点を含む）を $S$ とすると、時間 $O(N+\sum_{a\in A}\log(m_a+1)+S\log S)$、一時領域 $O(N+S)$。$S\le |A|+1$。
結果が持つ領域は $O(N)$、長さ $L$ の経路復元は $O(L)$。辺を含まない経路の復元は定数時間。便数が $1$ 以下なら構築の時間は $O(N)$。

同じ向きの停留所の組ごとに出発時刻でソートし、各接尾区間から最も早く着く便を取得する。早く着くほど後の選択肢が減らないので Dijkstra 法で到着が確定する。

```cpp
#include "daily/graph/ScheduledEarliestArrival.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ScheduledTrip> trips{ {0, 1, 0, 8}, {0, 1, 3, 4}, {1, 2, 4, 7} };
    const auto paths = ScheduledEarliestArrival(3, trips).earliest_from(0, 0);
    assert(paths.arrival(2) == 7);
    assert((paths.itinerary(2) == std::vector<std::size_t>{1, 2}));
}
```
