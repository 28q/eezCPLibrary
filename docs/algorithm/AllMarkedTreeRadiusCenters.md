---
title: すべての指定地点に制限距離内で到達できる木の出発地を選ぶ
documentation_of: ../../daily/algorithm/AllMarkedTreeRadiusCenters.hpp
---

## 問題

木の上の複数の必須地点と距離上限に対し、どの必須地点へもその距離以内で到達できる頂点を列挙する。

## API

`all_marked_tree_radius_centers(parent, marked, radius)`。無重み木。指定の重複可、$radius\ge0$。指定点なしなら全頂点が条件を満たす。

## 計算量

$N$ 頂点・$K$ 個の指定に対して時間 $O(N+K)$、空間 $O(N)$（入力を除く）。

## なぜ正しいか

指定点集合の直径の両端を $a,b$ とする。木の距離では、任意頂点 $v$ から最も遠い指定点までの距離は $\max(d(v,a),d(v,b))$。直径路への各点の付着位置を考えると、その路からの枝はどちらの直径端をも追い越せない。任意指定点から最遠の指定点、そこからさらに最遠の指定点を求めれば直径端になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AllMarkedTreeRadiusCenters.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((all_marked_tree_radius_centers({-1,0,1,1},{0,2},1)==std::vector<int>{1}));
}
~~~
{% endraw %}
