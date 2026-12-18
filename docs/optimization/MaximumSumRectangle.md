---
title: 最大和の非空長方形
documentation_of: ../../daily/optimization/MaximumSumRectangle.hpp
---

符号付き整数の行列に対して、含まれる要素の和が最大となる非空の連続長方形を求める。

## API

- `maximum_sum_rectangle(a)`：`sum` と、行の半開区間 `[top,bottom)`、列の半開区間 `[left,right)` を返す。空の行列では `nullopt`。
- 最適解が複数ある場合は `(top,left,bottom,right)` が辞書順最小のものを返す。行の長さは等しくする。

## 制約（適用条件）

- 符号付き64ビットで部分長方形の和を計算する。評価中の和が範囲を超えれば例外。
- 高さを $H$、幅を $W$ とすると、時間 $O(\min(H,W)^2\max(H,W))$（空列の行検査を除く）、追加領域 $O(\max(H,W))$。
