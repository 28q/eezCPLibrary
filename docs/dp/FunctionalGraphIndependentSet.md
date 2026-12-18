---
title: 関数グラフの最大重み独立集合
documentation_of: ../../daily/dp/FunctionalGraphIndependentSet.hpp
---

各頂点に重みと遷移先が与えられる。どの辺の両端も同時に選ばない条件で、選ぶ頂点の重みの総和を最大にする。

## API

- `eez::daily::functional_graph_independent_set(to,weights)`：頂点ごとの遷移先を `std::span<const std::size_t>`、重みを `std::span<const std::int64_t>` で渡す。最大値 `weight` は `std::uint64_t`、`selected` は最適集合一例の入力順のフラグ。空集合も可。
- 弧の向きは独立性の判定に使わない。自己ループがある頂点は選べない。各頂点に遷移先が1個必要で、木の根も遷移先省略は不可。要素数の不一致は `std::invalid_argument`、遷移先が $[0,N)$ の外なら `std::out_of_range`。

## 制約（適用条件）

- 負の重みの頂点は選ばない。選択不可能な頂点も含む、入力中の全ての正の重みの総和が符号なし64ビットを超えると `std::overflow_error`。最適値が表せるかどうかとは別の入力制約。
- 入次数 $0$ から除去した木部分を集約し、残った各閉路で採用・不採用を DP する。頂点数 $N$ に対して時間 $O(N)$、領域 $O(N)$。
