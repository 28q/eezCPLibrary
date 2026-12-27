---
title: 1・5・10額面で価格8の買物を繰り返し、投入する硬貨の総枚数を最小化する
documentation_of: ../../daily/algorithm/RepeatedEightCoinVend.hpp
---

初期財布の額面別個数が与えられる。価格8の品を一個ずつ買い、機械は最少枚数で釣銭を返す。受け取った硬貨も次回以降に使える。 指定個数を買うのに必要な投入枚数の最小値を返す。資金不足なら解なし。

## API

`repeated_eight_coin_vend(count,ones,fives,tens)`。個数上限は順に150,500,100,50。料金に届いた時点で精算。返却枚数は費用に含めない。

~~~cpp
#include "daily/algorithm/RepeatedEightCoinVend.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(repeated_eight_coin_vend(2,2,1,1)==5);
}
~~~

## 正当性と計算量

一回の支払と釣銭の共通硬貨を相殺すると、8枚の1、5と1三枚、5二枚、10一枚、10と1三枚の五形態で十分。最後だけ釣銭として5を得る。購入数が定まると総残金が決まるので、5と10の残数だけを状態にし最少投入枚数を更新する。

購入数 $C$、初期5・10硬貨数 $F,T$ として時間 $O(C(F+C+1)(T+1))$、空間 $O((F+C+1)(T+1))$。
