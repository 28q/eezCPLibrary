---
title: 長さ制約付き連続区間の XOR 順位
documentation_of: ../../daily/algorithm/SubarrayXorEndingIndex.hpp
---

符号なし整数列が与えられる。
右端 $r$ と長さの範囲が指定されたとき、連続区間 $[l,r)$ の XOR を値順に並べた第 $k$ 区間、
または XOR が指定範囲に入る区間の個数を求める。

右端を固定せず、全区間に対して個数や最小・最大の XOR を求めることもできる。

## API

- `SubarrayXorEndingIndex(a)`： `uint64_t` の静的な列から構築する。
- `size()`：元の列長。
- `kth_ending(r,min_len,max_len,k,descending)`：右端が $r$、長さが閉区間 `[min_len,max_len]` に入る候補のうち、 $0$ 始まり第 $k$ 区間の `{value,left,right}`。順位がなければ `nullopt`。
- `count_ending(r,min_len,max_len,lo,hi)`：同じ右端・長さ制約で、XOR が閉区間 $[lo,hi]$ に入る区間数。
- `summarize(min_len,max_len,lo,hi)`：すべての右端を対象に、長さ・XOR の両制約を満たす区間数 `count` と、その中の極値 `minimum`、`maximum`。該当なしの場合、両極値は `nullopt`。

順位は既定で XOR の昇順。 `descending=true` で降順。同じ XOR の区間は左端が小さい順。
全体の極値が同値なら、座標の組 $(l,r)$ が辞書順最小のものを返す。
XOR 値域を省略すると `uint64_t` 全域。

$N\le 2^{32}-1$。区間は非空なので `min_len` は $1$ 以上、 `max_len\ge min_len`。
右端 $r$ は $0$ から $N$。範囲外の右端や不正な長さ範囲は例外。
長さの上限が右端を越える分は無視し、XOR の範囲が逆なら空の結果を返す。

## 計算量

$W$ を累積 XOR に必要なビット数（$0\leq W\leq 64$）とする。累積値がすべて $0$ ならレベルを構築しません。
構築 $O((N+1)(W+1))$、一右端の順位・個数照会 $O(W+1)$。
全体集約は、最小長 $A$ に対し $O(1+\max(0,N-A+1)(W+1))$。XOR の値域が逆順なら、引数の検査後に定数時間で空の結果を返す。
領域は $O(N+1+W\lceil(N+1)/64\rceil)$ ワード。

$[l,r)$ の XOR を二つの累積値の XOR として扱う。
左端候補は連続した添字区間なので、ビットベクトルを積んだウェーブレット行列で
累積値と $r$ の累積値との XOR 順位を求められる。

[CSES Maximum Xor Subarray](https://cses.fi/problemset/task/1655/) は、
長さ・XOR の制約なしに全体の最大を求める場合に対応する。
