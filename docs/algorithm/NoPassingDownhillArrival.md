---
title: 区分線形な位置上限と加速度上限の最早到達時刻
documentation_of: ../../daily/algorithm/NoPassingDownhillArrival.hpp
---

## 問題

時刻と位置を結ぶ区分線形な先行車の観測列が与えられる。初速 0、指定の加速度上限の下で先行車を追い越さず目的地点へ着く最早時刻を求める。

## API

`NoPassingDownhillArrival(distance,observations)` に時刻 0 からの非減少の先行車位置と狭義増加の時刻を渡す。最終観測で目的位置以上に達する必要がある。`earliest(acceleration)` が各加速度に答える。すべて有限、距離と加速度は正。途中での減速・停止は自由。

## 計算量

観測数を $N$ として構築・一照会とも $O(N)$、空間 $O(N)$。

## なぜ正しいか

位置 $x$ で可能な速さは $\sqrt{2ax}$ 以下である。したがって時刻 $t$ に位置が $x$ 以下という制約は、到着時刻に $t+\sqrt{2D/a}-\sqrt{2x/a}$ の下界を与える。各区間の先行車位置は線形なので、その区間内では両端を確認すればよい。この下界の最大に達するまで出発を遅らせ、その後一定加速度で走ればすべての制約を守る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoPassingDownhillArrival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=NoPassingDownhillArrival;
    std::vector<A::Observation> lead{{0,0},{10,100}};
    A p(100,lead);
    assert(std::abs(p.earliest(8)-10)<1e-12L);
}
~~~
{% endraw %}
