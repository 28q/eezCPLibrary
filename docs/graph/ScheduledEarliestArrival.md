---
title: 時刻表ネットワークの最早到着 (ScheduledEarliestArrival)
documentation_of: ../../daily/graph/ScheduledEarliestArrival.hpp
---

出発・到着時刻が固定された便、開始地点、開始時刻が与えられる。各地点への最早到着時刻と、その便の列を求める。

## 問題例

駅で待つことができるとき、先に出る普通列車より後発の快速が早く着く場合も含めて、最短の乗継を求める。

## API

- `ScheduledEarliestArrival(n,trips)`: `ScheduledTrip{from,to,departure,arrival}` の列を前処理する。
- `earliest_from(source,start_time)`: 各地点への最早到着を表す `Paths` を返す。時刻は符号付き 64 ビット、`departure <= arrival`。
- `arrival(v)` は到着時刻、`arrivals()` は全地点の到着時刻列。`itinerary(v)` は一つの最早経路の便 ID 列。
- 待機および到着時刻と同時刻の乗継を許す。乗継の最低時間は $0$。到達不能なら `nullopt`。
- 出発地点の最早到着は開始時刻で、便列は空。最早の旅程が複数あるとき、そのどれを返すかは未規定。

## 計算量

構築 $O(N+M\log(M+2))$、検索 $O(N+P\log(M+2))$、領域 $O(N+M)$、経路復元 $O(L)$。
$N$ は地点数、$M$ は便数、$P$ は便がある異なる有向地点対の数、$L$ は経路の便数です。 C++20、AVX2 不要です。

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
