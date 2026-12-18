---
title: 最長単調部分列の長さと個数
documentation_of: ../../daily/algorithm/LongestMonotoneSubsequenceCount.hpp
---

列と、単調性の比較規則が与えられる。
選ぶ位置を昇順に並べたとき、値が狭義増加または広義増加になる部分列に対し、
最大長と、その長さを達成する位置の選び方の個数を求める。

## API

- `count_longest_monotone_subsequences<Count>(a,order,less,one)`：全体の結果 `best` と各位置で終わる結果 `ending[i]` を返す。各結果は `{length,count}`。ending[i] は第 i 要素を必ず最後に選ぶ場合に限り、その条件での最長長と件数を返す。
- `order` は `LisOrder::strict`（既定）または `LisOrder::nondecreasing`。比較器は狭義弱順序。降順なら減少列を扱い、比較上同値な値を続けられるのは広義の場合だけ。
- `Count{}` を加法の零、`one`（既定値は `Count{1}`）を一通りの数とする。法を持つ型を指定するとその法で数えられる。

同じ値の並びでも添字の組が違えば別に数える。
空入力は best={0,one}、ending は空。既定の uint64_t は $2^{64}$ を法とする。
剰余やラップアラウンドにより count が 0 でも、length が正なら達成する部分列は存在する。正確な個数が必要なら、十分な範囲を持つ加算型を指定する。

## 計算量

$N$ 要素に対して時間 $O(N\log(N+1))$、領域 $O(N)$。
値の比較と個数の加算は定数時間とする。
