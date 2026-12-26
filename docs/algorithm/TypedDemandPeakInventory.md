---
title: 需要を全て満たし保管数のピークを最小にする採取計画
documentation_of: ../../daily/algorithm/TypedDemandPeakInventory.hpp
---

時刻順に品目付きの入手機会と必須消費が与えられる。各機会を受け取るか見送るか選び、全消費を満たしたときの同時保管個数のピークを最小化する。

## API

`eez::daily::typed_demand_peak_inventory(events)`

最少ピークと、受け取るイベントの 0 始まりの位置。実現不能なら `nullopt`。 ペア `(supply, type)` の true は任意入手、false は当該型の 1 個消費。初期在庫は空。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/TypedDemandPeakInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=typed_demand_peak_inventory({ {true,3},{true,4},{true,3},{false,3} }); assert(p && p->peak==1 && p->supplies==std::vector<int>({2}));
}
~~~

## 成立する理由

消費を後ろから調べ、使える最も遅い同型の入手機会を割り当てる。既存の割当をより遅い未使用機会に付け替えても余分に保管する時間帯は増えない。後ろ向きの型別必要数でこの付け替えを一括実行できる。得た採用列を前から再生すればピークになる。

**関連問題：** [ABC333E](https://atcoder.jp/contests/abc333/tasks/abc333_e)
