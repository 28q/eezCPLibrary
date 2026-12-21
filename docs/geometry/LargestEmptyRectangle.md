---
title: 疎な点集合を避ける最大の空長方形
documentation_of: ../../daily/geometry/LargestEmptyRectangle.hpp
---

## 問題

軸平行の枠と、その中の整数点が与えられる。点を厳密な内部に含まない、枠内の軸平行長方形の最大面積を求める。点が辺や頂点にあってもよい。

## API

- `largest_empty_rectangle(box,points)`：枠は `EmptyRectangleBox{xl,xr,yl,yr}`、点は `EmptyRectanglePoint{x,y}`。最大面積 `area` と最適な枠 `box` を返す。
- 座標は符号付き64ビット全域。入力枠の面積は符号なし64ビットに収まること。逆転した枠、枠外の点、面積の上限超過は例外。
- 点の重複可。幅または高さが0の枠では面積0を返す。同値の候補が複数ならどれか1つを返す。

~~~cpp
#include "daily/geometry/LargestEmptyRectangle.hpp"
#include <cassert>
int main() {
    const eez::daily::EmptyRectanglePoint points[] = { {2,2} };
    const auto r=eez::daily::largest_empty_rectangle({0,4,0,4},points);
    assert(r.area==8);
}
~~~

## 計算量

入力点数を $N$、枠の厳密な内部にある点数を $I$（重複も数える）とする。
$U$ は、内部点の座標と枠の両端からなる異なる座標数を各軸で数えたときの小さい方。
$I=0$ なら、全入力点の検査だけで枠そのものを返す（時間 $O(N)$、追加領域 $O(1)$。空入力は定数）。
$I>0$ のときは時間 $O(N+UI\log(I+1))$、追加領域 $O(I)$。

最適な長方形の辺は、枠またはいずれかの点に接するまで広げられる。一方の軸で左右の辺を走査し、その間にある点の他方の座標を管理して最大の空き区間を求める。
