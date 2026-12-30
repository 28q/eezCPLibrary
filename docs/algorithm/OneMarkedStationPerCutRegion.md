---
title: 各木連結成分が指定頂点をちょうど一つ含む辺削除集合数
documentation_of: ../../daily/algorithm/OneMarkedStationPerCutRegion.hpp
---

## 問題

指定駅を持つ木の辺を切り、得られる各連結区域に指定駅がちょうど一つ存在する切り方の個数を求める。

## API

`one_marked_station_per_cut_region(parent,marked,mod)`。`marked` は 0/1 列、$1\le\text{mod}\le 2^{32}-1$。指定駅がなければ 0。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

子部分木の根に接する区域だけが未確定で、その中の指定駅数を 0/1 の二状態で持つ。他の区域には指定駅がちょうど一つある。子の辺を切れるのは子の未確定区域に指定駅が一つあるとき。残すなら二つの未確定区域を合併し、指定駅数が 2 にならない組だけを足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneMarkedStationPerCutRegion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_marked_station_per_cut_region({-1,0,1},{1,0,1},100)==2);
}
~~~
{% endraw %}
