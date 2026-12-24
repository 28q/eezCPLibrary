---
title: 燃料切れを避けて停車する補給地点数を最小にする
documentation_of: ../../daily/algorithm/RoadRefuelStops.hpp
---

## 問題

直線路の終点、初期燃料、途中の駅ごとの位置と供給量が与えられる。進む距離だけ燃料を消費し、容量無制限で走るときの最少補給停車数を求める。

## API

`road_refuel_stops(goal,initial,stations)` は最少停車の駅番号列、または到達不能を返す。

非負の uint32_t 座標と燃料。駅は任意順でよく、0から終点までにあること。同じ座標の複数駅を別の停車と数える。返す駅番号は実際の走行順。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

到達可能な範囲にあった駅は、必要になるまで採否を保留できる。もう進めないとき、そのうち供給量が最大の未使用駅を1つ選ぶと、同じ停車数で到達できる最遠点が最大になる。選んだ駅を最後に位置順に並べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadRefuelStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> stations{ {3,5},{5,3}};
    auto p=road_refuel_stops(8,3,stations);assert(p && *p==std::vector<int>{0});
}
~~~
{% endraw %}
