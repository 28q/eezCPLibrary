---
title: 指定した同色成分の境界セルだけを別の色に塗る
documentation_of: ../../daily/algorithm/ComponentBoundaryRecolor.hpp
---

色の整数盤、始点と新色に対し、始点と同じ4近傍同色連結成分のうち、盤外か他成分に辺を接するマスだけを同時に新色に変える。

## API

`component_boundary_recolor(matrix,start,new_color)`。内部の穴に接する輪郭も境界。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ComponentBoundaryRecolor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(3,std::vector<int>(3,1)); auto b=component_boundary_recolor(a,{1,1},4); assert(b.cells.size()==8 && b.colors[1][1]==1);
}
~~~
{% endraw %}

## 正当性

元盤を更新せずに始点と同色の成分をBFSする。この成分のセルが境界であることは、少なくとも一つの隣が盤外または異色であることに等しい。元の色に基づく判定後に出力盤だけを塗る。

## 計算量・制約

時間・空間ともに $O(HW)$。
