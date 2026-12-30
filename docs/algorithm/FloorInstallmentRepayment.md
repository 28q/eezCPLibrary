---
title: 整数商による減少漸化式の到達期限付き最大除数
documentation_of: ../../daily/algorithm/FloorInstallmentRepayment.hpp
---

非負整数 $P,M,D$ に対し、正整数 $X$ を固定して $R_0=P$、$R_{i+1}=\max(0,R_i-\max(M,\lfloor R_i/X\rfloor))$ とする。$R_D=0$ を満たす最大の $X$、無上限、または実行不能を求める。

関連する一般版: [整数商で減少する漸化式の最大除数](GroupedQuotaRepayment.hpp.html)。

## API

`floor_installment_repayment(principal,days,minimum)` は `Kind::finite` と最大の `divisor`、または `unlimited,impossible` を返す。全入力非負64ビット。$P=0$ は無上限。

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

更新後の $R$ は $X$ と更新前の $R$ について単調非減少なので、条件を満たす最大の $X$ を二分探索する。現在の商 $y=\lfloor R/X\rfloor>M$ が変わらない反復回数は $\lfloor(R-Xy)/y\rfloor+1$。商が $M$ 以下になれば定数減算だけになる。商が $\sqrt P$ を超える反復回数と、それ以下の異なる正の商の数は、いずれも $O(\sqrt P)$。

初期値 $P>0$、反復上限 $D$ に対して時間 $O(\min(D,\sqrt P)\log(P+2))$、空間 $O(1)$。
