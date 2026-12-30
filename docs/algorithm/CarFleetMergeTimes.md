---
title: 同方向の等速点列で前方点に追いつく最初の時刻
documentation_of: ../../daily/algorithm/CarFleetMergeTimes.hpp
---

## 問題

位置順に並んだ車の位置と速度が与えられる。追いついた車は前車列と同じ速度になるとき、各車自身が前車列に合流する最初の時刻を求める。

## API

`car_fleet_merge_times(pos,speed)` は各車の初回合流時刻（既約分数）または接触なしを返す。

位置は int32_t の狭義昇順、速度は uint32_t（0も可）。後ろから追いつかれただけではその車の合流と数えない。追いつかない車は nullopt。時刻比較に浮動小数点を使わない。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

右から車を調べ、前方の候補がさらに前へ合流する時刻より遅くしかその候補へ追いつけないなら、その候補を捨てる。より前の車列の軌道だけで以後の位置が決まるためである。各候補の追加・削除は1回ずつ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CarFleetMergeTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{1,4,6}; std::vector<std::uint32_t> v{4,2,2};
    auto t=car_fleet_merge_times(p,v);assert(t[0] && t[0]->numerator==3 && t[0]->denominator==2 && !t[1]);
}
~~~
{% endraw %}
