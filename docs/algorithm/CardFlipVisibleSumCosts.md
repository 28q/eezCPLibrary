---
title: 表裏のカードを返して作れる各合計の最少反転数
documentation_of: ../../daily/algorithm/CardFlipVisibleSumCosts.hpp
---

表裏に非負整数を書いたカードがすべて表向きに並ぶ。裏返すカードを選んで可視値の合計を作る。各合計に必要な最少反転数を求める。

## API

`eez::daily::card_flip_visible_sum_costs(cards)`

出力 [s] は合計 s の最少枚数。不可能なら -1。出力範囲より大きい合計も到達不能。 各カードは {front,back}。最大可視和 $W=\sum\max(A_i,B_i)$ は INT_MAX/2 以下。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+W(1+G))$ 時間、$O(N+W)$ 空間。$G$ は相異なる非零差ごとの二進分割ブロック数の合計。

## 使用例

~~~cpp
#include "daily/algorithm/CardFlipVisibleSumCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=card_flip_visible_sum_costs({ {1,3},{2,1} }); assert(q[2]==1 && q[3]==0 && q[5]==1);
}
~~~

## 成立する理由

裏返すと合計が $B_i-A_i$ だけ動く。同じ差を持つ $c$ 枚は、1 枚から $c$ 枚まで全枚数を表せる二進分割でまとめる。ブロックの符号で走査を反転し、各ブロックを一回だけ使う最少枚数 DP を行う。

**関連問題：** [ABC269G](https://atcoder.jp/contests/abc269/tasks/abc269_g)
