---
title: K個以上の直方体で覆われた空間の体積を全Kで求める
documentation_of: ../../daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
---

整数座標の直方体を重なりも含めて置く。各正の K について、K 個以上の直方体で覆われた部分の体積を求める。

## API

`cuboid_multiplicity_volume_profile(boxes)`。既存の `eez::daily::AxisAlignedBox3` を使う。圧縮面数の積は400万以下。unionだけなら既存の `box_union_volume`。uint64で表せない体積は overflow_error。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CuboidMultiplicityVolumeProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using B=eez::daily::AxisAlignedBox3; auto v=cuboid_multiplicity_volume_profile(std::vector<B>{{0,2,0,1,0,1},{1,3,0,1,0,1}}); assert(v[1]==3 && v[2]==1);
}
~~~
{% endraw %}

## 正当性

端点で三軸を座標圧縮すると各小直方体内の被覆数は一定。各入力の八隅に符号付き差分を置き、三軸に累積して被覆数を復元する。各小直方体の正しい体積をその個数のバケットに加え、接尾和を取る。

## 計算量・制約

入力数 $N$、各軸の異なる端点数の積を $V$ として時間 $O(N\log N+V)$、空間 $O(N+V)$。
