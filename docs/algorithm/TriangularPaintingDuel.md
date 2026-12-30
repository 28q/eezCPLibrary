---
title: 三角格子上の未訪問隣接セルを選択する零和ゲームの得点差
documentation_of: ../../daily/algorithm/TriangularPaintingDuel.hpp
---

辺長 S の三角形を単位三角形の部屋に分けた盤、二人の開始部屋、閉鎖室に対し、交互に空いている隣室へ移動・着色する。動けなければパスし、両者が動けなくなるまでの最適な塗色数の差を求める。

## API

`triangular_painting_duel(side,a,b,blocked)`。行 r には 2r+1 個の部屋。2≤S≤6。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TriangularPaintingDuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(triangular_painting_duel(2,{0,0},{1,0},{})==2);
}
~~~
{% endraw %}

## 正当性

部屋集合は着手のたびに1つ増える。現手番で新しい部屋へ動けば1点を得て役割を交替するため、手の価値は1から次の手番の値を引いたもの。連続パスで終了する。合法手を全て比較する有限ゲーム木評価である。

## 計算量・制約

空いている部屋を $F$ として単純な上界は時間 $O(3^F)$、再帰空間 $O(F+1)$。盤の辺長は6以下。
