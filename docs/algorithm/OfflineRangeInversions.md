---
title: 区間転倒数・区間反転数の一括計算
documentation_of: ../../daily/algorithm/OfflineRangeInversions.hpp
---

列と半開区間列に対して、各区間内で $i<j$ かつ $a_i>a_j$ となる対の個数を求める。

## API

- `offline_range_inversions<T>(a, queries[, less])`：
  `span<const T>` で列、`span<const pair<int,int>>` で半開区間を渡します。
  反転数は `vector<long long>` で、照会の入力順に返ります。
  `a` を `vector<T>` のまま渡す場合はテンプレート引数 `T` を明示します。
- `less` は狭義弱順序です。反転の条件は `less(a[j],a[i])`。比較で同値な要素同士は数えません。
  更新のない列への一括照会に限ります。

## 制約（適用条件）

列長を $N$、照会数を $Q$ とすると、$$N,Q\leq\mathrm{INT\_MAX}$$、$0\leq L\leq R\leq N$。空区間の反転数は $0$。列長・照会数が上限を超えると `std::length_error`、逆順・範囲外の端点は `std::out_of_range`。

## 計算量

列の座標圧縮と照会の整列の後、Mo 法で窓を動かし、Fenwick 木で反転数の増減を求めます。
$N,Q>1$ なら時間 $O(N\sqrt Q\log N+Q\log Q)$、空間 $O(N+Q)$。
$Q=0$ は定数時間、$Q=1$ は $O(N\log N)$（$N\le1$ なら定数時間）、
$N\le1$ かつ $Q>1$ は $O(Q\log Q)$ です。比較・コピーは定数時間とします。

二次元前計算を持つ高速版 `InversionTable` と異なり、線形空間で処理します。
