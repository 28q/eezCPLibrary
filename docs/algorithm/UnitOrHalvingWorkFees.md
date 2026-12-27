---
title: 一件ずつ削減または切捨て半減してちょうど目標件数にする最小料金
documentation_of: ../../daily/algorithm/UnitOrHalvingWorkFees.hpp
---

仕事が $N$ 件あり、一件削減と現在件数の切捨て半減に別々の非負固定費用がかかる。 目標 $M$ 件にする最小料金と、最適解の単位削減・半減の使用回数を返す。

## API

`unit_or_halving_work_fees(n,m,unit,half)`。$0\le m\le n\le 10^{12}$、各費用は100万以下。

~~~cpp
#include "daily/algorithm/UnitOrHalvingWorkFees.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=unit_or_halving_work_fees(100,5,1,10); assert(a.cost==37);
}
~~~

## 正当性と計算量

現在値の半分が目標以上なら、まず半分までを半減一回か単位削減で進める。後で初めて半減を使う解で半減前に行った単位削減は、先に半減した後に同じ地点まで進めても回数が増えない。半分が目標未満なら単位削減のみ。

時間 $O(\log(N+2))$、追加空間 $O(1)$。
