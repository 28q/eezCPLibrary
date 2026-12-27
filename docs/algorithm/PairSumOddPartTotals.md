---
title: 全添字対の和から2の因子を除いた奇数部分を合計する
documentation_of: ../../daily/algorithm/PairSumOddPartTotals.hpp
---

正の 32 ビット整数列に対し、すべての $i\le j$ で $a_i+a_j$ を奇数になるまで 2 で割った値を求め、合計する。

## API

`eez::daily::pair_sum_odd_part_totals(a)`

対角の i=j を一度ずつ含む uint64_t の厳密な総和。 0 は不可。最終和が 64 ビットに収まらなければ overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(BN\log N)$ 時間、$O(N)$ 空間。$B$ は最大ペア和のビット数。

## 使用例

~~~cpp
#include "daily/algorithm/PairSumOddPartTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(pair_sum_odd_part_totals({4,8})==5);
}
~~~

## 成立する理由

和が $2^b$ でちょうど割り切れることは、$2^{b+1}$ を法とした和の剰余が $2^b$ となることと同値。相手の剰余クラスに属する個数・商の和を使い、個々のペアを作らずに商と繰り上がりを集計する。

**関連問題：** [ABC384F](https://atcoder.jp/contests/abc384/tasks/abc384_f)
