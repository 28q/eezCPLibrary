---
title: 二長方形の塗りと消去による残存重み和の minimax
documentation_of: ../../daily/algorithm/NestedRectangleStampDuel.hpp
---

非負の盤に先手が指定サイズの長方形を一つ塗り、後手が別の指定サイズの長方形を一つ消す。先手は残る総和を最大化し後手は最小化するときの値を求める。

## API

`nested_rectangle_stamp_duel(weight,paint_h,paint_w,erase_h,erase_w)`。長方形は盤内に収まる正の大きさ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NestedRectangleStampDuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(nested_rectangle_stamp_duel({{1,3,4}},1,2,1,1)==3);
}
~~~
{% endraw %}

## 正当性

両長方形の交わりは、先手長方形内にあり縦横がそれぞれ両寸法の小さい方である長方形に拡大できる。その領域は実際に後手が覆え、重みが非負なので最悪の消去重みはその最大和。縦横のスライド最大で全先手位置に対し求める。

## 計算量・制約

時間・空間 $O(HW)$。
