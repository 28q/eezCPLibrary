---
title: 区間反転数の一括計算
documentation_of: ../../daily/algorithm/OfflineRangeInversions.hpp
---

列と半開区間列に対して、各区間内で $i<j$ かつ $a_i>a_j$ となる対の個数を求める。

## API

- `offline_range_inversions<T>(a, queries[, less])`：区間は `{L,R}`。クエリの入力順に、符号付き64ビットの反転数を返す。同順位の要素同士は数えない。
- 比較順は `less` で変更できる。静的な列への一括問い合わせ専用。

## 制約（適用条件）

- $N,Q\leq\mathrm{INT\_MAX}$、$0\leq L\leq R\leq N$。空区間の反転数は $0$。
- $N,Q$ を列長、クエリ数として、時間 $O(N\log(N+1)+Q\log(Q+1)+(N\sqrt Q+Q)\log(N+1))$、空間 $O(N+Q)$。
- 二次元前計算を持つ高速版 `InversionTable` と異なり、Mo 法と Fenwick 木で線形空間を使う。
