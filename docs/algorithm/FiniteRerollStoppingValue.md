---
title: 残りの振り直しを失う代わりに出目を確定できるゲームの最適期待得点を求める
documentation_of: ../../daily/algorithm/FiniteRerollStoppingValue.hpp
---

同じ確率で選ばれる面得点の列と、ダイスを振れる最大回数がある。各回の出目を見て確定するか、捨ててもう一度振るか選ぶ。最後の出目は確定させる。 最適な停止方針の期待得点と、残り回数ごとの継続価値を返す。

## API

`finite_reroll_values(scores,throws)` の要素 $i$ はあと $i+1$ 回振れるときの価値。面は非空の符号付き32ビット、回数0なら空。重複面は確率の重みになる。Kick Start「Lucky Dip」のように初回の抽選後に $K$ 回引き直せる場合は、最大試行数を $K+1$ とする。

~~~cpp
#include "daily/algorithm/FiniteRerollStoppingValue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=finite_reroll_values({1,2,3,4,5,6},2); assert(v.size()==2 && v[0]==3.5L && v[1]==4.25L);
}
~~~

## 正当性と計算量

一回の価値は平均。あと $k$ 回振れるとき各面で、確定した得点と残り $k-1$ 回の期待値の大きい方を選ぶ。整列した面のうち継続値以下の範囲は上限検索でき、残りの得点和は累積和で求まる。

面数 $F$、回数 $T$ として時間 $O((F+T)\log(F+2))$、空間 $O(F+T)$。
