---
title: 最長単調部分列の長さと個数
documentation_of: ../../daily/algorithm/LongestMonotoneSubsequenceCount.hpp
---

列と、単調性の比較規則が与えられる。
選ぶ位置を昇順に並べたとき、値が狭義増加または広義増加になる部分列に対し、
最大長と、その長さを達成する位置の選び方の個数を求める。

## API

- `count_longest_monotone_subsequences<Count>(a,order,less,one)`：全体の結果 `best` と各位置で終わる結果 `ending[i]` を返す。各結果は `{length,count}`。
- `order` は `LisOrder::strict`（既定）または `LisOrder::nondecreasing`。降順の比較関数を渡せば減少列を扱える。
- `Count{}` を加法の零、`one`（既定値は `Count{1}`）を一通りの数とする。法を持つ型を指定するとその法で数えられる。

同じ値の並びでも添字の組が違えば別に数える。
空入力は長さ $0$、空部分列一通り。既定の `uint64_t` は $2^{64}$ を法とするので厳密な値が必要なら桁あふれに注意。

## 計算量

$N$ 要素に対して時間 $O(N\log(N+1))$、領域 $O(N)$。
値の比較と個数の加算は定数時間とする。
