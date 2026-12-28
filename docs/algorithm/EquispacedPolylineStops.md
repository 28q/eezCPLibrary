---
title: 折れ線に沿う距離で両端を含めて等間隔の位置を配置する
documentation_of: ../../daily/algorithm/EquispacedPolylineStops.hpp
---

順序付きの道路頂点列と個数Kに対し、始点と終点を含め、道に沿った距離が等しいK個の位置を歩く順に求める。

## API

`equispaced_polyline_stops(points,k)`。k≥2、全長0なら全て始点。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EquispacedPolylineStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=equispaced_polyline_stops({{0,0},{2,0},{2,2}},3);assert(std::abs(p[1]-std::complex<long double>(2,0))<1e-10L);
}
~~~
{% endraw %}

## 正当性

各区間の累積長を記録し、全長のi/(K−1)が属する区間を一方向に進める。区間内の残距離から線形補間すると正しい点になる。

## 計算量・制約

頂点数 $N$ に対し時間・空間 $O(N+K)$。
