---
title: 辺ラベル付き最短経路（連続使用の開始費用）
documentation_of: ../../daily/graph/LabeledBoardingRoute.hpp
---

ラベル付き有向辺の費用と頂点・ラベルごとの使用開始費用に対し、同じラベルの辺の連続区間では開始費用を一度だけ加える最小費用経路を求める。

## 問題例

ラベル付き辺を連続使用する区間ごとに初回だけ開始費用を足す最短路。頂点・ラベルごとに開始可否と費用を指定できる。[ARC061 E](https://atcoder.jp/contests/arc061/tasks/arc061_c) は開始費用が一律の例。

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
