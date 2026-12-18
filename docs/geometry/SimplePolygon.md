---
title: 単純多角形の面積と内外判定
documentation_of: ../../daily/geometry/SimplePolygon.hpp
---

単純多角形の輪郭に対して、向きを含む面積の2倍と、指定した整数点が内部・境界・外部のどこにあるかを求める。

## API

- `eez::daily::signed_area_twice(points)`：向き付き面積を2倍した `int64_t`。反時計回りなら正、時計回りなら負。靴紐公式の途中の和が範囲外に出ると、最終値が収まる場合でも `overflow_error`。
- `eez::daily::polygon_location(points,q)`：`PolygonLocation` の `outside`、`boundary`、`inside`。頂点上・辺上は `boundary`。時計回り・反時計回りのどちらでもよく、非凸な単純多角形も扱う。

頂点と照会点は `IntPoint`。各座標は $[-10^9,10^9]$。最後の頂点から先頭までを自動で結ぶため、終端に始点を書かない。単純性や座標範囲は検査しない。

頂点数が0、1、2の場合、面積は0。0点なら全て外部、1点ならその点のみ境界、2点ならその閉線分のみ境界で、内部はない。
各操作は頂点数 $N>0$ で $O(N)$ 時間・$O(1)$ 追加領域。空列は定数時間。

## 使用例

~~~cpp
#include "daily/geometry/SimplePolygon.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint vertices[]{ {0, 0}, {0, 2}, {2, 2}, {2, 0}};
    assert(signed_area_twice(vertices) == -8);
    assert(polygon_location(vertices, {1, 1}) == PolygonLocation::inside);
    assert(polygon_location(vertices, {0, 1}) == PolygonLocation::boundary);
}
~~~
