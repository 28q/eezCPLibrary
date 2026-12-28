---
title: 方向別の料金演算がある街で全配達後の最大所持金を求める
documentation_of: ../../daily/algorithm/DirectionalTollDeliveries.hpp
---

各方向の移動によって所持金に正定数の加減乗除が適用される。格子で待機もでき、顧客を訪問したとき一回限りの配達収入を任意で得る。制限手数で全配達する最大の最終所持金を求める。

## API

`directional_toll_deliveries(h,w,s,minutes,tolls,orders)`。方向は北東南西。20手・顧客10・演算定数と報酬1..4まで。負数の除算は床。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DirectionalTollDeliveries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::array<DeliveryToll,4>f;f.fill({'+',1});assert(directional_toll_deliveries(1,2,{0,0},1,f,{{{0,1},2}})==3);
}
~~~
{% endraw %}

## 正当性

同じ時刻・位置・完了集合なら所持金の大きい状態が小さいものを常に支配する。全料金関数が単調非減少で同じ移動・受取を再現できるからである。移動後の顧客では受取と見送りを分ける。

## 計算量・制約

顧客 $P$、手数 $T$ として時間 $O(THW2^P)$、空間 $O(HW2^P)$。
