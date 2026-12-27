---
title: 同じ目標和を持つ素な二区間の長さの和を最小にする
documentation_of: ../../daily/algorithm/TwoTargetSumShortestRanges.hpp
---

符号付き整数列から、和がともに指定値になる二つの重ならない非空連続区間を選び、長さの合計を最小化する。

## API

`eez::daily::two_target_sum_shortest_ranges(a,target)`

二区間を左から半開区間で返す。実現不能なら nullopt。 目標 0・負値・同じ累積和の繰り返しを含めて扱う。隣接する二区間も選べる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoTargetSumShortestRanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_target_sum_shortest_ranges({3,2,2,4,3},3); assert(p && (*p)[0].second-(*p)[0].first+(*p)[1].second-(*p)[1].first==2);
}
~~~

## 成立する理由

各右端で有効な開始位置のうち一番遅いものだけを考えれば、その区間は短く、左側で先行区間を探せる範囲も広い。累積和の最終出現と各接頭辞の最短一区間を記録する。

**関連問題：** [LC1477](https://leetcode.com/problems/find-two-non-overlapping-sub-arrays-each-with-target-sum/)
