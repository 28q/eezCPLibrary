---
title: 区間の最大値と最小値の差が大きい順に上位を列挙する
documentation_of: ../../daily/algorithm/LargestWindowSpreadIntervals.hpp
---

整数列の非空区間を最大値と最小値の差で順位づけし、同じ区間を二度選ばず上位 $K$ 個を返す。

## API

`eez::daily::largest_window_spread_intervals(a,k)`

幅 spread、左端 left、半開右端 end の列。重なり可。同点順は任意、全区間数を超える要求は全て返す。

**計算量：** $O((N+K)\log N)$ 時間、結果を除き $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LargestWindowSpreadIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(largest_window_spread_intervals({1,3,2},2)[1].spread==2);
}
~~~

## 成立する理由

左端固定で右端を末尾から縮めれば、区間幅は非増加。各左端の先頭をヒープに入れ、取り出した列の次候補を区間最小・最大木から補う。

**関連問題：** [LC3691](https://leetcode.com/problems/maximum-total-subarray-value-ii/)
