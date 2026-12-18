---
title: 連続 Fréchet 距離のしきい値判定
documentation_of: ../../daily/geometry/ContinuousFrechet.hpp
---

## 問題
2 本の折れ線と距離の上限 \(r\) が与えられる。双方の始点から終点まで、後戻りせずに連続して移動するとき、常に距離を \(r\) 以下に保てるか判定する。停止や移動速度の変更は可能とする。

頂点間だけを比較する離散版と異なり、辺の内部も通過できる。各辺対の自由空間は凸なので、入口と出口のパラメータがともに非減少なら、セル内を直線で接続できる。

## API
- `FrechetPoint{x,y}`: `long double` 座標。
- `continuous_frechet_within(a,b,r)`: 閾値以下であれば `true`。両方空なら `true`、片方だけ空なら `false`。同じ頂点の連続も可。
- 座標の絶対値と非負の \(r\) は \(10^{100}\) 以下。不正値は `std::invalid_argument`。浮動小数点判定のため、接する場合や極端にスケールが違う場合は丸め誤差で答えが変わり得る。厳密判定用途には使わない。

## 計算量
頂点数を \(N,M\) として、時間 \(O(NM+N+M)\)、追加領域 \(O(\min(N,M))\)。

~~~cpp
#include "daily/geometry/ContinuousFrechet.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<FrechetPoint> a = { {0,0}, {6,0} };
    const std::vector<FrechetPoint> b = { {0,0}, {3,0}, {6,0} };
    assert(continuous_frechet_within(a,b,0));
}
~~~
