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
- 出力はクエリ入力順。長さ 0 のパスにより各頂点から自分へは到達可能。同じ時刻のクエリや、重複した辺の有効期間を許す。自己ループと空期間は到達可能性を増やさない。
- 頂点番号は $0$ 始まり。`from_count` は `to` を、`total_pairs` は両方の端点欄を参照しない。不正な頂点・逆転した有効期間は例外。
- 閉包を保持するので頂点数が小さい場合向け。増加だけのオンライン問題には `IncrementalReachability` を使う。

## 計算量

頂点数を $N$、辺数を $M$、照会数を $Q$、異なる照会時刻数を $T$、$W=\lceil N/64\rceil$ とする。
辺の有効期間を時刻のセグメント木に載せた件数を $A$ とすると、$A=O(M\log(T+1))$。どの照会時刻にも有効でない辺や自己ループは載せない。従って辺の登録があるときは $N\ge2$。

- $Q>0$：時間 $O(NW+Q\log Q+M\log(T+1)+ANW)$、領域 $O(N^2+Q+A)$。
- $Q=0$：頂点数と辺入力を検査し、閉包は作らない。時間 $O(M)$、追加領域 $O(1)$。この検査は辺がなければ定数時間。

クエリ時刻を圧縮し、辺の有効期間を区間木に載せる。遷移閉包をビット列で持ち、辺を追加するとき、新たに立ったビットを 64 ビット語ごとのマスクで記録して巻き戻す。
一つの探索枝上では各ビットを高々一度しか立てないため、履歴は高々 $O(N^2)$ 件。照会が $1$ 件なら、照会の整列・前処理の定数分は他の項に含まれる。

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
