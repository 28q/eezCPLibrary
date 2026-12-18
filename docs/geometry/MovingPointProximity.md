---
title: 等速で移動する平面上の2点が近接する時刻
documentation_of: ../../daily/geometry/MovingPointProximity.hpp
---

等速直線運動する2点、しきい距離、時間範囲に対して、点間距離がしきい距離以下になる時刻の区間を求める。

## API

- `eez::daily::planar::moving_point_proximity(a,b,radius,lo,hi)`：閉区間 $[lo,hi]$ 内の最初と最後の近接時刻をペアで返す。交わらなければ `nullopt`。
- `MovingPlanarPoint{position,velocity}` の位置は時刻0。等速度で進む。相対速度0なら、条件が全時間で成立するか全時間で不成立かのどちらか。

値は `long double`、位置・速度成分・時刻・非負半径の絶対値は $10^{12}$ 以下。計算時間と領域は $O(1)$。
接線や非常に近い時刻の分類は、数値丸めの影響を受ける。

## 適用例

「2台の移動物体が一定距離以内になる時間帯の開始・終了を求める」。
