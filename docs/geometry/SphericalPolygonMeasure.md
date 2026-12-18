---
title: 球面多角形の符号付き面積と周長
documentation_of: ../../daily/geometry/SphericalPolygonMeasure.hpp
---

一つの開半球内に収まる単純球面多角形に対して、囲まれた領域の符号付き面積と周長を求める。

## API

- `eez::daily::spherical::spherical_polygon_measure(polygon,hemisphere)`：`signed_area_steradians, angular_perimeter`。
- 頂点は `geo3d::Vec` の有限非零ベクトルで、周回順。辺は隣り合う点を結ぶ短い大円弧。`hemisphere` は全頂点との内積が正となる向き。
- 単位球で測るので、半径 $R$ の球の面積・長さに直すにはそれぞれ $R^2,R$ を掛ける。

凹形にも対応し、向きを反転すると面積だけが負号に変わる。自己交差や穴は扱わない。
符号付き球面三角形へ分けて集計する。頂点数 $N$ に対して時間・領域 $O(N)$。値は丸め誤差を含む。

## 適用例

「地球上の緯度・経度で与えられた領域の面積と、大円航路に沿った境界の長さを求める」。
