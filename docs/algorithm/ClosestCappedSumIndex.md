---
title: 全要素を同じ上限で切り詰めて目標和に近づける
documentation_of: ../../daily/algorithm/ClosestCappedSumIndex.hpp
---

非負整数列に対し、各要素を $\min(a_i,c)$ に置き換える。複数の目標和それぞれについて、変更後の和が最も近い非負整数上限 $c$ を求める。

## API

`eez::daily::ClosestCappedSumIndex(a)`

closest(target) は上限と実際の和、sum(cap) は指定上限での和。 同じ絶対誤差なら小さい上限を選ぶ。空列の答えは常に (0,0)。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、各問 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ClosestCappedSumIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ClosestCappedSumIndex q({4,9,3}); assert(q.closest(10).cap==3 && q.sum(4)==11);
}
~~~

## 成立する理由

上限が隣り合うソート値の間にある間、和は残りの個数を傾きとする一次式。累積和を用いて目標を初めて超える区間を二分探索し、その一次式を満たす実数上限の前後の整数を比較する。

**関連問題：** [LC1300](https://leetcode.com/problems/sum-of-mutated-array-closest-to-target/)
