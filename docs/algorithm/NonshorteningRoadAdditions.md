---
title: 二駅間の最短距離を縮めない追加道路の候補数
documentation_of: ../../daily/algorithm/NonshorteningRoadAdditions.hpp
---

## 問題

単純連結無向道路網に存在しない道路を一本追加する。指定された二駅の最短距離が元より短くならない追加の仕方を数える。

## API

`NonshorteningRoadAdditions::count(n, roads, s, t)`。0 始まりの単純連結無向グラフ。既存辺、自己ループは追加候補にしない。入力違反は例外。

## 計算量

時間 $O(N^2+M)$、空間 $O(N+M)$。

## なぜ正しいか

最短路が新辺を使うなら、向きは二通りで高々一度だけ通る。両方向の候補 $d_s(u)+1+d_t(v)$、$d_s(v)+1+d_t(u)$ が元の距離以上なら安全。起点ごとに隣を印して既存辺を除く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NonshorteningRoadAdditions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> r{{0,1},{1,2},{2,3}};
    assert(NonshorteningRoadAdditions::count(4,r,0,3)==0);
}
~~~
{% endraw %}
