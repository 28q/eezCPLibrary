---
title: 出辺交換できる置換の巡回
documentation_of: ../../daily/data-structure/DynamicPermutationCycles.hpp
---

置換 $p$ に対し、指定した二頂点の行き先を交換する操作が与えられる。各時点の巡回の個数、所属する巡回、または $p^k(v)$ を求める。

## API

- `DynamicPermutationCycles(p,seed)`：$0,\ldots,N-1$ の置換から構築。既定 seed で再現可能。値の重複や範囲外の要素は `std::invalid_argument`、長さが `INT_MAX` を超えれば `std::length_error`。空置換の巡回数は 0。
- `swap_successors(u,v)`：現在の $p(u)$ と $p(v)$ を交換する。頂点の名前や入辺は入れ替えない。同じ頂点を指定すると何もしない。
- `successor(v,k)`：$p^k(v)$。$k$ は符号なし64ビットで、省略時は $1$。$k=0$ なら $v$ 自身で、大きな $k$ は巡回長で剰余を取る。
- `cycle_count()`、`cycle_size(v)`、`same_cycle(u,v)`：巡回数、長さ、同じ巡回かどうか。

頂点を指定する照会・更新では、存在しない頂点は `std::out_of_range`。
異なる頂点での出辺交換は、同じ巡回なら 2 つに分割し、別々の巡回なら 1 つに併合する。
期待時間は優先度の seed と操作列が独立なときの値。意図的に固定 seed に合わせた入力に対する均衡は保証しない。

## 計算量

頂点数 $N$ に対し、構築は期待 $O(N\log N)$、異なる頂点の出辺交換と個別照会は期待 $O(\log N)$。$N\le1$ では構築・個別照会・有効な更新は定数時間。
巡回数、同じ有効頂点を指定する出辺交換は $O(1)$、領域は $O(N)$。木が偏ったときの一操作は最悪 $O(N)$。
