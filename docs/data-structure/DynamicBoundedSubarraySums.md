---
title: 点更新付き・長さ制約付き部分配列和の最小値・最大値
documentation_of: ../../daily/data-structure/DynamicBoundedSubarraySums.hpp
---

整数列と、採用する連続区間の長さの範囲 $[A,B]$ が与えられる。
一点の置換を処理しながら、指定区間 $[l,r)$ に完全に含まれる長さ $A$ 以上 $B$ 以下の連続区間のうち、
和が最小・最大になるものとその元の座標を求める。

## API

- `DynamicBoundedSubarraySums(values,min_len,max_len)`：初期列と固定の長さ範囲を指定する。
- `set(i,x)`：位置 $i$ の値の置換。 `size()`：列長。
- `query(l,r)`：半開区間に対する `{minimum,maximum}`。各結果は `{sum,left,right}` で、該当する長さがなければ両方とも `nullopt`。
- `Sum::decimal()`：和の十進文字列。 `Sum::as_int64()`：64ビット整数に収まる場合だけその値を返す。

和が等しいときは半開座標 $(left,right)$ が辞書順最小の区間を使う。
長さの制約は閉区間で、 $1\le A\le B$。一回の管理器で長さ制約は固定。
値は符号付き64ビット、列長 $N\le 2^{32}-1$。和は符号付き128ビット相当で厳密に扱う。
範囲外の添字・区間は `std::out_of_range`、$A=0$ または $A>B$ は `std::invalid_argument`。$B>N$ も有効。$A>N$ なら任意の照会で解がないが、点置換は可能。

## 計算量

$$B'=\min(B,N)$$ とする。
構築・領域は $$O(N\log B')$$、一点置換・区間照会は $$O(B'\log N)$$。$$B'=1$$ の構築・領域は $O(N)$、$N=1$ の操作と空列の構築・領域は定数。照会区間が $A$ 未満なら定数時間で解なしを返す。
長さ上限が小さい用途向け。長さ制約が不要なら `MaxSubarrayTree` を使える。

セグメント木の各節点で、最適区間と上限長までの接頭辞和・接尾辞和を持つ。
境界をまたぐ候補では、左の接尾辞の長さを変えながら、右の許容できる接頭辞長の範囲をずらす。
単調キューにより、各境界での候補探索を $$O(B')$$ にまとめられる。

[CSES Maximum Subarray Sum II](https://cses.fi/problemset/task/1644) は、更新なし・全体区間の最大だけを求める場合に対応する。
この場合は静的専用の `BoundedLengthMaxSubarray` の方が速い。
