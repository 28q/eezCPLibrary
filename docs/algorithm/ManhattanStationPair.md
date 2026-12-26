---
title: 二地点の設置費とマンハッタン接続費の和を最小化する
documentation_of: ../../daily/algorithm/ManhattanStationPair.hpp
---

セルごとの設置費と1歩当たりの接続費 C に対し、異なる二セルに設備を置き、設置費の和と C 倍のマンハッタン距離の合計を最小化する。

## API

`manhattan_station_pair(cost,c)`。設置費は符号付き int32、接続費は非負 int32。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ManhattanStationPair.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=manhattan_station_pair({{3,1,4}},2); assert(p && p->cost==6);
}
~~~
{% endraw %}

## 正当性

行列がともに増える向きでは、前地点の設置費から C 倍の座標和を引いた最小値だけ保持すればよい。自分を使う前に上と左の接頭最小を参照して別地点を保証し、左右反転も走査して全ての対を覆う。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
