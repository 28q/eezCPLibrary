---
title: 静的区間の異なる値の個数
documentation_of: ../../daily/data-structure/OfflineDistinctCount.hpp
---

数列 $a$ と半開区間 $[l_i,r_i)$ がまとめて与えられる。
各区間に現れる異なる値の個数を、照会の入力順に求める。

## API

- `offline_distinct_count(a, queries)`：`vector<T>` と `vector<pair<size_t,size_t>>` から、回答の `vector<size_t>` を返す。
- 第 3 引数に狭義弱順序の比較関数を指定できる。順序上で区別できない値は同一扱い。

各区間は $0\le l_i\le r_i\le |a|$。空区間は $0$。数列への更新はありません。
右端を左から進め、各値について最も右の出現位置だけを Fenwick 木に残します。

## 計算量

長さ $N$、照会数 $Q$ に対し、時間 $O((N+Q)\log(N+2))$、領域 $O(N+Q)$。
