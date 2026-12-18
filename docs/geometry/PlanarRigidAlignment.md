---
title: 対応点の平面剛体変換を最小二乗で推定
documentation_of: ../../daily/geometry/PlanarRigidAlignment.hpp
---

平面上の対応点の組と重みに対して、移動後の点と対応先の平方距離の重み付き総和を最小にする回転と平行移動を求める。

## API

名前空間は `eez::daily::planar`。

- `planar_rigid_alignment(pairs,allow_reflection=false)`：`PlanarAlignmentPair{source,target,weight}` の列から `PlanarRigidTransform` を返す。重みの既定値は1。
- `apply(p)` は、任意の点に対して、必要ならx軸で鏡映し、`unit_rotation` 倍して `translation` を足す。
- `weighted_squared_error` は目的値。鏡映を許可した場合でも誤差が同じなら鏡映なし。重みがすべて0なら恒等変換。

有限な座標の絶対値・非負重みは $10^{12}$ 以下。共分散を複素数に集約して回転を決める。時間 $O(N)$、追加領域 $O(1)$。
`long double` で計算するため、極端に小さい残差の相対精度や同値判定は丸めに依存する。

## 適用例

「対応するランドマークを持つ2枚の平面地図の回転角・位置ずれを、拡大縮小せずに合わせる」。
