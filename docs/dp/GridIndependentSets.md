---
title: 隣接しないグリッドセルの選び方の数
documentation_of: ../../daily/dp/GridIndependentSets.hpp
---

選択可能セルを持つグリッドに対して、上下左右に隣接する2セルを同時に選ばない選択集合を数える。

## API

- `grid_independent_sets(permitted,one)`： `permitted` は長方形の真偽値行列。真のセルだけを選べる。
- `one` は数え上げ型の $1$。既定構築の $0$ と加算が必要。空集合を含め、異なる位置集合を区別する。

## 制約（適用条件）

- 短辺 $W$ は $20$ 以下。長辺を $H$ とし、直前列と互いに素なマスクの個数を部分集合ゼータ変換で集約する。
- 時間 $O(HW2^W)$（空列の行検査を除く）、空間 $O(2^W)$。件数が大きい場合は剰余型を使う。

検索例：障害物のある盤面で隣接しない選択を数える、grid independent set count profile DP.
