---
title: 大きい方の座標を片側に足して指定点へ移る最短手順を求める
documentation_of: ../../daily/algorithm/MaxCoordinateSteps.hpp
---

非負座標(x,y)に対し、現在のmax(x,y)を一方の座標だけに加える。既知の始点・終点が与えられたとき、最小手数の経路を求める。

## API

`max_coordinate_steps(s,t)`。Cellの行・列を二座標として使う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaxCoordinateSteps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=max_coordinate_steps({1,2},{5,4});assert(p && p->size()==3);
}
~~~
{% endraw %}

## 正当性

終点の大きい成分Xが他方Yの二倍より大きければXを偶数から半分に戻す以外にない。Y＜X＜2YならX−Yに戻す。等号2Yでは両規則の結果が同じ、X=Y>0のときだけ二つの軸上の前駆から選ぶ。軸上では半減のみで再分岐しない。

## 計算量・制約

最大座標 $M$ に対し時間・出力空間 $O(\log(M+2))$。差し戻しで最大座標が半減しないときも、座標和は少なくとも元の1/3減る。
