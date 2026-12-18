---
title: 最小長つき最大平均区間
documentation_of: ../../daily/optimization/MaximumDensitySegment.hpp
---

整数列と最小長 $L$ に対して、長さが $L$ 以上の連続区間の平均値を最大化し、該当区間を求める。

## API

- `maximum_density_segment(a, minimum_length)`： `numerator` が区間和、`denominator` が区間長、`left,right` が半開区間 $[l,r)$。分数は約分しない。同じ平均値なら辞書順最小の $(l,r)$。
- $L>N$ なら `nullopt`。$L=0$ は不正。

## 制約（適用条件）

- $N\leq10^6$、各値の絶対値は $10^6$ 以下。平均値を浮動小数点で比較しない。
- 接頭辞和の点列から下側凸包を作り、傾きの最大値を二分探索。時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：平均が最大の区間、長さ下限つき平均最大、maximum density segment.
