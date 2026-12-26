---
title: 傾き45度の菱形の周りだけを足した異なる上位3和
documentation_of: ../../daily/algorithm/TopRhombusBorders.hpp
---

整数盤の中に完全に収まる45度の菱形を全て考える。周上セルの合計値として異なるもののうち大きい順に3つまで求める。半径0の単独セルも認める。

## API

`top_rhombus_borders(a)`。負の値を許す。四頂点を二重に加算しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TopRhombusBorders.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((top_rhombus_borders({{1,2,3},{4,5,6},{7,8,9}})==std::vector<std::int64_t>{20,9,8}));
}
~~~
{% endraw %}

## 正当性

2方向の対角累積和で任意の斜辺の和を定数時間で取得する。菱形の4辺の和から二度含めた4頂点を1回ずつ引く。上位3値だけを集合で保てば等しい和を区別しない。

## 計算量・制約

$K=\min(H,W)$、時間 $O(HWK)$、領域 $O(HW)$。
