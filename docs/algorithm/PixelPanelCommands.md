---
title: 点灯矩形と行・列スクロールを受ける表示盤を更新する
documentation_of: ../../daily/algorithm/PixelPanelCommands.hpp
---

初めは消灯した表示盤に対し、左上矩形の点灯、指定行の右回転、指定列の下回転を順番に適用し、表示と点灯数を得る。

## API

`PixelPanelCommands(h,w)` の `light(height,width)`、`row_right(row,shift)`、`column_down(col,shift)`、`pixels(),lit()`。シフトは非負。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PixelPanelCommands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    PixelPanelCommands p(2,3); p.light(1,2); p.column_down(0,1); assert(p.lit()==2 && p.pixels()[1]=="100");
}
~~~
{% endraw %}

## 正当性

点灯はまだ0のセルだけを数に足し、循環シフトはセルの置換なので点灯数を保つ。行・列の向きに合わせ、シフト量を長さで割った余りの距離だけ右・下に戻す。

## 計算量・制約

矩形点灯 $O(hw)$、行回転 $O(W)$、列回転 $O(H)$、点灯数 $O(1)$。
