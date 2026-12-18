---
title: 直線・線分への射影と距離
documentation_of: ../../daily/geometry/PlanarProjection.hpp
---

点と直線、または点と閉線分に対して、最近点・距離・鏡映点を求める。

## API

名前空間は `eez::daily::planar`。 `Point` は `std::complex<long double>` の別名。

- `project_line(p,a,b)`, `distance_line(p,a,b)`：点 $p$ と $a,b$ を通る無限直線の最近点・距離。
- `reflect_line(p,a,b)`：同じ直線に関する $p$ の鏡映点。
- `project_segment(p,a,b)`, `distance_segment(p,a,b)`：閉線分 $[a,b]$ を対象とした最近点・距離。$a=b$ は点として扱う。
- `dot(a,b)`, `cross(a,b)`, `unit_vector(a)`：内積・外積・単位方向。

各操作 $O(1)$。直線や単位方向に長さ $0$ のベクトルを渡すと `std::invalid_argument`。
有限で、通常の `long double` 演算範囲内の点を対象とする。
