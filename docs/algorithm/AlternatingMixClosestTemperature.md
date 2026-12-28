---
title: 二つの温度を交互に一杯ずつ注ぎ、目標平均に最も近くする
documentation_of: ../../daily/algorithm/AlternatingMixClosestTemperature.hpp
---

高温側から、等量を高温・低温の順に交互に注ぐ。1杯以上でいつでも終了できる。 平均温度と目標の絶対差を最小にする杯数。同率なら少ない方を返す。

## API

`alternating_mix_closest_temperature(hot,cold,target)`。$0\le C<H\le10^6, C\le T\le H$。

~~~cpp
#include "daily/algorithm/AlternatingMixClosestTemperature.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_mix_closest_temperature(41,15,30)==7);
}
~~~

## 正当性と計算量

偶数杯は常に二温度の中点。奇数 $2k+1$ 杯の平均は $H$ から中点へ単調に下がる。目標が中点より上なら、等しくなる実数解 $k=(H-T)/(2T-H-C)$ の切り下げとその次を分数のまま比較する。

時間・空間 $O(1)$。
