---
title: 使用後の準備状態が猶予時間だけ続く設備に予約を割り当て、再準備を減らす
documentation_of: ../../daily/algorithm/GracePeriodMachineReuse.hpp
---

各予約は決まった時刻に始まり一定時間だけ設備を独占する。直前の利用が終了し、猶予を過ぎていない設備を使えば再準備がいらない。 再準備を省ける最大の予約件数を返す。

## API

`grace_period_machine_reuse(visits,grace)`。予約は(開始,正の所要時間)の非負32ビット、終了・猶予終了ちょうどの再利用は許す。

~~~cpp
#include "daily/algorithm/GracePeriodMachineReuse.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>v{ {1,2},{5,2},{8,3} };assert(grace_period_machine_reuse(v,2)==2);
}
~~~

## 正当性と計算量

開始時刻順に見て、再利用できるもののうち最も早く終了した設備を選ぶ。別の利用可能な設備を使った解と交換しても、後で期限がより長く残る方を使えるので不利にならない。

時間 $O(N\log(N+2))$、空間 $O(N)$。
