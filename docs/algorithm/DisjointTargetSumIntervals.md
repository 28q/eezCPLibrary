---
title: 和がちょうど目標の互いに素な区間を最大個数選ぶ
documentation_of: ../../daily/algorithm/DisjointTargetSumIntervals.hpp
---

符号付き整数列から、指定した和になる非空連続区間を重ならないように最大個数選ぶ。

## API

`eez::daily::disjoint_target_sum_intervals(values,target)`

左から並ぶ 0 始まり半開区間を返す。区間同士の隣接を許す。 目標和は int64_t。長さ 0 の区間は、目標が 0 でも選ばない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DisjointTargetSumIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=disjoint_target_sum_intervals({1,1,1,1,1},2); assert(q.size()==2);
}
~~~

## 成立する理由

候補区間を列挙する代わりに、直前の採用区間以降の累積和を保持する。終点を左から見て最初に目標を作れた区間を採ると、以降に残る選択肢が最も広い。

**関連問題：** [LC1546](https://leetcode.com/problems/maximum-number-of-non-overlapping-subarrays-with-sum-equals-target/)
