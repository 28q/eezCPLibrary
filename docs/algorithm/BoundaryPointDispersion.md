---
title: 正方形の境界上でK点間の最小マンハッタン距離を最大化する
documentation_of: ../../daily/algorithm/BoundaryPointDispersion.hpp
---

正方形境界にある相異なる整数点からK個を選び、点対のマンハッタン距離の最小値を最大化する。Kは4以上。

## API

`boundary_point_dispersion(side,points,k)`。座標は[0,side]。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoundaryPointDispersion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<Cell> p{{0,0},{0,3},{3,3},{3,0}};assert(boundary_point_dispersion(3,p,4).distance==3);
}
~~~
{% endraw %}

## 正当性

K≥4なので最適距離は周長/K以下、特に一辺以下。二点が同じ辺または隣辺なら近い周弧とマンハッタン距離は一致し、向かい辺ならマンハッタン距離は一辺以上。従って距離しきい値D以下の判定は各隣接周弧にDを要求することに等しい。最初の点を固定し、次を最も早い合法点にすれば閉じるための余裕が最大になる。

## 計算量・制約

$N$ 点、座標上限 $B$。時間 $O(N\log N+N\log K\log(B+1))$、空間 $O(N\log K)$。
