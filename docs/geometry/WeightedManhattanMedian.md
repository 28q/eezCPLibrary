---
title: 重み付きマンハッタン距離和の最小化
documentation_of: ../../daily/geometry/WeightedManhattanMedian.hpp
---

非負の重みを持つ整数座標の点列と、選択可能な位置を表す軸平行長方形に対して、
距離和 $\sum_i w_i(|x-x_i|+|y-y_i|)$ の最小値と、最小値を取る位置の全体を求める。

## API

- `eez::daily::planar::weighted_manhattan_median(points,bounds)`：
  `WeightedManhattanPoint{x,y,weight}` の列と
  `ManhattanMedianBox{min_x,max_x,min_y,max_y}` を渡す。点・端点の座標は `int64_t`、重みは `uint64_t`。端点はいずれも両側を含む。
- 結果の `minimizers` は、目的関数を最小化するすべての整数座標を含む長方形。
  `bounds` を省略すると、両座標は `int64_t` の全範囲を取れる。
- 結果の `cost` は最小距離和。値が `uint64_t` に収まらない場合は `nullopt` だが、
  `minimizers` はその場合も厳密。最小距離和が表現可能かどうかの判定は厳密で、ちょうど `UINT64_MAX` の距離和は値として返す。
- 空の点列、または全重みが0の場合、最適解は指定範囲の全体で距離和は 0。
  範囲の上下が逆なら `invalid_argument`、重み和が `uint64_t` を超える場合は `overflow_error`。

## 計算量

点数を $N$ とすると、時間 $O(N\log(N+1))$、追加領域 $O(N)$。
座標ごとに目的関数を分離し、重み付き中央値の両端を許容範囲に収める。

## 適用例

倉庫の位置と出荷量、配送拠点を置ける区画に対して、マンハッタン距離で測った輸送費の最小値と候補地の範囲を求める。
