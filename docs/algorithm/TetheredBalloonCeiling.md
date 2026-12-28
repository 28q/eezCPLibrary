---
title: 地面の複数の綱でつながれた気球の最大高度と水平位置を求める
documentation_of: ../../daily/algorithm/TetheredBalloonCeiling.hpp
---

平面上の固定点と綱の長さに対し、どの固定点からの三次元距離も綱の長さ以下となる気球の最大高度とその水平位置を求める。

## API

`tethered_balloon_ceiling(anchors)`。各要素はx,y,綱長。座標は整数±100万、綱長0..100万。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TetheredBalloonCeiling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=tethered_balloon_ceiling({{0,0,5},{6,0,5}});assert(z&&std::abs(z->height-4)<1e-9L);
}
~~~
{% endraw %}

## 正当性

水平位置pでの許容高度の二乗は、各固定点cと長さLに対する L²−‖p−c‖² の最小値。最大点は最小値を与える固定点の凸包に含まれる（外なら全てへの距離を同時に縮められる）。平面では高々3個で足りる。1個なら固定点自身、2個なら結線と等値直線の交点、非共線3個なら二本の等値直線の交点を調べればよい。

## 計算量・制約

綱 $N$ 本について時間 $O(N^4)$、入力外の空間 $O(1)$。浮動小数近似。
