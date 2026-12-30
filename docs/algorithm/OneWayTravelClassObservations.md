---
title: 根付き木の経路ごとの二種人数差と片方向種別変更の整合性
documentation_of: ../../daily/algorithm/OneWayTravelClassObservations.hpp
---

## 問題

根から各駅へ帰る人数と、各駅を通過する上級・普通の人数差が与えられる。移動中に上級から普通への変更だけを許すとき、すべての観測を同時に実現できるか判定する。

## API

`OneWayTravelClassObservations::reconcile(parent,home,signed_difference)` は `optional<vector<uint64_t>>` を返す。`home` は各駅に住む人数（`uint32_t`）、差は上級人数から普通人数を引いた `int64_t`。根発時の等級は自由。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

駅 $v$ の通過人数 $s$ はその部分木の住民数。差を $h$ とすると上級人数は $(s+h)/2$ に一意で、範囲・偶奇の条件が要る。等級は上がらないため、子を通る上級人数の総和は親の上級人数以下でなければならない。この条件なら、まず各子で必要な上級者をそこに割り当て、残りは終着するか進路上で降級させて実現できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneWayTravelClassObservations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};
    std::vector<std::uint32_t> home{0,1,1};
    std::vector<std::int64_t> dif{2,-1,-1};
    auto r=OneWayTravelClassObservations::reconcile(p,home,dif);
    assert(r && (*r)[0]==2 && (*r)[1]==0);
}
~~~
{% endraw %}
