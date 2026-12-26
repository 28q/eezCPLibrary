---
title: 同じ辺長の正方形を3個重ねず選んで合計を最大化する
documentation_of: ../../daily/algorithm/ThreeDisjointSquares.hpp
---

整数盤と辺長 K に対し、内部セルを共有しない軸平行な K×K 正方部分をちょうど3個選ぶ。含まれる全セルの値の合計を最大化する。負の入力も許す。

## API

`three_disjoint_squares(a,k)`。盤外にはみ出せない。空きセルは許し、各正方形の辺や角は接してよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeDisjointSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=three_disjoint_squares({{3,-7,2}},1);
    assert(t && t->sum==-2);
}
~~~
{% endraw %}

## 正当性

非交差な軸平行3正方形は、3つの平行な帯に分けるか、1個と2個を直線で分けてから後者を垂直方向に分けられる。実際、各対を横か縦の分離で分類すると、2対は同じ向きになり、その共有する1個が間なら3帯、片側なら1対2の分割ができる。上方全体・下左右の領域最大（位置付き）を前計算してすべての仕切りを調べる。転置・反転で全向きを覆う。

## 計算量・制約

時間・領域 $O(HW)$。
