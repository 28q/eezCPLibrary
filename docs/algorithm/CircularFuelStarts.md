---
title: 有限タンクで一周する最小出発燃料を全駅で求める
documentation_of: ../../daily/algorithm/CircularFuelStarts.hpp
---

## 問題

円形の道の各駅に補給量と次駅までの消費量が与えられる。タンク容量を越えた補給は捨て、各出発駅から一周するための最小初期燃料を求める。

## API

`circular_fuel_starts(refill,cost,cap)` は駅ごとの最小初期燃料または不可能を返す。

各値は uint32_t。各駅では補給してから走る。答えが0なら空タンクで出発できる。補給後でも走れない区間があればその出発駅の答えは nullopt。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

区間を「初期燃料の下限、増減量、終了時の上限」で表す。定義域内の終了燃料は min(上限, 初期値+増減)。前半の出力を後半の必要量以上にする下限を逆算すると同じ表現で連結できる。各駅の接尾辞と接頭辞を連結すれば、全出発点を線形で判定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularFuelStarts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> gas{3,0}, travel{1,2};
    auto s=circular_fuel_starts(gas,travel,3);assert(s[0]==0 && s[1]==2);
}
~~~
{% endraw %}
