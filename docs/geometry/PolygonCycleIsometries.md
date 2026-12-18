---
title: 多角形の頂点列を保つ回転と鏡映
documentation_of: ../../daily/geometry/PolygonCycleIsometries.hpp
---

## 問題

整数頂点を周回順に並べた単純多角形に対して、印を付けた頂点の集合を変えないすべての回転と鏡映を求める。
一直線上の中間頂点も印の一部とする。

## API

- `eez::daily::polygon_cycle_isometries(polygon)`：周回順の `IntPoint` 列を渡す。時計回り・反時計回りとも可。単純性は前提で検査しない。
- `rotations` は回転で頂点0が写る番号 $k$ の昇順。恒等変換 $k=0$ を含む。頂点 $i$ の像は $(k+i)\bmod N$。
- `reflections` は `vertex0_image=k` の昇順。頂点 $i$ の像は $(k-i)\bmod N$。`axis_source,axis_image` は写り合う異なる頂点番号で、2点の垂直二等分線が鏡映軸。
- 頂点3個未満、長さ0の辺、$[-10^9,10^9]$ 外の座標は `invalid_argument`。

~~~cpp
#include "daily/geometry/PolygonCycleIsometries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint sq[]{ {0,0},{1,0},{1,1},{0,1} };
    const auto v=polygon_cycle_isometries(sq);
    assert(v.rotations.size()==4 && v.reflections.size()==4);
}
~~~

## 計算量

各辺の長さの二乗と、次の辺との内積・外積を巡回列にする。
最初の辺を写す変換が決まれば、次の辺は内積と外積から一意に定まる。
巡回列をKMPで照合し、逆順と鏡映を組み合わせた列も同様に照合する。

頂点数 $N$ に対して時間・領域ともに $O(N)$。
