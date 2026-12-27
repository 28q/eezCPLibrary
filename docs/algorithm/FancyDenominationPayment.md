---
title: 二つの額面の通常コインで不足する分を補い、ちょうど支払う追加コイン枚数を最小化する
documentation_of: ../../daily/algorithm/FancyDenominationPayment.hpp
---

額面1と $K$ の通常コインが所定枚数あり、同じ二額面の追加コインを無制限に使える。釣り銭なしで指定額を支払う。 必要な追加枚数と、支払う1額面・$K$ 額面の総枚数を返す。

## API

`fancy_denomination_payment(amount,k,ones,large)`。金額・在庫 $10^{18}$ 以下、$K$ は正。

~~~cpp
#include "daily/algorithm/FancyDenominationPayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=fancy_denomination_payment(17,5,2,1); assert(z.extra==2 && z.ones+5*z.large==17);
}
~~~

## 正当性と計算量

$K$ 額面を $t$ 枚使うと必要な追加は $\max(0,t-A_K)+\max(0,M-Kt-A_1)$。二つの折れ線の和なので、整数範囲の端と二つの折点の前後で最小を得る。購入不要な在庫を無理に使い切る必要はない。

時間・空間 $O(1)$。
