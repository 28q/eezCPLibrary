---
title: 頂点対距離が K より大きい木の最大重み頂点集合
documentation_of: ../../daily/algorithm/DistanceSeparatedPrizeStations.hpp
---

## 問題

賞品付き木に対し、選んだ二駅の辺距離が全て K より大きくなるように駅を選ぶ。最大賞品合計を求める。

## API

`distance_separated_prize_stations(parent,prize,k)`。賞品は非負 32 bit、距離上限 $k$ は非負。$k=0$ なら全駅を選べる。

## 計算量

$D=\min(N,K+1)$ として時間・空間 $O(ND)$。$K\ge N-1$ は時間・空間 $O(N)$。

## なぜ正しいか

各部分木から選ぶとき、根から最近の選択駅までの距離を $K+1$ で打ち切って状態にする（未選択も打切り値）。二つの子グループ間で最も近い一対は両側の最近距離の和なので、その和が $K$ を超える場合だけ合併できる。合併後の最近距離を固定すると片側は等号、他方は下限のみになり、後方最大値を使えば一段 $O(D)$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DistanceSeparatedPrizeStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(distance_separated_prize_stations({-1,0,1,2},{2,4,3,5},1)==9);
}
~~~
{% endraw %}
