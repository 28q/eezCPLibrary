---
title: 二冪サイズ部分正方形の回転と正近傍数による減算反復
documentation_of: ../../daily/algorithm/IceBlockFirestorm.hpp
---

辺長が2の冪の氷盤と指数列を与える。各手で盤を辺長 $2^L$ の正方形に分け、個別に90度時計回りに回す。その後、正の氷がある四近傍が3個未満の正セルは氷を1失う。最後の盤・氷の総量・最大連結氷面積を求める。

## API

`ice_block_firestorm(a,levels)`。非負の正方形盤。$0\le L\le\log_2 H$。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IceBlockFirestorm.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=ice_block_firestorm({{1,2},{3,4}},{1});
    assert((x.board==Matrix{{2,0},{3,1}})&&x.total==6&&x.largest==3);
}
~~~
{% endraw %}

## 正当性

各ブロックの回転後座標を計算して別盤へ写す。その盤の近傍だけから減少対象をまとめて決めるため、同じ手の途中の融解を誤って二度反映しない。最後に四連結成分を巡回して面積を比較する。

## 計算量・制約

セル数 $N=HW$、手数 $K$ で時間 $O(N+KN)$、領域 $O(N)$。
