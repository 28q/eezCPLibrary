---
title: 塗りつぶした多角形が作る連結なインク領域を分類する
documentation_of: ../../daily/algorithm/FilledPolygonInkGroups.hpp
---

閉じた単純多角形を全て塗りつぶす。頂点接触・辺共有・包含も接続とみなし、各図形が属する黒い連結領域の番号を求める。

## API

`filled_polygon_ink_groups(polygons)`。整数座標±100万。各単純多角形は順に並ぶ非退化頂点3個以上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FilledPolygonInkGroups.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using P=InkPolygonPoint;std::vector<P>a{{0,0},{3,0},{0,3}},b{{1,0},{2,0},{1,1}};assert(filled_polygon_ink_groups({a,b}).count==1);
}
~~~
{% endraw %}

## 正当性

二つの閉単純多角形が交われば、辺同士が接触するか一方が他方を包含する。辺交差と半開の水平射線の交差奇偶で判定し、交わる組を併合する。

## 計算量・制約

全頂点数 $V$ について時間 $O(V^2\alpha(V))$、補助空間 $O(V)$。
