---
title: 残高の整数商と最低額で返済できる最大分母を求める
documentation_of: ../../daily/algorithm/FloorInstallmentRepayment.hpp
---

毎日、残りの元本 $R$ から $\max(M,\lfloor R/X\rfloor)$ を返し、完済したら停止する。分母 $X$ は期間を通して同じ正整数。 期限内に完済できる最大の分母、無上限または不可能を求める。

カタログでは同じ契約を二度数えず、[残量に比例する日次引き落としの最大除数を求める](GroupedQuotaRepayment.hpp.html) に統合している。このページと既存APIは今まで通り利用できる。

## API

`floor_installment_repayment(principal,days,minimum)` は `Kind::finite` と最大の `divisor`、または `unlimited,impossible` を返す。全入力非負64ビット。元本0は無上限。

~~~cpp
#include "daily/algorithm/FloorInstallmentRepayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto r=floor_installment_repayment(10,3,3); assert(r.kind==InstallmentLimit::Kind::finite && r.divisor==2);
}
~~~

## 正当性と計算量

分母が大きいほど一日後の残高は小さくならない（残高自体についても単調）。従って達成可能な分母を二分探索できる。現在の商 $y=\lfloor R/X\rfloor>M$ の返済は $(R-Xy)/y$ の整数商に1を足した日数だけ同じ額が続く。最低額に達した後は定額だけ。各判定で商が $\sqrt{P}$ を超す日数と、それ以下の異なる正商の数は、ともに $O(\sqrt P)$。

正元本 $P$、日数 $D$ に対して時間 $O(\min(D,\sqrt P)\log(P+2))$、空間 $O(1)$。
