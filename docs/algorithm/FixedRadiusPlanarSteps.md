---
title: 歩幅が一定の平面移動で指定の整数座標に立つ最少歩数
documentation_of: ../../daily/algorithm/FixedRadiusPlanarSteps.hpp
---

## 問題

平面で任意の向きにちょうどRだけ進む操作を繰り返す。原点から指定整数座標に至る最少回数を丸め誤差なく求める。

## API

`fixed_radius_steps(radius,x,y)`。歩幅は正の `uint32_t`、目標は `int32_t` 二座標。原点は 0 歩。平方根は使わず完全に整数計算する。

## 計算量

座標の最大絶対値を $C$ として時間 $O(\log(C+2))$ 以下（実装は固定 32 回）、空間 $O(1)$。

## なぜ正しいか

一歩で届く距離はちょうど $R$ だけ。二歩で届く距離は連続な区間 $[0,2R]$、以降は一歩増やすたび到達半径が $R$ 増え、内側もすべて埋まる。よって一歩未満の正距離だけ特別扱いし、それ以外は必要半径を超える最小整数歩数を二乗比較で厳密に求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FixedRadiusPlanarSteps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(fixed_radius_steps(5,3,4)==1 && fixed_radius_steps(5,0,1)==2);
}
~~~
{% endraw %}
