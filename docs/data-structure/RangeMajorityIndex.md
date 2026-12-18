---
title: 静的区間の過半数要素
documentation_of: ../../daily/data-structure/RangeMajorityIndex.hpp
---

更新のない列と区間 $[l,r)$ が与えられる。
出現回数が $(r-l)/2$ を厳密に超える値を求める。そのような値がなければ、ないことを返します。

## API

- `RangeMajorityIndex(a)`：`vector<T>` から構築。値の同一性は `<` による順序上の同値。
- `majority(l,r)`：過半数の値を返す。要素が存在しない、半数ちょうど、または空区間なら `nullopt`。
- `count(l,r,x)`：指定した値の出現回数。`size()`：全体の長さ。

添字は $0\le l\le r\le N$。対消去で候補を一つに絞り、位置リストから回数を確認します。
比較で同値な表現が複数あれば、そのいずれかが返ります。

## 計算量

構築 $O(N\log(N+1))$、照会 $O(\log(N+1))$、領域 $O(N)$。
