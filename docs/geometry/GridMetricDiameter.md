---
title: マンハッタン・チェビシェフ距離の直径
documentation_of: ../../daily/geometry/GridMetricDiameter.hpp
---

整数座標の点集合に対して、マンハッタン距離またはチェビシェフ距離を最大にする入力番号の組を求める。

## API

- `grid_metric_diameter(points,metric)`：`GridMetric::manhattan`（既定）か `GridMetric::chebyshev` を指定する。
- 結果は昇順の入力番号 `first,second` と距離 `distance`。同距離なら番号対が辞書順最小のものを返す。
- 空なら `std::nullopt`、1点なら番号対 $(0,0)$ と距離 $0$。2点以上では異なる入力番号を返す。

各座標は $[-10^9,10^9]$。点数 $N$ に対し $O(N)$ 時間・$O(1)$ 追加空間。整数で厳密に計算する。
