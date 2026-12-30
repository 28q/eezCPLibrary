---
title: 整数点集合から方向ベクトルの種類数を最大化する点を求める
documentation_of: ../../daily/algorithm/AsteroidSightStations.hpp
---

格子上の複数の点を与える。各点を観測地点としたとき、同じ半直線上の近い点に隠されない他の点の個数を求め、最多を達成する全観測地点を返す。

## API

`asteroid_sight_stations(points)`。点は相異なる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AsteroidSightStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto s=asteroid_sight_stations({{0,0},{0,2},{0,4}}); assert(s.visible[1]==2 && s.best.size()==1);
}
~~~
{% endraw %}

## 正当性

観測点から各候補への整数変位を二成分の絶対値のGCDで割る。符号を保った原始方向が同じなら近い一つだけが見え、異なれば双方が見える。したがって異なる原始方向の総数が視認数。

## 計算量・制約

点数 $N$、最大座標差 $D$ に対し時間 $O(N^2(\log N+\log(D+2)))$、補助空間 $O(N)$。
