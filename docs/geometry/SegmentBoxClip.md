---
title: 直線・半直線・線分の長方形内区間
documentation_of: ../../daily/geometry/SegmentBoxClip.hpp
---

整数座標で与えられた直線・半直線・線分と閉長方形に対して、長方形内に入るパラメータ区間を厳密に求める。

## API

- `clip_to_box(a,b,box,domain)`：$a+t(b-a)$ を考える。 `LinearDomain::line` は全実数、`ray` は $t\ge0$、`segment`（既定）は $0\le t\le1$。
- `AxisBox{lo,hi}` は座標ごとの閉区間。幅・高さ $0$ も許す。区間が逆転していれば例外。
- 交わらなければ外側の `std::optional` が空。交わる場合、`lo,hi` は閉区間を表す。各端は整数分子と正の分母の組で、約分はしない。片側の端が空なら無限遠を表す。
- $a=b$ なら結果は全パラメータ領域か空。

各座標は $[-10^9,10^9]$。時間・追加空間は $O(1)$。返却された有限端は `operator<` で分数のまま比較できる。
