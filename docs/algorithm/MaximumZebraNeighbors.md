---
title: 未確定セルを塗り隣り合う異色対を最大にする
documentation_of: ../../daily/algorithm/MaximumZebraNeighbors.hpp
---

白・黒・未確定の盤で、確定した色を保ったまま他のセルを二色に塗る。四近傍の異色対の最大数とその塗り分けを求める。

## API

`maximum_zebra_neighbors(board)` は `{score, board}`。B・W・? を受理し、完成盤はB・W。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumZebraNeighbors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [n,b]=maximum_zebra_neighbors({"B?","??"}); assert(n==4 && b[0]=="BW");
}
~~~
{% endraw %}

## 正当性

市松模様を重ねて片側の色を反転すると、元の異色辺は同色辺になる。異色になった辺の最小数を二端子最小カットで求める。確定セルと端子は全隣接辺数より大きい容量で結ぶため最適解で分断されない。

## 計算量・制約

$S=HW$ に対して Dinic 法の一般保証は時間 $O(S^3)$、空間 $O(S)$。
