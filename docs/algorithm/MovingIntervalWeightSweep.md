---
title: 等速で動く点を時刻自由な固定幅区間で最も重く囲う
documentation_of: ../../daily/algorithm/MovingIntervalWeightSweep.hpp
---

重み・初期座標・速度を持つ点が一直線上を進む。時刻 $t\ge0$ と幅 $A$ の閉区間を一度選ぶとき、区間内の点の最大総重量を求める。

## API

`eez::daily::moving_interval_weight_sweep(points,width)`

最大重量、左端となる点の番号、その時刻の厳密な有理数を返す。 各点は {非負重量,初期座標,速度}。座標・速度の絶対値と幅は最大 $10^9$。空なら anchor=-1, weight=0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2\log N)$ 時間、$O(N)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/MovingIntervalWeightSweep.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=moving_interval_weight_sweep({ {1,0,2},{3,4,0} },0); assert(q.weight==4 && q.num==2*q.den);
}
~~~

## 成立する理由

重みが非負なので最適な閉区間の左端をある点に合わせられる。その点との相対座標が $[0,A]$ に入る時刻は各点につき一閉区間。同時刻の開始を加えた後、終了を引く前に最大を更新する。

**関連問題：** [ABC274F](https://atcoder.jp/contests/abc274/tasks/abc274_f)
