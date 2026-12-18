---
title: 対応点の平面剛体変換を最小二乗で推定
documentation_of: ../../daily/geometry/PlanarRigidAlignment.hpp
---

平面上の対応点の組と重みに対して、移動後の点と対応先の平方距離の重み付き総和を最小にする回転と平行移動を求める。

## API

名前空間は `eez::daily::planar`。

- `planar_rigid_alignment(pairs,allow_reflection=false)`：`PlanarAlignmentPair{source,target,weight}` の列から `PlanarRigidTransform` を返す。重みの既定値は1。列は `std::span<const PlanarAlignmentPair>`。対応関係は入力で固定し、点の割当・拡大縮小は行わない。
- `apply(p)` は、任意の点に対して、`reflected` が真ならまず $x$ 軸で鏡映し、次に `unit_rotation` を複素数として掛け、最後に `translation` を足す。
- `weighted_squared_error` は重み付き二乗誤差の総和で、平均や平方根ではない。実装中の比較で鏡映による改善がない場合は鏡映なし。回転を決める共分散が0なら回転を恒等にする。空・全重み0なら変換全体が恒等で誤差0。

有限な各座標成分の絶対値・非負重みは $10^{12}$ 以下。違反は `std::invalid_argument`。重み0の点も入力値を検査する。共分散を複素数に集約して回転を決める。時間 $O(N)$、追加領域 $O(1)$。
`long double` で計算するため、極端に小さい残差の相対精度や同値判定は丸めに依存する。

## 適用例

「対応するランドマークを持つ2枚の平面地図の回転角・位置ずれを、拡大縮小せずに合わせる」。
