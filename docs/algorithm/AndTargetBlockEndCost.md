---
title: 各区間のANDが指定列に等しい分割で末尾値の和を最小化する
documentation_of: ../../daily/algorithm/AndTargetBlockEndCost.hpp
---

非負整数列を非空区間に分ける。順に各区間のビットANDが指定列に一致するとき、各区間の末尾値の総和の最小と切れ目を求める。

## API

`eez::daily::and_target_block_end_cost(a,target)`

cost と半開終端 ends、不能なら nullopt。 空の区間は使わない。0および同値を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 区間数 $K$、ビット幅 $W$ に対し $O(KNW)$ 時間、$O(KN+W+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AndTargetBlockEndCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=and_target_block_end_cost({7,3,2},{3,2}); assert(q && q->cost==5);
}
~~~

## 成立する理由

同じ右端の区間ANDは、区間を延ばすにつれ各ビットが高々一度落ちる。そのため同じANDを持つ候補ごとに前段費用の最小と切れ目だけを残せる。

**関連問題：** [LC3117](https://leetcode.com/problems/minimum-sum-of-values-by-dividing-array/)
