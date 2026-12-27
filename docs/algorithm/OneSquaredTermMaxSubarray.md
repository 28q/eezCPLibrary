---
title: 一点だけ二乗して連続区間の和を最大化する
documentation_of: ../../daily/algorithm/OneSquaredTermMaxSubarray.hpp
---

整数列で一点を選びその値を二乗する。その点を含む非空の連続区間のうち、区間和が最大のものを求める。

## API

`eez::daily::one_squared_term_max_subarray(a)`

最大和、半開区間 [l,r)、二乗した添字を返す。 空列は nullopt。同点は (l,r,二乗位置) の辞書順で小さい方。整数では二乗して値は減らないので、全体の非空最大部分和を使う原題の最適値とも一致する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneSquaredTermMaxSubarray.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=one_squared_term_max_subarray({-4,2,-1}); assert(q && q->sum==18 && q->squared==0);
}
~~~

## 成立する理由

二乗位置を $i$ に固定する。右側の最大累積和と左側の最小累積和の差に $a_i^2-a_i$ を足せば最適値。右側を後ろから、左側を前から走査して全位置を比較する。

**関連問題：** [LC1746](https://leetcode.com/problems/maximum-subarray-sum-after-one-operation/)
