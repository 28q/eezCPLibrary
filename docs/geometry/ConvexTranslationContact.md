---
title: 凸図形が接触する最短の平行移動
documentation_of: ../../daily/geometry/ConvexTranslationContact.hpp
---

## 問題

2つの点集合の凸包 $A,B$ と移動ベクトル $t$ が与えられる。 $A$ と $B+t$ が離れているか、交差する移動領域の境界上か、内部かを求める。接触境界までの最短の追加移動も求める。

## API

- `ConvexTranslationContact(a,b)`：順不同の `IntPoint` 列。点や線分への退化も可。入力の座標は絶対値 $5\cdot10^8$ 以下。
- `collision_region()`： $A\cap(B+t)\ne\varnothing$ となる $t$ の凸包 $A-B$。空・点・線分の可能性もある。返値は内部頂点を参照する `span<const IntPoint>` なので、構築したオブジェクトの生存中に使う。
- `locate(t)`：`separated` は領域外、`contact` は境界、`overlap` は2次元の内部。点や線分だけの移動領域では、属していれば `contact`。移動ベクトルの各座標は絶対値 $10^9$ 以下。この判定は整数演算で、範囲外なら `std::out_of_range`。入力点が指定の範囲外の場合も構築時に同じ例外。
- `nearest_boundary(t)`：境界上の最も近い移動ベクトル `translation`、追加移動 `displacement`、距離 `distance`。領域が空なら `nullopt`。両ベクトルは `complex<long double>`（実部が $x$、虚部が $y$）、距離は `long double` の近似値。接触済みなら追加移動と距離は0。
  境界に達すると接触するため、厳密に交差がなくなる移動を返すものではない。

~~~cpp
#include "daily/geometry/ConvexTranslationContact.hpp"
#include <cassert>
int main() {
    const eez::daily::IntPoint a[] = { {0,0}, {4,0}, {4,4}, {0,4} };
    const eez::daily::IntPoint b[] = { {0,0}, {1,0}, {1,1}, {0,1} };
    const eez::daily::ConvexTranslationContact c(a,b);
    const auto r=c.nearest_boundary({2,2});
    assert(r && r->status==eez::daily::ConvexTranslationContact::Status::overlap && r->distance==2);
}
~~~

## 計算量

総入力点数 $N$、移動領域の頂点数 $H$ に対し、構築 $O(N\log N)$、保持領域 $O(H)$。
位置判定は $O(\log H)$、最近点照会は $O(H)$。$H\le1$ ならともに定数時間。どちらも追加領域 $O(1)$。
