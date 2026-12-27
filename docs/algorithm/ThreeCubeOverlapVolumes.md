---
title: 重なりの多重度別体積から同じ大きさの三立方体を置く
documentation_of: ../../daily/algorithm/ThreeCubeOverlapVolumes.hpp
---

一辺 L の三つの軸平行な立方体を整数座標に置く。ちょうど1個・2個・3個に含まれる体積が指定値になる配置を求める。

## API

`three_cube_overlap_volumes(l,v1,v2,v3)`。$1\le L\le7$。返す各軸座標は0から2L。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeCubeOverlapVolumes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=three_cube_overlap_volumes(2,0,0,8); assert(p && (*p)[0]==(*p)[2]);
}
~~~
{% endraw %}

## 正当性

各軸で三つの始点を並べ、連続するすき間を L に切り詰めても、二本・三本の長さ L 区間の交差長は変わらない。順列と二つのすき間を全列挙し、交差長が同一の軸配置は一つにまとめる。三軸の組で三重体積と二者交差体積和を計算すれば三つの指定値を照合できる。

## 計算量・制約

異なる一次元交差パターン数 $P=O(L^2)$ として時間 $O(L^2\log P+P^3)$、空間 $O(P)$。
