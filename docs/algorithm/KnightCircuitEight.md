---
title: 8×8のどの開始マスからでも閉じたナイト全周路を返す
documentation_of: ../../daily/algorithm/KnightCircuitEight.hpp
---

通常の8×8盤と開始セルを与える。全64セルを一度ずつ通り、最後のセルから開始セルにもナイトの1手で戻れる巡回を返す。

## API

`knight_circuit_eight(start)`。開始を最後に重ねて返すことはない。障害・他サイズ・任意の終点指定は対象外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightCircuitEight.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=knight_circuit_eight({3,4});
    assert((p.front()==Cell{3,4}));
}
~~~
{% endraw %}

## 正当性

ヘッダ内の巡回証人は0..63の順列で、最後→最初を含む各隣接対の差の絶対値が (1,2) または (2,1)。この2条件はコンパイル時にも検査する。巡回を指定開始位置へ回転しても両条件は不変。

## 計算量・制約

8×8固定で時間・領域 $O(1)$（64座標を返す）。
