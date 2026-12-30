---
title: 異なる2項を floor(x/4) に置換して全項0にする最小回数
documentation_of: ../../daily/algorithm/BatchedQuarterReductionRounds.hpp
---

整数区間 $[L,R]$ の各値を1個ずつ並べる。一手で異なる二位置を選び、それぞれを4で割って切り捨てる。すべてを0にする最少回数を各区間について求める。

## API

`eez::daily::batched_quarter_reduction_rounds(queries)`

戻り値は区間ごとの最少回数。区間を展開しない。 各端点は uint32_t で $1\le L<R$。既に0の位置も相手にできる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最大右端を $U$ として $O(Q\log U)$ 時間、結果を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BatchedQuarterReductionRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(batched_quarter_reduction_rounds({ {2,4} })[0]==2);
}
~~~

## 成立する理由

値 v の必要手数は4進桁数なので、区間和は4の冪の境目で分ける。各位置の必要手数が決まれば、最多回数と総数の半分の切り上げが下界。残数の大きい二位置を優先するとこの下界で終了する。

**関連問題：** [LC3495](https://leetcode.com/problems/minimum-operations-to-make-array-elements-zero/)
