---
title: 二列の同位置区間を一度交換して片方の総和を最大化する
documentation_of: ../../daily/algorithm/CrossArraySingleSegmentSwap.hpp
---

同長の整数列 $A,B$ に対し、高々一つの同位置区間を両列で交換する。得られる二列のうち大きい方の総和を最大化する。

## API

`eez::daily::cross_array_single_segment_swap(a,b)`

最大総和、どちらの列が得点を達成するか、交換する半開区間。 符号付きの値に対応。長さが異なる場合は invalid_argument。空区間は交換なし。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CrossArraySingleSegmentSwap.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=cross_array_single_segment_swap({60,60,60},{10,90,10}); assert(p.score==210);
}
~~~

## 成立する理由

$A$ 側の変化量は選択区間での $B_i-A_i$ の和。左右を替えた場合も同様なので、二方向の差について最大区間和を同時に追い、それぞれの元の総和に加える。

**関連問題：** [LC2321](https://leetcode.com/problems/maximum-score-of-spliced-array/)
