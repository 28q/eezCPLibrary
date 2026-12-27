---
title: 各区間の最小キーの得点が最大になる切り方を復元する
documentation_of: ../../daily/algorithm/MinimumOwnerPartitionReward.hpp
---

各位置がキーと得点を持つ列を非空連続区間に分割する。各区間の最小キーの位置の得点を加えた総和の最大値を求める。

## API

`eez::daily::minimum_owner_partition_reward(keys,rewards)`

最適総得点と各区間の右端。最小キーが並んだ場合は最右の位置がその区間を代表する。 キー・得点とも任意の int。得点が全て負でも列全体を分割する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumOwnerPartitionReward.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=minimum_owner_partition_reward({3,1,2},{2,-5,4}); assert(p.score==1);
}
~~~

## 成立する理由

右端を延ばしたとき、今のキー以上だった末尾側の区間最小は一斉に今の位置へ変わる。単調スタックでそれらの区間始点のうち前側の最適得点が最大のものを引き継ぎ、有効な各最小キーの総得点の最大も蓄える。

**関連問題：** [CF1482E](https://codeforces.com/contest/1482/problem/E)
