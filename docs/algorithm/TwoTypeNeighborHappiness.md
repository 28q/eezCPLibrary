---
title: 隣人による得点変化を含む二種の住人の最適配置を求める
documentation_of: ../../daily/algorithm/TwoTypeNeighborHappiness.hpp
---

空の長方形盤に内向型を高々I人、外向型を高々E人配置する。基礎点は120・40、隣接辺の合計加点は内内−60、内外−10、外外+40とする。総得点の最大を求める。

## API

`two_type_neighbor_happiness(h,w,intro,extro)`。辺長5以下、各人数6以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoTypeNeighborHappiness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(two_type_neighbor_happiness(2,3,1,2)==240);
}
~~~
{% endraw %}

## 正当性

各セルを空・内・外の3通りで表した一行の状態を列挙する。現行内・現行と前行にまたがる辺を現行の追加時に一度ずつ足せば、前行とこれまでの使用人数だけで以降の選択を決められる。

## 計算量・制約

短辺を $B$、長辺を $A$、$S=3^B$ として時間 $O(S^2(B+A(I+1)(E+1)))$、空間 $O(S^2+S(I+1)(E+1))$。
