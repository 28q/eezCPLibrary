---
title: 疎な重み付き点集合の最大和長方形
documentation_of: ../../daily/geometry/SparseMaximumWeightRectangle.hpp
---

## 問題

平面上の整数点と符号付き重みが与えられる。点を1個以上含む軸平行閉長方形のうち、内部と境界にある点の重みの総和が最大のものを求める。

## API

- `sparse_maximum_weight_rectangle(points, policy)`：`RectangleWeightPoint{x,y,weight}` の列。結果は `sum,xmin,ymin,xmax,ymax`。同一点の重みはすべて数える。境界も含むため点・線分の形（幅または高さが0）でもよい。返す各境界は、有効な入力座標から選ぶ。
- 既定の `RectangleEmptyPolicy::require_point` では点がない入力だけ `nullopt`。`allow_empty` では負の最適値のときも `nullopt`（点を含まない長方形を選び、和は0）。非空解の最適値が0なら `allow_empty` でも非空の結果を返す。
- 複数の最適解があればどれか1つを返す。座標は符号付き64ビット全域。全入力の正重みの和と負重みの和がそれぞれ符号付き64ビットに収まらなければ `std::overflow_error`。同座標で正負の重みが打ち消し合っても、正負の総和は別々に検査する。

~~~cpp
#include "daily/geometry/SparseMaximumWeightRectangle.hpp"
#include <cassert>
int main() {
    const eez::daily::RectangleWeightPoint p[] = { {0,0,-9}, {0,2,5}, {2,2,6} };
    const auto a=eez::daily::sparse_maximum_weight_rectangle(p);
    assert(a && a->sum==11 && a->ymin==2 && a->ymax==2);
}
~~~

## 計算量

点数を $N$、異なる座標数が少ない軸を $U$、もう一方を $V$ とする。
時間 $O(N\log N + UN\log(V+1))$、追加領域 $O(N)$。

一方の座標の区間を順に伸ばし、直交する軸上で点を含む最大部分和を点更新セグメント木で保つ。座標圧縮後の密な $U\times V$ 行列は用意しない。
