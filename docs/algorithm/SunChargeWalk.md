---
title: 二種類の残量と条件付き片側回復による最大移動長
documentation_of: ../../daily/algorithm/SunChargeWalk.hpp
---

## 問題

晴天・曇天の道と使い捨て電池・満充電の蓄電池から、各地点で1単位を使って進む。晴天で使い捨て電池を使えば蓄電池が1回復する。

## API

`sun_charge_walk(sun,battery,maxcharge)` は最大進行距離と、各歩で使い捨て電池を使ったかの列を返す。

蓄電池の容量を超える充電は失われる。進行順は固定。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

晴天で蓄電池に空きがあるときに使い捨て電池を使えば、1歩分の消費を充電で補える。それ以外では蓄電池を先に使って次の充電余地と、より柔軟な使い捨て電池を残す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SunChargeWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=sun_charge_walk(std::vector<int>{0,1,0},1,1); assert(p.reached==3);
}
~~~
{% endraw %}
