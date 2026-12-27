---
title: 六角格子上で直径が D 以下となる点の選び方を数える
documentation_of: ../../daily/algorithm/HexDiameterSubsetCount.hpp
---

六角格子の相異なる点と距離上限 D に対し、選んだどの二点間の最短距離も D 以下となる空でない部分集合を数える。

## API

`hex_diameter_subset_count(points,d,mod)`。整数座標の隣接差は(±1,0),(0,±1),(1,1),(−1,−1)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/HexDiameterSubsetCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(hex_diameter_subset_count({{0,0},{0,1},{1,0}},1,1000)==5);
}
~~~
{% endraw %}

## 正当性

距離は x、y、x−y の差の絶対値の最大。x・y の各最小を達成する最若番号を固定して他の点を絞る。x−y 順の窓で第三の最小を固定し、三つの担当点を含み残りを自由に選べば各部分集合を一度だけ数える。

## 計算量・制約

$N$ 点で時間 $O(N^3)$、追加空間 $O(N)$。
