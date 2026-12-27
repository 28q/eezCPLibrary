---
title: 四隅の色が一致する六枚のタイルで立方体を組む方法を数える
documentation_of: ../../daily/algorithm/CornerTileCubeAssemblies.hpp
---

四隅に色があり片面に番号と向きのあるタイルから異なる六枚を選んで立方体を作る。全頂点で三枚の色が一致する組み方を、立方体全体の回転を同一として数える。

## API

`corner_tile_cube_assemblies(tiles)`。各面の四隅は外から見て時計回り。反転不可。400枚以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerTileCubeAssemblies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::array<int,4>> tiles(6,{0,0,0,0}); assert(corner_tile_cube_assemblies(tiles)==122880);
}
~~~
{% endraw %}

## 正当性

使った番号の最小を上面に固定し、その印の向きも固定すれば、全体の回転による重複がなくなる。下面とその回転を選び、四側面が要求する時計回りの四色を求める。同じ回転型を既に使った枚数だけ残数から引き、その型で一致する向き数も掛ける。

## 計算量・制約

$N$ 枚で時間 $O(N^2\log N)$、空間 $O(N)$。
