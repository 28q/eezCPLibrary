---
title: 全要素とのビット相違費用の和が予算を超えない最大の共通値を求める
documentation_of: ../../daily/algorithm/SharedXorCostBudget.hpp
---

公開の非負整数列と予算 $M$ に対し、全ての $a_i$ と同じ値 $k$ とのビットごとの差を二進重みで課金する。 相違費用の総和が予算以下となる最大の符号なし64ビット整数を返し、実現不能なら解なし。

## API

`shared_xor_cost_budget(values,budget)`。和の制限は $\sum_i(a_i\mathbin{\mathrm{xor}}k)\le M$。空列では64ビット最大値。

~~~cpp
#include "daily/algorithm/SharedXorCostBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,2}; assert(shared_xor_cost_budget(a,3)==3);
}
~~~

## 正当性と計算量

各ビットの0・1で課金される総額を個別に計算できる。下位ビットで不可避の最小支払額を先に計算し、上位から1を採っても残りを払えるなら1、さもなくば0を選ぶ。残額との除算比較で64ビットを超える中間積を作らない。

ビット幅 $W$ として時間 $O(WN+W)$、空間 $O(W)$。
