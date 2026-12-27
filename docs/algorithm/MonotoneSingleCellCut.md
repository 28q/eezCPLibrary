---
title: 右下路をすべて遮る内部セル一つを見つける
documentation_of: ../../daily/algorithm/MonotoneSingleCellCut.hpp
---

0/1盤で、1を通り左上から右または下へ移動して右下に到達する。端点以外の1を高々一つ0にして全経路を切れるかを求める。

## API

`monotone_single_cell_cut(bits)`。端点は変更しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneSingleCellCut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=monotone_single_cell_cut({"11","01"}); assert((v.cell==Cell{0,1}));
}
~~~
{% endraw %}

## 正当性

入口から到達でき出口へ進めるセルだけが経路上にある。各経路は各反対角線を1セルずつ通るため、有効セルが1個だけの中間層があればそれが全路を遮る。逆にあるセルが全路を通るなら、同層の別の有効セルを通る経路は存在できない。

## 計算量・制約

時間・空間ともに $O(HW)$。
