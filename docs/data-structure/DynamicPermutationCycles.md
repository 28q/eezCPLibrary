---
title: 出辺交換できる置換の巡回
documentation_of: ../../daily/data-structure/DynamicPermutationCycles.hpp
---

置換 $p$ に対し、指定した二頂点の行き先を交換する操作が与えられる。各時点の巡回の個数、所属する巡回、または $p^k(v)$ を求める。

## API

- `DynamicPermutationCycles(p,seed)`：$0,\ldots,N-1$ の置換から構築。既定 seed で再現可能。
- `swap_successors(u,v)`：現在の $p(u)$ と $p(v)$ を交換する。
- `successor(v,k)`：$p^k(v)$。$k$ は符号なし64ビットで、省略時は $1$。
- `cycle_count()`、`cycle_size(v)`、`same_cycle(u,v)`：巡回数、長さ、同じ巡回かどうか。

期待時間は優先度の seed と操作列が独立なときの値。意図的に固定 seed に合わせた入力に対する均衡は保証しない。

## 計算量

構築は期待 $O(N\log N)$、巡回数以外の更新・照会は期待 $O(\log N)$。
巡回数は $O(1)$、領域は $O(N)$。
