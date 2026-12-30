---
title: 左と上の最大値を伝播させる巨大整数行列の頻度分布
documentation_of: ../../daily/algorithm/BoundaryMaxColorHistogram.hpp
---

一列目と一行目の色番号を固定し、内部を上と左の色の大きい方で埋める。全マスを展開せず、各色の出現数を求める。

## API

`boundary_max_color_histogram(left,top)`。両辺は非空で左上の値が一致する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoundaryMaxColorHistogram.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto f=boundary_max_color_histogram({9,1},{9,2}); assert(f[9]==1 && f[2]==2);
}
~~~
{% endraw %}

## 正当性

内部の色は、左端と上端それぞれの先頭セルを除く接頭最大値のうち大きい方。値 x 以下の内部マス数は、両接頭最大が x 以下の行数と列数の積になる。値順に増分を取り固定境界分を足す。

## 計算量・制約

時間 $O((H+W)\log(H+W))$、空間 $O(H+W)$。
