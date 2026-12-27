---
title: 同色の四隅を作らない25色以下の格子を構成する
documentation_of: ../../daily/algorithm/NoMonochromeCornersPalette.hpp
---

指定された高さと幅の盤面を25色以下で塗り、どの相異なる二行・二列を選んでも四隅がすべて同色にはならないようにする。

## API

`no_monochrome_corners_palette(h,w)`。各辺1から529まで。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NoMonochromeCornersPalette.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=no_monochrome_corners_palette(25,50); assert(z.size()==25 && z[0].size()==50);
}
~~~
{% endraw %}

## 正当性

行を(a,b)、列を(x,y)とし色を ax+b+y (mod q) とする。傾きが違う二行が一致する x は高々一つ。同じ x の異なる y は異色であり、傾きが同じ二行は一致しない。

## 計算量・制約

両辺を $q^2$ 以下とする素数 $q\le23$ を選ぶ。時間・出力空間 $O(HW)$。
