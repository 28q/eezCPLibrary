---
title: 整数円周の連結成分と経路
documentation_of: ../../daily/geometry/CircleBoundaryConnectivity.hpp
---

## 問題

整数座標の中心と非負整数半径で与えられる円の集合に対して、円周の和集合の連結成分を求める。
2点間を円周上だけ通って移動できるか判定し、経由する円の一例を求める。

## API

- `eez::daily::CircleBoundaryConnectivity(circles)`：`IntegerBoundaryCircle{center,radius}` の列を渡す。半径は `uint32_t`。半径0は1点、接する円や一致する円はつながる。
- `representative(i)` は同じ成分で最小の円番号、`component_count()` は成分数。`containing_circle(p)` は点が円周上に乗る最小の円番号、なければ `nullopt`。
- `connected(a,b)` と `route(a,b)`：円番号2つ、または `IntPoint` 2点を指定する。経路の連続する円は互いに交わる。経由する円の数は最小化しない。
- 座標は $[-10^9,10^9]$。範囲外は `invalid_argument`、円番号の範囲外は `out_of_range`。

~~~cpp
#include "daily/geometry/CircleBoundaryConnectivity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntegerBoundaryCircle circles[]{ { {0,0},2 }, { {4,0},2 }, { {0,0},1 } };
    const CircleBoundaryConnectivity index(circles);
    assert(index.connected(IntPoint{-2,0},IntPoint{6,0}));
    assert(!index.connected(0,2) && index.route(0,1)->size()==2);
}
~~~

## 計算量

円の $x$ 方向の射影が重なる組だけを調べる。円周の交差は距離の二乗と半径の和・差の二乗で判定し、Union-Find で採用した辺だけを保存する。

円の個数 $N$、射影が重なる組数 $K$ に対して構築時間 $O(N\log(N+1)+K\alpha(N))$、領域 $O(N)$。
円番号での判定は $O(1)$、点の円周特定は $O(N)$、経路の復元は出力長に比例する。

## 検証問題

- [AtCoder ABC259 D: Circumferences](https://atcoder.jp/contests/abc259/tasks/abc259_d)
