---
title: 木の距離2の全頂点対に辺を追加した全頂点対距離和
documentation_of: ../../daily/algorithm/TwoHopSubwayDistanceTotal.hpp
---

## 問題

木の全ての距離 2 の駅対に直通線を加える。異なる駅の非順序対について最短乗車回数の和を求める。

## API

`two_hop_subway_distance_total(parent)`。結果は `uint64_t`、表せなければ `overflow_error`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

旧距離 $d$ は新路線で $\lceil d/2\rceil$。旧距離総和は各辺を跨ぐ頂点対数の和、奇距離の対数は二部彩色の両組サイズの積である。この二数の和を半分にすれば切り上げを反映できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoHopSubwayDistanceTotal.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(two_hop_subway_distance_total({-1,0,1,2})==7);
}
~~~
{% endraw %}
