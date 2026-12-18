---
title: 二列から一つずつ選ぶ和の順位と個数
documentation_of: ../../daily/algorithm/SortedPairSumIndex.hpp
---

符号付き整数列 $A,B$ が与えられる。
各列から一つずつ要素を選ぶ全ての組 $(i,j)$ に対し、
和 $A_i+B_j$ の値域別の組数や、小さい方から $k$ 番目の和を求める。

## API

- `SortedPairSumIndex(a,b)`：値の列を受け取る。入力は未整列でもよい。
- `size()`：選び方の総数。
- `count_below(x)`、`count_at_most(x)`：和が $x$ 未満・以下になる組数。
- `count_between(lo,hi)`：閉区間 $[lo,hi]$ に和が入る組数。lo>hi なら 0。
- `kth(k)`：和の昇順で $0$ 始まりの $k$ 番目の値。
- `kth_pair(k)`：同じ順位の `{sum,first,second}`。和が同じときは入力中の添字 $(i,j)$ の辞書順。

異なる添字の組は和が等しくても別に数える。片方が空なら全体が空。範囲外の順位は `nullopt`。
片方が空なら和の検査・ソートを行わず、組数は 0。両方非空ならあり得る最小和・最大和を検査し、符号付き64ビットを超えると std::overflow_error。
組数は uint64_t で、積がこの範囲を超える場合は std::length_error。
各組を列挙せずに順位・範囲個数を照会できる。

## 計算量

$A$ と $B$ の長さを $N,M$ とする。構築 $O((N+M)\log(N+M+1))$、領域 $O(N+M)$。
閾値別の集計は二列を両端から走査して $O(N+M)$。
$W$ を和の値域を二分する回数（高々 64）とすると、`kth` は $O((W+1)(N+M))$。
添字付き取得は、追加で $O(N\log(M+1))$。
