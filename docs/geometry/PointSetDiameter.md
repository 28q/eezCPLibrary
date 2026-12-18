---
title: 点集合の直径・最遠点対
documentation_of: ../../daily/geometry/PointSetDiameter.hpp
---

整数座標の点集合に対して、ユークリッド距離が最大となる入力番号の組を求める。

## API

- `point_set_diameter(points)`：入力番号の対 `first, second` と平方距離 `distance_squared` を返す。
- 同距離なら、昇順に並べた番号対が辞書順最小のものを選ぶ。入力が空なら `std::nullopt`、1点なら番号対 $(0,0)$ と距離 $0$。

各座標は $[-10^9,10^9]$。点数 $N$ に対し $O(N\log N)$ 時間・$O(N)$ 空間。凸包上の処理は頂点数に線形。
