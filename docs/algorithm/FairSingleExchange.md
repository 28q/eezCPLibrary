---
title: 各袋から 1 個ずつ交換して総和を等しくする
documentation_of: ../../daily/algorithm/FairSingleExchange.hpp
---

非負整数の 2 袋からちょうど 1 個ずつ選んで交換する。 交換後の総和が等しくなる元添字の組数を求める。

## API

名前空間は `eez::daily`。`fair_sum_exchange_count(p,q)`。空の袋を含めて組数 0 を返せる。重複した値でも異なる個体を区別する。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/FairSingleExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(fair_sum_exchange_count(A{1,1},A{2,2})==4);
}
~~~

## 正当性と計算量

$P$ から $x$、$Q$ から $y$ を出すと、総和差は $2(y-x)$ 変わる。総和差が奇数なら不可能。大きい側から必要な差額だけ小さい値を相手の頻度表で引き、個体数分を加算する。

要素数の合計 $N$、小さい総和側の異なる値数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
