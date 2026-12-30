---
title: 一つの点追加による最近傍マンハッタン距離最大値の最小化
documentation_of: ../../daily/algorithm/SingleDepotCoverRadius.hpp
---

配送所を示す二値盤に対し、空きマス一つまでを配送所に変えた後の、全マスから最寄り配送所までのマンハッタン距離の最大値を最小化する。

## API

`single_depot_cover_radius(bits)`。既存の配送所が0個でも使える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleDepotCoverRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=single_depot_cover_radius({"10000"}); assert(a.radius==1 && a.added.has_value());
}
~~~
{% endraw %}

## 正当性

多点BFSで既存所が半径内にない点を求める。新設点がその全てを覆う条件は、各点との二つの斜交座標 r+c, r−c の差が半径以下であること。極値だけで各候補を判定し、実現可能な最小半径を二分探索する。

## 計算量・制約

時間 $O(HW\log(H+W))$、空間 $O(HW)$。
