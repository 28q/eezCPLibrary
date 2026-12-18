---
title: 多角形の単純性判定と交差辺
documentation_of: ../../daily/geometry/PolygonSimplicity.hpp
---

多角形として並べた整数座標の点列に対して、自己交差・接触・辺の重なりがないかを判定する。

## API

- `polygon_simplicity(points)`：`kind` は `simple`、`too_few_vertices`、`zero_edge`、`edge_conflict` のいずれか。
- `zero_edge` では `first` が長さ0の辺、`edge_conflict` では `first,second` が衝突する辺。辺番号は始点の入力添字。
- 隣り合う2辺は共通端点だけで接してよい。隣接しない辺の端点接触も違反とする。連続する共線頂点は辺が重ならなければよい。

座標は $[-10^9,10^9]$。末尾に始点を繰り返さない。全辺対の位置関係を調べ、時間 $O(N^2)$、追加領域 $O(1)$。
