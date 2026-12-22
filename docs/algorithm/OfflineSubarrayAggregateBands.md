---
title: 区間長と集約値で連続区間を数える
documentation_of: ../../daily/algorithm/OfflineSubarrayAggregateBands.hpp
---

長さ $N$ の列と、結合的な二項演算 $\circ$ が与えられる。
各照会で、連続区間の長さと区間集約値の両方について許容範囲が指定される。

長さが $[L,R]$ に入り、集約値 $A_l\circ\cdots\circ A_{r-1}$ が $[X,Y]$ に入る非空区間 $[l,r)$ の個数を求める。

## API

- `SubarrayAggregateBand<T>{min_length,max_length,low,high}`：長さの下限・上限と、集約値の下限・上限。すべて端を含む。
- `offline_subarray_aggregate_bands<T>(values,op,queries,less,equal)`：各照会の個数を元の順で返す。
- `op` は区間を左から右へ畳み込む結合的な二項演算。可換性・単位元は不要。
- `less` は集約値の狭義弱順序。 `equal` は同じ集約値としてまとめる判定。既定はそれぞれ `std::less<>` と `std::equal_to<>`。

`equal` で同値となる値は、範囲比較で区別されず、その後ろに同じ要素を結合しても同値のままであること。
$N\le 2^{32}-1$ で、答えは `uint64_t`、長さ超過は `std::length_error`。
最小長が $0$ または最大長より大きい場合は `std::invalid_argument`。集約値の上下限が逆の場合や、列長を超える長さしか許されない場合は $0$。

## 計算量

すべての右端に対し、集約値が等しい連続した左端候補を一つのランとする。
走査したラン数を $S$、有効な照会の最小長から最大長までの包絡と交わるラン数を $B$、照会数を $Q$、長さ・値の条件が有効な照会数を $$Q'$$ とする。包絡内の個々の長さが照会に実際に使われるとは限らない。

有効な照会が一つ以上なら、時間は $$O(N+Q+S+(B+Q')\log(B+Q'+N))$$、領域は $$O(N+B+Q)$$。有効な照会がなければ入力検査と零の結果作成だけなので時間・領域 $$O(Q)$$、集約演算は呼ばない。 $Q=0$ の早期終了は定数時間・領域。
ビット OR・AND や非負整数の GCD のように、右端ごとのラン数が少ない場合に向く。
一般の演算では $S$ が $O(N^2)$ になることがある。

同じ右端・同じ集約値のランを、長さの連続区間に写す。
集約値の順にランを追加し、長さの区間加算・区間和を Fenwick 木で扱う。
集約値の上限以下と、下限未満の個数の差が答えとなる。

## 対応する問題

- [Codeforces 475D: CGCDSSQ](https://codeforces.com/problemset/problem/475/D)：長さ制約なしで GCD が特定の値になる区間数。
- [LeetCode 3209: Number of Subarrays With AND Value of K](https://leetcode.com/problems/number-of-subarrays-with-and-value-of-k/)：長さ制約なしで AND が特定の値になる区間数。

集約値の一致だけを調べる場合は、ランから直接頻度表を作る方が簡潔。
