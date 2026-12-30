---
title: 障害物隣接セルで移動停止する格子の出発点別到達セル数
documentation_of: ../../daily/algorithm/StickyMagnetGrid.hpp
---

磁石 `#` と床 `.` の盤で、磁石に上下左右から隣接する床に入ると以後動けない。任意の出発点から何マスに到達できるかを求める。

## API

`StickyMagnetGrid(P); index.reachable_count(p); index.reachable(p,q); index.maximum()`（名前空間 `eez::daily::board`）

出発マス自身も到達先。磁石からの到達数は0。範囲外の座標はエラー。隣接停止床からは自身だけに到達する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StickyMagnetGrid.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    StickyMagnetGrid g({"#..","..."}); assert(g.reachable_count({0,1})==1 && g.maximum()==5);
}
~~~
{% endraw %}

## 判定の根拠

自由床の連結成分は行き来でき、その境界の停止床には最後の一歩で到達できる。境界セルは成分ごとに一度だけ数える。同じ停止床が複数成分の境界になる場合もある。

## 計算量と契約

前処理時間・領域 $O(HW)$、各問い合わせ $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
