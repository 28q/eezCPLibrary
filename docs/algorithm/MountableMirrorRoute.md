---
title: 限定セルでのみ 90 度方向転換できる最少転換数の格子経路
documentation_of: ../../daily/algorithm/MountableMirrorRoute.hpp
---

壁のある直交格子で光線を水平または垂直に発射する。指定されたセルのみで光を直角に曲げられるとき、始点から終点へ届くための最少の鏡と設置位置を求める。

## API

`mountable_mirror_route(g,start,goal)`。#は壁、.は透過のみ、!は鏡を設置可能。光の初期方向・終点での入射方向は自由。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MountableMirrorRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=mountable_mirror_route({".!",".."}, {0,0},{1,1});
    assert((a&&*a==std::vector<Cell>{{0,1}}));
}
~~~
{% endraw %}

## 正当性

壁で区切った水平帯と垂直帯をそれぞれ頂点にし、!セルで交わる二帯の間に辺を張る。同じ帯上の次の反射位置までは鏡不要であり、辺1本が鏡1個に対応する。始点の二帯から終点の二帯までの最短辺列は帯を重複しないため、各反射位置を順に使用できる。

## 計算量・制約

時間・領域 $O(HW)$。
