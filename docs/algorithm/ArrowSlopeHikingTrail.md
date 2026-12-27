---
title: 斜面の向きに従い同じセルを二度踏まない最長山道を求める
documentation_of: ../../daily/algorithm/ArrowSlopeHikingTrail.hpp
---

壁・平地・矢印からなる盤で、矢印セルを出るときはその方向にだけ進む。始点から終点までセルを再訪しない道の最長歩数を求める。

## API

`arrow_slope_hiking_trail(board,s,t,junction_limit=24)`。上限は1〜30。探索は指数時間であり広い開放盤には適さない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ArrowSlopeHikingTrail.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=arrow_slope_hiking_trail({".>."},{0,0},{0,2}); assert(v==2);
}
~~~
{% endraw %}

## 正当性

始終点と無向次数が2でないセルを分岐とする。単純路は次数2の通路に入ると逆戻りできず次の分岐まで一意に進むため、通路が許す方向だけを長さ付き辺にする。通路内部は他の通路と交わらない。訪問済み分岐集合を記録した探索は元の盤の単純路と一対一に対応する（長さ違いの並行通路も保持）。

## 計算量・制約

分岐数 $J$、圧縮辺数 $E$ として時間 $O(HW+2^J E\log(2^J J+2))$、空間 $O(HW+J2^J)$。
