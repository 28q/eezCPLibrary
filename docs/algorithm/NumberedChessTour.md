---
title: 駒種3種類の移動・切替で順列番号順に訪問する辞書順最短路
documentation_of: ../../daily/algorithm/NumberedChessTour.hpp
---

1から N² までの番号が1個ずつ並ぶ正方形で、ナイト・ビショップ・ルークから初期駒を選び、番号順に全番号を訪れる。移動とその場の駒替えを各1手として、手数を最小化し、その範囲で駒替えを最小化する。

## API

`numbered_chess_tour(a)`。N≤10。未到達の大きい番号を先に通過しても回収したことにはならない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NumberedChessTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((numbered_chess_tour({{1,2},{4,3}})==std::pair{3,0}));
}
~~~
{% endraw %}

## 正当性

次の番号まで、現在位置と駒の種類の状態グラフを辞書順非負重みで探索する。次の番号に着いた3種類すべての最適費用を残して以後を続ける。これで目先だけの駒選択を固定せず、辞書順の最適性を保てる。

## 計算量・制約

時間 $O(N^5\log N)$、領域 $O(N^3)$。
