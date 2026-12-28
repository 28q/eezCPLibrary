---
title: 全線分を向き付きで描くペンの最短作業時間
documentation_of: ../../daily/algorithm/OrientedSegmentPlotterTour.hpp
---

## 問題

平面に線分群とペンの始点がある。各線分はどちらの端からでもよいが最後まで一度に描く。空走と描画の速度が異なるときの最短時間を求める。

## API

`minimum(start,segments,travel,draw)`。整数座標、正の有限速度。重複・長さ 0 の線分も個別の印刷物として扱う。線分数は 16 以下。

## 計算量

時間 $O(2^N N^2)$、空間 $O(2^N N)$。

## なぜ正しいか

描画時間の合計は線分の順・向きに依らない。描いた集合と最後に到着した線分端を状態とし、次の線分のどちらの端まで空走するかで遷移する。空走距離の最小値を速度で割って固定の描画時間を足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrientedSegmentPlotterTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=OrientedSegmentPlotterTour;
    assert(A::minimum({0,0},{{{1,0},{3,0}}},1,2)==2);
}
~~~
{% endraw %}
