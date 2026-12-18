---
title: 列を最少本数の単調部分列に分割
documentation_of: ../../daily/algorithm/MinimumMonotoneChainCover.hpp
---

列に対して、全要素を重複なく広義増加または狭義増加の部分列へ分け、必要本数を最小にする。

## API

- `minimum_monotone_chain_cover(a,strict=false,less={})`： `chains` に各部分列の元の添字を昇順で返す。`strict=true` は狭義増加。
- `obstruction` は同一の部分列に2個以上入れられない添字列。広義増加で分割する場合は狭義減少、狭義増加で分割する場合は広義減少になり、その長さは最小本数と等しい。

## 制約（適用条件）

- 比較器は狭義弱順序を与えること。`std::greater<>{}` なら減少列へ分ける。
- 各部分列の末尾のうち追加できる値が最も大きいものに割り当てる。時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：列を最少本数の昇順列に分ける、Dilworthの証拠列、minimum monotone subsequence chain cover.
