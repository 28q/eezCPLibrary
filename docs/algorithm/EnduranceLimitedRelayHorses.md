---
title: 頂点別速度・最大距離制約付き多段乗換の全頂点対最短時間
documentation_of: ../../daily/algorithm/EnduranceLimitedRelayHorses.hpp
---

## 問題

各都市で異なる速度と持久距離の乗り物に交換できる。道路距離を消費しながら向かうときの、各出発地から目的地への最短所要時間を求める。

## API

`EnduranceLimitedRelayHorses(horses, roads)`。`RelayHorse{endurance,speed}`、有向 `HorseRoad{from,to,length}`。距離は `uint32_t`、持久距離は `uint64_t`、速度は正。`time(a,b)` は `optional<long double>`。

## 計算量

構築時間 $O(N^3+M)$、空間 $O(N^2)$。問い合わせ $O(1)$。

## なぜ正しいか

一頭を乗り続ける区間では速度一定なので、道路距離の最短路が最も速く限界距離にも有利。最短道路距離が馬の限界以内の都市対だけ、一頭で乗り切る有向辺を張れる。その時間グラフで再び全対最短路を取れば全ての乗換候補を含む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EnduranceLimitedRelayHorses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    EnduranceLimitedRelayHorses h({{3,2},{5,1}},{{0,1,3}});
    assert(h.time(0,1)==1.5L && !h.time(1,0));
}
~~~
{% endraw %}
