---
title: 全量を相異なる単位倍数に分けて個数を最大にする
documentation_of: ../../daily/algorithm/DistinctUnitPortions.hpp
---

総量 $S$ を、互いに異なる正の $U$ の倍数に分ける。 合計がちょうど $S$ となる最大個数とその簡潔な分割表現を返す。

## API

`distinct_unit_portions(total,unit)` の結果は `(count,last)`。先頭 $count-1$ 項は $U,2U,\ldots$、末項だけ `last`。単位で割れなければ `nullopt`、総量 0 は空分割、単位 0 は不正。

~~~cpp
#include "daily/algorithm/DistinctUnitPortions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=distinct_unit_portions(28,2); assert(p && p->first==4 && p->second==16);
}
~~~

## 正当性と計算量

$k$ 個の相異なる正の単位数の和は少なくとも $k(k+1)/2$。逆にこの量以上なら余剰を最大の項に足せばよい。積を取る前に偶数の因子を半分にし、除算でしきい値を判定する。

時間 $O(\log(S+2))$、追加空間 $O(1)$。
