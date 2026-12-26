---
title: 残量に比例する日次引き落としの最大除数を求める
documentation_of: ../../daily/algorithm/GroupedQuotaRepayment.hpp
---

残量 $D$ から毎日、現在残量を除数 $X$ で割った商と最低日量 $M$ の大きい方だけを引く（0 を下回ると終了）。$K$ 日以内に終える正の除数のうち指定上限以下で最大のものを求める。

## API

`eez::daily::grouped_quota_repayment(amount, days, minimum, max_divisor)`

最大の除数。正の上限が無いか期日内に終えられない場合は `nullopt`。 全量は `uint64_t`。最低日量 0 は `invalid_argument`。商と残量を整数のまま扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 除数上限 $U$ に対し時間 $O((1+\sqrt D)\log(U+2))$、領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/GroupedQuotaRepayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(grouped_quota_repayment(10,4,2,10)==2);
}
~~~

## 成立する理由

除数を上げると各日の残量は減りにくくなるので可否で二分探索できる。ある日の商 $y>M$ は残量が $yX$ を下回るまで変わらないため、その日数をまとめて消費する。商が $\sqrt{D}$ 以上の日は高々 $\sqrt D$ 日で、それ未満の異なる商も高々 $\sqrt D$ 個である。

**関連問題：** [USACO 2020 January Silver Loan Repayment](https://usaco.org/index.php?page=viewproblem2&cpid=991)
