---
title: 平面・円筒・トーラスの最近点対
documentation_of: //daily/geometry/ClosestPair2D.hpp
---

2次元の点集合で、ユークリッド距離が最小になる相異なる入力点の組を求めます。
各軸に独立な周期を指定でき、周期境界をまたぐ距離も厳密に比較します。

## API

`eez::daily::closest_pair_2d(points, period_x=0, period_y=0)` は
`std::span<const ClosestPoint2D>` と、各軸の `uint64_t` の周期を受け取ります。
点の座標は `int64_t` の全範囲を使えます。

- 周期0は通常の軸です。正の周期ではその方向の座標を周期で同一視します。周期1ではその軸の距離は常に0です。
- 2点未満は `std::nullopt`。同一座標や周期を除いて同一になる点は距離0の候補になります。
- 戻り値の `first, second` は 0-index の入力番号で `first<second` です。同距離ならこの対が辞書順で最小のものを返します。
- 二乗距離は `squared_carry * 2^128 + squared_low` です。
  下位128ビットは `__uint128_t`、上位1ビットは `bool` で返します。

```cpp
#include "daily/geometry/ClosestPair2D.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<ClosestPoint2D> p{ {0, 0}, {9, 0}, {3, 0} };
    const auto planar = closest_pair_2d(p);
    assert(planar && planar->first == 0 && planar->second == 2 && planar->squared_low == 9);
    const auto periodic = closest_pair_2d(p, 10, 0);
    assert(periodic && periodic->first == 0 && periodic->second == 1);
    assert(!periodic->squared_carry && periodic->squared_low == 1);
}
```

## アルゴリズムと計算量

O(n log(n+1)) 時間・O(n) メモリです。周期軸の座標を正規化し、まず距離0の候補を調べます。
周期がある軸では正規化した点と周期分だけずらした点を用意すると、各軸の最短差がタイル間に現れます。
点の複製は1点あたり最大4個で、同じ入力点同士は対にしません。
その後は x 座標で分割し、左右を y 座標順に併合しながら境界近くの点を比較します。
片側内で既知の最小距離より近い点は同じ入力番号に限られるため、複製があっても調べる近傍数は定数です。

浮動小数点は使いません。タイル間では座標差が65ビットになる場合もあるため、
中間の二乗距離は上位・下位の2語で比較します。GCC / Clang の128ビット整数拡張が必要です。

検証：[Closest Pair of Points](https://judge.yosupo.jp/problem/closest_pair)（周期なし）。
周期ありと全幅座標は、別の多倍長整数による全探索で検証します。
