---
title: 一成分から B 減算・他成分へ A 加算で最小値を最大化
documentation_of: ../../daily/algorithm/LossyTwoAccountMaxFloor.hpp
---

非負の各残高に対し、異なる一口から $B$ 減らし他口を $A$ 増やす。$0<A\le B$。 到達できる最小残高の最大値を返す。

## API

`lossy_two_account_max_floor(balances,a,b)`。非空、100万口以下。入力残高と単位は32ビット。

~~~cpp
#include "daily/algorithm/LossyTwoAccountMaxFloor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,9,6};assert(lossy_two_account_max_floor(a,2,3)==3);
}
~~~

## 正当性と計算量

下限 $t$ に届かない口が必要とする入金回数と、余裕のある口が出せる出金回数を比較する。いったん入出金両方を同じ口へ使っても $A\le B$ なので改善しない。同じ口を経由する二振替は直接振替に置き換えられ、余分な往復は取り除ける。出金可能数が必要数以上なら任意の順に直接に配分できる。

時間 $O(N\log V)$、空間 $O(1)$（$V$ は最大残高が2以上のときその値、それ以下は定数時間/口）。
