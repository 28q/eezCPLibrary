---
title: 各区間長に下限のある非交差K区間の和を最大化する
documentation_of: ../../daily/algorithm/MinimumLengthSegmentsMaxSum.hpp
---

整数列に対し、それぞれの長さが $W$ 以上の非交差区間をちょうど $K$ 本選び、和を最大化する。

## API

`eez::daily::minimum_length_segments_max_sum(a,k,width)`

最大 sum と各半開区間 ranges。配置できないとき nullopt。 $W\ge1,\;K\ge0$。空隙も隣接した区間も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NK)$ 時間・空間（$K=0$ は定数時間）。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumLengthSegmentsMaxSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=minimum_length_segments_max_sum({1,2,-1,3,3,4},2,2); assert(q && q->sum==13);
}
~~~

## 成立する理由

右端を1ずつ延ばすと、その右端で終わる区間の左端候補が一つずつ増える。前段の最適和からその左端の接頭和を引いた最大値を持ち、右端の接頭和を加えるだけで遷移できる。

**関連問題：** [LC3473](https://leetcode.com/problems/sum-of-k-subarrays-with-length-at-least-m/)
