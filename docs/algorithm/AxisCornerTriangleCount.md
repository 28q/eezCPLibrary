---
title: 印三つからできる軸に平行な直角三角形を数える
documentation_of: ../../daily/algorithm/AxisCornerTriangleCount.hpp
---

印のうち一つを直角の頂点、残り一つをその行上、もう一つを列上に選んでできる異なる直角三角形の数を求める。三点は隣接していなくてよい。

## API

`axis_corner_triangle_count(marks)`。1が印。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AxisCornerTriangleCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(axis_corner_triangle_count({"101","100","100"})==2);
}
~~~
{% endraw %}

## 正当性

各三角形の直角頂点は一意。その行の別の印とその列の別の印は独立に選べるので、両個数の積を直角頂点ごとに足す。

## 計算量・制約

時間 $O(HW)$、空間 $O(H+W)$。
