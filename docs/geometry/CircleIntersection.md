---
title: 円・直線および二円の交点
documentation_of: ../../daily/geometry/CircleIntersection.hpp
---

円と直線、または2つの円に対して、交点の個数と座標を求める。

## API

- `RealPoint{x,y}` と `Circle{center,radius}` は `long double`。
- `intersect_circle_line(c,a,b,eps)`：異なる2点 $a,b$ を通る無限直線と円の交点。線分ではない。
- `intersect_circles(a,b,eps)`：2円の交点。半径 $0$ は点として扱う。
- 結果は `count`（`none`、`one`、`two`、`coincident`）と `points`。1点なら先頭、2点なら両方が有効。同一の正半径円だけが `coincident`。

各操作は $O(1)$ 時間・空間。有限な座標と非負の有限半径に限る（座標・半径の絶対値は $10^{12}$ 以下を想定）。
接するかの判定は距離・半径に対する相対許容値 `eps`（既定 $64$ 機械イプシロン）を用いる。丸め誤差の範囲では厳密な分類を保証しない。
