---
title: 点を最も多く含む正方形と最小の辺長
documentation_of: ../../daily/geometry/AxisAlignedSquareCoverage.hpp
---

## 問題

平面上の整数点に対して、指定した辺長の軸平行閉正方形に含められる点の最大個数を求める。または、少なくとも $K$ 点を含む軸平行閉正方形の最小の辺長を求める。

## API

- `AxisAlignedSquareCoverage(points)`：`Point{x,y}` の列。各座標は符号付き64ビット。同座標の点も個別に数える。
- `max_covered(side)`：辺長 `side` で最大個数を達成する正方形の一例を返す。空集合では `{0,0,side,0}`。同点時に辞書順最小の左下座標を保証しない。
- `minimum_cover(k)`：最小辺長の正方形を返す。 $K>N$ なら `std::nullopt`。`K<=1` かつ実現可能なら辺長0で最多点を含む正方形を返す。一般に `count` は要求値 $K$ と一致するとは限らない。
- `Square{x,y,side,count}` の `x,y` は左下座標、`side` は符号なし64ビットの辺長、`count` はその正方形に含む実際の点数。境界上の点も数える。右上の座標は符号付き64ビットに収まるとは限らないので、必要なら十分な幅の整数型（例: 符号付き128ビット）で足す。

~~~cpp
#include "daily/geometry/AxisAlignedSquareCoverage.hpp"
#include <cassert>
int main() {
    using S = eez::daily::AxisAlignedSquareCoverage;
    const S::Point points[] = { {0,0}, {2,1}, {4,1} };
    const S index(points);
    const auto r = index.minimum_cover(2);
    assert(r && r->side==2 && r->count==2);
}
~~~

## 計算量

点数 $N\ge2$ に対して構築と固定辺長の照会は各 $O(N\log N)$、領域 $O(N)$。$N\le1$ は定数時間。
座標の最大幅のビット数を $B$ とすると、最小辺長の照会は $O((B+1)N\log N)$（二分探索は最大64回）。

候補となる左下の $y$ 座標ごとの点数を、$x$ 方向の幅が辺長以内となる窓を動かしながら区間加算で更新する。
