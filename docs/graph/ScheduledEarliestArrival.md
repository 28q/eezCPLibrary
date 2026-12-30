---
title: 時刻表ネットワークの最早到着 (ScheduledEarliestArrival)
documentation_of: ../../daily/graph/ScheduledEarliestArrival.hpp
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
