---
title: 残す棒で非退化多角形の周長を最大化する
documentation_of: ../../daily/algorithm/LargestStickPolygon.hpp
---

正の長さの棒の袋から 3 本以上を選び、すべての棒を辺として面積が正の単純多角形を作る。 最大周長または不可能を求める。

## API

`max_polygon_perimeter(sticks)` は64ビットの周長か `nullopt`。長さ 0 は不正、全入力長の和は64ビット以内とする。

~~~cpp
#include "daily/algorithm/LargestStickPolygon.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,12,1,2,5,50,3}; assert(max_polygon_perimeter(a)==12);
}
~~~

## 正当性と計算量

正の辺長で非退化多角形が作れる必要十分条件は、最長辺が他の辺の和より厳密に小さいこと。全棒で失敗すれば最長辺を含むどんな部分集合でも失敗する。最大辺を除く操作を繰り返し、最初に条件を満たした残り全体が最大周長。

時間 $O(N\log N)$、空間 $O(N)$。
