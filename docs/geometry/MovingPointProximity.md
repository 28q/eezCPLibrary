---
title: 等速で移動する平面上の2点が近接する時刻
documentation_of: ../../daily/geometry/MovingPointProximity.hpp
---

等速直線運動をする2点と距離の上限、対象の時間範囲に対して、点間距離が上限以下になる時刻の区間を求める。

## API

- `eez::daily::planar::moving_point_proximity(a,b,radius,lo,hi)`：閉区間 $[lo,hi]$ 内で距離条件を満たす最初・最後の時刻を返す。距離が上限と等しい場合も含める。該当時刻がなければ `nullopt`、1点だけならペアの両方が同じ時刻。
- `MovingPlanarPoint{position,velocity}` の位置は時刻0の値。時刻 $t$ の位置は $p+tv$。相対速度0なら、条件が全範囲で成立するか全範囲で不成立かのどちらか。負の時刻も指定できる。

値は `long double`。位置・速度成分・時刻・非負半径は有限で、絶対値が $10^{12}$ 以下、かつ $lo\le hi$ が必要。違反には `invalid_argument`。時間・領域は $O(1)$。
距離や時刻の厳密な境界判定は保証しない。接する場合や極めて短い区間では浮動小数点の丸めによって結果が変わることがある。

## 適用例

「2台の移動物体が一定距離以内になる時間帯の開始・終了を求める」。

## 使用例

~~~cpp
#include "daily/geometry/MovingPointProximity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const MovingPlanarPoint a{Point(0, 0), Point(1, 0)};
    const MovingPlanarPoint b{Point(0, 1), Point(0, 0)};
    const auto hit = moving_point_proximity(a, b, 1, -1, 1);
    assert(hit && hit->first == 0 && hit->second == 0);
}
~~~
