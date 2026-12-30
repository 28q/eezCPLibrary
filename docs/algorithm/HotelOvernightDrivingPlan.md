---
title: 指定頂点のみで距離上限をリセットできる最少遷移数
documentation_of: ../../daily/algorithm/HotelOvernightDrivingPlan.hpp
---

## 問題

道路とホテルのある駅が与えられる。一日ごとの総走行時間に上限があり、途中泊はホテル駅でしかできないとき、最少宿泊回数と宿泊先を求める。

## API

`stops(n, roads, s, t, hotels, limit)`。`Road{u,v,minutes}` は双方向。日ごとに最大 `limit` 走行し、日の切替はホテルのみで行う。返す列は途中泊するホテルの順、空列は直行、`nullopt` は不可能。

## 計算量

異なる途中ホテル数を $H$ とし、時間 $O((H+1)((N+M)\log(N+M)+H))$、空間 $O(N+M+H)$。

## なぜ正しいか

ホテル・始終点間の最短時間が上限以内なら一日で直接移動できる。各地点を一度だけ展開する幅優先探索でこの「一日辺」をたどり、最少日数の親から途中泊の地点を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HotelOvernightDrivingPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using H=HotelOvernightDrivingPlan;
    auto a=H::stops(3,{{0,1,5},{1,2,5}},0,2,{1},6);
    assert(a && *a==std::vector<int>{1});
}
~~~
{% endraw %}
