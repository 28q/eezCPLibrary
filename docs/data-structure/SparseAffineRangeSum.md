---
title: 巨大な配列への区間アフィン写像と区間和
documentation_of: ../../daily/data-structure/SparseAffineRangeSum.hpp
---

全要素が同じ値の巨大な整数列に対し、指定区間の各要素を同じアフィン写像で置換し、区間和を求める。

## API

たとえば長さ $10^9$ の空配列に、区間代入・加算・定数倍を混在させる。

- `SparseAffineRangeSum<T>(n,initial)`：長さ $N$ の一様な初期配列。既定値は 0。
- `apply(l,r,a,b)`：各値 $x$ を $ax+b$ に置換。`sum(l,r)` / `get(i)`：区間和・点値。
- `allocated_nodes()`：作成された木のノード数。照会で増えない。

添字と長さは `uint64_t`、区間は $0$ 始まりの半開範囲。$T$ は整数から変換できる可換環。
長さを値型に写した積やアフィン合成など、中間値も型で表せること。

## 計算量

各更新・照会 $O(\log N)$（$N\ge 2$）。$Q$ 回の更新で領域 $O(1+Q\log N)$。
