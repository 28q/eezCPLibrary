---
title: 各区間和の二乗和を最小化する固定個数の分割
documentation_of: ../../daily/algorithm/SquareCostSequencePartition.hpp
---

非負整数列をちょうど $K$ 個の空でない連続区間に分ける。区間ごとの要素和を二乗して足した値の最小値と切断位置を求める。

## API

`eez::daily::square_cost_sequence_partition(a,k)`

最小費用と各区間の排他的な右端。不可能なら nullopt。 非負 int 値。全要素の和は 3037000499 以下とする（費用の64ビット安全域、超過は overflow_error）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(KN\log N)$ 時間、復元込み $O(KN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SquareCostSequencePartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=square_cost_sequence_partition({1,3,2},2); assert(q && q->cost==20);
}
~~~

## 成立する理由

非負列の累積和は単調であり、二つの区間を交差させた費用差の符号が決まる。そのため各終点の最左の最適切断位置は後戻りしない。区間数ごとの DP の候補を分割統治で狭め、採用位置を逆にたどる。

**関連問題：** [CSES2086](https://cses.fi/problemset/task/2086)
