---
title: 仕事順を保ち日ごとの最大難度の合計を最小化する
documentation_of: ../../daily/algorithm/OrderedJobPeakPartition.hpp
---

仕事列を順序を保ってちょうど $D$ 個の非空な日に分割する。一日の費用がその日の仕事の最大難度であるとき、総費用を最小化する。

## API

`eez::daily::ordered_job_peak_partition(a,days,recover=true)`

最小費用と任意で各日の終了位置（半開端）。分割不能なら `nullopt`。 負の難度も許す。零日は空の仕事列だけに可能。`recover=false` では端点を構築しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(DN)$ 時間。復元あり $O(DN)$、なし $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedJobPeakPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_job_peak_partition({6,5,4,3,2,1},2); assert(p && p->cost==7 && p->ends==std::vector<int>({5,6}));
}
~~~

## 成立する理由

最後の日の開始候補を、その日内の最大難度で単調スタックにまとめる。新要素以下の最大値の組は新要素に統合し、以前の費用から最大値だけを差し替える。それより大きい組では既存費用を保つ。各添字は各日一度ずつ入出する。

**関連問題：** [LC1335](https://leetcode.com/problems/minimum-difficulty-of-a-job-schedule/)
