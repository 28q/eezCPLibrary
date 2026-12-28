---
title: 同じ値の添字対を所定数含む最短右端と全区間数
documentation_of: ../../daily/algorithm/EqualPairThresholdEnds.hpp
---

整数列と $K$ に対し、等しい値の添字対を $K$ 組以上含む非空区間を数え、各左端で最初に成立する右端を求める。

## API

`eez::daily::equal_pair_threshold_ends(a,k)`

first_end は半開区間の右端。存在しない左端は −1。count は区間総数。 $K\ge0$。重なる対も数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualPairThresholdEnds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_pair_threshold_ends({1,1,1},2).count==1);
}
~~~

## 成立する理由

窓に値を足すと、その値の追加前頻度だけ対が増える。左端を外すと削除後の頻度だけ減る。右端を戻さずに走査できる。

**関連問題：** [LC2537](https://leetcode.com/problems/count-the-number-of-good-subarrays/)
