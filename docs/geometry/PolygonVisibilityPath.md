---
title: 単純多角形の内部を通る2点間最短路
documentation_of: ../../daily/geometry/PolygonVisibilityPath.hpp
---

穴のない単純多角形と2点に対して、多角形の内部または境界だけを通る最短経路を求める。

## API

- `shortest_path_in_simple_polygon(polygon,start,goal)`：`length` に経路長、`points` に始点・曲がる頂点・終点の列を返す。端点が外部なら `nullopt`。
- 多角形は向きがどちらでもよい周回順。閉じるために始点を繰り返さない。単純性は前提。

入力の `IntPoint` 座標は $[-10^9,10^9]$。靴紐和の途中値は符号付き64ビットに収まること。
可視性は整数で判定するが、経路長の比較・出力は `long double`。
頂点間の可視性を必要になったときに判定して密な Dijkstra 法を行う。時間 $O(N^3)$、領域 $O(N)$。

## 適用例

「凹形の敷地から外に出ずに、入口から出口までを結ぶ最短の折れ線を求める」。
