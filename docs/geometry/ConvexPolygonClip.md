---
title: 凸多角形の半平面切断と共通領域
documentation_of: ../../daily/geometry/ConvexPolygonClip.hpp
---

凸多角形と有向直線、または2個の凸多角形に対して、残る頂点列を求める。

## API

名前空間は `eez::daily::planar`。頂点型は `PlanarProjection.hpp` の `Point`。

- `clip_left(poly,a,b,expand=0)`：有向直線 $a\to b$ の左側と境界を残す。 `expand` は境界を外側へずらす距離（有限非負）。
- `intersect_convex_polygons(poly,clipper)`：両方の閉領域の共通部分。 `clipper` は面積が正の反時計回り頂点列で、長さ $0$ の辺がないもの。 `poly` は輪郭順。
- 空・点・線分に退化した結果も頂点列で返す。丸め誤差を含み、ほぼ接する場合に厳密な退化判定を保証しない。

切断は $O(N)$。$N$ 頂点と $M$ 頂点の共通領域は、順次切断により最悪 $O(M(N+M))$ 時間・$O(N+M)$ 空間。
