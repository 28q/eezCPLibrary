---
title: 一定間隔の大通りだけ安い無限格子の最少運賃
documentation_of: ../../daily/algorithm/MainStreetGridFare.hpp
---

B の倍数の行に沿う水平移動、または B の倍数の列に沿う垂直移動は1、その他の1辺は K の格子を考える。二つの整数座標間の最少料金を求める。

## API

`main_street_grid_fare(b,k,x,y,u,v)`。B,K は1..10^9、座標は0..10^9。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MainStreetGridFare.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(main_street_grid_fare(5,3,1,1,1,3)==6);
}
~~~
{% endraw %}

## 正当性

初めて／最後に使う大通りへの取り付きは、出発／到着セルから上下左右に最も近い大通りへの垂直射影を試せば十分。大通り上での2点間は通常マンハッタン距離だが、同じブロック帯内の平行な別の通りにあるときは、上下あるいは左右の交差点に一度迂回する。大通りを一度も使わない経路も比較する。

## 計算量・制約

時間・領域 $O(1)$。
