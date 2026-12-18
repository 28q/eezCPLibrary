---
title: 部分集合・上位集合のゼータ変換
documentation_of: ../../daily/dp/SubsetZeta.hpp
---

部分集合を添字とする値の配列が与えられる。各集合について、その部分集合または上位集合の値を合計する。逆変換により元の配列を求められる。

## API

- `subset_zeta(a, superset=false)`：既定では $a[S]\gets\sum_{T\subseteq S}a[T]$ を in-place で計算。`true` では $T\supseteq S$ を集計する。
- `subset_mobius(a, superset=false)`：同じ方向のゼータ変換の逆変換。

## 制約（適用条件）

- 配列長 $N=2^k$。添字を $k$ ビットの集合と解釈する。
- ゼータ変換には可換な加算、逆変換には対応する減算が必要。
- $N\geq2$ で時間 $O(N\log N)$、追加空間 $O(1)$。$N=1$ では恒等変換。
