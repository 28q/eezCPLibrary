---
title: 線分の和集合上の格子点数
documentation_of: ../../daily/geometry/LatticeSegmentUnionCount.hpp
---

## 問題

平面上の整数座標を端点とする閉線分が与えられる。少なくとも1本の線分に含まれる格子点の個数を、重複なく求める。

## API

- `lattice_segment_union_count(segments)`：`LatticeSegment{a,b}` の列を渡す。各端点は `IntPoint`、座標の絶対値が $10^9$ を超える場合は `std::out_of_range`。端点の並びは任意。
  結果は `uint64_t`、空入力なら0。
- 同一直線上での重なり、複数線分の同一点での交差、重複入力、点への退化をすべて扱う。格子点でない交点は個数に影響しない。長さ0の線分は1格子点として扱い、ほかの線分が通る点なら追加で数えない。

~~~cpp
#include "daily/geometry/LatticeSegmentUnionCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const LatticeSegment s[] = { { {0,0},{4,0}}, { {2,0},{6,0}}, { {3,-1},{3,1}} };
    assert(lattice_segment_union_count(s)==9);
}
~~~

## 計算量

線分数 $N$ に対して時間 $O(N^2\log(N+1))$、追加領域 $O(N)$。

同一直線上の重なる線分を統合し、各線分上の点数を端点差の最大公約数から求める。既に数えた線分との格子交点を線分ごとに重複なく引く。交点は既約なパラメータの分母の整除性で判定する。
