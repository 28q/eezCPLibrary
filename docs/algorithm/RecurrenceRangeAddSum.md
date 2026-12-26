---
title: 二次線形漸化列を区間へ加算して総和を保つ
documentation_of: ../../daily/algorithm/RecurrenceRangeAddSum.hpp
---

固定係数 $u,v$ の漸化式 $f_{i+2}=u f_i+v f_{i+1}$ を用いる。更新ごとに初項・第二項を指定し、任意区間へその数列を加算する。区間和を法 $m$ で管理する。

## API

`eez::daily::RecurrenceRangeAddSum(a,u,v,m); add(l,r,first,second); sum(l,r)`

半開区間への漸化列加算と区間和。Fibonacci 加算は $u=v=1$ の一例。 法は正の int で素数条件なし、値・係数・初期二項は符号付き int。法の違反は `invalid_argument`、不正な区間は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、更新・照会 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RecurrenceRangeAddSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RecurrenceRangeAddSum p({0,0,0,0,0},1,1,100); p.add(0,5,1,1); p.add(2,4,3,4); assert(p.sum(0,5)==19);
}
~~~

## 成立する理由

初期二項に対し各位置の値と区間和は線形である。二つの基底列とそれぞれの累積和を前計算すれば、開始を任意箇所へずらしたときの新しい二項と節点への加算和が定数時間で決まる。遅延タグは節点左端での二項に統一し、加算同士を係数別に重ねる。

**関連問題：** [CF446C](https://codeforces.com/problemset/problem/446/C)
