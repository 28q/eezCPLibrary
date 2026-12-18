---
title: 区間内の異なる値の個数・順位
documentation_of: ../../daily/data-structure/StaticRangeDistinctValueIndex.hpp
---

静的な整数列に対し、区間 $[l,r)$ に現れる値を重複を除いて昇順に並べる。
その第 $k$ 値と元の列での最初の出現位置、または指定した値域に入る値の種類数を求める。

例えば区間の値が $[5,5,1,7,1]$ なら、順位の対象は $[1,5,7]$ の三種類。

## API

- `StaticRangeDistinctValueIndex(values)`：静的な符号付き64ビット整数列を構築する。 `size()` は列長。
- `count(l,r)`：区間内の種類数。
- `count_less(l,r,x)`：区間内で $x$ 未満の値の種類数。
- `count_band(l,r,lo,hi)`：区間内で閉値域 $[lo,hi]$ に入る値の種類数。
- `kth(l,r,k)`：昇順の $0$ 始まり第 $k$ 値と、区間内でその値が初めて現れる元の添字 `{value,first}`。存在しなければ `nullopt`。

位置の範囲は半開区間。値域が逆なら種類数は $0$。
$N\le 2^{32}-1$。長さの超過は `std::length_error`、不正な位置区間は `std::out_of_range`。値域が逆でも位置区間は先に検査する。空の位置区間では個数は $0$、順位照会は `nullopt`。点更新はできない。

## 計算量

列長を $N$、異なる値の数を $\sigma$ とし、$L_N=\log(N+1)$、$L_\sigma=\log(\sigma+1)$ とする。

- 構築：$O(NL_NL_\sigma)$、全種類数の照会：$O(L_N)$。
- 値域別の種類数と順位照会：$O(L_NL_\sigma)$。
- 領域：$O(NL_\sigma+NL_NL_\sigma/64)$ ワード。大きな節点の順位表は64ビット単位に詰め、小さな節点の照会は高々64要素の直接走査。空列の構築・照会は定数時間。列全体の値が1種類なら各照会は定数時間。

区間内で各値を一度だけ数えるには、その値の区間内最初の出現だけを採用する。
ある位置 $i\in[l,r)$ が採用されるのは、その値の直前出現位置が $l$ 未満のときである。
値を分割する木の各節点で、この条件を満たす位置を数え、順位に応じて左右の子を選ぶ。同じ値の位置は元の添字順で保持するため、選んだ葉で区間内の最初の添字も得られる。

[Library Checker: Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) は全種類数だけを照会する場合。
値の順位や値域別の種類数が不要なら、`PersistentDistinctRange` やオフライン専用実装も使える。
