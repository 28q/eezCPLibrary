---
title: 選んだ要素の値を加点してから 1 減らす K 回以下の最大総和
documentation_of: ../../daily/algorithm/DiminishingAttractionHarvest.hpp
---

各種類の現在価値は非負整数。一手で任意の正価値の種類を選び、現在価値を得てその種類の価値を1減らす。手数は高々 $K$ とする。 最大獲得額と、元の各種類に使った手数を返す。

## API

`diminishing_attraction_harvest(values,k)`。32ビット非負価値、件数100万以下。最大獲得額が64ビットに収まらなければ例外。

~~~cpp
#include "daily/algorithm/DiminishingAttractionHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{4,2}; auto z=diminishing_attraction_harvest(a,4); assert(z.reward==11 && z.uses[0]==3);
}
~~~

## 正当性と計算量

種類 $i$ は値 $a_i,a_i-1,\ldots,1$ の列を提供し、この和集合の上位 $K$ 件は各列の接頭辞になる。閾値を二分探索し、その厳密上の値を等差数列の和で取り、閾値と同額の残数を配る。個々の手を列挙しない。

最大価値 $V$ に対し時間 $O(N\log(V+2))$、空間 $O(N)$。
