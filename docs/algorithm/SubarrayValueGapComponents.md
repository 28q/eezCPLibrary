---
title: 区間内の相異なる値の連続整数区間数から1引いた値の総和
documentation_of: ../../daily/algorithm/SubarrayValueGapComponents.hpp
---

各非空連続区間の異なる値だけを整列し、隣り合う値の差が 1 より大きい箇所の数を得点とする。全区間についてこの得点を合計する。

## API

`eez::daily::subarray_value_gap_components(a)`

64 ビットの得点和。結果が表現不能なら overflow_error。 任意の int ラベル。値域に比例する配列や、区間ごとのソートは不要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayValueGapComponents.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subarray_value_gap_components({2,3,1,4})==3);
}
~~~

## 成立する理由

得点は値の連続成分の数から 1 を引いたもの。右端に新しく現れる値 $x$ を足すと成分がまず一つ増え、$x-1$ または $x+1$ があれば各々一つ減る。三つの値の最終出現位置で影響を受ける左端数を一括で数える。

**関連問題：** [LC2763](https://leetcode.com/problems/sum-of-imbalance-numbers-of-all-subarrays/)
