---
title: 円環道路を強連結にそろえる最少向き変更費
documentation_of: ../../daily/algorithm/OneWayRingOrientationCost.hpp
---

## 問題

向きと反転費用を持つ道路が無向として一つの環をなす。任意の駅から任意の駅に進めるための最小反転費と辺番号を求める。

## API

`minimum(n, roads)`。各 `Road{from,to,cost}` の番号は入力順。無向にすると長さ三以上の単一の単純閉路であることを検査する。費用は非負。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

環の各頂点が入辺と出辺をともに持つには、二本の辺が必ず一入一出になる。よって強連結な向き付けは時計回りと逆回りの二通りだけ。環を一周して二通りそれぞれで反転が必要な道路と費用を求めて比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneWayRingOrientationCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=OneWayRingOrientationCost;std::vector<P::Road> e{{0,2,1},{0,1,5},{2,1,1}};
    assert(P::minimum(3,e).cost==2);
}
~~~
{% endraw %}
