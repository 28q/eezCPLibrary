---
title: 各区間の値の種類数の和が最大の分割を求める
documentation_of: ../../daily/algorithm/DistinctRewardPartition.hpp
---

整数列を $K$ 個の非空連続区間に分け、各区間に含まれる異なる値の種類数の総和を最大化する。

## API

`eez::daily::distinct_reward_partition(a,k)`

score と昇順の半開終端 ends。分割不可能なら nullopt。 空列を0区間に分ける方法を許す。負の区間数は不可。列長は INT_MAX/4 以下。

**計算量：** $O((K+1)N\log N)$ 時間、復元を含め $O((K+1)N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctRewardPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=distinct_reward_partition({1,2,1,2},2); assert(q && q->score==4 && q->ends.front()==2);
}
~~~

## 成立する理由

右端に値を追加したとき、その値の直前出現より後を区間開始にする候補だけ種類数が1増える。前段DPの各切れ目候補に範囲加算し、最大値と対応する切れ目を取得する。

**関連問題：** [ABC397F](https://atcoder.jp/contests/abc397/tasks/abc397_f)
