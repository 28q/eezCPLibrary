---
title: 重ならない長方形を高々二つ重ね塗りしてちょうど K 層を最大化する
documentation_of: ../../daily/algorithm/DisjointPaintCoatGains.hpp
---

現在の塗り回数を各セルに与える。互いにセルを共有しない軸平行長方形を高々二個まで追加で1回ずつ塗り、塗り回数がちょうど K になるセル数を最大化する。

## API

`disjoint_paint_coat_gains(a,k)`。縦横正、回数とKは非負。返値の各長方形は [top,bottom)×[left,right)。無益な長方形は不要。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointPaintCoatGains.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=disjoint_paint_coat_gains({{0,1,0}},1);
    assert(p.exact_cells==3&&p.rectangles.size()==2);
}
~~~
{% endraw %}

## 正当性

K−1回のセルは利得+1、K回のセルは−1、他は0。互いに重ならない二長方形は縦か横の一本の直線で分離できる。上下の辺を固定して一次元最大部分和からその範囲の最良長方形を得て、上下または左右の各切れ目で両側の最大利得を足す。

## 計算量・制約

時間 $O(HW(H+W))$、領域 $O(HW)$（利得盤を含む）。
