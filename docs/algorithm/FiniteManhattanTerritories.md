---
title: 各地点が唯一の最近傍になる格子領域の大きさと有限性を求める
documentation_of: ../../daily/algorithm/FiniteManhattanTerritories.hpp
---

平面上の整数地点に対し、マンハッタン距離で各地点だけが唯一最も近い格子点を割り当てる。同距離の点は誰にも割り当てず、各地点の領域が有限かとその格子点数を求める。

## API

`finite_manhattan_territories(sites,cell_limit=50000000)`。sitesは符号付き行列座標。大きすぎる外接矩形を誤って列挙しないよう上限を用意。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FiniteManhattanTerritories.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=finite_manhattan_territories({{0,0},{0,2},{2,0},{2,2},{1,1}}); assert(v[4] && *v[4]==1 && !v[0]);
}
~~~
{% endraw %}

## 正当性

外接矩形の外から矩形内へ座標をクランプすると全地点への距離が同じ量だけ減る。したがって外側に固有領域がある場合は境界にもあり、逆に境界点の固有の所有者は外向き半直線でも固有のまま。境界に触れない所有者は内部で数えた面積がすべてである。

## 計算量・制約

地点数 $N$、外接矩形の格子点数 $A$ に対し時間 $O(NA)$、補助空間 $O(N)$。
