---
title: 2つの多角形の最短距離と最近点対
documentation_of: ../../daily/geometry/PolygonClosestPair.hpp
---

内部と境界を含む2つの多角形に対して、最短距離と、その距離を達成する点の組を求める。点や線分への退化にも対応する。

## API

- `polygon_closest_pair(a,b)`：`intersects` は共通部分の有無、`first, second` は各集合の最近点、`distance_squared` は平方距離。
- 交わる場合は共通点を一つ返す。空集合を含む場合は `nullopt`。

入力は `IntPoint` の列。座標は $[-10^9,10^9]$。3頂点以上では穴のない単純多角形を周回順（向きは任意）で指定する。
交差判定・包含判定は整数で厳密に行い、座標の復元と平方距離は `long double` の近似値を返す。
接触判定には誤差のある平方距離ではなく `intersects` を使う。

全辺の組の交差・射影と包含判定により、時間 $O(NM)$、追加領域 $O(1)$。
