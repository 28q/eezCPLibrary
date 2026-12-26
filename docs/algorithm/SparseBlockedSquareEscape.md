---
title: 巨大な正方形盤の少数の障害物を迂回できるか判定
documentation_of: ../../daily/algorithm/SparseBlockedSquareEscape.hpp
---

一辺 L の正方形格子のうち、指定された少数の点だけが通れない。盤全体を確保せず、四近傍で与えられた二セル間を移動できるか求める。

## API

`sparse_blocked_square_escape(side,blocked,start,goal)`。各軸に障害物と端点の座標、その直前と直後、外枠を残す。重複した障害物も可。圧縮後のセル数は int に収まること。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseBlockedSquareEscape.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(sparse_blocked_square_escape(1000000,{{1,1}},{0,0},{999999,999999}));
}
~~~
{% endraw %}

## 正当性

残した2座標の間に障害物の行や列は無い。各無障害帯の内部の経路を端の残存線に寄せられ、圧縮グラフの水平・垂直辺を元の格子の直線へ戻すこともできる。よって圧縮盤の到達性と実際の到達性が一致する。

## 計算量・制約

障害物 $B$ 個、残す異なる行数・列数を $R,C$ とする。時間 $O(B\log(B+2)+RC)$、領域 $O(B+RC)$。Lには比例しない。
