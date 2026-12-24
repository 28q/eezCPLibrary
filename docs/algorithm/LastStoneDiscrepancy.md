---
title: 2 個の石をぶつけて最後の石を軽くする
documentation_of: ../../daily/algorithm/LastStoneDiscrepancy.hpp
---

任意の 2 石 $a,b$ を選び、差の絶対値の石 1 個に置き換える。差 0 は消える。 石が高々 1 個になるまで操作したときの最小残量を求める。

## API

名前空間は `eez::daily`。`minimum_last_stone(weights,half_sum_limit=2000000)`。部分和表の半総量が制限超過なら `length_error`。空またはすべて消える場合は 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/LastStoneDiscrepancy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_last_stone(A{2,7,4,1,8,1})==1);
}
~~~

## 正当性と計算量

どの衝突列でも最終値は元石の符号付き和の絶対値になる。絶対値最小の符号割当を選び、逆符号の石を順次ぶつけ、差は大きい側の符号で残す。同符号の正の石が 2 個以上だけ残ればその一つに属する元石すべての符号を反転すると絶対値は減り、最適性に反する。従って最小の 2 分割差は本当に達成でき、半総量以下の最大部分和を DP で求める。

正の総量 $S$、石数 $N$ に対して時間 $O(NS)$、追加空間 $O(S)$。全量 0 なら時間 $O(N)$、追加空間 $O(1)$。
