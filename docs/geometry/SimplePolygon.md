---
title: 単純多角形の面積と内外判定
documentation_of: ../../daily/geometry/SimplePolygon.hpp
---

単純多角形の頂点列に対して、符号付き面積と整数点の内外を求める。

## API

- `signed_area_twice(points)`：符号付き面積を2倍した整数。反時計回りが正。靴紐公式の途中の総和が符号付き64ビット範囲外なら `std::overflow_error`。
- `polygon_location(points,q)`：`outside`（外部）、`boundary`（境界）、`inside`（内部）。凸でない多角形も扱う。

各座標は $[-10^9,10^9]$。頂点は輪郭順。各操作は頂点数 $N$ に対し $O(N)$ 時間・$O(1)$ 追加空間。
