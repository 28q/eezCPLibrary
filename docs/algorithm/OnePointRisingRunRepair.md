---
title: 一点を任意整数に直して最長の狭義増加区間を作る
documentation_of: ../../daily/algorithm/OnePointRisingRunRepair.hpp
---

整数列の高々一点を任意の整数に変更できる。変更後に狭義単調増加となる最長の連続区間と、達成する変更を求める。

## API

`eez::daily::one_point_rising_run_repair(a)`

区間 [l,r)、変更添字と変更値。変更不要なら添字は −1。 元の値は int だが、変更値は int64_t を許す。区間外は変更しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OnePointRisingRunRepair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_point_rising_run_repair({1,2,9,5,6}); assert(p.r-p.l==5 && p.index==2);
}
~~~

## 成立する理由

変更点の両側には元から狭義増加の連が必要。左右の隣接値の間に整数が一個でも入れば両側をつなげる。つなげない場合は片側だけを一個延ばす二候補を調べる。

**関連問題：** [CF446A](https://codeforces.com/contest/446/problem/A)
