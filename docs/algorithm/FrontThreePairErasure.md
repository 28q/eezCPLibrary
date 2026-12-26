---
title: 先頭三点のうち二点ずつ消し支払う最大値の合計を最小化
documentation_of: ../../daily/algorithm/FrontThreePairErasure.hpp
---

先頭三個のうち好きな二個を消し、その大きいほうの値を支払う。残りが二個以下なら残り全部を最大値一回分で消す。列を空にする最小総費用を求める。

## API

`eez::daily::front_three_pair_erasure(a)`

最少費用。空列の費用は 0。 負の値も扱い、最後まで全て消す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FrontThreePairErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(front_three_pair_erasure({6,2,8,4})==12);
}
~~~

## 成立する理由

各回の先頭三個は前回の生き残り一個と、まだ手を付けていない次の二個である。次に残す一個を三通り比較すればよい。次の新規位置は二ずつ進むため、後方から生き残りの添字別に値を更新し、過去の段は捨てられる。

**関連問題：** [LC3469](https://leetcode.com/problems/find-minimum-cost-to-remove-array-elements/)
