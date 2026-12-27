---
title: 二つの電池を交互に充放電して遊べる最大時間を求める
documentation_of: ../../daily/algorithm/TwoPackChargeLifetime.hpp
---

毎分、一方の電池を1充電し、他方から2消費する。開始時に両方が正で、消費側に2以上ある分だけ動かせる。消費側が0になる最後の一分も数える。 どちらを充電するかを自由に選んだ最大分数を返す。

## API

`two_pack_charge_lifetime(a,b)`。初期残量は非負32ビット、既に0があれば時間0。

~~~cpp
#include "daily/algorithm/TwoPackChargeLifetime.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(two_pack_charge_lifetime(4,4)==5);
}
~~~

## 正当性と計算量

和は毎分1減り、差の3での剰余は不変。大きい方を消費し続けると最大残量2以下まで両方正で保て、最後は(0,2)か(0,3)となる。(1,1)は初期状態以外では入れない。二本の残量が3を法として等しいときだけ終端和3、他は2。これ以上は消費できない。

時間・空間 $O(1)$。
