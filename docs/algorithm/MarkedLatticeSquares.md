---
title: 傾き自由で4頂点すべて印の格子正方形を数える
documentation_of: ../../daily/algorithm/MarkedLatticeSquares.hpp
---

長方形の二値盤の印付き格子点を頂点とする正方形の個数を数える。軸平行に限らず辺が斜めの正方形も、同じ4頂点なら一度だけ数える。

## API

`marked_lattice_squares(g)`。1=候補頂点。正方形内部に別の印があってもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MarkedLatticeSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(marked_lattice_squares({"010","101","010"})==1);
}
~~~
{% endraw %}

## 正当性

異なる印2個を有向辺とし、そのベクトルを90度回して残り2頂点を得る。指定方向への回転を固定すると各正方形には同じ周回向きの辺が4本ある。辞書順で最も小さい頂点を始点とするとその1本だけになる。

## 計算量・制約

$S=HW$、印 $P$ 個で時間 $O(S+P^2)$、領域 $O(P)$。
