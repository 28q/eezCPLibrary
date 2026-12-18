---
title: 燃料購入と移動の最小費用 (FuelPriceRouting)
documentation_of: ../../daily/graph/FuelPriceRouting.hpp
---

給油単価を持つ頂点、燃料消費量を持つ有向辺、タンク容量・初期燃料・終点で必要な燃料が与えられる。条件を満たす経路と給油計画の最小費用を求める。

## 問題例

燃料が安い地点で追加購入しながら、タンク容量を超えずに目的地へ移動する最安の給油計画を求める。

頂点と残り燃料を状態にし、燃料の購入・道路の通過を辺とする状態グラフで Dijkstra 法を実行する。

## API

`minimum_fuel_route(price, roads, capacity, source, target, initial_fuel=0, required_fuel=0)`。
`FuelRoad{source,target,consumption}` は有向辺です。無向の道路は逆方向も追加します。
`FuelRoute{cost, final_fuel, actions}` は費用、到着燃料、順序付きの購入・移動操作を返します。
`FuelAction` の `kind` は `Buy` または `Travel`、`vertex` は操作開始の頂点、`amount` は購入量または消費量です。
`road` は移動なら入力順の辺 ID、購入なら辺数です。燃料は整数単位で捨てる操作はありません。
費用が `uint64_t` に収まる計画がなければ `nullopt`。終点での購入により、必要量を満たして終了することもできます。
初期燃料・終点で必要な燃料はともにタンク容量以下とし、容量を超える消費量の辺は通れません。
費用が同じ最適計画の間で、到着燃料や操作数は最適化しません。

## 計算量

容量を $B$ として時間 $O((N+M)(B+1)\log((N+M)(B+1)+2))$、領域 $O((N+M)(B+1))$。
頂点数を $N$、辺数を $M$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/graph/FuelPriceRouting.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::uint64_t> prices{2, 20, 0};
    const std::vector<FuelRoad> roads{ {0, 1, 1}, {1, 2, 1} };
    assert(minimum_fuel_route(prices, roads, 2, 0, 2)->cost == 4);
}
```
