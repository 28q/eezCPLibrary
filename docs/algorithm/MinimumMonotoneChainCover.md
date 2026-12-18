---
title: 列を最少本数の単調部分列に分割
documentation_of: ../../daily/algorithm/MinimumMonotoneChainCover.hpp
---

列に対して、すべての添字を一度ずつ用いる広義増加または狭義増加部分列への分割と、その最小本数を証明する逆方向の部分列を求める。要素の並べ替えはしない。

## API

- `minimum_monotone_chain_cover(a,strict=false,less={})`： `chains` に各部分列の元の添字を昇順で返す。`strict=true` は狭義増加で、比較上同値の値を同じ鎖に入れない。既定の広義では同値も入れられる。
- `obstruction` は同一の部分列に2個以上入れられない添字列。広義増加で分割する場合は狭義減少、狭義増加で分割する場合は広義減少になり、その長さは最小本数と等しい。各添字は 0 始まりで、障害列の添字も元の順序に従う。空列では両方空。

## 制約（適用条件）

- 比較器は狭義弱順序を与えること。`std::greater<>{}` なら減少列へ分ける。
- 追加できる末尾のうち、比較順で最後のものへ割り当てる。障害列のうち二つを同じ鎖へ入れられないため、その長さが必要本数の下界になる。時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：列を最少本数の昇順列に分ける、Dilworthの証拠列、minimum monotone subsequence chain cover.
