---
title: 分割して和の小さい側を残す反復操作の累積和最大化
documentation_of: ../../daily/algorithm/SmallerSideSplitRewards.hpp
---

正整数列を二つの非空区間に切り、和の小さい側を残してその和を得点に加える。同点時は好きな側を残す。これを繰り返す最大総得点を求める。

## API

`eez::daily::smaller_side_split_rewards(a)`

最終得点の最大値を int64_t で返す。要素数が 1 以下なら 0。 各要素は正の int。切断位置を三重ループで全ては試さない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SmallerSideSplitRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(smaller_side_split_rewards({6,2,3,4,5,5})==18);
}
~~~

## 成立する理由

固定左端に対し、左の和が右の和以下になる最後の切断位置は、右端を伸ばすと右にしか動かない。左側採用の区間得点＋和を切断の接頭最大、右側採用の値を接尾最大にし、同点なら両方を比較する。

**関連問題：** [LC1563](https://leetcode.com/problems/stone-game-v/)
