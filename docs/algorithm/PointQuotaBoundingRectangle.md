---
title: K点以上を含む軸平行長方形の最小面積と位置を求める
documentation_of: ../../daily/algorithm/PointQuotaBoundingRectangle.hpp
---

格子上の点列とKに対し、境界を含めK個以上の点が入る軸平行長方形の面積を最小化する。重複点は別々に数え、一直線上なら面積0を許す。

## API

`point_quota_bounding_rectangle(points,k)`。座標は signed 32bit、kは正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PointQuotaBoundingRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=point_quota_bounding_rectangle({{1,1},{1,3},{3,1}},2); assert(p && p->area==0);
}
~~~
{% endraw %}

## 正当性

最適解の左右を内側へ縮めて両端を入力点のx座標に合わせられる。その縦帯内のy座標を順に並べれば、K個の連続区間から最短の幅を選ぶだけで最適な上下端が決まる。

## 計算量・制約

点数 $N$。時間 $O(N^3)$、空間 $O(N)$。
