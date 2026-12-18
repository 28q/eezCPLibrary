---
title: 扇形内の点数と距離の順位選択
documentation_of: ../../daily/geometry/PolarSectorIndex.hpp
---

## 問題

中心と固定した整数座標の点集合に対して、方向の範囲と距離の範囲に入る点の個数を求める。または、方向の範囲に入る点のうち、中心から指定順位の距離を求める。

## API

- `PolarSectorIndex(origin,points)`：中心・各点は `IntPoint`、各座標の絶対値は $10^9$ 以下。同座標の点も入力番号ごとに数える。
- `Sector{first,last,full_circle=false}`：方向 `first` から `last` まで反時計回りの範囲。両端を含み、同じ方向ならその半直線だけを指す。 `full_circle` なら全方向。通常の方向ベクトルは非零で各成分の絶対値 $2\cdot10^9$ 以下。
- `count(sector,lower_squared,upper_squared)`：距離の**二乗**が半開区間内にあるものを数える。中心そのものは全方向に含め、二乗距離は0。
- `kth_squared_distance(sector,k)`：0始まりで第 $k$ 位の二乗距離。存在しなければ `nullopt`。整数演算のみで判定する。

~~~cpp
#include "daily/geometry/PolarSectorIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::IntPoint p[] = { {0,0}, {2,0}, {0,1}, {-1,0} };
    const eez::daily::PolarSectorIndex index({0,0},p);
    const eez::daily::PolarSectorIndex::Sector s{ {1,0},{0,1} };
    assert(index.count(s,0,4)==2 && index.kth_squared_distance(s,2)==4);
}
~~~

## 計算量

点数 $N$ に対して構築時間・領域 $O(N\log N)$。点数照会は $O(\log N)$、順位選択は $O(\log^2 N)$。

偏角順で選ばれる1区間または2区間について、距離の二乗の頻度をウェーブレット行列で求める。
