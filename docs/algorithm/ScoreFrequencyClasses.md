---
title: 個別加点のたびに存在する得点の種類数を求める
documentation_of: ../../daily/algorithm/ScoreFrequencyClasses.hpp
---

同点から開始する各選手に対し、指定した一人の点数を符号付きで更新する。 各更新直後の異なる得点の種類数と、指定得点の人数を返す。

## API

`ScoreFrequencyClasses(n,initial=0)`。選手番号は0始まり。`change(id,delta)` は更新後の種類数、`frequency(score)` はその得点の人数、`score(id)` は現在値。点数の64ビット超過・不正番号は例外。

~~~cpp
#include "daily/algorithm/ScoreFrequencyClasses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ScoreFrequencyClasses s(3); assert(s.change(0,5)==2); assert(s.change(1,5)==2 && s.frequency(5)==2);
}
~~~

## 正当性と計算量

得点別人数表を常に正の頻度だけに保つ。古い得点の人数を一つ減らし最後なら消し、新得点に一人加える。全得点の重複を毎回数え直すことなく、キー数が求める階級数に一致する。

構築 $O(N)$、個別更新・人数照会 $O(\log(D+2))$、得点照会 $O(1)$。空間 $O(N+D)$。$D$ は現在の得点種類数。
