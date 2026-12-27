---
title: 消費と返却の異なる交換を行える最大回数を求める
documentation_of: ../../daily/algorithm/RepeatedBottleExchangePlan.hpp
---

保有個数と交換規則 $(A_i,B_i)$ が与えられる。高々保有数の $A_i$ 個を渡して $B_i<A_i$ 個取り戻す交換を繰り返す。最多交換回数を求める。

## API

`eez::daily::repeated_bottle_exchange_plan(held,offers)`

exchanges、remaining、各規則の使用回数 times。 初期在庫は uint64。必要数は正、返却数は0以上。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 規則数 $M$ に対して $O(M\log M)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedBottleExchangePlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=repeated_bottle_exchange_plan(8,{ {5,4},{3,0} }); assert(q.exchanges==5 && q.remaining==1);
}
~~~

## 成立する理由

使える規則のうち純減が最小のものを選べば、交換後の保有数を最大に保てる。使用不能になった規則はもう復活しないため、純減順に同じ規則を商でまとめて適用する。

**関連問題：** [ABC415D](https://atcoder.jp/contests/abc415/tasks/abc415_d)
