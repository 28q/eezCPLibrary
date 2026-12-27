---
title: すべての区間和の指定冪を右端別に合計する
documentation_of: ../../daily/algorithm/SubarraySumPowerTotals.hpp
---

整数列と非負整数 $K$ が与えられる。右端ごとに、そこまでの全非空連続区間の和の $K$ 乗を足した値を求める。

## API

`eez::daily::subarray_sum_power_totals(a,k)`

出力 [r] は右端 r を含む総和を $998244353$ で割った値。$K=0$ では各区間を 1 と数える。 負の値を許す。固定の小さい指数向け。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(K^2+N(K+1))$ 時間、出力以外に $O(K+1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarraySumPowerTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto t=subarray_sum_power_totals({1,2},2); assert(t==std::vector<int>({1,13}));
}
~~~

## 成立する理由

累積和 $P$ を用い $(P_{r+1}-P_l)^K$ を二項展開すると、各次数の過去の累積和の冪和だけで右端の全区間を評価できる。$P_{r+1}$ を評価に使った後で集計に追加する。

**関連問題：** [ABC399F](https://atcoder.jp/contests/abc399/tasks/abc399_f)
