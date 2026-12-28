---
title: 両端が内部和に等しい区間を右端別に数える
documentation_of: ../../daily/algorithm/EqualEndpointsInteriorSums.hpp
---

符号つき整数列に対し、長さ3以上で両端値がともに内部の和に等しい区間を数える。

## API

`eez::daily::equal_endpoints_interior_sums(a)`

各右端で終わる該当区間数を返す。負値・0を許す。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualEndpointsInteriorSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_endpoints_interior_sums({9,3,3,3,9})[4]==1);
}
~~~

## 成立する理由

累積和を P とすると必要条件は a[l]=a[r] と P[l+1]=P[r]−a[r]。l≤r−2 のキーだけを順に頻度表に追加する。

**関連問題：** [LC3728](https://leetcode.com/problems/stable-subarrays-with-equal-boundary-and-interior-sum/)
