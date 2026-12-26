---
title: ドラゴン曲線の頂点で囲まれる単位正方形を数える
documentation_of: ../../daily/algorithm/DragonCurveUnitSquares.hpp
---

指定された位置と向きから長さ1の線分を描く。一世代ごとに直前の折れ線をその終点まわりに時計回り90度回転してつなぎ足す。すべての曲線で印の付いた格子点のうち、四隅すべてに印のある単位正方形の個数を求める。

## API

`dragon_curve_unit_squares(curves)`。開始格子点は (row,column)、向きは0,1,2,3が右,上,左,下。最大20世代。盤面を暗黙に制限しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DragonCurveUnitSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(dragon_curve_unit_squares({{{0,0},0,2}})==1);
}
~~~
{% endraw %}

## 正当性

終点で既存の折れ線を逆にたどった経路を回転する。反転で方向が2進み、時計回転で1戻るので、追加する方向列は直前の列を逆順にして各方向に1を足す。すべての印を集め、左上隅ごとに3点を確認すれば重複しない。

## 計算量・制約

$L=\sum_i2^{g_i}$、印の総数を $V$ として時間 $O(L\log V)$（曲線0本なら即座に0）、領域 $O(V+\max_i 2^{g_i})$。
