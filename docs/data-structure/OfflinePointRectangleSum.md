---
title: 静的な点集合の長方形和
documentation_of: ../../daily/data-structure/OfflinePointRectangleSum.hpp
---

平面上の重み付きの点と、長方形 $[x_l,x_r)\times[y_l,y_r)$ の列が与えられる。
各長方形に含まれる点の重みの総和を、長方形の入力順に求める。

## API

- `offline_point_rectangle_sum(points,queries)`：点 `WeightedPoint2D<Coord,Sum>{x,y,weight}` と長方形 `QueryRectangle<Coord>{xl,yl,xr,yr}` の各ベクトルを渡す。
- 点の座標が重複すれば、それぞれを別の点として加算。面積ゼロの長方形の和はゼロ。

座標は `<` で比較し、差は必要ありません。長方形の端は各軸で昇順です。`Sum{}` はゼロで、加減算および中間の累積値を表す必要があります。

## 計算量

点数 $N$、照会数 $Q$ に対し、時間 $O((N+Q)\log(N+Q+1))$、領域 $O(N+Q)$。
$x$ 軸の順に走査し、$y$ 座標を圧縮した Fenwick 木で集計します。
