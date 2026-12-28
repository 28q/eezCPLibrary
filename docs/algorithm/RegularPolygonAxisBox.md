---
title: 正多角形の3頂点から最小の軸平行外枠を求める
documentation_of: ../../daily/algorithm/RegularPolygonAxisBox.hpp
---

同じ正N角形の3頂点を、頂点順や連続性を仮定せず与える。全頂点を含む最小軸平行長方形を求める。

## API

`regular_polygon_axis_box(n,a,b,c)`。異なる非共線3頂点が同じ正N角形に属することを仮定。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RegularPolygonAxisBox.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=regular_polygon_axis_box(4,{1,0},{0,1},{-1,0});assert(std::abs(z.area()-4)<1e-10L);
}
~~~
{% endraw %}

## 正当性

二本の垂直二等分線で外心が一意。第一頂点を外心の回りに等角回転して全頂点を列挙し、x,yの極値を取る。

## 計算量・制約

時間 $O(N)$、空間 $O(1)$。
