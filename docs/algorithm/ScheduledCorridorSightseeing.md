---
title: 周期辺の列における固定待機時間付き選択の締切内最大個数
documentation_of: ../../daily/algorithm/ScheduledCorridorSightseeing.hpp
---

## 問題

順番の決まった各区間に初便時刻・周期・所要時間がある。各出発駅で一度だけ定時間の観光を選べる。最終駅への締切を守って観光できる最多の駅数を求める。

## API

`ScheduledCorridorSightseeing::best(legs,visit,deadline)` は `optional<Plan{stops,arrival}>`。`Leg{first,period,travel}` は `uint32_t`、周期は正。時刻 0 発。終点駅での観光は数えない。

## 計算量

区間数を $N$ として時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

今までの観光数ごとに各駅へ最も早く着く時刻を保存する。早着は待てば遅い到着と同じ行動が可能である。観光する・しない両方について乗れる最初の便へ丸め、次の駅で同じ観光数の最早時刻だけを残す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ScheduledCorridorSightseeing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using S=ScheduledCorridorSightseeing;
    std::vector<S::Leg> l{{1,5,2},{4,2,1}};
    auto z=S::best(l,2,7);
    assert(z && z->stops==1 && z->arrival==7);
}
~~~
{% endraw %}
