---
title: 両端の値がともに区間最大となる区間を右端別に数える
documentation_of: ../../daily/algorithm/EqualMaximumEndpointIntervals.hpp
---

整数列に対し、左右の端点がともに区間の最大値である連続区間の個数を、右端ごとに求める。

## API

`eez::daily::equal_maximum_endpoint_intervals(a)`

右端を含む長さ 1 の区間も数える。総数は出力列の 64 ビット和。 等しい最大値が区間の内部に何個あってもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualMaximumEndpointIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=equal_maximum_endpoint_intervals({3,1,3,2}); assert(v==std::vector<int>({1,1,2,1}));
}
~~~

## 成立する理由

単調減少のスタックに各値と候補左端の数を積む。新値未満の候補は、それより大きい値を挟むため二度と端点になれない。同値の候補と今回の単点が、今の右端の解と一致する。

**関連問題：** [LC3113](https://leetcode.com/problems/find-the-number-of-subarrays-where-boundary-elements-are-maximum/)
