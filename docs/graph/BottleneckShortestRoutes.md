---
title: 最大辺リスクを最小化する最短経路 (BottleneckShortestRoutes)
documentation_of: ../../daily/graph/BottleneckShortestRoutes.hpp
---

各辺に非負のリスクと長さが付いた有向グラフと始点が与えられる。各終点に対し、経路上の最大リスクを最小化し、その条件を満たす経路のうち長さの和が最小のものを求める。

## 問題例

通る道路の最大難易度を最小化し、同じ最大難易度なら総移動時間を最小化する。

## API
- `BottleneckShortestRoutes(n, arcs, source)`: 各 `Arc{from, to, risk, length}` を登録する。有向多重辺と自己ループを許す。
- `minimum_risk(t)` / `minimum_risk_path(t)`: 最小リスクまたはそれを達成する入力辺 ID 列。長さを最小化するとは限らない。
- `shortest_at_minimum_risk(t)` / `shortest_batch(targets)`: 最小リスクと、その条件下での最短長および入力辺 ID 列。バッチの結果は入力順。

到達不能は `nullopt`。始点への空経路はリスク・長さとも 0。最適な長さが `uint64_t` を超える場合、外側の値は存在し、`Route::length` が `nullopt`、辺列は空になる。範囲外頂点は例外。
## 計算量

構築と長さ探索 1 回$O(N+M\log M)$、最小リスク$O(1)$、復元（返す辺数を $P$ とする）$O(P)$、作業領域（出力を除く）$O(N+M+Q)$。辺数が $1$以下なら、その整列費用は入力走査に含まれる。
バッチは到達可能な終点の最小リスクの種類数だけ長さ探索を行う。終点数 $Q$、種類数 $B$ に対し、振り分けは $O(Q\log(B+2))$。最大リスクと合計長を単一の辞書順ラベルとしてダイクストラ法で更新すると、後から大きいリスクの辺を通る際に順位が逆転し得るので、二段階で求める。 C++20、AVX2 不要です。

最大リスクだけをダイクストラ法で求め、その値以下の辺に限定して長さを最小化する。同じリスクの終点をまとめて処理できる。

```cpp
#include "daily/graph/BottleneckShortestRoutes.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using R = BottleneckShortestRoutes;
    const std::vector<R::Arc> arcs{ {0,1,1,100}, {0,1,2,1}, {1,2,4,1} };
    const R index(3, arcs, 0);
    assert(index.minimum_risk(1) == 1);
    const auto answer = index.shortest_at_minimum_risk(2);
    assert(answer && answer->risk == 4 && answer->length == 2);
}
```
