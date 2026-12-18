---
title: 球面距離・短い大円弧の補間と交差
documentation_of: ../../daily/geometry/SphericalArcs.hpp
---

球上の2点、または2つの短い大円弧に対して、中心角、弧上の補間点、または弧の共通部分を求める。

## API

名前空間は `eez::daily::spherical`、入力点は `geo3d::Vec` の有限な非零ベクトル。結果の点は単位球上。

- `from_latitude_longitude(lat,lon)`：ラジアンの緯度・経度を単位球の点に変換。
- `angular_distance(a,b)`：ラジアン単位の非負中心角。球の半径を掛ければ球面距離。
- `interpolate_minor_arc(a,b,t,eps)`：短い方の円弧上での比率 $0\leq t\leq1$ に対応する点。
- `intersect_minor_arcs(a,b,c,d,eps)`：共通部分なしなら空、交点だけなら1点、同じ大円上の弧が重なれば端点2つ。

各操作は時間・領域 $O(1)$。始終点の中心角が $\pi$ に近すぎる場合、短い弧を一意に指定できないため例外。
`eps` でほぼ同点・同一大円・弧端の判定が変わる。既定値は `geo3d::axis_eps`、変更時は既定値以上かつ $0.01$ 未満。
