---
title: 交わる長方形の組の列挙
documentation_of: ../../daily/geometry/RectangleIntersectionPairs.hpp
---

## 問題

軸平行長方形が複数与えられる。共通部分を持つ長方形の組を列挙する。または、正の面積で重なる組だけを列挙する。

## API

- `enumerate_rectangle_intersections(boxes, emit, mode)`：`IntersectionRectangle{xl,xr,yl,yr}` の列を渡す。見つかった組ごとに `emit(i,j)` を1回呼ぶ。元の入力の0始まり添字で $i<j$、全体の列挙順は未規定。同じ座標の別長方形も区別する。座標は符号付き64ビットの全範囲。
- 既定の `RectangleIntersectionMode::closed` は辺や頂点だけの接触、線分・点への退化も含む。`positive_area` では除外する。逆転した座標区間はどのモードでも `std::invalid_argument`。検査はコールバックを呼ぶ前に行う。
- `emit` が `void` なら最後まで列挙する。真偽値を返す場合、偽で中断する。関数は、偽を返したコールバックで中断した場合に `false`、中断しなければ（報告が0件でも） `true`。同じ二つの長方形を複数回報告しない。

~~~cpp
#include "daily/geometry/RectangleIntersectionPairs.hpp"
#include <cassert>
int main() {
    const eez::daily::IntersectionRectangle r[] = { {0,2,0,2}, {2,3,1,4}, {4,5,4,5} };
    int pairs=0;
    eez::daily::enumerate_rectangle_intersections(r,[&](auto i,auto j) {
        assert(i==0 && j==1);
        ++pairs;
    });
    assert(pairs==1);
}
~~~

## 計算量

長方形の個数を $N$、実際に報告した組の数を $K$ とする。
コールバックの処理を除いて、$N\ge2$ で時間 $O((N+K)\log N)$、追加領域 $O(N)$。組全体をメモリに保持しない。

$x$ 方向に走査し、$y$ 区間の下端で並べたセグメント木に、現在有効な上端の最大値を持つ。上端が交差条件を満たす候補へ境界探索で飛ぶ。
