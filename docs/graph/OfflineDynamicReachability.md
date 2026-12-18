---
title: 辺の有効期間付き有向グラフの到達可能性 (OfflineDynamicReachability)
documentation_of: ../../daily/graph/OfflineDynamicReachability.hpp
---

有向辺の有効期間と、時刻を指定したクエリが与えられる。その時刻に有効な辺だけを使った到達可能性や、到達できる頂点の個数を求める。

## 問題例

期間内だけ通行できる一方通行の辺がある。指定時刻ごとに、二地点間の到達可否、ある地点からの到達先数、または到達可能な順序付き頂点対の総数を答える。

## API

- `offline_dynamic_reachability(n,arcs,queries)`: `DirectedArcLifetime{from,to,begin,end}` は半開区間 `[begin,end)` で有効。
- `TimedReachabilityQuery{time,kind,from,to}` の `kind` は `pair`（可否を 0/1 で返す）、`from_count`（起点から到達できる頂点数）、`total_pairs`（順序付き到達可能頂点対数）。
- 出力はクエリ入力順。長さ 0 のパスにより各頂点から自分へは到達可能。同じ時刻のクエリや、重複した辺の有効期間を許す。
- 閉包を保持するので頂点数が小さい場合向け。増加だけのオンライン問題には `IncrementalReachability` を使う。

## 計算量

時間 $O(N\lceil N/64\rceil+(M+Q+N\lceil N/64\rceil M)\log(Q+2))$、領域 $O(N^2+M\log(Q+2)+Q)$。
$N$ は頂点数、$M$ は期間付き辺数、$Q$ はクエリ数。ロールバック履歴の最悪上界は一つの探索枝で $O(N^2)$ 件です。 C++20、AVX2 不要です。

クエリ時刻を圧縮し、辺の有効期間を区間木に載せる。遷移閉包をビット列で持ち、辺の追加で新たに立ったビットだけを記録してロールバックする。

```cpp
#include "daily/graph/OfflineDynamicReachability.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        using Kind = ReachabilityQueryKind;
        const std::vector<DirectedArcLifetime> arcs{ {0,1,0,5}, {1,2,3,8} };
        const std::vector<TimedReachabilityQuery> q{ {4,Kind::pair,0,2}, {5,Kind::pair,0,2} };
        const std::vector<std::uint64_t> expected{1,0};
        assert(offline_dynamic_reachability(3,arcs,q) == expected);
}
```
