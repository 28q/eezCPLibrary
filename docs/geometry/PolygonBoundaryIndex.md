---
title: 多角形の周長・弧長座標・境界最近点
documentation_of: ../../daily/geometry/PolygonBoundaryIndex.hpp
---

多角形と頂点0から境界に沿った移動距離、または問い合わせ点に対して、境界上の座標、または最も近い境界点を求める。

## API

名前空間は `eez::daily::planar`、頂点型は `Point`。

- `PolygonBoundaryIndex(points)`：入力の周回順で弧長を前計算する。明示的に終点へ始点を追加しない。2点なら往復する線分。
- `perimeter()`：周長。空の入力なら0。
- `at(offset)`：有限な符号付き弧長に対応する座標。負や周長を超える値は、周長で巡回する。空の入力に対する照会は例外。
- `closest(query)`：境界最近点の `point, edge, offset, distance`。数値的に同距離なら最初の辺。入力が空なら `nullopt`。内部点にも境界までの距離を返す。

頂点数 $N$ に対し、構築時間・領域は $O(N)$、弧長から座標への変換は $O(\log N)$、最近点照会は $O(N)$。
辺の長さは正で、周長の累積和が各辺で厳密に増える精度の範囲で使う。
