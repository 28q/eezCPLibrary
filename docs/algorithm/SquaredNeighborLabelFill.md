---
title: 既知の値を保ち隣接差の二乗和が最小のラベル盤を求める
documentation_of: ../../daily/algorithm/SquaredNeighborLabelFill.hpp
---

正のラベルが部分的に指定された盤を1から K の整数で埋め、上下左右に隣り合うセルの差の二乗和を最小化する。

## API

`squared_neighbor_label_fill(partial,k)`。0は未指定、$1\le K\le32$。未指定を0のまま残せる設定でも、0を1に丸めると費用は増えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquaredNeighborLabelFill.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [cost,b]=squared_neighbor_label_fill({{1,0,5}},5); assert(cost==8 && b[0][1]==3);
}
~~~
{% endraw %}

## 正当性

閾値ごとの「ラベルが t より大きい」変数を最小カットで決め、閾値間の含意を強制する。隣接ラベル差 d に対し、同じ閾値の相違が d 個、異なる閾値の片向き不一致が d(d−1)/2 個ある。前者の容量を1、後者を2とすればカット費用がちょうど二乗和になる。

## 計算量・制約

$S=HW$、頂点数 $V=O(SK)$、辺数 $E=O(SK^2)$。時間 $O(V^2 E)$、空間 $O(V+E)$（Dinic 法の一般保証）。
