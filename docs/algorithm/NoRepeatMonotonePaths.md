---
title: 同じ値のセルを二度踏まない右下経路を数える
documentation_of: ../../daily/algorithm/NoRepeatMonotonePaths.hpp
---

10×10以下の整数盤の左上から右下へ右・下移動し、踏んだセルの値がすべて相異なる経路の総数を求める。

## API

`no_repeat_monotone_paths(a)`。値は任意の32bit整数。開始セル・到着セルも重複判定に含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NoRepeatMonotonePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(no_repeat_monotone_paths({{1,1},{2,3}})==1);
}
~~~
{% endraw %}

## 正当性

経路を1歩ずつ延長し、すでに使った値を保持する。値を再訪した経路は延長しても適格にならず、安全に枝を打ち切れる。到着時に1を足すと全適格経路を一度ずつ数える。

## 計算量・制約

最悪時間 $O(\binom{H+W}{H}(H+W))$、補助領域 $O(H+W)$。$H,W\le10$。
