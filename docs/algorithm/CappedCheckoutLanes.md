---
title: 選べるレジ数を制限して指定個数の精算が終わる最初の時刻を求める
documentation_of: ../../daily/algorithm/CappedCheckoutLanes.hpp
---

各レジは固定の準備時間後に一定時間ごとに一品を処理し、生涯の処理数にも上限がある。高々 $R$ 台を同時に選べる。 全レジ合計で目標個数が終わる最早時刻を求める。

## API

`earliest_capped_checkout(lanes,r,goal)`。各 `CheckoutLane{capacity,per_item,setup}` の要素は32ビット、per_item は正。目標0は0、全容量が足りなければ `nullopt`。

~~~cpp
#include "daily/algorithm/CappedCheckoutLanes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<CheckoutLane>a{ {3,2,2},{4,1,5} }; assert(earliest_capped_checkout(a,2,5)==8);
}
~~~

## 正当性と計算量

時刻 $t$ までの一台の能力は $t$ が準備時間 $p$ より前なら0、それ以降は $\min(m,\lfloor(t-p)/s\rfloor)$。上位 $R$ 台の能力和が希望数以上なら可能であり、これは時刻に対し単調。全台の処理完了時刻の最大までの範囲で二分探索する。

レジ数 $N$、上限時刻 $T$ として時間 $O(N\log(N+2)\log(T+2))$、空間 $O(N)$。
