---
title: 両端の値の差が指定値となる区間の最大和を求める
documentation_of: ../../daily/algorithm/EndpointDifferenceMaxSum.hpp
---

整数列に対して、両端の値の絶対差が $K$ となる長さ 2 以上の区間を選ぶ。区間和の最大値と区間を求める。

## API

`eez::daily::endpoint_difference_max_sum(values,k)`

0 始まり半開区間と符号付き最大和。該当なしは nullopt とし、最大和が負の場合と区別する。 $0\le K\le2^{32}-1$。同点は区間の辞書順、$K=0$ でも異なる二つの添字が必要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EndpointDifferenceMaxSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=endpoint_difference_max_sum({-1,-2,-3,-4},2); assert(q && q->sum==-6);
}
~~~

## 成立する理由

右端値が $v$ のとき左端値は $v-K$ または $v+K$。各値ごとに左端直前の最小累積和を保てば候補区間和の最大を得る。

**関連問題：** [LC3026](https://leetcode.com/problems/maximum-good-subarray-sum/)
