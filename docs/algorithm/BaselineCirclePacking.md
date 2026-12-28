---
title: 全円を底辺に接して箱に納める最小幅と配置を求める
documentation_of: ../../daily/algorithm/BaselineCirclePacking.hpp
---

正の半径の円を、同じ水平底辺に接し内部が交わらないように置く。中心の並び順も自由なとき必要な最小箱幅と中心x座標を求める。

## API

`baseline_circle_packing(radii)`。最大9円。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BaselineCirclePacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=baseline_circle_packing({1,1});assert(std::abs(z.width-4)<1e-10L);
}
~~~
{% endraw %}

## 正当性

半径a,bの円の水平距離は少なくとも $2\sqrt{ab}$。左から右の順を固定すれば各円の最早位置は左壁と全先行円の下界の最大。全順序を調べると最適。

## 計算量・制約

時間 $O(N!N^2)$、空間 $O(N)$。
