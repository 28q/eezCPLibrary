---
title: 二色の材料比を入れ替えられる二種類の贈答セットを最多数作る
documentation_of: ../../daily/algorithm/ReversibleTwoIngredientKits.hpp
---

一セットには赤 $A$・青 $B$、または赤 $B$・青 $A$ が必要。二色それぞれの在庫が与えられる。 最多セット数と最初・二番目の配合で作る個数を返す。

## API

`reversible_two_ingredient_kits(red,blue,a,b)`。在庫各 $10^{18}$ 以下、配合は32ビット非負で両方0は禁止。

~~~cpp
#include "daily/algorithm/ReversibleTwoIngredientKits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=reversible_two_ingredient_kits(10,12,5,2); assert(z.first+z.second==3);
}
~~~

## 正当性と計算量

一セットずつ両色から $\min(A,B)$ を仮に引くと、残りは1セットにつきどちらか一色から差分を引くだけになる。残在庫で賄える各色の差分単位数の和がセット数以上なら十分。この条件は個数で単調なので二分探索する。

在庫合計 $S$ として時間 $O(\log(S+2))$、空間 $O(1)$。
