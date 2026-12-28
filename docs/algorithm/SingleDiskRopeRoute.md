---
title: 一つの円柱を横切らない二点間の最短ロープ長を求める
documentation_of: ../../daily/algorithm/SingleDiskRopeRoute.hpp
---

平面上の二点と円形の立入禁止領域を与える。境界に触れてよいが内部を通らずに二点を結ぶ最短経路長と、そのうち円弧の長さを求める。

## API

`single_disk_rope_route(a,b,center,radius)`。両端は円外または円周上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleDiskRopeRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=single_disk_rope_route({-1,0},{1,0},{0,0},1);assert(std::abs(z.length-std::acos(-1.L))<1e-10L);
}
~~~
{% endraw %}

## 正当性

線分が円内部を通らなければ直線が最短。通る場合は両端からの接線2本と、その接点を結ぶ短い円弧からなる。中心から両端を見た小角から両接線の接点角を引く。

## 計算量・制約

時間・空間 $O(1)$。浮動小数近似。
