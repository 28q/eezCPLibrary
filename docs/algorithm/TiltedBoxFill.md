---
title: 開いた直方体を傾けた後の液体の残量と流出量を求める
documentation_of: ../../daily/algorithm/TiltedBoxFill.hpp
---

長さL、幅W、高さHの箱に初期体積の液体を入れ、幅に平行な底辺を軸に指定角度まで傾ける。こぼれた後の体積を求める。

## API

`tilted_box_fill(l,w,h,degrees,initial)`。0度から90度まで。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TiltedBoxFill.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(std::abs(tilted_box_fill(2,1,2,45,4).left-2)<1e-10L);
}
~~~
{% endraw %}

## 正当性

開口側の縁を通る水平線より下だけに液体が残る。長さ方向の断面が台形か三角形かで切り替え、その面積に幅を掛けて保持容量を得る。

## 計算量・制約

時間・空間 $O(1)$、浮動小数。
