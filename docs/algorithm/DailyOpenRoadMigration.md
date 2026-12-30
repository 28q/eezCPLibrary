---
title: 時刻付き閉区間内自由移動の複数頂点対最早到達時刻
documentation_of: ../../daily/algorithm/DailyOpenRoadMigration.hpp
---

## 問題

各日に指定された閉区間内なら移動自由。複数の出発点・行先に対して最も早い到着日を求める。

## API

`daily_open_road_arrivals(intervals,journeys)`。各要素は `int64_t` の対。出発点と目的地が同じなら 0、到着不能なら -1、それ以外は 1 始まりの日番号。座標系は離散・負値とも可。

## 計算量

日数 $D$、旅客数 $K$ として時間 $O(DK+D+K)$、出力以外の補助空間 $O(1)$。

## なぜ正しいか

右を目指すなら各日終了時に可能な限り右（目的地より先へは行かない）にいるのが支配的である。今の最遠点を含まない区間はそれより先の到達を増やさないからである。左向きも対称。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DailyOpenRoadMigration.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=std::pair<std::int64_t,std::int64_t>;std::vector<P>open{{1,5},{4,9}},q{{1,8},{9,1}};
    assert((daily_open_road_arrivals(open,q)==std::vector<int>{2,-1}));
}
~~~
{% endraw %}
