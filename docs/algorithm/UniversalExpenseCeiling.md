---
title: 各人に実費と共通上限の小さい方を支給し、予算内の最大上限を求める
documentation_of: ../../daily/algorithm/UniversalExpenseCeiling.hpp
---

非負の個別交通費 $a_i$ があり、一律の非負整数上限 $x$ を決めて支給額を $\min(a_i,x)$ とする。総支給額が予算以下でなければならない。 最大の有限上限を返し、任意上限で可能なら上限なしを返す。

## API

`universal_expense_ceiling(expenses,budget)`。各実費は非負64ビット。 `nullopt` は全額支給可能なため上限なし。合計の64ビット溢れを生じない。

~~~cpp
#include "daily/algorithm/UniversalExpenseCeiling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(universal_expense_ceiling({1,5,8},9)==4 && !universal_expense_ceiling({1,2},3));
}
~~~

## 正当性と計算量

実費の昇順に処理し、残り人数 $s$ で予算残額 $B$ を割る。最小の未処理実費まで全員に支給できなければ $\lfloor B/s\rfloor$ が最大。できればその最小者へ全額を確定し、対象から外せる。

人数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
