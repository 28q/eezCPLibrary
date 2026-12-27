---
title: 各タイルの二つの出口が噛み合う街路で経路を復元する
documentation_of: ../../daily/algorithm/TwoPortStreetRoute.hpp
---

各セルに直線または曲がり角の二出口タイルを固定する。隣接する双方の出口が向かい合う辺だけを通って、指定セル間を結ぶ最短経路を返す。

## API

`two_port_street_route(tiles,s,t)`。1=左右, 2=上下, 3=左下, 4=右下, 5=左上, 6=右上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoPortStreetRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>(3,1)); auto z=two_port_street_route(a,{0,0},{0,2}); assert(z && z->size()==3);
}
~~~
{% endraw %}

## 正当性

出口の向きと隣の反対向きの両方があるときにだけ無向辺を作る。このグラフの親付きBFSは実行可能な経路のうち最短を返す。

## 計算量・制約

時間・空間 $O(HW)$。
