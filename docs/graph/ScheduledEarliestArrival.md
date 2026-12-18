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
- `arrival(v)` は最早到着の optional。`arrivals()` は全地点の optional 時刻列への const 参照。`itinerary(v)` は一つの最早経路を、時系列の入力便 ID の列で返す。
  Paths は結果と復元情報を所有する。前計算オブジェクトの破棄後も使えるが、arrivals の参照自体は Paths に従う。
- 待機および到着時刻と同時刻の乗継を許す。乗継の最低時間は $0$。到達不能な地点については時刻・便列とも `nullopt`。符号付き64ビットの最小・最大時刻も有効で、時刻に番兵値は使わない。
- 出発地点の最早到着は開始時刻で、便列は空。最早の旅程が複数あるとき、そのどれを返すかは未規定。

地点は 0 始まり。範囲外の頂点は std::out_of_range、地点数が負または到着が出発より早い便は std::invalid_argument。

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
