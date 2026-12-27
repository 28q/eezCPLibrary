---
title: 空行を含む不揃い行列を斜め順に並べるセル列を求める
documentation_of: ../../daily/algorithm/RaggedDiagonalVisit.hpp
---

行ごとに長さが異なる行列の行長を与える。有効セルを行番号と列番号の和が小さい順、同じ和では行の大きい順にちょうど一度ずつ列挙する。

## API

`ragged_diagonal_visit(lengths)`。空行を許し、欠けた部分を矩形に埋めない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RaggedDiagonalVisit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=ragged_diagonal_visit({2,0,1}); assert(z.size()==3 && z.back()==(Cell{2,0}));
}
~~~
{% endraw %}

## 正当性

行を大きい方から走査して和ごとの箱に加え、箱を和の昇順に連結する。各箱の挿入順が要求の下から上である。

## 計算量・制約

行数 $H$、実セル総数 $V$ として時間・空間 $O(H+V)$。
