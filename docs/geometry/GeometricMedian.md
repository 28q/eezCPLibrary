---
title: 平面上の重み付き幾何中央値
documentation_of: ../../daily/geometry/GeometricMedian.hpp
---

非負重みつきの点集合に対して、各点までのユークリッド距離の重み付き総和が最小となる位置を近似する。

## API

- `eez::daily::planar::geometric_median(sites, abs_gap, max_iterations)`：`{point, objective, gap_upper_estimate, iterations, converged}`。
- `WeightedPlanarPoint{point,weight}` の座標絶対値・重みは $10^{12}$ 以下。重み0は無視し、全点の重みが0なら原点を返す。
- `gap_upper_estimate` は入力の外接箱上の劣勾配不等式による目的値誤差の上限（丸め誤差を含む推定）。`converged` はこの値が非負の許容誤差 `abs_gap` 以下になったことを表す。反復上限や丸めにより、未収束のまま現在の候補を返すことがある。

現在点と一致する入力点の重みをまとめて扱う修正 Weiszfeld 法を使う。
点数 $N$、実際の反復回数 $T$ に対して時間 $O(N(T+1))$、追加領域 $O(1)$。

## 適用例

「顧客ごとの需要を重みとして、直線距離の総費用が最小になる施設の位置を求める」。
