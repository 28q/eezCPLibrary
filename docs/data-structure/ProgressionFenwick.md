---
title: 等差数列の区間加算と区間和
documentation_of: ../../daily/data-structure/ProgressionFenwick.hpp
---

ゼロで初期化した数列への操作として、指定区間に等差数列を加える。各時点での半開区間の和を求める。

## API

たとえば、区間の最初の位置に 3、次に 5、その次に 7 を足し、その後に部分和を求める。

- `ProgressionFenwick<T>(n)`：全て 0 の長さ $N$ の列。
- `add(l,r,first,step)`：$a_i$ に $first+(i-l)step$ を加える。
- `prefix_sum(r)` / `sum(l,r)` / `get(i)`：$[0,r)$ の和・$[l,r)$ の和・第 $i$ 要素。`size()` は要素数。

添字は 0 始まり。空区間（$l=r$）の加算は何もしない、和は 0。
$0\le l\le r\le N$ に反する区間、または $i\ge N$ の点は `std::out_of_range`。
$T$ は整数から変換できる可換環。Fenwick 木で使う加算代入も必要で、係数の積・符号反転・累積が $T$ の範囲に収まること。
二項係数 $\binom{x}{2}$ の計算では、偶数の因子を整数として先に 2 で割る。
環で 2 の逆元を求めないので、法が偶数の剰余型も使える。

## 計算量

構築と領域は $O(N)$。各更新・照会は $O(\log N)$（$N\ge 2$）。
