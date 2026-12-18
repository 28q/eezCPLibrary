---
title: 凸費用の整数資源配分
documentation_of: ../../daily/optimization/ConvexResourceAllocation.hpp
---

各箱の個数の上下限と、個数を一つ増やす費用が与えられる。合計個数を指定値に固定して、総費用を最小にする配分を求める。

## API

- `convex_resource_allocation(bounds, total, marginal)`：上下限は `ResourceBounds{lower,upper}`。`marginal(i,j)` は箱 $i$ の個数を $j$ から $j+1$ に増やす費用。
- 結果の `amount` が最適配分。`last_marginal` は下限を超えて割り当てた単位のうち最大の費用で、追加不要なら `nullopt`。条件を満たす配分がなければ結果自体が `nullopt`。
- 最大費用で同点なら入力順に追加する。下限状態での費用は全候補に共通なので、配分のみ求める場合は不要。

## 制約（適用条件）

- 個数と上下限は符号なし64ビット、増分費用は符号付き64ビット。各箱の増分費用は単調非減少。
- 箱数を $N$、最大の上下限幅を $W$ とすると、増分費用の計算が定数時間の場合、時間 $O(64N\log(W+2))$、追加領域 $O(N)$。合計個数に比例する反復はしない。
