---
title: 関数グラフの最大重み独立集合
documentation_of: ../../daily/dp/FunctionalGraphIndependentSet.hpp
---

各頂点に重みと遷移先が与えられる。どの辺の両端も同時に選ばない条件で、選ぶ頂点の重みの総和を最大にする。

## API

- `functional_graph_independent_set(to, weights)`：最大値 `weight` と、頂点ごとの選択フラグ `selected` を返す。
- 辺の向きは独立性の判定に使わない。自己ループがある頂点は選べない。

## 制約（適用条件）

- 重みは符号付き64ビット。正の重みだけの総和が符号なし64ビットに収まること。
- 入次数 $0$ から除去した木部分を集約し、残った各閉路で採用・不採用を DP する。頂点数 $N$ に対して時間 $O(N)$、領域 $O(N)$。
