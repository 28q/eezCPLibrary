---
title: 重み付き添字移動距離 Σw[i]|P[i]−i| の最大化
documentation_of: ../../daily/algorithm/WeightedOutwardSeatAssignment.hpp
---

各添字 i に非負重み w[i] が与えられる。添字の順列 P を選び、Σ w[i]|P[i]−i| を最大化する。

## API

`eez::daily::weighted_outward_seat_assignment(weights)`

最大総和を int64_t で返す。結果が int64_t を超える場合は overflow_error。 重みは非負 int、距離は添字差の絶対値。並びが空なら 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedOutwardSeatAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(weighted_outward_seat_assignment({1,2,3})==9);
}
~~~

## 成立する理由

未配置の最大重みを持つ人の割当先が元位置の右側なら、右端の人と入れ替えても三角不等式で総和は減らない。左側なら左端へ移せる。重い順に処理し、左から使った席数だけを状態にする。

**関連問題：** [ABC163E](https://atcoder.jp/contests/abc163/tasks/abc163_e)
