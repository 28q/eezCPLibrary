---
title: 部分列の交互の位置だけにかかる上限を最小化する
documentation_of: ../../daily/algorithm/AlternatingPositionThresholdPick.hpp
---

長さ $K$ の部分列を残す。奇数順位に並ぶ値の最大と偶数順位に並ぶ値の最大のうち、小さい方を最小化する。選ぶ位置も求める。

## API

`eez::daily::alternating_position_threshold_pick(a,k)`

最適値、選んだ0始まり添字、上限を課した順位の偶奇。 空の順位集合の最大を避けるため $2\le K\le N$。0始まり順位の偶奇を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingPositionThresholdPick.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=alternating_position_threshold_pick({5,1,5,1},4); assert(p.threshold==1 && p.parity==1);
}
~~~

## 成立する理由

しきい値と制約する側を決めたら、次の順位が自由か、値がしきい値以下なら最初の要素を取ってよい。後ろの候補を最大限残せるからである。どちらかの偶奇で十分な長さを取れる最小しきい値を二分する。

**関連問題：** [CF1370D](https://codeforces.com/contest/1370/problem/D)
