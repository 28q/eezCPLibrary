---
title: 乗車料金つきラベル付き最短経路 (LabeledBoardingRoute)
documentation_of: ../../daily/graph/LabeledBoardingRoute.hpp
---

各辺のラベルと移動費用、各頂点で各ラベルに乗り始める費用、始点と終点が与えられる。同じラベルの辺を続ける間は乗車料金を払い直さず、最小費用の経路を求める。

## 問題例

複数の鉄道会社が運行する路線で、同じ会社を使い続ける間は最初の一度だけ料金を払う。初乗りが駅・会社ごとに異なる場合や、特定の駅では乗車できない場合も扱える。[ARC061 E](https://atcoder.jp/contests/arc061/tasks/arc061_c) は初乗り一律の例。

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
