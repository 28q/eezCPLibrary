---
title: 凸多角形を覆う最小面積長方形
documentation_of: ../../daily/geometry/MinimumAreaEnclosingRectangle.hpp
---

凸多角形に対して、軸に平行とは限らない、全頂点を覆う最小面積の長方形を求める。

## API

- `minimum_area_enclosing_rectangle(points)`：`area` は面積、`corners` は反時計回りの4頂点、`edge` は底辺と平行な元の凸包辺の0始まりの添字（辺は `points[edge]` から次の頂点へ）。
  `corners` は各座標を実部・虚部に持つ `planar::Point` の配列。
- 空なら `nullopt`。頂点数1・2なら面積0、隅は `[a,b,b,a]`（頂点1つなら同じ点4個）、`edge=0`。

頂点は厳密凸な反時計回りの順で、座標は $[-10^9,10^9]$。凸性・順序・座標範囲は呼び出し側の前提で、検査しない。未整列の点群は先に厳密凸包へ変換し、直線上の重複・中間点を除く。
支持点の比較は整数。面積比較と頂点復元は `long double` なので、ほぼ同じ面積の候補の順序は丸め誤差に依存する。
凸包辺を底辺に選び、支持点を回転キャリパーで進めるため、時間 $O(N)$、追加領域 $O(1)$。
