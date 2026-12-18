---
title: 対角線の費用と禁止条件がある最適三角形分割
documentation_of: ../../daily/geometry/MinimumCostPolygonTriangulation.hpp
---

## 問題

整数頂点の単純多角形と、各対角線を使う費用・可否に対して、元の頂点だけを使って正の面積の三角形に分割する。
使用する対角線の費用の総和が最小となる分割を求める。

## API

- `eez::daily::minimum_cost_polygon_triangulation(polygon,cost)`：穴のない単純多角形を周回順に渡す。時計回り・反時計回りとも可で、周上の共線点を許す。
- `cost(i,j)`：有効な内部対角線の費用を `optional<int64_t>` で返す。$i<j$。禁止なら `nullopt`。元の境界辺には費用を課さず、関数も呼ばない。
- 返値は最小費用 `cost`、反時計回りの元の頂点番号で表す `triangles` と `diagonals`。条件を満たす分割がなければ `nullopt`。
- 各座標は $[-5\times10^8,5\times10^8]$、費用は $[-10^{12},10^{12}]$。範囲外や単純でない輪郭は `invalid_argument`。頂点数と表領域に上限がある。

~~~cpp
#include "daily/geometry/MinimumCostPolygonTriangulation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0},{2,0},{2,2},{0,2} };
    const auto t=minimum_cost_polygon_triangulation(p,[](std::size_t i,std::size_t) {
        return i==0 ? 7 : -2;
    });
    assert(t && t->cost==-2 && t->diagonals.size()==1);
}
~~~

## 計算量

対角線と境界の交差、および対角線の中点の位置を調べて、使える内部対角線を作る。
境界の連続区間ごとに、その両端を含む三角形を選ぶ区間DPを行う。

頂点数 $N$ に対して時間 $O(N^3)$、領域 $O(N^2)$。費用関数を定数時間とする。
