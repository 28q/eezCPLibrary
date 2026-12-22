---
title: 平面・円筒・トーラスの最近点対
documentation_of: ../../daily/geometry/ClosestPair2D.hpp
---

整数座標の点列と各軸の周期に対して、周期を考慮したユークリッド距離が最小となる相異なる入力点の組と、平方距離を求める。

## API

`eez::daily::closest_pair_2d(points, period_x=0, period_y=0)` は
`std::span<const ClosestPoint2D>` と、各軸の `uint64_t` の周期を受け取ります。
点の座標は `int64_t` の全範囲を使えます。

- 周期0の軸では座標差の絶対値を使う。周期 $P>0$ の軸では正規化した座標差の絶対値を $d$ とし、軸方向の距離を $\min(d,P-d)$ とする。周期1ではこの距離が常に0。2軸の距離を二乗して足した値を比較する。
- 2点未満は `std::nullopt`。同一座標や周期の剰余が2軸とも一致する点は、入力添字が異なれば距離0の候補。
- 戻り値の `first, second` は 0-index の入力番号で `first<second` です。同距離ならこの対が辞書順で最小のものを返します。
- 二乗距離は上位ビット $$c=\mathrm{squared\_carry}$$ と下位 $$u=\mathrm{squared\_low}$$ で表す $c\cdot 2^{128}+u$。`squared_carry` は `bool`、`squared_low` は `__uint128_t`。上位ビットが立つ場合、下位値だけを比較すると大小関係が変わる。
- 周期軸ごとの複製を含む入力サイズが配列上限を超えるなら `length_error`。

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

点数 $N\ge2$ で $O(N\log N)$ 時間・$O(N)$ 領域。周期軸の座標を正規化し、まず距離0の候補を調べます。
周期がある軸では正規化した点と周期分だけずらした点を用意すると、各軸の最短差がタイル間に現れます。
点の複製は1点あたり最大4個で、同じ入力点同士は対にしません。
その後は x 座標で分割し、左右を y 座標順に併合しながら境界近くの点を比較します。
片側内で既知の最小距離より近い点は同じ入力番号に限られるため、複製があっても調べる近傍数は定数です。

浮動小数点は使いません。タイル間では座標差が65ビットになる場合もあるため、
中間の二乗距離は上位・下位の2語で比較します。GCC / Clang の128ビット整数拡張が必要です。

検証：[Closest Pair of Points](https://judge.yosupo.jp/problem/closest_pair)（周期なし）。
周期ありと全幅座標は、別の多倍長整数による全探索で検証します。
