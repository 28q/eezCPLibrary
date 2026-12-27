---
title: 高さ上限と隣接差制約のもとで最も高くできる位置を求める
documentation_of: ../../daily/algorithm/CappedSlopeBuildingPeak.hpp
---

最初の高さが 0、隣接する整数高さの差が高々 1 の非負列に、いくつかの位置の上限が与えられる。到達可能な最大の高さと位置を求める。

## API

`eez::daily::capped_slope_building_peak(n,caps)`

最大高さと 0 始まりの達成位置。全列を作らず、位置数が大きくても制約数に比例した領域を使う。 $N\ge1$。上限は {位置,高さ} で同じ位置を複数回指定できる。高さ上限は非負 int。

**計算量：** $O(M\log M)$ 時間、$O(M)$ 空間（制約数 $M$）。

## 使用例

~~~cpp
#include "daily/algorithm/CappedSlopeBuildingPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=capped_slope_building_peak(5,{ {1,1},{3,1} }); assert(q.height==2);
}
~~~

## 成立する理由

上限を位置順に左右二回伝播すれば、制約点で達成できる最大高さが決まる。二点間の高さは左・右の傾き 1 の上限線の小さい側であり、交差の前後で局所最大になる。

**関連問題：** [LC1840](https://leetcode.com/problems/maximum-building-height/)
