---
title: 区間内の各点を独立に減らして全要素を 0 にできる最短指示列
documentation_of: ../../daily/algorithm/IndependentRangeClearPrefix.hpp
---

非負整数列と区間指示列が与えられる。一つの指示は、区間内の各点を独立に 0 以上指定上限以下だけ減らせる。全要素を 0 にできる最短の指示接頭辞を求める。

## API

`eez::daily::independent_range_clear_prefix(a,operations)`

必要な指示件数。既に 0 なら 0、全件でも不足なら nullopt。 0 始まりの {l,r,cap} で対象は半開区間。攻撃回数などの共有予算ではなく、各点ごとの上限である。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+Q)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IndependentRangeClearPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(independent_range_clear_prefix({2,0,2},{ {0,3,1},{0,3,1},{1,2,9} })==2);
}
~~~

## 成立する理由

各位置で利用可能な容量総和がその位置の必要量以上であることが必要十分。左から走査し、不足する地点でだけ未使用の次の指示を消費する。以後の容量差分を更新すれば、二分探索なしで最短接頭辞を得られる。

**関連問題：** [LC3356](https://leetcode.com/problems/zero-array-transformation-ii/)
