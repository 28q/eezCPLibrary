---
title: 同じ主軸を持つ AND と OR の積をすべての三つ組について足す
documentation_of: ../../daily/algorithm/PivotAndOrTripleSum.hpp
---

非負整数列を与える。重複を許す順序付き添字 $(i,j,k)$ ごとに、$a_i$ と $a_j$ のビット積、$a_i$ と $a_k$ のビット和を求めて二値を掛ける。 全三つ組にわたる総和を指定した正整数で割った余りを返す。

## API

`pivot_and_or_triple_sum(a,mod=1000000007)`。入力は64ビット非負、法は任意の正32ビット整数。

~~~cpp
#include "daily/algorithm/PivotAndOrTripleSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{1,7}; assert(pivot_and_or_triple_sum(a)==128);
}
~~~

## 正当性と計算量

主軸 $i$ が固定なら $j,k$ は独立なので、AND の合計と OR の合計を先に求めて掛ける。主軸の立ったビットは AND にそのビットが立った要素数だけ、OR に全件分寄与する。立っていないビットは OR にだけ要素数分寄与。

ビット幅を $W$ として時間 $O(WN)$、空間 $O(W)$。
