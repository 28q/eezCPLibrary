---
title: 交互の符号と逓減重みで互いに重ならない連続区間を選ぶ
documentation_of: ../../daily/algorithm/AlternatingWeightedSubarrayChain.hpp
---

整数列から左順にちょうど $K$ 個の非空区間を残す。第 $j$ 区間の和に $(-1)^{j-1}(K-j+1)$ を掛け、その合計を最大化する。

## API

`eez::daily::alternating_weighted_subarray_chain(a,k)`

得点の最大値。区間は隣接してよい。 $0\le K\le N$。偶数個にも対応。$K\sum\lvert A_i\rvert$ が INT64_MAX 以下（超過は overflow_error）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NK)$ 時間、$O(K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingWeightedSubarrayChain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_weighted_subarray_chain({1,2,3,-1,2},3)==22);
}
~~~

## 成立する理由

最後の区間数ごとに、現在点で閉じる最適値と過去全体の最適値を分ける。現在の区間を一つ延ばすか、直前の区間数の最適解の後ろに新しい区間を始めるかを選ぶ。

**関連問題：** [LC3077](https://leetcode.com/problems/maximum-strength-of-k-disjoint-subarrays/)
