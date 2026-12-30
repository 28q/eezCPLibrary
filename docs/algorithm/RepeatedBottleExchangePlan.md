---
title: x≥A[i] のとき x←x−A[i]+B[i] を行える最大回数
documentation_of: ../../daily/algorithm/RepeatedBottleExchangePlan.hpp
---

初期整数 x と整数対 (A[i],B[i])（0≤B[i]<A[i]）が与えられる。x≥A[i] の場合に x←x−A[i]+B[i] と更新できる。最大更新回数を求める。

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
