---
title: 区間別速度上限・加速度上限の速度関数の最大積分値
documentation_of: ../../daily/algorithm/TrainSpeedEnvelope.hpp
---

## 問題

各区間の継続時間と制限速度、加速度の絶対値1、始終端速度0のもとで最大走行距離を求める。

## API

`train_speed_envelope(duration,cap)` は最大距離の4倍を表す整数を返す。

各時間は正で最大10億、制限速度は0から10億。距離の4倍が64ビットで表現不能なら overflow_error。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

境界の上限速度を前後2方向から伝播する。区間内で速さを最大にするのは、左から加速する直線、右から逆算する減速直線、速度上限の最小値。台形または三角形の面積を整数演算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TrainSpeedEnvelope.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(train_speed_envelope(std::vector<std::uint32_t>{3},std::vector<std::uint32_t>{10})==9);
}
~~~
{% endraw %}
