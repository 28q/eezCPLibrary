---
title: 切断方向に制約を課さず長方形を最少枚数の正方形で敷き詰める
documentation_of: ../../daily/algorithm/FreeSquareRectangleTiling.hpp
---

辺長が13以下の整数長方形を、任意の整数辺長の正方形で隙間も重なりもなく埋める。途中で長方形を二分する必要はなく、非ギロチン配置も含め最少枚数と配置を求める。

## API

`free_square_rectangle_tiling(h,w)`。両辺は1..13。11×13は6枚。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FreeSquareRectangleTiling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=free_square_rectangle_tiling(2,3); assert(z.size()==3);
}
~~~
{% endraw %}

## 正当性

高さの最も低い未充填位置を左から選ぶ。その位置を埋める次の正方形は、同じ高さが連続する列範囲でそこを左端として必ず置ける。全合法サイズを試し、同じ高さ列へより少ない枚数で到達した状態のみ残せば最適解を失わない。

## 計算量・制約

$W=\min(H_0,W_0),H=\max(H_0,W_0)$。高さ状態は最大 $(H+1)^W$。同一状態での採用枚数更新は $HW$ 回以下、各更新に $O(W^2)$ で、指数時間の小盤専用。
