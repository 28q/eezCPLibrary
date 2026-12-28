---
title: 全通過駅でエネルギーを正に保ち終点へ着けるか
documentation_of: ../../daily/algorithm/StrictlyPositiveEnergyItinerary.hpp
---

## 問題

有向網に駅到着時のエネルギー増減がある。所定の初期エネルギーから出発し、途中で一度も 0 以下にならず終点に至れるかを判定する。

## API

`StrictlyPositiveEnergyItinerary::can(gain,arcs,s,t,initial)`。`gain` は駅到着時に加える `int32_t`。開始時は `gain[s]` を適用せず、再訪時には適用する。初期量は正の `uint32_t`。

## 計算量

時間 $O(N(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

通過辺数ごとに各駅の正の最大残量を求め、0 以下になる遷移は捨てる。$N-1$ 辺までに終点へ届かなければ、さらに一段で改善できた駅は実行可能な増益閉路の下流である。その駅から終点へ道があれば、閉路で十分に貯めてから向かえる。逆に増益閉路がなければ不要な繰返しを外せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StrictlyPositiveEnergyItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> w{0,2,-100};
    std::vector<std::pair<int,int>> e{{0,1},{1,1},{1,2}};
    assert(StrictlyPositiveEnergyItinerary::can(w,e,0,2,1));
}
~~~
{% endraw %}
