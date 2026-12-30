---
title: 水平・垂直の既存整数境界から等間隔の二対を選ぶ最大正方形
documentation_of: ../../daily/algorithm/FenceSpanSquare.hpp
---

水平柵の座標集合と垂直柵の座標集合がある。任意の内部柵を撤去でき、残す水平二本と垂直二本を四辺とする最大の正方形を求める。

## API

`fence_span_square(horizontal,vertical)`。外周も柵として入力する。等間隔の限定された連続除去問題とは異なり任意座標の二本差を使う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FenceSpanSquare.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=fence_span_square({0,2,8},{1,7,10});assert(z&&z->side==6);
}
~~~
{% endraw %}

## 正当性

各軸の異なる二本の差の共通値が辺長の必要十分条件。片方の軸の差を全て記録し、他方の二本差と突き合わせる。

## 計算量・制約

本数 $H,W$ に対し、期待時間 $O(H^2+W^2)$、追加空間 $O(\min(H,W)^2)$。
