---
title: 折れ線の許容距離つき近似
documentation_of: ../../daily/geometry/PolylineSimplification.hpp
---

折れ線と許容距離に対して、一部の頂点を残して近似した折れ線を求める。

## API

- `eez::daily::planar::simplify_polyline(points,tolerance)`：昇順の元の添字 `indices` と距離の上限 `deviation_bound` を返す。空でなければ最初と最後の頂点を残す。
- 元の折れ線上の点から、その区間に対応する近似線分までの距離が、計算誤差を除いて `deviation_bound` 以下であり、これは許容距離以下。逆方向の距離、頂点数の最小性、自己交差の保存は保証しない。

頂点は有限な `Point`、許容距離は有限非負。長さ0の区間も可。
Ramer–Douglas–Peucker 法で、最も遠い頂点を基準に反復的に分割する。最悪時間 $O(N^2)$、領域 $O(N)$。

## 適用例

「移動軌跡の点を間引き、元の軌跡から近似折れ線へのずれを指定距離以下に抑える」。
