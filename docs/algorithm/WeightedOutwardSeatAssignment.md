---
title: 並べ替え後の重み付き移動距離を最大化する
documentation_of: ../../daily/algorithm/WeightedOutwardSeatAssignment.hpp
---

各人が一列の元の席を持ち、各人に非負重みがある。全員を一席ずつに割り当て、元と新しい席の距離に重みを掛けた総和を最大化する。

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
