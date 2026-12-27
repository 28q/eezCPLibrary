---
title: 各行に一本の黒帯がある巨大盤の窓内個数を一括で求める
documentation_of: ../../daily/algorithm/RowBandWindowCounts.hpp
---

各行の黒マスは一つの半開区間で表される。指定された長方形窓ごとに中の黒マス数を求める。盤面の幅の大きさによらず処理する。

## API

`row_band_window_counts(width,bands,windows)`。窓は {rowBegin,rowEnd,colBegin,colEnd} の半開区間、空帯も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowBandWindowCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=row_band_window_counts(6,{{1,4},{3,6}},{{0,2,2,5}}); assert(v[0]==4);
}
~~~
{% endraw %}

## 正当性

行区間の差をとるため、行プレフィックスごとにイベントを置く。区間 [l,r) のうち列 x 未満の長さは max(0,x−l)−max(0,x−r)。既出の端点について符号付き個数と位置和を Fenwick 木に入れれば、この和を各 x に対して求められる。

## 計算量・制約

行数 $H$、窓数 $Q$ に対し時間 $O((H+Q)\log(H+2))$、空間 $O(H+Q)$。
