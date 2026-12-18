---
title: 折れ線の許容距離つき近似
documentation_of: ../../daily/geometry/PolylineSimplification.hpp
---

折れ線と許容距離に対して、一部の頂点を残して近似した折れ線を求める。

## API

- `eez::daily::planar::simplify_polyline(points,tolerance)`：`std::span<const Point>` を受け取り、昇順の0始まり頂点番号 `indices` と距離の上限推定 `deviation_bound` を返す。空列では空の番号列・距離0。1頂点ならその点を、2頂点以上なら両端を残す。
- 各短縮区間の元頂点から対応する閉線分までの最大距離を、全区間について最大化したものが `deviation_bound` で、計算上の値は許容距離以下。距離の凸性により元の辺の途中にも、丸めを無視すれば同じ上界が成り立つ。逆方向の距離、頂点数の最小性、自己交差の保存は保証しない。

座標は有限で、射影・距離計算の中間値も `long double` で表せること（頂点は検査しない）。許容距離が有限非負でなければ `std::invalid_argument`。長さ0の線分も可。
Ramer–Douglas–Peucker 法で、最も遠い頂点を基準に反復的に分割する。最悪時間 $O(N^2)$、領域 $O(N)$。

## 適用例

「移動軌跡の点を間引き、元の軌跡から近似折れ線へのずれを指定距離以下に抑える」。
