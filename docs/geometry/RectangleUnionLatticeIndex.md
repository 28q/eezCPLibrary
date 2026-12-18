---
title: 長方形の和集合の格子点順位と選択
documentation_of: ../../daily/geometry/RectangleUnionLatticeIndex.hpp
---

## 問題

整数座標の軸平行長方形の列に対して、和集合上の格子点を $(x,y)$ の辞書順に並べ、個数・順位・指定順位の格子点を求める。

## API

- `RectangleUnionLatticeIndex(rectangles)`：`Rectangle{xl,xr,yl,yr}` は半開長方形 $[x_l,x_r)\times[y_l,y_r)$。面積0の入力は無視し、逆転は例外。重複領域の点は1回だけ数える。
- `size()`：和集合の格子点数。`contains(x,y)`：所属判定。
- `rank(x,y)`：指定点より辞書順で前にある格子点の個数。指定点は和集合外でもよい。
- `kth(k)`：0始まり第 $k$ 位の $(x,y)$。範囲外なら `nullopt`。
- 座標は符号付き64ビット全域。和集合の格子点数が符号なし64ビットを超える場合は例外。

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

長方形数 $N$ に対して構築時間・領域 $O(N\log N)$。順位・順位選択・所属判定は $O(\log N)$、個数照会は $O(1)$。

$x$ 方向の掃引で断面ごとの $y$ 座標の和集合を永続区間木に保持する。同じ断面を共有する連続した $x$ の範囲をまとめ、累積点数から順位を探す。
