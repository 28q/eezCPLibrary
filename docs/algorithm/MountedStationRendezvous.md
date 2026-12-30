---
title: 指定頂点通過後に辺時間半減できる二始点の最早合流
documentation_of: ../../daily/algorithm/MountedStationRendezvous.hpp
---

## 問題

偶数時間の無向道路、乗馬できる駅、二人の出発駅がある。乗馬後の移動時間が半分となるとき、駅上で合流する最早時刻と合流駅を求める。

## API

`mounted_station_rendezvous(horse,edges,a,b)`。`horse` は 0/1 列。道路所要時間は非負の偶数。乗馬は任意・即時で、以降の全時間を半分にする。合流は駅上のみ、待機可。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

徒歩・乗馬の二層で各人の最早到着時刻を求める。一駅に同じ馬を必要とする経路同士でも、両者が初めてその駅に着いた段階で、遅い方の到着時刻までに合流できる。このため共有馬を重複して使わない最適解が存在する。合流駅ごとに二人の到着時刻の大きい方を取り、その最小を選ぶ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MountedStationRendezvous.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=mounted_station_rendezvous({1,0,0},{{0,1,6},{1,2,4}},0,2);
    assert(r && r->first==4 && r->second==1);
}
~~~
{% endraw %}
