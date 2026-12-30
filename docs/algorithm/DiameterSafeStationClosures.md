---
title: 誘導部分グラフの全頂点対距離が閾値以下となる頂点部分集合数
documentation_of: ../../daily/algorithm/DiameterSafeStationClosures.hpp
---

## 問題

重み付き無向道路網で支店の部分集合を閉鎖し、その頂点を通る道路を使えなくする。営業店間の全最短距離が上限以下となる閉鎖集合を数える。

## API

`diameter_safe_station_closures(n, roads, cap)`。`ClosureRoad{u,v,length}` の列（長さ非負）。$N\le15$、平行道路可。

## 計算量

時間 $O(M+2^N N^3)$、補助空間 $O(N^2)$。

## なぜ正しいか

営業状態の部分集合を一度ずつ選ぶ。閉じた頂点を中継できないため、選ばれた頂点だけを使って全対最短距離を計算する。全ての対が有限で上限以下なら、まさに許された閉鎖集合である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DiameterSafeStationClosures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(diameter_safe_station_closures(3,{{0,1,1},{1,2,1}},1)==6);
}
~~~
{% endraw %}
