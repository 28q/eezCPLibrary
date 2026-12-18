---
title: 等差数列の区間加算と区間和
documentation_of: ../../daily/data-structure/ProgressionFenwick.hpp
---

ゼロで初期化した数列への操作として、指定区間に等差数列を加える。各時点での半開区間の和を求める。

## API

たとえば、区間の最初の位置に 3、次に 5、その次に 7 を足し、その後に部分和を求める。

- `ProgressionFenwick<T>(n)`：全て 0 の長さ $N$ の列。
- `add(l,r,first,step)`：$a_i$ に $first+(i-l)step$ を加える。
- `prefix_sum(r)` / `sum(l,r)` / `get(i)`：前半和・区間和・点の値。

区間は $0$ 始まりの半開範囲。$T$ は整数から変換できる可換環で、累積する中間値を表せること。
2 で割る操作は係数の整数計算で行うため、法が偶数の剰余型も使える。

## 計算量

構築と領域は $O(N)$。各更新・照会は $O(\log N)$（$N\ge 2$）。
