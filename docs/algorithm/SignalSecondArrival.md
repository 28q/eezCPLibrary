---
title: 周期的な全頂点の出発可否制約付き第二最早到着時刻
documentation_of: ../../daily/algorithm/SignalSecondArrival.hpp
---

## 問題

全道路が同一所要時間で全交差点が同周期で赤青を切り替える。有向道路網の始終点から2番目に小さい異なる到着時刻を求める。

## API

`signal_second_arrival(g,start,goal,travel,phase)` は2番目の時刻、存在しなければ `nullopt`を返す。

時刻0で青、青・赤各 phase。青なら即座に出る。再訪可。始終点一致時は0手も数える。64ビットを超えれば overflow_error。

## 計算量

N は頂点数、M は辺数。 時間 $O(N+M)$、領域 $O(N)$。

## なぜ正しいか

同手数は同時刻になり、手数に対して時刻は厳密増加する。各頂点で異なる2手数だけを幅優先順に保持し、2番目の手数に対し信号をシミュレートする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SignalSecondArrival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=signal_second_arrival({ {1},{0} },0,1,2,3); assert(v && *v==8);
}
~~~
{% endraw %}
