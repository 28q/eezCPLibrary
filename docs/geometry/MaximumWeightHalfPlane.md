---
title: 重み付き点集合を覆う最大和半平面
documentation_of: ../../daily/geometry/MaximumWeightHalfPlane.hpp
---

## 問題

平面上の整数点と符号付き重みが与えられる。点を1個以上含む閉半平面のうち、含まれる点の重みの総和が最大となるものを求める。

## API

- `maximum_weight_half_plane(points,policy)`：`HalfPlaneWeightPoint{point,weight}` の列を渡す。同座標の点の重みはすべて数える。
- `sum` は最適値。 `pivot,direction` は基準点と境界の向き。`pivot` を通る直線を `direction` の向きに進むとき、左側の半平面を採用する。
- `after=false` は境界も含む。`after=true` はその向きを反時計回りに十分小さく回した場合を表す。元の入力上で同じ点集合を選ぶ正角が存在し、`contains(p)` はその集合への所属を整数演算で判定する。任意の新しい実点に対する回転角は定義しない。`contains(p)` を呼ぶ点にも同じ座標範囲が必要で、この関数は範囲を検査しない。
- 既定は点を1個以上含む条件付き。入力に点がない場合、または `HalfPlaneEmptyPolicy::allow_empty` で非空解の最適値が負の場合は `std::nullopt`。非空解の最適値が $0$ なら、空との同点で非空解を返す。
- 入力の座標の絶対値が $10^9$ を超えると `std::out_of_range`。正重みの総和、負重みの総和の一方でも符号付き64ビットを超えると `std::overflow_error`。

~~~cpp
#include "daily/geometry/MaximumWeightHalfPlane.hpp"
#include <cassert>
int main() {
    const eez::daily::HalfPlaneWeightPoint p[] = { { {0,0},5}, { {1,0},-9}, { {2,0},7} };
    const auto r=eez::daily::maximum_weight_half_plane(p);
    assert(r && r->sum==7 && r->contains({2,0}) && !r->contains({1,0}));
}
~~~

## 計算量

入力件数を $N$、異なる点の個数を $U$ とする。
時間 $O(N\log N+U^2\log(U+1))$、追加領域 $O(N)$。

点を含む最適半平面の境界は、選んだ点の集合を変えずに少なくとも1点を通るまで移動できる。各支点を通る境界を回転し、点が出入りする向きと、その直後の向きを評価する。
