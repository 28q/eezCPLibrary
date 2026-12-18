---
title: 凸多角形を覆う最小面積長方形
documentation_of: ../../daily/geometry/MinimumAreaEnclosingRectangle.hpp
---

凸多角形に対して、軸に平行とは限らない、全頂点を覆う最小面積の長方形を求める。

## API

- `minimum_area_enclosing_rectangle(points)`：`area` は面積、`corners` は反時計回りの4頂点、`edge` は底辺と平行な元の凸包辺の添字。
- 空なら `nullopt`。点・線分なら面積0で、隅を必要に応じ繰り返す。

頂点は厳密凸な反時計回りの順で、座標は $[-10^9,10^9]$。未整列の点群は先に凸包へ変換する。
支持点の比較は整数。面積比較と頂点復元は `long double` なので、ほぼ同じ面積の候補の順序は丸め誤差に依存する。
凸包辺を底辺に選び、支持点を回転キャリパーで進めるため、時間 $O(N)$、追加領域 $O(1)$。
