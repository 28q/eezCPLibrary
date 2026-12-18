---
title: 3次元の外積・体積と平面の交差
documentation_of: ../../daily/geometry/Geometry3D.hpp
---

3次元の点・ベクトル・直線・平面に対して、向きと体積、または平面との交差を求める。

## API

名前空間は `eez::daily::geo3d`、`Vec{x,y,z}` は `long double`。

- `dot`, `cross`, `norm`：内積、外積、長さ。 `volume_six(a,b,c,d)`：四面体の符号付き体積の6倍。
- `intersect_line_plane(Line{point,direction}, Plane{point,normal}, distance_eps, angular_eps)`：直線と平面の交差。点1つなら、その座標と方向ベクトルに対するパラメータを返す。
- `intersect_segment_plane(a,b,plane,distance_eps)`：閉線分の平面との交差。点1つなら $a+t(b-a)$ の座標と $t$。
- `intersect_planes(a,b,distance_eps,angular_eps)`：2平面の交線。結果の方向は単位ベクトル。
- 結果の `kind` は `none`（交差なし）、`unique`（1点または1本の直線）、`contained`（直線・線分が平面内、あるいは平面同士が一致）。

すべて $O(1)$。入力ベクトルは有限で、法線・直線方向は非零。通常の `long double` 演算範囲内で使う。許容値は距離と、単位方向同士の内積または外積の絶対値に適用する。ほぼ平行な場合の分類は許容値に依存する。
