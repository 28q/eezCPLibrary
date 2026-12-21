---
title: 矩形障害物を避ける直交最短路
documentation_of: ../../daily/geometry/RectilinearObstaclePath.hpp
---

## 問題

整数座標の始点・終点と軸平行な矩形障害物に対して、矩形の内部を通らない水平・垂直の最短折れ線を求める。
各矩形の境界は通れるが、ほかの矩形の内部に入る部分は通れない。

## API

- `eez::daily::shortest_rectilinear_obstacle_path(start,goal,obstacles,cell_budget=2000000)`。
- 障害物は `RectilinearObstacle{low,high}` の列で、各座標の下限・上限を渡す。重なりを許し、幅0または高さ0の矩形は無視する。
- 解があれば `RectilinearObstaclePath{length,points}` を返す。`length` は `uint64_t` の正確な長さ、`points` は始点から終点までの座標列で、一直線の途中の頂点は省く。
  有効な始点と終点が同じなら、長さ0でその点だけを返す。始点や終点が障害物内部、または到達不能なら `nullopt`。
- 各座標は $[-10^9,10^9]$。範囲外または上下限が逆なら `invalid_argument`。予算は圧縮後の格子点数 $XY$ ではなく、格子辺の中点などを含む $S=(2X-1)(2Y-1)$ に適用する。
  $S$ が予算を超えるか、圧縮格子の大きさ・障害物数のいずれかが `INT32_MAX` を超えると `length_error`。

~~~cpp
#include "daily/geometry/RectilinearObstaclePath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const RectilinearObstacle walls[]{ { {1,-1}, {3,1} } };
    const auto path = shortest_rectilinear_obstacle_path({0,0},{4,0},walls);
    assert(path && path->length == 6);
}
~~~

## 計算量

障害物の辺と両端点の座標に経路の折れ点を寄せても、最短長は増えない。
圧縮した格子の点・辺の中央に対し、矩形の内部を2次元差分でまとめて禁止し、Dijkstra 法で最短路を求める。

障害物数 $R$、圧縮座標数 $X,Y$、$S=(2X-1)(2Y-1)$ として時間 $O((R+S)\log(R+S))$、領域 $O(R+S)$。

$R+S$ が $1$ 以下なら定数時間。
