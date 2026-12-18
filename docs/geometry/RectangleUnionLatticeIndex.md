---
title: 長方形の和集合の格子点順位と選択
documentation_of: ../../daily/geometry/RectangleUnionLatticeIndex.hpp
---

## 問題

整数座標の軸平行長方形の列に対して、和集合上の格子点を $(x,y)$ の辞書順に並べ、個数・順位・指定順位の格子点を求める。

## API

- `RectangleUnionLatticeIndex(rectangles)`：`Rectangle{xl,xr,yl,yr}` は半開長方形 $[x_l,x_r)\times[y_l,y_r)$。幅または高さ0の長方形は無視する。ただし逆転を先に検査し、いずれかの軸で逆転すれば `std::invalid_argument`。重複領域の点は1回だけ数える。
- `size()`：和集合の格子点数。`contains(x,y)`：所属判定。
- `rank(x,y)`：指定点より辞書順で前にある格子点の個数。指定点は和集合外でもよい。順位はその点自体を含まない個数。
- `kth(k)`：0始まり第 $k$ 位の $(x,y)$。範囲外なら `nullopt`。
- 端点と照会座標は符号付き64ビット全域。ただし、上限を含まないので座標が `INT64_MAX` の点はどの長方形にも含まれない。和集合の格子点数が `UINT64_MAX` を超える場合は `std::overflow_error`。

~~~cpp
#include "daily/geometry/RectangleUnionLatticeIndex.hpp"
#include <cassert>
int main() {
    using R=eez::daily::RectangleUnionLatticeIndex;
    const R::Rectangle rectangles[] = { {0,2,0,2}, {1,3,1,2} };
    const R r(rectangles);
    assert(r.size()==5 && r.rank(1,1)==3 && r.kth(4)==R::Point(2,1));
}
~~~

## 計算量

長方形数 $N\ge2$ で構築時間・領域 $O(N\log N)$。順位・順位選択・所属判定は $O(\log N)$、個数照会は $O(1)$。空の和集合ではどの照会も定数時間。

$x$ 方向の掃引で断面ごとの $y$ 座標の和集合を永続区間木に保持する。隣り合うイベント座標間では断面が変わらないので、区間ごとの断面と累積点数を保持して順位を探す。
