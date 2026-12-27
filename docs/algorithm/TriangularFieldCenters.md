---
title: 三角形タイルの行優先通番から重心と重心間距離を求める
documentation_of: ../../daily/algorithm/TriangularFieldCenters.hpp
---

単位正三角形を上から1,3,5,…枚ずつ左右対称に並べ、各段を左から番号付けする。二つの番号に対応するタイル重心の座標と直線距離を求める。

## API

`triangular_field_center(id),triangular_field_distance(i,j)`。0始まり。原点は最上段の上頂点、y下向き。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TriangularFieldCenters.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(std::abs(triangular_field_distance(9,10)-1/std::sqrt(3.0L))<1e-10L);
}
~~~
{% endraw %}

## 正当性

第r段までのタイル数が平方数なので、番号はr²から(r+1)²−1。横は半辺刻み、重心の高さは偶数列で三角形高さの2/3、奇数列で1/3だけ段の上端から下にある。

## 計算量・制約

32bit非負整数IDに対し整数二分探索で時間 $O(\log(\mathrm{ID}+2))$、空間 $O(1)$。
