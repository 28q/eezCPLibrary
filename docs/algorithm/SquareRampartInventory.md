---
title: 外周に障害物がない辺長 L 以上の全正方形の個数
documentation_of: ../../daily/algorithm/SquareRampartInventory.hpp
---

障害マスと最小辺長 L に対し、障害が外周に載らない辺長 L 以上の全正方形を数える。内部には障害があってもよい。

## API

`square_rampart_inventory(blocked,min_side)`。障害は1、Lは1以上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareRampartInventory.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(square_rampart_inventory({"000","010","000"},3)==1);
}
~~~
{% endraw %}

## 正当性

各左上に右・下の連続空き長、各右下に左・上の連続空き長を割り当てる。同一対角線上で辺長が両方の長さ以下なら四辺が空く。有効化された右下を Fenwick 木に入れ、左上から届く距離内の登録数を足す。

## 計算量・制約

$S=HW, D=\min(H,W)$ として時間 $O(S\log(D+1))$、空間 $O(S)$。
