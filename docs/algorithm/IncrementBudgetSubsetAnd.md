---
title: 単位増加の総予算でK個のビットANDを最大化する
documentation_of: ../../daily/algorithm/IncrementBudgetSubsetAnd.hpp
---

非負整数列の好きな要素を合計 $M$ 回まで1ずつ増加できる。その後に $K$ 個の異なる添字を選び、選んだ値のビットANDを求める。 達成できる最大ANDと選択添字・各要素の増加量を返す。

## API

`increment_budget_subset_and(values,k,budget)`。要素と予算は32ビット非負、件数100万以下、$1\le K\le N$。最終値は33ビットになる場合がある。

~~~cpp
#include "daily/algorithm/IncrementBudgetSubsetAnd.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,4,6}; auto z=increment_budget_subset_and(a,2,3); assert(z.value==6);
}
~~~

## 正当性と計算量

希望ビット集合 $m$ がすべて立つまでの最小増加量を各要素で計算する。足りない最上位ビットを立てるとき、それより下は希望ビットだけを残し、高い部分を変えないのが最小。安い順に $K$ 個の増加量の和が予算以内なら実現可能。可能性はビットを消すと保たれるので高い桁から貪欲に立てられる。

ビット幅 $W$（ここでは33）として時間 $O(WN\log N)$、空間 $O(N)$。
