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

点数を $N$、異なる候補辺座標の個数が少ない軸の個数を $U$ とする（枠の両端も含む）。
時間 $O(N\log N+U^2+UN\log(N+1))$、追加領域 $O(N)$。

最適な長方形の辺は、枠またはいずれかの点に接するまで広げられる。一方の軸で左右の辺を走査し、その間にある点の他方の座標を管理して最大の空き区間を求める。
