---
title: 点集合から作る最大面積の四角形
documentation_of: ../../daily/geometry/MaximumAreaQuadrilateral.hpp
---

## 問題

整数座標の点列に対して、4つの点を頂点に持つ自己交差のない四角形の最大面積と、四角形の一例を求める。
凹四角形や隣り合う辺が一直線になる四角形も許し、面積0は除く。

## API

- `eez::daily::maximum_area_quadrilateral(points)`：順不同の `IntPoint` 列を渡す。重複座標があってもよい。4頂点には相異なる座標を選ぶ。正の面積の解がなければ `nullopt`（異なる座標が3つ以下、全点が共線など）。
- `maximum_area_convex_quadrilateral(polygon)`：厳密凸多角形の頂点を周回順に渡す。時計回り・反時計回りとも可。厳密凸・周回順は呼び出し側の前提で、検査しない。4頂点未満なら `nullopt`。
- 返値の `indices` は元の入力の0始まりの番号で、反時計回りの順。先頭位置と最適解の選び方は未規定。`area_twice` は最大面積を2倍した正確な `int64_t` 値（奇数なら面積は半整数）。
- 各座標は $[-10^9,10^9]$。範囲外なら `invalid_argument`。

~~~cpp
#include "daily/geometry/MaximumAreaQuadrilateral.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0}, {0,4}, {4,0}, {4,4}, {2,3} };
    const auto result = maximum_area_quadrilateral(p);
    assert(result && result->area_twice == 32);
}
~~~

## 計算量

四角形を内側の対角線で2つの三角形に分ける。対角線を固定すると、両側の面積を独立に最大化できる。
厳密凸の場合は一端を固定して対角線を順に回すと、各側の最大面積を与える頂点も同じ向きに進められる。

点数 $N$ に対して一般版の時間は $O(N^3)$。厳密凸版は頂点数 $H$ で $O(H^2)$。
いずれも追加空間 $O(1)$。

## 検証問題

- [Codeforces 340B: Maximal Area Quadrilateral](https://codeforces.com/problemset/problem/340/B)（一般版）
