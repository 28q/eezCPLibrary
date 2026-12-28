---
title: 異なる値を一度ずつ足した和が目標以上となる最短区間
documentation_of: ../../daily/algorithm/DistinctValueSumThresholdWindow.hpp
---

非負整数列から、内部の異なる値を一度ずつ足した和が目標以上となる最短の非空区間を求める。

## API

`eez::daily::distinct_value_sum_threshold_window(a,k)`

半開区間の添字対。該当なければ nullopt。目標は符号つき int64_t。

**計算量：** $O(N\log N)$ 時間、$O(D)$ 空間（$D$ は相異値数）。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctValueSumThresholdWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=distinct_value_sum_threshold_window({2,2,3,1},4); assert(p && p->second-p->first==2);
}
~~~

## 成立する理由

窓に初めて現れる値だけを足し、最後に消える値だけを引く。非負性により条件を満たす間だけ左端を詰めればよい。

**関連問題：** [LC3795](https://leetcode.com/problems/minimum-subarray-length-with-distinct-sum-at-least-k/)
