---
title: Knuth最適化による区間分割DP
documentation_of: ../../daily/dp/KnuthOptimization.hpp
---

順序付きの要素列と区間ごとの結合費用に対して、全区間の最小費用と最適な分割点を求める。

## API

- `knuth_optimization<T>(n,cost)`：半開区間 $[l,r)$ の結合費用を返す `cost(l,r)` を指定する。
- 長さ $0,1$ の費用は $0$。それ以外は
  $dp[l][r]=cost(l,r)+\min_{l<k<r}(dp[l][k]+dp[k][r])$。
- 結果の `dp[l][r]` が最小費用、`split[l][r]` が最左の最適分割点。短い区間の `split` は復元に使わない。

## 制約（適用条件）

- 最左の最適分割点が $opt(l,r-1)\leq opt(l,r)\leq opt(l+1,r)$ を満たす。
- 例えば非負列の区間和を結合費用とする場合、この条件を満たす。
- $N\geq1$、費用評価と演算が定数時間なら時間・空間ともに $O(N^2)$。
