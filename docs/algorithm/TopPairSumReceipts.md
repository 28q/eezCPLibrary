---
title: 二数列の直積から和が大きい上位 K 個の総和
documentation_of: ../../daily/algorithm/TopPairSumReceipts.hpp
---

非負整数列 $A,B$ の添字対 $(i,j)$ に値 $a_i+b_j$ を割り当てる。同値でも異なる添字対は区別する。 ちょうど $K$ 個の異なる添字対の値の総和の最大値を求める。

## API

`top_pair_sum_total(a,b,k)` は64ビットの最適合計。左右それぞれ32ビット値・長さ $2^{32}-1$ 以下で、組数不足は `nullopt`、最適額が64ビットを超えれば `overflow_error`。同じ袋を両方に渡すと順序付き・同一添字可。

~~~cpp
#include "daily/algorithm/TopPairSumReceipts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,1}; assert(top_pair_sum_total(a,a,3)==14);
}
~~~

## 正当性と計算量

しきい値 $v$ 以上の組の数は、各 $a_i$ について $b_j\ge v-a_i$ の個数を数えればよい。二分探索で $K$ 番目の金額を求め、それより大きい全組の合計を右袋の累積和から計算する。残る件数にしきい値を掛けて同額の組を必要数だけ足す。

左 $N$・右 $M$ 個、取り得る和の上限 $W$ に対し時間 $O(M\log M+N\log(M+2)\log(W+2))$、空間 $O(M)$。
