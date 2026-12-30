---
title: 全 N 記号が出るまでの復元抽出の重複回数の期待値（手番別）
documentation_of: ../../daily/algorithm/AlternatingCouponRepeatCosts.hpp
---

N 種類の記号を二人が交互に一様復元抽出し、全種が出た時点で終了する。既出記号を抽出した回数の期待値を手番別・既出種類数別に求める。

## API

`eez::daily::alternating_coupon_repeat_costs(n)`

出力 [i] の current と other は i 種既出のとき手番側と相手側の期待回数（法 998244353）。 $1\le N\le499122176$。

**計算量：** 法を $p$ として $O(N\log p)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingCouponRepeatCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=alternating_coupon_repeat_costs(1); assert(q[0].current==0 && q[0].other==0);
}
~~~

## 成立する理由

重複確率を s=i/N とする。重複すれば手番側だけ1回加算し、新種なら既出数が増える。どちらも手番は交代するので、同一iの2状態の一次方程式を解き i=N から戻せる。

**関連問題：** [ARC174C](https://atcoder.jp/contests/arc174/tasks/arc174_c)
