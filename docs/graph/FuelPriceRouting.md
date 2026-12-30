---
title: 頂点での資源追加費用・辺での資源消費付き最短路
documentation_of: ../../daily/graph/FuelPriceRouting.hpp
---

頂点ごとの資源単位追加費用、辺の資源消費量、資源容量・初期量・終点での必要量に対し、資源量の制約を満たす始点から終点までの最小追加費用と操作列を求める。

## 問題例

容量制約付き整数資源を頂点ごとの単位費用で追加・辺で消費する経路探索。資源を捨てる操作はない。

頂点と残り燃料を状態にし、燃料の購入・道路の通過を辺とする状態グラフで Dijkstra 法を実行する。

## API

`minimum_fuel_route(price, roads, capacity, source, target, initial_fuel=0, required_fuel=0)`。
`FuelRoad{source,target,consumption}` は有向辺です。無向の道路は逆方向も追加します。
`FuelRoute{cost, final_fuel, actions}` は費用、到着燃料、順序付きの購入・移動操作を返します。
`FuelAction` の `kind` は `Buy` または `Travel`、`vertex` は操作開始の頂点、`amount` は購入量または消費量です。
`road` は移動なら入力順の辺 ID、購入なら辺数です。燃料は整数単位で捨てる操作はありません。
費用が `uint64_t` に収まる計画がなければ `nullopt`。終点での購入により、必要量以上を満たして終了することもできる。連続する同じ地点の購入操作は一件にまとめて返す。
初期燃料・終点で必要な燃料はともにタンク容量以下とし、容量を超える消費量の辺は端点を検査した後で探索から除く。範囲外の頂点は `std::out_of_range`、初期・必要燃料が容量を超える場合は `std::invalid_argument`。
費用が同じ最適計画の間で、到着燃料や操作数は最適化しません。

## 計算量

頂点数 $N$、入力辺数 $M$、タンク容量 $B$ 以下の消費量の辺数 $F$ とする。$X=(N+F)(B+1)$ とすると、$X\ge2$ では時間 $O(M+X\log X)$、追加領域 $O(X)$。$X=1$ なら時間 $O(M+1)$、追加領域は定数。容量を超える辺は入力検査以外の費用に影響しない。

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
