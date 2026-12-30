---
title: 未訪問隣接セルへの優先旋回・後退による格子移動の停止状態
documentation_of: ../../daily/algorithm/LeftTurningFloorCleaner.hpp
---

壁付き格子に掃除機がある。現在の床を掃除し、隣に未清掃床があれば左へ回りながら最初に向いた未清掃床へ進む。無ければ向きを変えず後退し、後ろが壁なら停止する。最終状態を求める。

## API

`left_turning_floor_cleaner(g,start,d)`。`#` は壁、`.` は未清掃。向きは0,1,2,3が上,右,下,左。盤外も壁。清掃後は `o`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LeftTurningFloorCleaner.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=left_turning_floor_cleaner({"..."},{0,0},0);
    assert(p.cleaned==3);
}
~~~
{% endraw %}

## 正当性

未清掃隣接床がある場合、その場の向きから最大4回左に回れば最初に優先される床が定まる。無い場合の後退は必ず同じ向きで続き、一度の連続後退は盤外に向かうので有限。

## 計算量・制約

セル数 $N=HW$ とすると時間 $O(N\max(H,W))$、結果の盤以外の追加領域 $O(1)$。
