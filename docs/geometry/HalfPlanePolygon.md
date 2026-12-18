---
title: 整数半平面と箱の共通部分の頂点列
documentation_of: ../../daily/geometry/HalfPlanePolygon.hpp
---

整数係数の閉半平面と軸平行な箱に対して、共通部分が正の面積を持つとき、その多角形の頂点列を厳密に求める。

## API

- `half_plane_polygon(HalfPlaneBox{xl,xr,yl,yr}, bounds)`：反時計回りの頂点列。元が空、点、線分のどれでも、正の面積がなければ空を返す。
- `HalfPlaneBound{a,b,c}` は $ax+by\leq c$。法線 $(a,b)$ は非零。箱の幅・高さは正。
- `HalfPlaneVertex{x,y,denominator}` の実座標は分子を共通の正の分母で割った値。整数の3成分は共通因子で約分する。

箱の境界・全係数の絶対値は $10^6$ 以下。演算は符号付き64ビット整数で行う。
方向順に並べた半平面から有効な辺を両端キューで選ぶ。制約数 $N$ に対し時間 $O(N\log(N+1))$、領域 $O(N+1)$。

## 適用例

「直線による切断を多数指定し、残った凸領域の有理数頂点を復元する」。
