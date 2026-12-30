---
title: 最寄り始点を選ぶ指定点対訪問の残量制約付きシミュレーション
documentation_of: ../../daily/algorithm/NearestFareTaxi.hpp
---

壁盤、出発点、燃料と乗客ごとの乗降場所を与える。最短距離、乗車行、乗車列の順で最小の未配達客を選ぶ。移動1辺に燃料1を払い、降車成功時に実車距離の2倍を補給する。

## API

`nearest_fare_taxi(g,start,fuel,trips)`。0=空き、1=壁。乗車点は別々。到着直前に燃料がちょうど0でも補給を受けられるが、足りない燃料を先借りできない。結果はint64以内。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NearestFareTaxi.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=nearest_fare_taxi({"000"},{0,0},2,{{{0,1},{0,2}}});
    assert(t&&t->fuel==2);
}
~~~
{% endraw %}

## 正当性

現在位置からのBFSで全未配達客を距離順・座標順に正しく比較する。選択した乗車点からのBFSで実車距離を求める。乗車点または降車点へ最短経路で届かない時点で、その客へのどの経路でも不足する。

## 計算量・制約

$S=HW$、客数 $P$ として時間 $O(S(P+1))$、領域 $O(S+P)$。
