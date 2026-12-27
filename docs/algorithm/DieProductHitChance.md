---
title: 出目を順に掛けて初めて目標以上になった値が目標自身である確率を求める
documentation_of: ../../daily/algorithm/DieProductHitChance.hpp
---

積を1から始め、目標 $n$ 以上になるまで一様六面ダイスの出目を掛ける。 停止時の積がちょうど $n$ である確率を法998244353で返す。

## API

`die_product_hit_chance(n)` は正64ビット目標を受ける。$n=1$ では既に到達しているので1。

~~~cpp
#include "daily/algorithm/DieProductHitChance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(die_product_hit_chance(2)==598946612 && die_product_hit_chance(7)==0);
}
~~~

## 正当性と計算量

残りの倍率が $t$ のとき、次の有効な出目は2から6で一様（1はやり直し）。$t$ がその出目で割り切れない枝からは到達しない。よって割り切れる $d$ に対する $F(t/d)$ を足して5で割り、$F(1)=1$ とすればよい。

異なる残倍率の数 $S$ に対し時間 $O(S\log(S+2))$、空間 $O(S+\log(n+2))$。
