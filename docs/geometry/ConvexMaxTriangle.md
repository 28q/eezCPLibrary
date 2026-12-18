---
title: 凸多角形の頂点から最大面積の三角形
documentation_of: ../../daily/geometry/ConvexMaxTriangle.hpp
---

凸多角形の頂点列に対して、そのうち3頂点を結んだ三角形の最大面積と頂点の添字を求める。

## API

- `convex_max_triangle(points)`：`indices` は昇順の元の添字、`area_twice` は面積の2倍。最大面積が複数ならその一つ。3頂点未満では `nullopt`。

入力は厳密凸で反時計回りの周回順。座標は $[-10^9,10^9]$。途中の共線点は凸包構築時に除く。
1頂点を固定し、次の頂点を進めながら外積最大の頂点を単調に更新する。時間 $O(N^2)$、追加領域 $O(1)$。
