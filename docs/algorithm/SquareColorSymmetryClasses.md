---
title: 回転または鏡映で一致する正方形の塗り分けを同一視して数える
documentation_of: ../../daily/algorithm/SquareColorSymmetryClasses.hpp
---

N×N盤の全セルを Q 色で独立に塗る。90度回転で一致する塗り方を同一視する場合と、さらに鏡映も同一視する場合の異なる塗り方数を求める。

## API

`square_color_symmetry_classes(n,q)`。1≤N≤10^9、Q≥0。色の置換自体は同一視しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareColorSymmetryClasses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto n=square_color_symmetry_classes(2,2);
    assert(n.rotations==6 && n.dihedral==6);
}
~~~
{% endraw %}

## 正当性

各固定対称変換について、写り合うセルの各サイクルで色を1つ選ぶ。回転で固定される塗り方数の平均が回転同値類数（Burnside の補題）。鏡軸は主・副対角が常にNセルを固定し、水平・垂直は奇数辺のときだけNセルを固定する。残りは2セルの組なので8変換の平均も計算できる。

## 計算量・制約

時間 $O(\log N)$、領域 $O(1)$。
