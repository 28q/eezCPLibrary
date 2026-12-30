---
title: 選んだ各項の重みを区間内で調整する厳密総重量ナップサック
documentation_of: ../../daily/algorithm/IntervalWeightExactKnapsack.hpp
---

品物ごとに重量の上下限と価値が決まる。選んだ品物の重量を各区間内の整数に調整し、総重量をちょうど $W$ にする最大価値を求める。

## API

`eez::daily::interval_weight_exact_knapsack(items,weight)`

達成できる最大価値を int64_t で返し、不可能なら nullopt。 品物は {最低重量,最高重量,価値} で一品一回。重量 0 の品物、負の価値にも対応。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(W+1))$ 時間、$O(W+1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalWeightExactKnapsack.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(interval_weight_exact_knapsack({ {2,4,5},{3,5,7} },8)==12);
}
~~~

## 成立する理由

品物の重量を全列挙せず、各目標重量から逆算した前段の連続範囲の最大値を使う。範囲両端は目標重量と同じ速さで動くため、単調 deque で各品物を線形時間で反映できる。

**関連問題：** [Typical90-037](https://atcoder.jp/contests/typical90/tasks/typical90_ak)
