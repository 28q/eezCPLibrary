---
title: 充電地点のある教室で全てのごみを回収する最少歩数
documentation_of: ../../daily/algorithm/RechargeLitterTour.hpp
---

壁付き盤に開始点・ごみ・充電セルがある。1歩ごとに残量1を消費し、充電セル到着時は必ず満充電に戻る。すべてのごみを少なくとも一度訪れる最少歩数を求める。

## API

`recharge_litter_tour(g,capacity)`。20×20以下、ごみ10個以下、容量0..50。S=開始、L=ごみ、R=充電、X=壁、.=床。到着で残量が0になる歩行は可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RechargeLitterTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(recharge_litter_tour({"SR.L"},2)==3);
}
~~~
{% endraw %}

## 正当性

状態をセル・回収済み集合・残量に分ける。さらに、同じセル・集合で既に同じ歩数以下かつ高残量の状態が届いていたら以降の行動を再現できる。BFSで時刻順に新しい残量記録だけを追加するので初めて全回収になった時刻が最短。

## 計算量・制約

セル数 $S$、ごみ数 $L$、満充電 $E$ として最悪時間・領域 $O(S2^L(E+1))$。最大残量表自体は $O(S2^L)$。
