---
title: 整数点・線分の位置関係
documentation_of: ../../daily/geometry/IntegerGeometry.hpp
---

整数点に対して、向き・平方距離・線分上にあるかを求める。また、2本の閉線分の交わり方を分類する。

## API

- 名前空間は `eez::daily`。`IntPoint{x,y}` は符号付き64ビット整数の点。比較順は $(x,y)$ の辞書順。
- `cross(a,b,c)`：$(b-a)\times(c-a)$。 `orientation(a,b,c)` は左折 $1$、右折 $-1$、一直線 $0$。
- `on_segment(a,b,p)`：閉線分 $[a,b]$ に $p$ が含まれるか。両端を含み、$a=b$ なら $p=a$ の場合だけ真。
- `segment_relation(a,b,c,d)`：2本の閉線分の位置関係を `SegmentRelation` で返す。
  - `disjoint`：交わらない。
  - `touch`：共通部分は1点で、少なくとも一方の端点。点に退化した線分も含む。
  - `proper_cross`：双方の端点以外の1点で横切る。
  - `overlap`：同一直線上に正の長さの共通部分がある。
- `squared_distance(a,b)`：2点間の平方距離。

すべて $O(1)$ 時間・空間。どの点も各座標を $[-10^9,10^9]$ に収める。範囲は検査しない。この範囲なら外積・平方距離を符号付き64ビット整数で厳密に計算できる。

## 使用例

~~~cpp
#include "daily/geometry/IntegerGeometry.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint a{0, 0}, b{4, 0}, c{2, 0};
    assert(segment_relation(a, b, c, c) == SegmentRelation::touch);
    assert(segment_relation(a, b, c, {5, 0}) == SegmentRelation::overlap);
    assert(segment_relation(a, b, {2, -1}, {2, 1}) == SegmentRelation::proper_cross);
}
~~~
