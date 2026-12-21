---
title: 二つの区間の集合・多重集合を厳密に比較する
documentation_of: ../../daily/algorithm/OfflineSubarrayMultisetRelations.hpp
---

二つの静的な整数列 $A,B$ が与えられる。
各照会で $A$ と $B$ から一つずつ区間を指定し、それぞれに含まれる値の集合または多重集合を比較する。

共通部分・和集合の大きさ、等価判定、包含関係、最初に異なる値を求められる。
値の並び順は比較しない。ハッシュ衝突による誤判定はない。

## API

- `offline_subarray_multiset_relations(a,b,queries,block_width)`：照会の結果を元の順で返す。ブロック幅 $0$ は自動設定。
- `SubarrayMultisetQuery{a_left,a_right,b_left,b_right}`：両列の半開区間を指定する。
- `a_size,b_size`：各区間の長さ。 `a_distinct,b_distinct`：各区間の異なる値の種類数。
- `multiset_intersection`、`multiset_union()`：値ごとの個数の小さい方・大きい方をそれぞれ合計する。
- `set_intersection`、`set_union()`：両方または少なくとも一方に現れる値の種類数。
- `a_submultiset()`、`b_submultiset()`、`same_multiset()`：各方向の多重集合包含と等価判定。
- `a_subset()`、`b_subset()`、`same_set()`：重複を除いた集合について同様に判定。
- `first_multiplicity_difference`、`first_presence_difference`：個数・存在の有無が最初に異なる最小のキーと、両側の実際の出現回数。差がなければ `nullopt`。

二列の長さは同じでなくてもよい。同じ列を両引数に渡すこともできる。
値は符号付き64ビット全域。区間外の添字は例外。
すべての照会を最初に渡す必要があり、列の更新は行わない。

## 計算量

長い方の列長を $N$、照会数を $Q$、値の種類数を $K$、ブロック幅を $B$ とする。
値の圧縮と照会の整列は $O(N\log N+Q\log Q)$。 圧縮・整列の対象が $1$ 件以下なら、その作業は定数時間。
四次元 Mo の端点移動回数は
$O(QB+N(1+\lceil N/B\rceil)^3)$。既定のブロック幅は $N/Q^{1/4}$ 程度（最低 $1$）。
端点移動と最初の差の取得は、階層ビット集合で $O(\log_{64}(K+2))$。
領域は $O(N+Q)$。

最大規模で等価判定だけが必要な場合に常に高速とは限らない。
正確な比較に加えて、複数の集合統計や差の証拠をまとめて必要とする場合に向く。

[ABC367 F](https://atcoder.jp/contests/abc367/tasks/abc367_f) は、各照会で `same_multiset()` だけを使う場合に対応する。
