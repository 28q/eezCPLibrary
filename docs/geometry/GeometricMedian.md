---
title: 平面上の重み付き幾何中央値
documentation_of: ../../daily/geometry/GeometricMedian.hpp
---

非負重みつきの点集合に対して、各点までのユークリッド距離の重み付き総和が最小となる位置を近似する。

## API

- `eez::daily::planar::geometric_median(sites, abs_gap, max_iterations)`：点 `point`、その点での目的値 `objective`、推定ギャップ `gap_upper_estimate`、更新回数 `iterations`、収束フラグ `converged`。絶対許容値の既定は $10^{-9}$、更新上限は512。
- `WeightedPlanarPoint{point,weight}` の各座標成分は有限で絶対値 $10^{12}$ 以下、重みは $[0,10^{12}]$。有限非負でない許容値や不正な点・重みは `std::invalid_argument`。妥当性検査の後で重み0を無視する。空または全点の重みが0なら、原点・費用0・更新0で収束済み。
- `gap_upper_estimate` は入力の外接箱上の劣勾配不等式による現在の目的値と最適値の差の推定上限。座標距離の誤差ではなく、丸め誤差の保証もない。`converged` はこの値が非負の許容誤差 `abs_gap` 以下になったことを表す。反復上限や丸めにより、未収束のまま現在の候補を返すことがある。`max_iterations=0` なら初期候補のみ評価する。

現在点と一致する入力点の重みをまとめて扱う修正 Weiszfeld 法を使う。
点数 $N$、実際の反復回数 $T$ に対して時間 $O(NT)$、追加領域 $O(1)$。反復しない場合でも入力の検査は $O(N)$。

## 適用例

「顧客ごとの需要を重みとして、直線距離の総費用が最小になる施設の位置を求める」。
