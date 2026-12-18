---
title: 容量制約付きナップサック
documentation_of: ../../daily/dp/Knapsack.hpp
---

重さと価値を持つ品物列と容量が与えられる。合計の重さが容量以下となる選び方の最大価値と、各品物の採用個数を求める。

## API

- `knapsack(items, capacity, unbounded=false)`：重さと価値の組 `{weight,value}` の列を渡す。既定では各品物を高々1個、`true` なら何個でも選べる。
- 結果の `value` は最大価値、`multiplicities[i]` は品物 $i$ の採用個数。

## 制約（適用条件）

- 容量 $W\geq0$、各品物の重さは正整数。空の選び方も許す。
- 実現可能な価値の和は符号付き64ビット整数に収まるとする。
- $W\geq1$ では時間 $O(NW)$、追加空間 $O(W)$ 語と $O(NW)$ ビット。$W=0$ では選択個数列などの構築に $O(N)$。
