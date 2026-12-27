---
title: 歩行と高速な地下鉄を乗り合わせた最少旅行時間
documentation_of: ../../daily/algorithm/WalkingSubwayTransfers.hpp
---

## 問題

平面の出発点・目的地と、走行速度の異なる地下鉄の停車点列が与えられる。任意の二点間を歩けるとき、乗り換えを含む最短旅行時間を求める。

## API

`time(start, goal, lines, walk, train)`。点は整数座標、各速度は座標単位/時間単位の正の有限値。線ごとに隣り合う駅だけ `train`、歩行は全点間で `walk`。乗車・乗換時間なし。

## 計算量

駅の延べ数 $S$ として時間 $O((S+2)^2)$、空間 $O(S+1)$。

## なぜ正しいか

座標間を徒歩で直行でき、地下鉄に乗降できるのは停車点だけである。始終点と停車点を頂点とし、全徒歩辺をその場で評価するダイクストラ法で、乗り換え回数を制限せず最速時間を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WalkingSubwayTransfers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=WalkingSubwayTransfers;
    assert(T::time({0,0},{12,0},{{{1,0},{11,0}}},1,2)==7);
}
~~~
{% endraw %}
