---
title: 点集合の凸包
documentation_of: ../../daily/geometry/ConvexHull.hpp
---

整数座標の点集合に対して、凸包の頂点を反時計回り順で求める。

## API

- `convex_hull(points, keep_collinear=false)`：重複点を除外し、辞書順最小点から反時計回りに並べる。始点を末尾に追加しない。
- `keep_collinear=true` は辺上の入力点も含める。全点が一直線なら辞書順。既定では両端のみ。

点数 $N$ に対し $O(N\log N)$ 時間・$O(N)$ 空間。各座標は $[-10^9,10^9]$。
