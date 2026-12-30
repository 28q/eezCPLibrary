---
title: 連続して撤去できる水平・垂直境界から最大正方形領域を求める
documentation_of: ../../daily/algorithm/RemovableDividerSquareHole.hpp
---

単位格子の長方形で、指定された内部の水平線・垂直線だけを全長にわたって除去できる。仕切りを含まない正方形の一区画の最大辺長を求める。

## API

`removable_divider_square_hole(h,w,row_lines,col_lines)`。H,Wは単位セル数、仕切り番号iはセルi−1とiの間（1以上）。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RemovableDividerSquareHole.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=removable_divider_square_hole(3,4,{1,2},{2,3}); assert(v.side==3 && v.corner.c==1);
}
~~~
{% endraw %}

## 正当性

辺長Sには連続するS−1本の内部仕切りを取り除く必要があり、それで十分。各軸で除去可能線の最大連続長を求め、短い方の長さに1を足す。

## 計算量・制約

除去候補が計 $K$ 本のとき時間 $O(K\log(K+2))$、空間 $O(K)$。
