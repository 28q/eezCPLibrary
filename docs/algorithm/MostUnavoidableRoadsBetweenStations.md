---
title: 二駅間で避けようのない道路の最大本数
documentation_of: ../../daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
---

## 問題

無向連結道路網から二駅を選ぶ。二駅を結ぶ全ての経路が必ず使う道路の本数を最大化し、その二駅を返す。

## API

`most_unavoidable_roads_between_stations(n,edges)`。無向・連結、$N\ge1$。自己ループや並行辺も可。始終点を区別できる $N\ge2$ では異なる二駅を返す。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

必ず通る辺は橋に限られる。橋を除いて連結な駅をまとめると、橋が作る木での距離が元の二駅間の必通道路数になる。木の直径を二回の探索で求め、親辺をたどれば最多の道路と端点を再現できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=most_unavoidable_roads_between_stations(4,{{0,1},{1,2},{2,0},{2,3}});
    assert((z.required==std::vector<std::size_t>{3}));
}
~~~
{% endraw %}
