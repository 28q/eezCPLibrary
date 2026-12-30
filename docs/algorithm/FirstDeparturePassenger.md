---
title: 最早出発辺を逐次選択する時刻付き有向グラフ上の位置照会
documentation_of: ../../daily/algorithm/FirstDeparturePassenger.hpp
---

## 問題

発着時刻つきの便が与えられる。旅客は駅に着くたびに乗車可能な最初の便を選ぶ。出発駅・開始時刻・観測時刻から、その時点の駅または乗車中の便を求める。

対応する競技問題: [ABC212F](https://atcoder.jp/contests/abc212/tasks/abc212_f)。

## API

`FirstDeparturePassenger(n,trips).observe(station,start,at)` は `PassengerObservation{station,trip}` を返す。使わない側は −1。駅と便 ID は0始まり、便は入力順。出発ラベル $s$・到着ラベル $e$ は実時刻 $s+0.5,e+0.5$ を表し、整数時刻に観測する。同じ出発ラベルの候補は小さい便 ID 優先。到着と同時の乗継を許す。`start<=at`、`s<e` が必要。

## 計算量

便数を $M$、駅数を $N$ として構築は時間・領域 $O(N+M\log M)$、各観測は $O(\log M)$ 時間。

## なぜ正しいか

出発時刻順に駅別の便を並べると、各便の次に乗る便は到着駅の下限探索で一意に決まる。乗継では出発ラベルが真に増える。ダブリングで観測時刻より前に発車した最後の便へ進み、その到着ラベルと観測時刻を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstDeparturePassenger.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<PassengerTrip> a{{0,1,2,4},{1,2,4,7}};
    FirstDeparturePassenger p(3,a);
    assert(p.observe(0,0,2).station==0 && p.observe(0,0,4).trip==0);
    assert(p.observe(0,0,5).trip==1 && p.observe(0,0,8).station==2);
}
~~~
{% endraw %}
