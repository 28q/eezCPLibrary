---
title: 整数点・線分の位置関係
documentation_of: ../../daily/geometry/IntegerGeometry.hpp
---

整数座標の点や2本の閉線分に対して、向き・点の所属・交差の種類を求める。

## API

- `IntPoint{x,y}`：符号付き64ビット整数の点。辞書順（$x,y$）で比較できる。
- `cross(a,b,c)`：$(b-a)\times(c-a)$。 `orientation(a,b,c)` は左折 $1$、右折 $-1$、一直線 $0$。
- `on_segment(a,b,p)`：閉線分 $[a,b]$ に $p$ が含まれるか。
- `segment_relation(a,b,c,d)`：`disjoint`（交点なし）、`touch`（端点を含む1点）、`proper_cross`（双方の内部で交差）、`overlap`（正長の共通区間）。点に退化する線分も扱う。
- `squared_distance(a,b)`：2点間の平方距離。

すべて $O(1)$ 時間・空間。各座標は $[-10^9,10^9]$（範囲の自動検査なし）。
