---
title: x単調な凹多角形の点包含を二分探索
documentation_of: ../../daily/geometry/MonotonePolygonIndex.hpp
---

x座標に関して単調な単純多角形と問い合わせ点に対して、その点が内部・境界・外部のどこにあるかを求める。

## API

- `MonotonePolygonIndex(points)`：周回順の多角形を下側と上側の2本の鎖に分けて前処理する。向きは任意。
- `locate(p)`：`PolygonLocation::inside, boundary, outside` を返す。鉛直辺上の点も境界と判定する。

座標は `IntPoint` の $[-10^9,10^9]$。靴紐和の途中値は符号付き64ビットに収まること。
穴・自己交差・閉じるための始点の繰り返しを含まない。各鉛直直線と多角形の共通部分が空または一つの閉区間であることを前提とする。
構築時間・領域は $O(N)$、照会時間は $O(\log N)$。

## 適用例

「稜線と谷線で囲まれた、横方向に単調な領域に点が入るかを多数判定する」。
